// [Alien pure view (rust) | 77 fns, 0 structs | 0 effectful]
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
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

/// Data definitions for AEAD, Keccak and SHA-512: lazy CPUID flag words, public AES Rcon, Keccak iota constants,
/// SHA-512 round constants and initial values, and error strings.
pub fn xa_air_rt_w1d_aead_data() -> Val {
    xa_append_fast(
        vec![
            vec![sym("data"), "rt_d_aead_hw_flags", "raw", vec![0, 0, 0, 0, 0, 0, 0, 0]],
            vec![sym("data"), "rt_d_aead_no_hw", "string", "ALIEN_NO_HW_AEAD"],
            vec![sym("data"), "rt_d_a64_sha2", "string", "ALIEN_A64_SHA2"],
            vec![sym("data"), "rt_d_sha_hw_probed", "raw", vec![0, 0, 0, 0, 0, 0, 0, 0]],
            vec![sym("data"), "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"],
            vec![sym("data"), "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"],
            vec![sym("data"), "rt_d_aead_bad_blk", "string", "AES-128-ECB: block must be 16 bytes\n"],
            vec![sym("data"), "rt_d_aes256_ecb_bad_key", "string", "AES-256-ECB: key must be 32 bytes\n"],
            vec![sym("data"), "rt_d_aes256_ecb_bad_blk", "string", "AES-256-ECB: block must be 16 bytes\n"],
            vec![
                sym("data"),
                "rt_d_aes128_dec_bad_key",
                "string",
                "AES-128-ECB-decrypt: key must be 16 bytes\n"
            ],
            vec![
                sym("data"),
                "rt_d_aes128_dec_bad_blk",
                "string",
                "AES-128-ECB-decrypt: block must be 16 bytes\n"
            ],
            vec![
                sym("data"),
                "rt_d_aes256_dec_bad_key",
                "string",
                "AES-256-ECB-decrypt: key must be 32 bytes\n"
            ],
            vec![
                sym("data"),
                "rt_d_aes256_dec_bad_blk",
                "string",
                "AES-256-ECB-decrypt: block must be 16 bytes\n"
            ],
            vec![sym("data"), "rt_d_aes128_cbc_bad_key", "string", "AES-128-CBC-MAC: key must be 16 bytes\n"],
            vec![sym("data"), "rt_d_aes128_cbc_bad_iv", "string", "AES-128-CBC-MAC: iv must be 16 bytes\n"],
            vec![
                sym("data"),
                "rt_d_aes128_cbc_bad_blks",
                "string",
                "AES-128-CBC-MAC: blocks length must be a multiple of 16 bytes\n"
            ],
            vec![sym("data"), "rt_d_aes128_ctr_bad_key", "string", "AES-128-CTR32BE: key must be 16 bytes\n"],
            vec![sym("data"), "rt_d_aes128_ctr_bad_iv", "string", "AES-128-CTR32BE: iv must be 16 bytes\n"],
            vec![
                sym("data"),
                "rt_d_aead_too_long",
                "string",
                "AEAD: plaintext exceeds the per-nonce length limit\n"
            ],
            vec![
                sym("data"),
                "rt_d_aes_rcon",
                "raw",
                vec![1, 2, 4, 8, 16, 32, 64, 128, 27, 54, 0, 0, 0, 0, 0, 0]
            ]
        ],
        xa_append_fast(
            xa_air_rt_w1d_keccak_data(),
            xa_append_fast(
                xa_air_rt_w1d_pq_data(),
                xa_append_fast(xa_air_rt_w1d_sha512_data(), xa_air_rt_w1d_ecc_data())
            )
        )
    )
}

/// Keccak data: the 24 FIPS 202 iota round constants as little-endian 64-bit slots and the parameter error string.
pub fn xa_air_rt_w1d_keccak_data() -> Val {
    vec![
        vec![
            sym("data"),
            "rt_d_keccak_rc",
            "raw",
            xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_kk_rc_halves(), None)
        ],
        vec![
            sym("data"),
            "rt_d_keccak_bad",
            "string",
            "Keccak: invalid sponge rate, domain byte, output length or state\n"
        ],
        vec![sym("data"), "rt_d_pqc_hw_flags", "raw", vec![0, 0, 0, 0, 0, 0, 0, 0]]
    ]
}

/// Boyar-Peralta 2011 115-gate AES S-box Boolean circuit rows `(dst op a b)` (x = XOR, a = AND, n = XNOR).
// local
fn xa_air_rt_w1d_aes_bp_gates() -> Val {
    vec![
        vec![sym("y14"), sym("x"), sym("x3"), sym("x5")],
        vec![sym("y13"), sym("x"), sym("x0"), sym("x6")],
        vec![sym("y9"), sym("x"), sym("x0"), sym("x3")],
        vec![sym("y8"), sym("x"), sym("x0"), sym("x5")],
        vec![sym("t0"), sym("x"), sym("x1"), sym("x2")],
        vec![sym("y1"), sym("x"), sym("t0"), sym("x7")],
        vec![sym("y4"), sym("x"), sym("y1"), sym("x3")],
        vec![sym("y12"), sym("x"), sym("y13"), sym("y14")],
        vec![sym("y2"), sym("x"), sym("y1"), sym("x0")],
        vec![sym("y5"), sym("x"), sym("y1"), sym("x6")],
        vec![sym("y3"), sym("x"), sym("y5"), sym("y8")],
        vec![sym("t1"), sym("x"), sym("x4"), sym("y12")],
        vec![sym("y15"), sym("x"), sym("t1"), sym("x5")],
        vec![sym("y20"), sym("x"), sym("t1"), sym("x1")],
        vec![sym("y6"), sym("x"), sym("y15"), sym("x7")],
        vec![sym("y10"), sym("x"), sym("y15"), sym("t0")],
        vec![sym("y11"), sym("x"), sym("y20"), sym("y9")],
        vec![sym("y7"), sym("x"), sym("x7"), sym("y11")],
        vec![sym("y17"), sym("x"), sym("y10"), sym("y11")],
        vec![sym("y19"), sym("x"), sym("y10"), sym("y8")],
        vec![sym("y16"), sym("x"), sym("t0"), sym("y11")],
        vec![sym("y21"), sym("x"), sym("y13"), sym("y16")],
        vec![sym("y18"), sym("x"), sym("x0"), sym("y16")],
        vec![sym("t2"), sym("a"), sym("y12"), sym("y15")],
        vec![sym("t3"), sym("a"), sym("y3"), sym("y6")],
        vec![sym("t4"), sym("x"), sym("t3"), sym("t2")],
        vec![sym("t5"), sym("a"), sym("y4"), sym("x7")],
        vec![sym("t6"), sym("x"), sym("t5"), sym("t2")],
        vec![sym("t7"), sym("a"), sym("y13"), sym("y16")],
        vec![sym("t8"), sym("a"), sym("y5"), sym("y1")],
        vec![sym("t9"), sym("x"), sym("t8"), sym("t7")],
        vec![sym("t10"), sym("a"), sym("y2"), sym("y7")],
        vec![sym("t11"), sym("x"), sym("t10"), sym("t7")],
        vec![sym("t12"), sym("a"), sym("y9"), sym("y11")],
        vec![sym("t13"), sym("a"), sym("y14"), sym("y17")],
        vec![sym("t14"), sym("x"), sym("t13"), sym("t12")],
        vec![sym("t15"), sym("a"), sym("y8"), sym("y10")],
        vec![sym("t16"), sym("x"), sym("t15"), sym("t12")],
        vec![sym("t17"), sym("x"), sym("t4"), sym("t14")],
        vec![sym("t18"), sym("x"), sym("t6"), sym("t16")],
        vec![sym("t19"), sym("x"), sym("t9"), sym("t14")],
        vec![sym("t20"), sym("x"), sym("t11"), sym("t16")],
        vec![sym("t21"), sym("x"), sym("t17"), sym("y20")],
        vec![sym("t22"), sym("x"), sym("t18"), sym("y19")],
        vec![sym("t23"), sym("x"), sym("t19"), sym("y21")],
        vec![sym("t24"), sym("x"), sym("t20"), sym("y18")],
        vec![sym("t25"), sym("x"), sym("t21"), sym("t22")],
        vec![sym("t26"), sym("a"), sym("t21"), sym("t23")],
        vec![sym("t27"), sym("x"), sym("t24"), sym("t26")],
        vec![sym("t28"), sym("a"), sym("t25"), sym("t27")],
        vec![sym("t29"), sym("x"), sym("t28"), sym("t22")],
        vec![sym("t30"), sym("x"), sym("t23"), sym("t24")],
        vec![sym("t31"), sym("x"), sym("t22"), sym("t26")],
        vec![sym("t32"), sym("a"), sym("t31"), sym("t30")],
        vec![sym("t33"), sym("x"), sym("t32"), sym("t24")],
        vec![sym("t34"), sym("x"), sym("t23"), sym("t33")],
        vec![sym("t35"), sym("x"), sym("t27"), sym("t33")],
        vec![sym("t36"), sym("a"), sym("t24"), sym("t35")],
        vec![sym("t37"), sym("x"), sym("t36"), sym("t34")],
        vec![sym("t38"), sym("x"), sym("t27"), sym("t36")],
        vec![sym("t39"), sym("a"), sym("t29"), sym("t38")],
        vec![sym("t40"), sym("x"), sym("t25"), sym("t39")],
        vec![sym("t41"), sym("x"), sym("t40"), sym("t37")],
        vec![sym("t42"), sym("x"), sym("t29"), sym("t33")],
        vec![sym("t43"), sym("x"), sym("t29"), sym("t40")],
        vec![sym("t44"), sym("x"), sym("t33"), sym("t37")],
        vec![sym("t45"), sym("x"), sym("t42"), sym("t41")],
        vec![sym("z0"), sym("a"), sym("t44"), sym("y15")],
        vec![sym("z1"), sym("a"), sym("t37"), sym("y6")],
        vec![sym("z2"), sym("a"), sym("t33"), sym("x7")],
        vec![sym("z3"), sym("a"), sym("t43"), sym("y16")],
        vec![sym("z4"), sym("a"), sym("t40"), sym("y1")],
        vec![sym("z5"), sym("a"), sym("t29"), sym("y7")],
        vec![sym("z6"), sym("a"), sym("t42"), sym("y11")],
        vec![sym("z7"), sym("a"), sym("t45"), sym("y17")],
        vec![sym("z8"), sym("a"), sym("t41"), sym("y10")],
        vec![sym("z9"), sym("a"), sym("t44"), sym("y12")],
        vec![sym("z10"), sym("a"), sym("t37"), sym("y3")],
        vec![sym("z11"), sym("a"), sym("t33"), sym("y4")],
        vec![sym("z12"), sym("a"), sym("t43"), sym("y13")],
        vec![sym("z13"), sym("a"), sym("t40"), sym("y5")],
        vec![sym("z14"), sym("a"), sym("t29"), sym("y2")],
        vec![sym("z15"), sym("a"), sym("t42"), sym("y9")],
        vec![sym("z16"), sym("a"), sym("t45"), sym("y14")],
        vec![sym("z17"), sym("a"), sym("t41"), sym("y8")],
        vec![sym("t46"), sym("x"), sym("z15"), sym("z16")],
        vec![sym("t47"), sym("x"), sym("z10"), sym("z11")],
        vec![sym("t48"), sym("x"), sym("z5"), sym("z13")],
        vec![sym("t49"), sym("x"), sym("z9"), sym("z10")],
        vec![sym("t50"), sym("x"), sym("z2"), sym("z12")],
        vec![sym("t51"), sym("x"), sym("z2"), sym("z5")],
        vec![sym("t52"), sym("x"), sym("z7"), sym("z8")],
        vec![sym("t53"), sym("x"), sym("z0"), sym("z3")],
        vec![sym("t54"), sym("x"), sym("z6"), sym("z7")],
        vec![sym("t55"), sym("x"), sym("z16"), sym("z17")],
        vec![sym("t56"), sym("x"), sym("z12"), sym("t48")],
        vec![sym("t57"), sym("x"), sym("t50"), sym("t53")],
        vec![sym("t58"), sym("x"), sym("z4"), sym("t46")],
        vec![sym("t59"), sym("x"), sym("z3"), sym("t54")],
        vec![sym("t60"), sym("x"), sym("t46"), sym("t57")],
        vec![sym("t61"), sym("x"), sym("z14"), sym("t57")],
        vec![sym("t62"), sym("x"), sym("t52"), sym("t58")],
        vec![sym("t63"), sym("x"), sym("t49"), sym("t58")],
        vec![sym("t64"), sym("x"), sym("z4"), sym("t59")],
        vec![sym("t65"), sym("x"), sym("t61"), sym("t62")],
        vec![sym("t66"), sym("x"), sym("z1"), sym("t63")],
        vec![sym("s0"), sym("x"), sym("t59"), sym("t63")],
        vec![sym("s6"), sym("n"), sym("t56"), sym("t62")],
        vec![sym("s7"), sym("n"), sym("t48"), sym("t60")],
        vec![sym("t67"), sym("x"), sym("t64"), sym("t65")],
        vec![sym("s3"), sym("x"), sym("t53"), sym("t66")],
        vec![sym("s4"), sym("x"), sym("t51"), sym("t66")],
        vec![sym("s5"), sym("x"), sym("t47"), sym("t65")],
        vec![sym("s1"), sym("n"), sym("t64"), sym("s3")],
        vec![sym("s2"), sym("n"), sym("t55"), sym("t67")]
    ]
}

/// Prefix Boyar-Peralta gate variable symbol `s` with `sbx_` to keep Alien-S locals distinct.
// local
fn xa_air_rt_w1d_aes_bp_sym(s: Val) -> Val {
    string_to_symbol(concat("sbx_", s.to_string()))
}

/// Emit input plane bindings `sbx_x{7-i}` from `ins` (LSB-first `p0..p7`).
// local
fn xa_air_rt_w1d_aes_bp_in(i: Val, xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        acc
    } else {
        xa_air_rt_w1d_aes_bp_in((i + 1), tail(xs), cons(
            vec![
                xa_air_rt_w1d_aes_bp_sym(string_to_symbol(concat("x", (7 - i).to_string()))),
                sym("i64"),
                head(xs)
            ],
            acc
        ))
    }
}

/// Emit 115 Boyar-Peralta gate bindings using `ones` as the active-lane XNOR mask.
// local
fn xa_air_rt_w1d_aes_bp_emit(ones: Val, gs: Val, acc: Val) -> Val {
    if gs.is_none() {
        acc
    } else {
        let g = head(gs);
        let op = head(tail(g));
        let ga = xa_air_rt_w1d_aes_bp_sym(head(tail(tail(g))));
        let gb = xa_air_rt_w1d_aes_bp_sym(head(tail(tail(tail(g)))));
        let rhs = (if al_eq(op, sym("a")) { vec![sym("and"), ga, gb] } else { (if al_eq(op, sym("n")) { vec![sym("xor"), vec![sym("xor"), ga, gb], ones] } else { vec![sym("xor"), ga, gb] }) });
        xa_air_rt_w1d_aes_bp_emit(ones, tail(gs), cons(vec![xa_air_rt_w1d_aes_bp_sym(head(g)), sym("i64"), rhs], acc))
    }
}

/// Emit output plane bindings `outs` (LSB-first `s0..s7`) from `sbx_s{7-i}`.
// local
fn xa_air_rt_w1d_aes_bp_out(i: Val, os: Val, acc: Val) -> Val {
    if os.is_none() {
        acc
    } else {
        xa_air_rt_w1d_aes_bp_out((i + 1), tail(os), cons(
            vec![
                head(os),
                sym("i64"),
                xa_air_rt_w1d_aes_bp_sym(string_to_symbol(concat("s", (7 - i).to_string())))
            ],
            acc
        ))
    }
}

/// Build an Alien-S `(let* ...)` evaluating the Boyar-Peralta AES S-box over 8 bit-planes `ins` -> `outs`.
pub fn xa_air_rt_w1d_aes_bp_sbox(ones: Val, ins: Val, outs: Val, body: Val) -> Val {
    let b1 = xa_air_rt_w1d_aes_bp_in(0, ins, None);
    let b2 = xa_air_rt_w1d_aes_bp_emit(ones, xa_air_rt_w1d_aes_bp_gates(), b1);
    let b3 = xa_air_rt_w1d_aes_bp_out(0, outs, b2);
    vec![sym("let*"), reverse(b3), body]
}

/// 4-lane 64-bit ShiftRows AST on one bit-plane `p` (each 16-bit lane stores byte (r,c) at bit 4r+c).
pub fn xa_air_rt_w1d_aes_sr(p: Val) -> Val {
    vec![
        sym("or"),
        vec![
            sym("or"),
            vec![
                sym("or"),
                vec![sym("and"), p, 4222189076152335],
                vec![sym("and"), vec![sym("shr"), p, 1], 31525678435270768]
            ],
            vec![
                sym("or"),
                vec![sym("and"), vec![sym("shl"), p, 3], 36029346783166592],
                vec![sym("and"), vec![sym("shr"), p, 2], 216176080698999552]
            ]
        ],
        vec![
            sym("or"),
            vec![
                sym("or"),
                vec![sym("and"), vec![sym("shl"), p, 2], 864704322795998208],
                vec![sym("and"), vec![sym("shr"), p, 3], 1152939097061330944]
            ],
            vec![sym("and"), vec![sym("shl"), p, 1], -2305596714850918400]
        ]
    ]
}

/// 4-lane 64-bit InvShiftRows AST on one bit-plane `p`.
pub fn xa_air_rt_w1d_aes_isr(p: Val) -> Val {
    vec![
        sym("or"),
        vec![
            sym("or"),
            vec![
                sym("or"),
                vec![sym("and"), p, 4222189076152335],
                vec![sym("and"), vec![sym("shl"), p, 1], 63051356870541536]
            ],
            vec![
                sym("or"),
                vec![sym("and"), vec![sym("shr"), p, 3], 4503668347895824],
                vec![sym("and"), vec![sym("shr"), p, 2], 216176080698999552]
            ]
        ],
        vec![
            sym("or"),
            vec![
                sym("or"),
                vec![sym("and"), vec![sym("shl"), p, 2], 864704322795998208],
                vec![sym("and"), vec![sym("shr"), p, 1], 8070573679429316608]
            ],
            vec![sym("and"), vec![sym("shl"), p, 3], -9223231297218904064]
        ]
    ]
}

/// 4-lane 64-bit column row-rotation by 1 AST on one bit-plane `p`.
pub fn xa_air_rt_w1d_aes_rr1(p: Val) -> Val {
    vec![
        sym("or"),
        vec![sym("and"), vec![sym("shr"), p, 4], 1152657617789587455],
        vec![sym("and"), vec![sym("shl"), p, 12], -1152657617789587456]
    ]
}

/// 4-lane 64-bit column row-rotation by 2 AST on one bit-plane `p`.
pub fn xa_air_rt_w1d_aes_rr2(p: Val) -> Val {
    vec![
        sym("or"),
        vec![sym("and"), vec![sym("shr"), p, 8], 71777214294589695],
        vec![sym("and"), vec![sym("shl"), p, 8], -71777214294589696]
    ]
}

/// Generated routine `rt_w1d_aes_sub_bytes(x)`: constant-time bitsliced Boyar-Peralta S-box over 8 byte lanes.
// local
fn xa_air_rt_w1d_aes_sub_bytes_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1d_aes_sub_bytes",
        vec![vec![sym("x"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard"), sym("no-tc")],
        vec![
            sym("let*"),
            vec![
                vec![sym("m"), sym("i64"), 72340172838076673],
                vec![sym("p0"), sym("i64"), vec![sym("and"), sym("x"), sym("m")]],
                vec![sym("p1"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("x"), 1], sym("m")]],
                vec![sym("p2"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("x"), 2], sym("m")]],
                vec![sym("p3"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("x"), 3], sym("m")]],
                vec![sym("p4"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("x"), 4], sym("m")]],
                vec![sym("p5"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("x"), 5], sym("m")]],
                vec![sym("p6"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("x"), 6], sym("m")]],
                vec![sym("p7"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("x"), 7], sym("m")]]
            ],
            xa_air_rt_w1d_aes_bp_sbox(sym("m"), vec![sym("p0"), sym("p1"), sym("p2"), sym("p3"), sym("p4"), sym("p5"), sym("p6"), sym("p7")], vec![sym("s0"), sym("s1"), sym("s2"), sym("s3"), sym("s4"), sym("s5"), sym("s6"), sym("s7")], vec![
                sym("ret"),
                vec![
                    sym("or"),
                    vec![
                        sym("or"),
                        vec![sym("or"), sym("s0"), vec![sym("shl"), sym("s1"), 1]],
                        vec![sym("or"), vec![sym("shl"), sym("s2"), 2], vec![sym("shl"), sym("s3"), 3]]
                    ],
                    vec![
                        sym("or"),
                        vec![sym("or"), vec![sym("shl"), sym("s4"), 4], vec![sym("shl"), sym("s5"), 5]],
                        vec![sym("or"), vec![sym("shl"), sym("s6"), 6], vec![sym("shl"), sym("s7"), 7]]
                    ]
                ]
            ])
        ]
    ]
}

/// Generated routine `rt_w1d_aes_enc_planes(rkp, nr, pl)`: constant-time 4-block bitsliced AES encryption in place.
// local
fn xa_air_rt_w1d_aes_enc_planes_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1d_aes_enc_planes",
        vec![vec![sym("rkp"), sym("ptr")], vec![sym("nr"), sym("i64")], vec![sym("pl"), sym("ptr")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard"), sym("no-tc")],
        vec![
            sym("let"),
            vec![
                vec![
                    sym("p0"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 0],
                        vec![sym("load"), sym("i64"), sym("rkp"), 0]
                    ]
                ],
                vec![
                    sym("p1"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 8],
                        vec![sym("load"), sym("i64"), sym("rkp"), 8]
                    ]
                ],
                vec![
                    sym("p2"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 16],
                        vec![sym("load"), sym("i64"), sym("rkp"), 16]
                    ]
                ],
                vec![
                    sym("p3"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 24],
                        vec![sym("load"), sym("i64"), sym("rkp"), 24]
                    ]
                ],
                vec![
                    sym("p4"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 32],
                        vec![sym("load"), sym("i64"), sym("rkp"), 32]
                    ]
                ],
                vec![
                    sym("p5"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 40],
                        vec![sym("load"), sym("i64"), sym("rkp"), 40]
                    ]
                ],
                vec![
                    sym("p6"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 48],
                        vec![sym("load"), sym("i64"), sym("rkp"), 48]
                    ]
                ],
                vec![
                    sym("p7"),
                    sym("i64"),
                    vec![
                        sym("xor"),
                        vec![sym("load"), sym("i64"), sym("pl"), 56],
                        vec![sym("load"), sym("i64"), sym("rkp"), 56]
                    ]
                ],
                vec![sym("r"), sym("i64"), 1]
            ],
            vec![
                sym("while"),
                vec![sym("<="), sym("r"), sym("nr")],
                vec![
                    sym("let"),
                    vec![vec![sym("ro"), sym("i64"), vec![sym("shl"), sym("r"), 6]]],
                    xa_air_rt_w1d_aes_bp_sbox(-1, vec![sym("p0"), sym("p1"), sym("p2"), sym("p3"), sym("p4"), sym("p5"), sym("p6"), sym("p7")], vec![sym("s0"), sym("s1"), sym("s2"), sym("s3"), sym("s4"), sym("s5"), sym("s6"), sym("s7")], vec![
                        sym("let*"),
                        vec![
                            vec![sym("u0"), sym("i64"), xa_air_rt_w1d_aes_sr(sym("s0"))],
                            vec![sym("u1"), sym("i64"), xa_air_rt_w1d_aes_sr(sym("s1"))],
                            vec![sym("u2"), sym("i64"), xa_air_rt_w1d_aes_sr(sym("s2"))],
                            vec![sym("u3"), sym("i64"), xa_air_rt_w1d_aes_sr(sym("s3"))],
                            vec![sym("u4"), sym("i64"), xa_air_rt_w1d_aes_sr(sym("s4"))],
                            vec![sym("u5"), sym("i64"), xa_air_rt_w1d_aes_sr(sym("s5"))],
                            vec![sym("u6"), sym("i64"), xa_air_rt_w1d_aes_sr(sym("s6"))],
                            vec![sym("u7"), sym("i64"), xa_air_rt_w1d_aes_sr(sym("s7"))]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("r"), sym("nr")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("v0"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("u0"))],
                                    vec![sym("v1"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("u1"))],
                                    vec![sym("v2"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("u2"))],
                                    vec![sym("v3"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("u3"))],
                                    vec![sym("v4"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("u4"))],
                                    vec![sym("v5"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("u5"))],
                                    vec![sym("v6"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("u6"))],
                                    vec![sym("v7"), sym("i64"), xa_air_rt_w1d_aes_rr1(sym("u7"))],
                                    vec![sym("t0"), sym("i64"), vec![sym("xor"), sym("u0"), sym("v0")]],
                                    vec![sym("t1"), sym("i64"), vec![sym("xor"), sym("u1"), sym("v1")]],
                                    vec![sym("t2"), sym("i64"), vec![sym("xor"), sym("u2"), sym("v2")]],
                                    vec![sym("t3"), sym("i64"), vec![sym("xor"), sym("u3"), sym("v3")]],
                                    vec![sym("t4"), sym("i64"), vec![sym("xor"), sym("u4"), sym("v4")]],
                                    vec![sym("t5"), sym("i64"), vec![sym("xor"), sym("u5"), sym("v5")]],
                                    vec![sym("t6"), sym("i64"), vec![sym("xor"), sym("u6"), sym("v6")]],
                                    vec![sym("t7"), sym("i64"), vec![sym("xor"), sym("u7"), sym("v7")]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p0"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), sym("t7"), sym("v0")],
                                        vec![
                                            sym("xor"),
                                            xa_air_rt_w1d_aes_rr2(sym("t0")),
                                            vec![sym("load"), sym("i64"), sym("rkp"), sym("ro")]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p1"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("t0"), sym("t7")], sym("v1")],
                                        vec![
                                            sym("xor"),
                                            xa_air_rt_w1d_aes_rr2(sym("t1")),
                                            vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 8]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p2"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), sym("t1"), sym("v2")],
                                        vec![
                                            sym("xor"),
                                            xa_air_rt_w1d_aes_rr2(sym("t2")),
                                            vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 16]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p3"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("t2"), sym("t7")], sym("v3")],
                                        vec![
                                            sym("xor"),
                                            xa_air_rt_w1d_aes_rr2(sym("t3")),
                                            vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 24]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p4"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), vec![sym("xor"), sym("t3"), sym("t7")], sym("v4")],
                                        vec![
                                            sym("xor"),
                                            xa_air_rt_w1d_aes_rr2(sym("t4")),
                                            vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 32]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p5"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), sym("t4"), sym("v5")],
                                        vec![
                                            sym("xor"),
                                            xa_air_rt_w1d_aes_rr2(sym("t5")),
                                            vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 40]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p6"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), sym("t5"), sym("v6")],
                                        vec![
                                            sym("xor"),
                                            xa_air_rt_w1d_aes_rr2(sym("t6")),
                                            vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 48]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p7"),
                                    vec![
                                        sym("xor"),
                                        vec![sym("xor"), sym("t6"), sym("v7")],
                                        vec![
                                            sym("xor"),
                                            xa_air_rt_w1d_aes_rr2(sym("t7")),
                                            vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 56]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("set!"),
                                    sym("p0"),
                                    vec![sym("xor"), sym("u0"), vec![sym("load"), sym("i64"), sym("rkp"), sym("ro")]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p1"),
                                    vec![sym("xor"), sym("u1"), vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 8]]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p2"),
                                    vec![
                                        sym("xor"),
                                        sym("u2"),
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 16]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p3"),
                                    vec![
                                        sym("xor"),
                                        sym("u3"),
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 24]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p4"),
                                    vec![
                                        sym("xor"),
                                        sym("u4"),
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 32]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p5"),
                                    vec![
                                        sym("xor"),
                                        sym("u5"),
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 40]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p6"),
                                    vec![
                                        sym("xor"),
                                        sym("u6"),
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 48]]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("p7"),
                                    vec![
                                        sym("xor"),
                                        sym("u7"),
                                        vec![sym("load"), sym("i64"), sym("rkp"), vec![sym("+"), sym("ro"), 56]]
                                    ]
                                ]
                            ]
                        ]
                    ]),
                    vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                ]
            ],
            vec![sym("store"), sym("i64"), sym("pl"), 0, sym("p0")],
            vec![sym("store"), sym("i64"), sym("pl"), 8, sym("p1")],
            vec![sym("store"), sym("i64"), sym("pl"), 16, sym("p2")],
            vec![sym("store"), sym("i64"), sym("pl"), 24, sym("p3")],
            vec![sym("store"), sym("i64"), sym("pl"), 32, sym("p4")],
            vec![sym("store"), sym("i64"), sym("pl"), 40, sym("p5")],
            vec![sym("store"), sym("i64"), sym("pl"), 48, sym("p6")],
            vec![sym("store"), sym("i64"), sym("pl"), 56, sym("p7")]
        ]
    ]
}

/// Portable constant-time bitsliced AES-128/256 key expansion, plane pack/unpack, and single-block encryption.
// local
fn xa_air_rt_w1d_aead_aes_sw() -> Val {
    cons(
        xa_air_rt_w1d_aes_sub_bytes_routine(),
        cons(
            xa_air_rt_w1d_aes_enc_planes_routine(),
            vec![
                vec![
                    sym("routine"),
                    "rt_w1d_aes_zero_regs",
                    vec![vec![sym("z"), sym("ptr")]],
                    sym("->"),
                    vec![sym("i64")],
                    vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("v0"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 0]],
                            vec![sym("v1"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 8]],
                            vec![sym("v2"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 16]],
                            vec![sym("v3"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 24]],
                            vec![sym("v4"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 32]],
                            vec![sym("v5"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 40]],
                            vec![sym("v6"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 48]],
                            vec![sym("v7"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 56]],
                            vec![sym("v8"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 64]],
                            vec![sym("v9"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 72]],
                            vec![sym("v10"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 80]],
                            vec![sym("v11"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 88]],
                            vec![sym("v12"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 96]],
                            vec![sym("v13"), sym("i64"), vec![sym("load-acq"), sym("i64"), sym("z"), 104]]
                        ],
                        vec![
                            sym("ret"),
                            vec![
                                sym("xor"),
                                vec![
                                    sym("xor"),
                                    vec![sym("xor"), vec![sym("xor"), sym("v0"), sym("v1")], vec![sym("xor"), sym("v2"), sym("v3")]],
                                    vec![sym("xor"), vec![sym("xor"), sym("v4"), sym("v5")], vec![sym("xor"), sym("v6"), sym("v7")]]
                                ],
                                vec![
                                    sym("xor"),
                                    vec![sym("xor"), vec![sym("xor"), sym("v8"), sym("v9")], vec![sym("xor"), sym("v10"), sym("v11")]],
                                    vec![sym("xor"), sym("v12"), sym("v13")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_aes_scrub_stack",
                    None,
                    sym("->"),
                    None,
                    vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline")],
                    vec![
                        sym("let"),
                        vec![vec![sym("buf"), sym("ptr"), vec![sym("alloca"), 3072]]],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("buf"), 3072],
                        vec![
                            sym("let"),
                            vec![vec![sym("z"), sym("i64"), vec![sym("call"), "rt_w1d_aes_zero_regs", sym("buf")]]],
                            vec![sym("set!"), sym("z"), sym("z")]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_aes128_expand_sw",
                    vec![vec![sym("kp"), sym("i64")], vec![sym("rk"), sym("ptr")]],
                    sym("->"),
                    None,
                    vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_aes_rcon"]]]
                            ]
                        ],
                        vec![sym("memcpy"), sym("rk"), vec![sym("i64->ptr"), sym("kp")], 16],
                        vec![
                            sym("let"),
                            vec![vec![sym("r"), sym("i64"), 0]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("r"), 10],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("po"), sym("i64"), vec![sym("*"), sym("r"), 16]],
                                        vec![sym("no"), sym("i64"), vec![sym("+"), sym("po"), 16]],
                                        vec![
                                            sym("word"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i32"), sym("rk"), vec![sym("+"), sym("po"), 12]]
                                            ]
                                        ],
                                        vec![
                                            sym("rot"),
                                            sym("i64"),
                                            vec![sym("or"), vec![sym("shr"), sym("word"), 8], vec![sym("shl"), sym("word"), 24]]
                                        ],
                                        vec![sym("sb"), sym("i64"), vec![sym("call"), "rt_w1d_aes_sub_bytes", sym("rot")]],
                                        vec![
                                            sym("first"),
                                            sym("i32"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![
                                                    sym("xor"),
                                                    sym("sb"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("rc"), sym("r")]]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("w0"),
                                            sym("i32"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![
                                                    sym("xor"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("rk"), sym("po")]],
                                                    vec![sym("zext"), sym("i64"), sym("first")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("w1"),
                                            sym("i32"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![
                                                    sym("xor"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i32"), sym("rk"), vec![sym("+"), sym("po"), 4]]
                                                    ],
                                                    vec![sym("zext"), sym("i64"), sym("w0")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("w2"),
                                            sym("i32"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![
                                                    sym("xor"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i32"), sym("rk"), vec![sym("+"), sym("po"), 8]]
                                                    ],
                                                    vec![sym("zext"), sym("i64"), sym("w1")]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("w3"),
                                            sym("i32"),
                                            vec![
                                                sym("trunc"),
                                                sym("i32"),
                                                vec![
                                                    sym("xor"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i32"), sym("rk"), vec![sym("+"), sym("po"), 12]]
                                                    ],
                                                    vec![sym("zext"), sym("i64"), sym("w2")]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i32"), sym("rk"), sym("no"), sym("w0")],
                                    vec![sym("store"), sym("i32"), sym("rk"), vec![sym("+"), sym("no"), 4], sym("w1")],
                                    vec![sym("store"), sym("i32"), sym("rk"), vec![sym("+"), sym("no"), 8], sym("w2")],
                                    vec![sym("store"), sym("i32"), sym("rk"), vec![sym("+"), sym("no"), 12], sym("w3")]
                                ],
                                vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_aes256_expand_sw",
                    vec![vec![sym("kp"), sym("i64")], vec![sym("rk"), sym("ptr")]],
                    sym("->"),
                    None,
                    vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("rc"),
                                sym("ptr"),
                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_aes_rcon"]]]
                            ]
                        ],
                        vec![sym("memcpy"), sym("rk"), vec![sym("i64->ptr"), sym("kp")], 32],
                        vec![
                            sym("let"),
                            vec![vec![sym("i"), sym("i64"), 8]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), 60],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("prev"),
                                            sym("i64"),
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i32"), sym("rk"), vec![sym("*"), vec![sym("-"), sym("i"), 1], 4]]
                                            ]
                                        ],
                                        vec![sym("m"), sym("i64"), vec![sym("and"), sym("i"), 7]],
                                        vec![
                                            sym("rot"),
                                            sym("i64"),
                                            vec![sym("or"), vec![sym("shr"), sym("prev"), 8], vec![sym("shl"), sym("prev"), 24]]
                                        ],
                                        vec![
                                            sym("tw"),
                                            sym("i64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("m"), 0],
                                                vec![
                                                    sym("xor"),
                                                    vec![sym("call"), "rt_w1d_aes_sub_bytes", sym("rot")],
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![sym("load"), sym("i8"), sym("rc"), vec![sym("-"), vec![sym("shr"), sym("i"), 3], 1]]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("m"), 4],
                                                    vec![sym("call"), "rt_w1d_aes_sub_bytes", sym("prev")],
                                                    sym("prev")
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i32"),
                                        sym("rk"),
                                        vec![sym("*"), sym("i"), 4],
                                        vec![
                                            sym("trunc"),
                                            sym("i32"),
                                            vec![
                                                sym("xor"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![sym("load"), sym("i32"), sym("rk"), vec![sym("*"), vec![sym("-"), sym("i"), 8], 4]]
                                                ],
                                                sym("tw")
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_aes_pack1",
                    vec![vec![sym("bp"), sym("i64")], vec![sym("pl"), sym("ptr")], vec![sym("sh"), sym("i64")]],
                    sym("->"),
                    None,
                    vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                            vec![
                                sym("w0"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 0]]
                            ],
                            vec![
                                sym("w1"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 4]]
                            ],
                            vec![
                                sym("w2"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 8]]
                            ],
                            vec![
                                sym("w3"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 12]]
                            ],
                            vec![sym("m"), sym("i64"), 16843009],
                            vec![sym("k"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), 8],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("x"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![
                                                sym("or"),
                                                vec![sym("and"), vec![sym("shr"), sym("w0"), sym("k")], sym("m")],
                                                vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w1"), sym("k")], sym("m")], 1]
                                            ],
                                            vec![
                                                sym("or"),
                                                vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w2"), sym("k")], sym("m")], 2],
                                                vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w3"), sym("k")], sym("m")], 3]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("y"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("or"), sym("x"), vec![sym("shr"), sym("x"), 4]], 16711935]
                                    ],
                                    vec![
                                        sym("g"),
                                        sym("i64"),
                                        vec![sym("and"), vec![sym("or"), sym("y"), vec![sym("shr"), sym("y"), 8]], 65535]
                                    ],
                                    vec![sym("o"), sym("i64"), vec![sym("shl"), sym("k"), 3]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sh"), 0],
                                    vec![sym("store"), sym("i64"), sym("pl"), sym("o"), sym("g")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("pl"),
                                        sym("o"),
                                        vec![
                                            sym("or"),
                                            vec![sym("load"), sym("i64"), sym("pl"), sym("o")],
                                            vec![sym("shl"), sym("g"), sym("sh")]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_aes_unpack1",
                    vec![vec![sym("pl"), sym("ptr")], vec![sym("sh"), sym("i64")], vec![sym("op"), sym("i64")]],
                    sym("->"),
                    None,
                    vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), sym("op")]],
                            vec![sym("w0"), sym("i64"), 0],
                            vec![sym("w1"), sym("i64"), 0],
                            vec![sym("w2"), sym("i64"), 0],
                            vec![sym("w3"), sym("i64"), 0],
                            vec![sym("m"), sym("i64"), 16843009],
                            vec![sym("k"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), 8],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("p"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![sym("shr"), vec![sym("load"), sym("i64"), sym("pl"), vec![sym("shl"), sym("k"), 3]], sym("sh")],
                                            65535
                                        ]
                                    ],
                                    vec![
                                        sym("u"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("and"), sym("p"), 255],
                                            vec![sym("shl"), vec![sym("and"), sym("p"), 65280], 8]
                                        ]
                                    ],
                                    vec![
                                        sym("x"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("and"), sym("u"), 983055],
                                            vec![sym("shl"), vec![sym("and"), sym("u"), 15728880], 4]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("w0"),
                                    vec![sym("or"), sym("w0"), vec![sym("shl"), vec![sym("and"), sym("x"), sym("m")], sym("k")]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("w1"),
                                    vec![
                                        sym("or"),
                                        sym("w1"),
                                        vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("x"), 1], sym("m")], sym("k")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("w2"),
                                    vec![
                                        sym("or"),
                                        sym("w2"),
                                        vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("x"), 2], sym("m")], sym("k")]
                                    ]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("w3"),
                                    vec![
                                        sym("or"),
                                        sym("w3"),
                                        vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("x"), 3], sym("m")], sym("k")]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![sym("store"), sym("i32"), sym("dst"), 0, vec![sym("trunc"), sym("i32"), sym("w0")]],
                        vec![sym("store"), sym("i32"), sym("dst"), 4, vec![sym("trunc"), sym("i32"), sym("w1")]],
                        vec![sym("store"), sym("i32"), sym("dst"), 8, vec![sym("trunc"), sym("i32"), sym("w2")]],
                        vec![sym("store"), sym("i32"), sym("dst"), 12, vec![sym("trunc"), sym("i32"), sym("w3")]]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_aes_pack_rk",
                    vec![vec![sym("rk"), sym("ptr")], vec![sym("nr"), sym("i64")], vec![sym("rkp"), sym("ptr")]],
                    sym("->"),
                    None,
                    vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                    vec![
                        sym("let"),
                        vec![vec![sym("r"), sym("i64"), 0], vec![sym("m"), sym("i64"), 16843009]],
                        vec![
                            sym("while"),
                            vec![sym("<="), sym("r"), sym("nr")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("rp"), sym("i64"), vec![sym("shl"), sym("r"), 4]],
                                    vec![sym("dp"), sym("i64"), vec![sym("shl"), sym("r"), 6]],
                                    vec![
                                        sym("w0"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("rk"), sym("rp")]]
                                    ],
                                    vec![
                                        sym("w1"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), sym("rk"), vec![sym("+"), sym("rp"), 4]]
                                        ]
                                    ],
                                    vec![
                                        sym("w2"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), sym("rk"), vec![sym("+"), sym("rp"), 8]]
                                        ]
                                    ],
                                    vec![
                                        sym("w3"),
                                        sym("i64"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), sym("rk"), vec![sym("+"), sym("rp"), 12]]
                                        ]
                                    ],
                                    vec![sym("k"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), 8],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("x"),
                                                sym("i64"),
                                                vec![
                                                    sym("or"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("and"), vec![sym("shr"), sym("w0"), sym("k")], sym("m")],
                                                        vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w1"), sym("k")], sym("m")], 1]
                                                    ],
                                                    vec![
                                                        sym("or"),
                                                        vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w2"), sym("k")], sym("m")], 2],
                                                        vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("w3"), sym("k")], sym("m")], 3]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("y"),
                                                sym("i64"),
                                                vec![sym("and"), vec![sym("or"), sym("x"), vec![sym("shr"), sym("x"), 4]], 16711935]
                                            ],
                                            vec![
                                                sym("g"),
                                                sym("i64"),
                                                vec![sym("and"), vec![sym("or"), sym("y"), vec![sym("shr"), sym("y"), 8]], 65535]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("rkp"),
                                            vec![sym("+"), sym("dp"), vec![sym("shl"), sym("k"), 3]],
                                            vec![sym("*"), sym("g"), 281479271743489]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_aes_enc_sw",
                    vec![
                        vec![sym("rk"), sym("ptr")],
                        vec![sym("nr"), sym("i64")],
                        vec![sym("inp"), sym("i64")],
                        vec![sym("outp"), sym("i64")]
                    ],
                    sym("->"),
                    None,
                    vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("rkp"), sym("ptr"), vec![sym("alloca"), 960]],
                            vec![sym("pl"), sym("ptr"), vec![sym("alloca"), 64]]
                        ],
                        vec![sym("call-void"), "rt_w1d_aes_pack_rk", sym("rk"), sym("nr"), sym("rkp")],
                        vec![sym("call-void"), "rt_w1d_aes_pack1", sym("inp"), sym("pl"), 0],
                        vec![sym("call-void"), "rt_w1d_aes_enc_planes", sym("rkp"), sym("nr"), sym("pl")],
                        vec![sym("call-void"), "rt_w1d_aes_unpack1", sym("pl"), 0, sym("outp")],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("pl"), 64],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rkp"), 960]
                    ]
                ],
                vec![
                    sym("routine"),
                    "rt_w1d_aes_ecb_enc_sw_run",
                    vec![
                        vec![sym("kp"), sym("i64")],
                        vec![sym("nr"), sym("i64")],
                        vec![sym("bp"), sym("i64")],
                        vec![sym("op"), sym("i64")]
                    ],
                    sym("->"),
                    None,
                    vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline")],
                    vec![
                        sym("let"),
                        vec![vec![sym("rk"), sym("ptr"), vec![sym("alloca"), 240]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("nr"), 14],
                            vec![sym("call-void"), "rt_w1d_aes256_expand_sw", sym("kp"), sym("rk")],
                            vec![sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")]
                        ],
                        vec![sym("call-void"), "rt_w1d_aes_enc_sw", sym("rk"), sym("nr"), sym("bp"), sym("op")],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 240]
                    ]
                ]
            ]
        )
    )
}

/// Portable GHASH helpers and buffer wipe (`rt_w1d_ghash_mul_sw`, `rt_w1d_ghash_update_sw`, `rt_w1d_gcm_tag_sw`, `rt_w1d_aead_zero_buf`).
// local
fn xa_air_rt_w1d_aead_ghash_sw() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ghash_mul_sw",
            vec![vec![sym("x"), sym("ptr")], vec![sym("h"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("xh"), sym("i64"), vec![sym("load"), sym("i64"), sym("x"), 0]],
                    vec![sym("xl"), sym("i64"), vec![sym("load"), sym("i64"), sym("x"), 8]],
                    vec![sym("vh"), sym("i64"), vec![sym("load"), sym("i64"), sym("h"), 0]],
                    vec![sym("vl"), sym("i64"), vec![sym("load"), sym("i64"), sym("h"), 8]],
                    vec![sym("zh"), sym("i64"), 0],
                    vec![sym("zl"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 128],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("bit"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("i"), 64],
                                    vec![sym("and"), vec![sym("shr"), sym("xh"), vec![sym("-"), 63, sym("i")]], 1],
                                    vec![sym("and"), vec![sym("shr"), sym("xl"), vec![sym("-"), 127, sym("i")]], 1]
                                ]
                            ],
                            vec![sym("mask"), sym("i64"), vec![sym("-"), 0, sym("bit")]]
                        ],
                        vec![sym("set!"), sym("zh"), vec![sym("xor"), sym("zh"), vec![sym("and"), sym("vh"), sym("mask")]]],
                        vec![sym("set!"), sym("zl"), vec![sym("xor"), sym("zl"), vec![sym("and"), sym("vl"), sym("mask")]]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("lsb"), sym("i64"), vec![sym("and"), sym("vl"), 1]],
                                vec![sym("rm"), sym("i64"), vec![sym("-"), 0, sym("lsb")]]
                            ],
                            vec![
                                sym("set!"),
                                sym("vl"),
                                vec![sym("or"), vec![sym("shr"), sym("vl"), 1], vec![sym("shl"), sym("vh"), 63]]
                            ],
                            vec![
                                sym("set!"),
                                sym("vh"),
                                vec![sym("xor"), vec![sym("shr"), sym("vh"), 1], vec![sym("and"), sym("rm"), -2233785415175766016]]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("store"), sym("i64"), sym("x"), 0, sym("zh")],
                vec![sym("store"), sym("i64"), sym("x"), 8, sym("zl")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ghash_update_sw",
            vec![
                vec![sym("x"), sym("ptr")],
                vec![sym("h"), sym("ptr")],
                vec![sym("bp"), sym("i64")],
                vec![sym("blen"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("pos"), sym("i64"), 0], vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 16]]],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("blen")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), sym("pos")]]],
                            vec![sym("bh"), sym("i64"), vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("p"), 0]]],
                            vec![sym("bl"), sym("i64"), vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("p"), 8]]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("x"),
                            0,
                            vec![sym("xor"), vec![sym("load"), sym("i64"), sym("x"), 0], sym("bh")]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("x"),
                            8,
                            vec![sym("xor"), vec![sym("load"), sym("i64"), sym("x"), 8], sym("bl")]
                        ],
                        vec![sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")]
                    ],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("pos"), sym("blen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("rem"), sym("i64"), vec![sym("and"), vec![sym("-"), sym("blen"), sym("pos")], 15]],
                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), sym("pos")]]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![sym("store"), sym("i64"), sym("tmp"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("tmp"), 8, 0],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("rem")],
                            vec![
                                sym("store"),
                                sym("i8"),
                                sym("tmp"),
                                sym("i"),
                                vec![sym("load"), sym("i8"), sym("sp"), sym("i")]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("x"),
                            0,
                            vec![
                                sym("xor"),
                                vec![sym("load"), sym("i64"), sym("x"), 0],
                                vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("tmp"), 0]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("x"),
                            8,
                            vec![
                                sym("xor"),
                                vec![sym("load"), sym("i64"), sym("x"), 8],
                                vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("tmp"), 8]]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_gcm_tag_sw",
            vec![
                vec![sym("x"), sym("ptr")],
                vec![sym("h"), sym("ptr")],
                vec![sym("ej0"), sym("ptr")],
                vec![sym("alen"), sym("i64")],
                vec![sym("ilen"), sym("i64")],
                vec![sym("tp"), sym("ptr")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("store"),
                sym("i64"),
                sym("x"),
                0,
                vec![sym("xor"), vec![sym("load"), sym("i64"), sym("x"), 0], vec![sym("shl"), sym("alen"), 3]]
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("x"),
                8,
                vec![sym("xor"), vec![sym("load"), sym("i64"), sym("x"), 8], vec![sym("shl"), sym("ilen"), 3]]
            ],
            vec![sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")],
            vec![
                sym("store"),
                sym("i64"),
                sym("tp"),
                0,
                vec![
                    sym("xor"),
                    vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("x"), 0]],
                    vec![sym("load"), sym("i64"), sym("ej0"), 0]
                ]
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("tp"),
                8,
                vec![
                    sym("xor"),
                    vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("x"), 8]],
                    vec![sym("load"), sym("i64"), sym("ej0"), 8]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_aead_zero_buf",
            vec![vec![sym("p"), sym("ptr")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("base"), sym("i64"), vec![sym("ptr->i64"), sym("p")]], vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("store-rel"),
                        sym("i64"),
                        vec![sym("i64->ptr"), vec![sym("+"), sym("base"), sym("i")]],
                        0,
                        0
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ]
            ],
            vec![sym("fence")]
        ]
    ]
}

/// Portable AES-128/256-GCM fallback (`rt_w1d_aes_gcm_sw`), supporting 12-byte and SP 800-38D §7.1 arbitrary-length IVs.
// local
fn xa_air_rt_w1d_aead_gcm_sw() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_aes_gcm_sw_inner",
            vec![vec![sym("ctx"), sym("ptr")], vec![sym("nr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("kp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 0]],
                    vec![sym("np"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 8]],
                    vec![sym("ap"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 16]],
                    vec![sym("alen"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 24]],
                    vec![sym("inp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 32]],
                    vec![sym("ilen"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 40]],
                    vec![sym("outp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 48]],
                    vec![sym("tagp"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 56]],
                    vec![sym("isdec"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 64]],
                    vec![sym("nlen"), sym("i64"), vec![sym("load"), sym("i64"), sym("ctx"), 80]],
                    vec![sym("rk"), sym("ptr"), vec![sym("alloca"), 240]],
                    vec![sym("hraw"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("h"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("x"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("j0"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("ej0"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![sym("ks"), sym("ptr"), vec![sym("alloca"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("nr"), 14],
                    vec![sym("call-void"), "rt_w1d_aes256_expand_sw", sym("kp"), sym("rk")],
                    vec![sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")]
                ],
                vec![sym("store"), sym("i64"), sym("hraw"), 0, 0],
                vec![sym("store"), sym("i64"), sym("hraw"), 8, 0],
                vec![
                    sym("call-void"),
                    "rt_w1d_aes_enc_sw",
                    sym("rk"),
                    sym("nr"),
                    vec![sym("ptr->i64"), sym("hraw")],
                    vec![sym("ptr->i64"), sym("hraw")]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("h"),
                    0,
                    vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("hraw"), 0]]
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    sym("h"),
                    8,
                    vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("hraw"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("nlen"), 12],
                    vec![
                        sym("progn"),
                        vec![sym("memcpy"), sym("j0"), vec![sym("i64->ptr"), sym("np")], 12],
                        vec![
                            sym("store"),
                            sym("i32"),
                            sym("j0"),
                            12,
                            vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), 1]]
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("store"), sym("i64"), sym("x"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("x"), 8, 0],
                        vec![sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("np"), sym("nlen")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("x"),
                            8,
                            vec![sym("xor"), vec![sym("load"), sym("i64"), sym("x"), 8], vec![sym("shl"), sym("nlen"), 3]]
                        ],
                        vec![sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("j0"),
                            0,
                            vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("x"), 0]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("j0"),
                            8,
                            vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("x"), 8]]
                        ]
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_aes_enc_sw",
                    sym("rk"),
                    sym("nr"),
                    vec![sym("ptr->i64"), sym("j0")],
                    vec![sym("ptr->i64"), sym("ej0")]
                ],
                vec![sym("store"), sym("i64"), sym("x"), 0, 0],
                vec![sym("store"), sym("i64"), sym("x"), 8, 0],
                vec![sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("ap"), sym("alen")],
                vec![
                    sym("let"),
                    vec![vec![sym("ok"), sym("i64"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("isdec"), 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("tag"), sym("ptr"), vec![sym("alloca"), 16]]],
                            vec![sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("inp"), sym("ilen")],
                            vec![
                                sym("call-void"),
                                "rt_w1d_gcm_tag_sw",
                                sym("x"),
                                sym("h"),
                                sym("ej0"),
                                sym("alen"),
                                sym("ilen"),
                                sym("tag")
                            ],
                            vec![
                                sym("set!"),
                                sym("ok"),
                                vec![sym("call"), "rt_w1d_aead_tag_eq", vec![sym("ptr->i64"), sym("tag")], sym("tagp")]
                            ],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("mask"), sym("i64"), vec![sym("-"), 0, sym("ok")]],
                            vec![
                                sym("ctr"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![
                                        sym("+"),
                                        vec![sym("zext"), sym("i64"), vec![sym("bswap32"), vec![sym("load"), sym("i32"), sym("j0"), 12]]],
                                        1
                                    ],
                                    4294967295
                                ]
                            ],
                            vec![sym("pos"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("pos"), sym("ilen")],
                            vec![
                                sym("store"),
                                sym("i32"),
                                sym("j0"),
                                12,
                                vec![sym("bswap32"), vec![sym("trunc"), sym("i32"), sym("ctr")]]
                            ],
                            vec![sym("set!"), sym("ctr"), vec![sym("and"), vec![sym("+"), sym("ctr"), 1], 4294967295]],
                            vec![
                                sym("call-void"),
                                "rt_w1d_aes_enc_sw",
                                sym("rk"),
                                sym("nr"),
                                vec![sym("ptr->i64"), sym("j0")],
                                vec![sym("ptr->i64"), sym("ks")]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("ilen"), sym("pos")]]],
                                vec![
                                    sym("if"),
                                    vec![sym(">="), sym("rem"), 16],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![sym("ip"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("inp"), sym("pos")]]],
                                            vec![sym("op"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("outp"), sym("pos")]]]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("op"),
                                            0,
                                            vec![
                                                sym("and"),
                                                vec![
                                                    sym("xor"),
                                                    vec![sym("load"), sym("i64"), sym("ip"), 0],
                                                    vec![sym("load"), sym("i64"), sym("ks"), 0]
                                                ],
                                                sym("mask")
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("op"),
                                            8,
                                            vec![
                                                sym("and"),
                                                vec![
                                                    sym("xor"),
                                                    vec![sym("load"), sym("i64"), sym("ip"), 8],
                                                    vec![sym("load"), sym("i64"), sym("ks"), 8]
                                                ],
                                                sym("mask")
                                            ]
                                        ],
                                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("k"), sym("i64"), 0]],
                                        vec![
                                            sym("while"),
                                            vec![sym("<"), sym("k"), sym("rem")],
                                            vec![
                                                sym("store"),
                                                sym("i8"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("outp"), vec![sym("+"), sym("pos"), sym("k")]]],
                                                0,
                                                vec![
                                                    sym("trunc"),
                                                    sym("i8"),
                                                    vec![
                                                        sym("and"),
                                                        vec![
                                                            sym("xor"),
                                                            vec![
                                                                sym("zext"),
                                                                sym("i64"),
                                                                vec![
                                                                    sym("load"),
                                                                    sym("i8"),
                                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("inp"), vec![sym("+"), sym("pos"), sym("k")]]],
                                                                    0
                                                                ]
                                                            ],
                                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ks"), sym("k")]]
                                                        ],
                                                        sym("mask")
                                                    ]
                                                ]
                                            ],
                                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                        ],
                                        vec![sym("set!"), sym("pos"), sym("ilen")]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("isdec"), 0], vec![sym(">"), sym("ilen"), 0]],
                        vec![sym("fence")]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("isdec"), 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("outp"), sym("ilen")],
                            vec![
                                sym("call-void"),
                                "rt_w1d_gcm_tag_sw",
                                sym("x"),
                                sym("h"),
                                sym("ej0"),
                                sym("alen"),
                                sym("ilen"),
                                vec![sym("i64->ptr"), sym("tagp")]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 240],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("hraw"), 16],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("h"), 16],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("j0"), 16],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ej0"), 16],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 16],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("x"), 16],
                    vec![sym("ret"), sym("ok")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_aes_gcm_sw",
            vec![vec![sym("ctx"), sym("ptr")], vec![sym("nr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("ok"), sym("i64"), vec![sym("call"), "rt_w1d_aes_gcm_sw_inner", sym("ctx"), sym("nr")]]],
                vec![sym("call-void"), "rt_w1d_aes_scrub_stack"],
                vec![sym("ret"), sym("ok")]
            ]
        ]
    ]
}

/// Portable RFC 8439 ChaCha20 1-block and XOR stream routines (`rt_w1d_chacha20_block_sw`, `rt_w1d_chacha20_xor_sw`).
// local
fn xa_air_rt_w1d_aead_chacha_sw() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_chacha20_block_sw",
            vec![
                vec![sym("kp"), sym("i64")],
                vec![sym("np"), sym("i64")],
                vec![sym("ctr"), sym("i64")],
                vec![sym("out64"), sym("ptr")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("k"), sym("ptr"), vec![sym("i64->ptr"), sym("kp")]],
                    vec![sym("n"), sym("ptr"), vec![sym("i64->ptr"), sym("np")]],
                    vec![sym("s0"), sym("i64"), 1634760805],
                    vec![sym("s1"), sym("i64"), 857760878],
                    vec![sym("s2"), sym("i64"), 2036477234],
                    vec![sym("s3"), sym("i64"), 1797285236],
                    vec![
                        sym("s4"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("k"), 0]]
                    ],
                    vec![
                        sym("s5"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("k"), 4]]
                    ],
                    vec![
                        sym("s6"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("k"), 8]]
                    ],
                    vec![
                        sym("s7"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("k"), 12]]
                    ],
                    vec![
                        sym("s8"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("k"), 16]]
                    ],
                    vec![
                        sym("s9"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("k"), 20]]
                    ],
                    vec![
                        sym("s10"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("k"), 24]]
                    ],
                    vec![
                        sym("s11"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("k"), 28]]
                    ],
                    vec![sym("s12"), sym("i64"), sym("ctr")],
                    vec![
                        sym("s13"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("n"), 0]]
                    ],
                    vec![
                        sym("s14"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("n"), 4]]
                    ],
                    vec![
                        sym("s15"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("n"), 8]]
                    ],
                    vec![sym("x0"), sym("i64"), sym("s0")],
                    vec![sym("x1"), sym("i64"), sym("s1")],
                    vec![sym("x2"), sym("i64"), sym("s2")],
                    vec![sym("x3"), sym("i64"), sym("s3")],
                    vec![sym("x4"), sym("i64"), sym("s4")],
                    vec![sym("x5"), sym("i64"), sym("s5")],
                    vec![sym("x6"), sym("i64"), sym("s6")],
                    vec![sym("x7"), sym("i64"), sym("s7")],
                    vec![sym("x8"), sym("i64"), sym("s8")],
                    vec![sym("x9"), sym("i64"), sym("s9")],
                    vec![sym("x10"), sym("i64"), sym("s10")],
                    vec![sym("x11"), sym("i64"), sym("s11")],
                    vec![sym("x12"), sym("i64"), sym("s12")],
                    vec![sym("x13"), sym("i64"), sym("s13")],
                    vec![sym("x14"), sym("i64"), sym("s14")],
                    vec![sym("x15"), sym("i64"), sym("s15")],
                    vec![sym("r"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("r"), 10],
                    vec![sym("set!"), sym("x0"), vec![sym("+"), sym("x0"), sym("x4")]],
                    vec![sym("set!"), sym("x12"), vec![sym("rotr32"), vec![sym("xor"), sym("x12"), sym("x0")], 16]],
                    vec![sym("set!"), sym("x8"), vec![sym("+"), sym("x8"), sym("x12")]],
                    vec![sym("set!"), sym("x4"), vec![sym("rotr32"), vec![sym("xor"), sym("x4"), sym("x8")], 20]],
                    vec![sym("set!"), sym("x0"), vec![sym("+"), sym("x0"), sym("x4")]],
                    vec![sym("set!"), sym("x12"), vec![sym("rotr32"), vec![sym("xor"), sym("x12"), sym("x0")], 24]],
                    vec![sym("set!"), sym("x8"), vec![sym("+"), sym("x8"), sym("x12")]],
                    vec![sym("set!"), sym("x4"), vec![sym("rotr32"), vec![sym("xor"), sym("x4"), sym("x8")], 25]],
                    vec![sym("set!"), sym("x1"), vec![sym("+"), sym("x1"), sym("x5")]],
                    vec![sym("set!"), sym("x13"), vec![sym("rotr32"), vec![sym("xor"), sym("x13"), sym("x1")], 16]],
                    vec![sym("set!"), sym("x9"), vec![sym("+"), sym("x9"), sym("x13")]],
                    vec![sym("set!"), sym("x5"), vec![sym("rotr32"), vec![sym("xor"), sym("x5"), sym("x9")], 20]],
                    vec![sym("set!"), sym("x1"), vec![sym("+"), sym("x1"), sym("x5")]],
                    vec![sym("set!"), sym("x13"), vec![sym("rotr32"), vec![sym("xor"), sym("x13"), sym("x1")], 24]],
                    vec![sym("set!"), sym("x9"), vec![sym("+"), sym("x9"), sym("x13")]],
                    vec![sym("set!"), sym("x5"), vec![sym("rotr32"), vec![sym("xor"), sym("x5"), sym("x9")], 25]],
                    vec![sym("set!"), sym("x2"), vec![sym("+"), sym("x2"), sym("x6")]],
                    vec![sym("set!"), sym("x14"), vec![sym("rotr32"), vec![sym("xor"), sym("x14"), sym("x2")], 16]],
                    vec![sym("set!"), sym("x10"), vec![sym("+"), sym("x10"), sym("x14")]],
                    vec![sym("set!"), sym("x6"), vec![sym("rotr32"), vec![sym("xor"), sym("x6"), sym("x10")], 20]],
                    vec![sym("set!"), sym("x2"), vec![sym("+"), sym("x2"), sym("x6")]],
                    vec![sym("set!"), sym("x14"), vec![sym("rotr32"), vec![sym("xor"), sym("x14"), sym("x2")], 24]],
                    vec![sym("set!"), sym("x10"), vec![sym("+"), sym("x10"), sym("x14")]],
                    vec![sym("set!"), sym("x6"), vec![sym("rotr32"), vec![sym("xor"), sym("x6"), sym("x10")], 25]],
                    vec![sym("set!"), sym("x3"), vec![sym("+"), sym("x3"), sym("x7")]],
                    vec![sym("set!"), sym("x15"), vec![sym("rotr32"), vec![sym("xor"), sym("x15"), sym("x3")], 16]],
                    vec![sym("set!"), sym("x11"), vec![sym("+"), sym("x11"), sym("x15")]],
                    vec![sym("set!"), sym("x7"), vec![sym("rotr32"), vec![sym("xor"), sym("x7"), sym("x11")], 20]],
                    vec![sym("set!"), sym("x3"), vec![sym("+"), sym("x3"), sym("x7")]],
                    vec![sym("set!"), sym("x15"), vec![sym("rotr32"), vec![sym("xor"), sym("x15"), sym("x3")], 24]],
                    vec![sym("set!"), sym("x11"), vec![sym("+"), sym("x11"), sym("x15")]],
                    vec![sym("set!"), sym("x7"), vec![sym("rotr32"), vec![sym("xor"), sym("x7"), sym("x11")], 25]],
                    vec![sym("set!"), sym("x0"), vec![sym("+"), sym("x0"), sym("x5")]],
                    vec![sym("set!"), sym("x15"), vec![sym("rotr32"), vec![sym("xor"), sym("x15"), sym("x0")], 16]],
                    vec![sym("set!"), sym("x10"), vec![sym("+"), sym("x10"), sym("x15")]],
                    vec![sym("set!"), sym("x5"), vec![sym("rotr32"), vec![sym("xor"), sym("x5"), sym("x10")], 20]],
                    vec![sym("set!"), sym("x0"), vec![sym("+"), sym("x0"), sym("x5")]],
                    vec![sym("set!"), sym("x15"), vec![sym("rotr32"), vec![sym("xor"), sym("x15"), sym("x0")], 24]],
                    vec![sym("set!"), sym("x10"), vec![sym("+"), sym("x10"), sym("x15")]],
                    vec![sym("set!"), sym("x5"), vec![sym("rotr32"), vec![sym("xor"), sym("x5"), sym("x10")], 25]],
                    vec![sym("set!"), sym("x1"), vec![sym("+"), sym("x1"), sym("x6")]],
                    vec![sym("set!"), sym("x12"), vec![sym("rotr32"), vec![sym("xor"), sym("x12"), sym("x1")], 16]],
                    vec![sym("set!"), sym("x11"), vec![sym("+"), sym("x11"), sym("x12")]],
                    vec![sym("set!"), sym("x6"), vec![sym("rotr32"), vec![sym("xor"), sym("x6"), sym("x11")], 20]],
                    vec![sym("set!"), sym("x1"), vec![sym("+"), sym("x1"), sym("x6")]],
                    vec![sym("set!"), sym("x12"), vec![sym("rotr32"), vec![sym("xor"), sym("x12"), sym("x1")], 24]],
                    vec![sym("set!"), sym("x11"), vec![sym("+"), sym("x11"), sym("x12")]],
                    vec![sym("set!"), sym("x6"), vec![sym("rotr32"), vec![sym("xor"), sym("x6"), sym("x11")], 25]],
                    vec![sym("set!"), sym("x2"), vec![sym("+"), sym("x2"), sym("x7")]],
                    vec![sym("set!"), sym("x13"), vec![sym("rotr32"), vec![sym("xor"), sym("x13"), sym("x2")], 16]],
                    vec![sym("set!"), sym("x8"), vec![sym("+"), sym("x8"), sym("x13")]],
                    vec![sym("set!"), sym("x7"), vec![sym("rotr32"), vec![sym("xor"), sym("x7"), sym("x8")], 20]],
                    vec![sym("set!"), sym("x2"), vec![sym("+"), sym("x2"), sym("x7")]],
                    vec![sym("set!"), sym("x13"), vec![sym("rotr32"), vec![sym("xor"), sym("x13"), sym("x2")], 24]],
                    vec![sym("set!"), sym("x8"), vec![sym("+"), sym("x8"), sym("x13")]],
                    vec![sym("set!"), sym("x7"), vec![sym("rotr32"), vec![sym("xor"), sym("x7"), sym("x8")], 25]],
                    vec![sym("set!"), sym("x3"), vec![sym("+"), sym("x3"), sym("x4")]],
                    vec![sym("set!"), sym("x14"), vec![sym("rotr32"), vec![sym("xor"), sym("x14"), sym("x3")], 16]],
                    vec![sym("set!"), sym("x9"), vec![sym("+"), sym("x9"), sym("x14")]],
                    vec![sym("set!"), sym("x4"), vec![sym("rotr32"), vec![sym("xor"), sym("x4"), sym("x9")], 20]],
                    vec![sym("set!"), sym("x3"), vec![sym("+"), sym("x3"), sym("x4")]],
                    vec![sym("set!"), sym("x14"), vec![sym("rotr32"), vec![sym("xor"), sym("x14"), sym("x3")], 24]],
                    vec![sym("set!"), sym("x9"), vec![sym("+"), sym("x9"), sym("x14")]],
                    vec![sym("set!"), sym("x4"), vec![sym("rotr32"), vec![sym("xor"), sym("x4"), sym("x9")], 25]],
                    vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    0,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x0"), sym("s0")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    4,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x1"), sym("s1")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    8,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x2"), sym("s2")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    12,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x3"), sym("s3")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    16,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x4"), sym("s4")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    20,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x5"), sym("s5")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    24,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x6"), sym("s6")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    28,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x7"), sym("s7")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    32,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x8"), sym("s8")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    36,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x9"), sym("s9")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    40,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x10"), sym("s10")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    44,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x11"), sym("s11")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    48,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x12"), sym("s12")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    52,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x13"), sym("s13")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    56,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x14"), sym("s14")]]
                ],
                vec![
                    sym("store"),
                    sym("i32"),
                    sym("out64"),
                    60,
                    vec![sym("trunc"), sym("i32"), vec![sym("+"), sym("x15"), sym("s15")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_chacha20_xor_sw",
            vec![
                vec![sym("kp"), sym("i64")],
                vec![sym("np"), sym("i64")],
                vec![sym("ctr"), sym("i64")],
                vec![sym("inp"), sym("i64")],
                vec![sym("ilen"), sym("i64")],
                vec![sym("outp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("ks"), sym("ptr"), vec![sym("alloca"), 64]], vec![sym("pos"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pos"), sym("ilen")],
                    vec![sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), sym("ctr"), sym("ks")],
                    vec![sym("set!"), sym("ctr"), vec![sym("and"), vec![sym("+"), sym("ctr"), 1], 4294967295]],
                    vec![
                        sym("let"),
                        vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("ilen"), sym("pos")]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("rem"), 64],
                            vec![
                                sym("let"),
                                vec![vec![sym("j"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), 64],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("outp"), vec![sym("+"), sym("pos"), sym("j")]]],
                                        0,
                                        vec![
                                            sym("xor"),
                                            vec![
                                                sym("load"),
                                                sym("i64"),
                                                vec![sym("i64->ptr"), vec![sym("+"), sym("inp"), vec![sym("+"), sym("pos"), sym("j")]]],
                                                0
                                            ],
                                            vec![sym("load"), sym("i64"), sym("ks"), sym("j")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 64]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("k"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("rem")],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("outp"), vec![sym("+"), sym("pos"), sym("k")]]],
                                        0,
                                        vec![
                                            sym("trunc"),
                                            sym("i8"),
                                            vec![
                                                sym("xor"),
                                                vec![
                                                    sym("zext"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("load"),
                                                        sym("i8"),
                                                        vec![sym("i64->ptr"), vec![sym("+"), sym("inp"), vec![sym("+"), sym("pos"), sym("k")]]],
                                                        0
                                                    ]
                                                ],
                                                vec![sym("zext"), sym("i8"), vec![sym("load"), sym("i8"), sym("ks"), sym("k")]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ],
                                vec![sym("set!"), sym("pos"), sym("ilen")]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 64]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_chacha20_xor_open_sw",
            vec![
                vec![sym("kp"), sym("i64")],
                vec![sym("np"), sym("i64")],
                vec![sym("inp"), sym("i64")],
                vec![sym("ilen"), sym("i64")],
                vec![sym("outp"), sym("i64")],
                vec![sym("mask"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ks"), sym("ptr"), vec![sym("alloca"), 64]],
                    vec![sym("ctr"), sym("i64"), 1],
                    vec![sym("pos"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pos"), sym("ilen")],
                    vec![sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), sym("ctr"), sym("ks")],
                    vec![sym("set!"), sym("ctr"), vec![sym("and"), vec![sym("+"), sym("ctr"), 1], 4294967295]],
                    vec![
                        sym("let"),
                        vec![vec![sym("rem"), sym("i64"), vec![sym("-"), sym("ilen"), sym("pos")]]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("rem"), 64],
                            vec![
                                sym("let"),
                                vec![vec![sym("j"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), 64],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("outp"), vec![sym("+"), sym("pos"), sym("j")]]],
                                        0,
                                        vec![
                                            sym("and"),
                                            vec![
                                                sym("xor"),
                                                vec![
                                                    sym("load"),
                                                    sym("i64"),
                                                    vec![sym("i64->ptr"), vec![sym("+"), sym("inp"), vec![sym("+"), sym("pos"), sym("j")]]],
                                                    0
                                                ],
                                                vec![sym("load"), sym("i64"), sym("ks"), sym("j")]
                                            ],
                                            sym("mask")
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                                ],
                                vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 64]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("k"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), sym("rem")],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("outp"), vec![sym("+"), sym("pos"), sym("k")]]],
                                        0,
                                        vec![
                                            sym("trunc"),
                                            sym("i8"),
                                            vec![
                                                sym("and"),
                                                vec![
                                                    sym("xor"),
                                                    vec![
                                                        sym("zext"),
                                                        sym("i64"),
                                                        vec![
                                                            sym("load"),
                                                            sym("i8"),
                                                            vec![sym("i64->ptr"), vec![sym("+"), sym("inp"), vec![sym("+"), sym("pos"), sym("k")]]],
                                                            0
                                                        ]
                                                    ],
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("ks"), sym("k")]]
                                                ],
                                                sym("mask")
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ],
                                vec![sym("set!"), sym("pos"), sym("ilen")]
                            ]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym(">"), sym("ilen"), 0], vec![sym("fence")]],
                vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 64]
            ]
        ]
    ]
}

/// Fast constant-time 5x26-bit Poly1305 (Donna layout) for RFC 8439 AEAD MAC.
// local
fn xa_air_rt_w1d_aead_poly1305() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_poly1305_blk",
            vec![vec![sym("st"), sym("ptr")], vec![sym("bp"), sym("i64")], vec![sym("hibit"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![
                        sym("t0"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 0]]
                    ],
                    vec![
                        sym("t1"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 4]]
                    ],
                    vec![
                        sym("t2"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 8]]
                    ],
                    vec![
                        sym("t3"),
                        sym("i64"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), 12]]
                    ],
                    vec![
                        sym("h0"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("load"), sym("i64"), sym("st"), 0], vec![sym("and"), sym("t0"), 67108863]]
                    ],
                    vec![
                        sym("h1"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), sym("st"), 8],
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("shr"), sym("t0"), 26], vec![sym("shl"), sym("t1"), 6]],
                                67108863
                            ]
                        ]
                    ],
                    vec![
                        sym("h2"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), sym("st"), 16],
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("shr"), sym("t1"), 20], vec![sym("shl"), sym("t2"), 12]],
                                67108863
                            ]
                        ]
                    ],
                    vec![
                        sym("h3"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), sym("st"), 24],
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("shr"), sym("t2"), 14], vec![sym("shl"), sym("t3"), 18]],
                                67108863
                            ]
                        ]
                    ],
                    vec![
                        sym("h4"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("load"), sym("i64"), sym("st"), 32],
                            vec![sym("or"), vec![sym("shr"), sym("t3"), 8], sym("hibit")]
                        ]
                    ],
                    vec![sym("r0"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 40]],
                    vec![sym("r1"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 48]],
                    vec![sym("r2"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 56]],
                    vec![sym("r3"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 64]],
                    vec![sym("r4"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 72]],
                    vec![sym("s1"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 80]],
                    vec![sym("s2"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 88]],
                    vec![sym("s3"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 96]],
                    vec![sym("s4"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 104]],
                    vec![
                        sym("d0"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("*"), sym("h0"), sym("r0")], vec![sym("*"), sym("h1"), sym("s4")]],
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("*"), sym("h2"), sym("s3")], vec![sym("*"), sym("h3"), sym("s2")]],
                                vec![sym("*"), sym("h4"), sym("s1")]
                            ]
                        ]
                    ],
                    vec![
                        sym("d1"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("*"), sym("h0"), sym("r1")], vec![sym("*"), sym("h1"), sym("r0")]],
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("*"), sym("h2"), sym("s4")], vec![sym("*"), sym("h3"), sym("s3")]],
                                vec![sym("*"), sym("h4"), sym("s2")]
                            ]
                        ]
                    ],
                    vec![
                        sym("d2"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("*"), sym("h0"), sym("r2")], vec![sym("*"), sym("h1"), sym("r1")]],
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("*"), sym("h2"), sym("r0")], vec![sym("*"), sym("h3"), sym("s4")]],
                                vec![sym("*"), sym("h4"), sym("s3")]
                            ]
                        ]
                    ],
                    vec![
                        sym("d3"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("*"), sym("h0"), sym("r3")], vec![sym("*"), sym("h1"), sym("r2")]],
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("*"), sym("h2"), sym("r1")], vec![sym("*"), sym("h3"), sym("r0")]],
                                vec![sym("*"), sym("h4"), sym("s4")]
                            ]
                        ]
                    ],
                    vec![
                        sym("d4"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("*"), sym("h0"), sym("r4")], vec![sym("*"), sym("h1"), sym("r3")]],
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("*"), sym("h2"), sym("r2")], vec![sym("*"), sym("h3"), sym("r1")]],
                                vec![sym("*"), sym("h4"), sym("r0")]
                            ]
                        ]
                    ],
                    vec![sym("c"), sym("i64"), vec![sym("shr"), sym("d0"), 26]]
                ],
                vec![sym("set!"), sym("h0"), vec![sym("and"), sym("d0"), 67108863]],
                vec![sym("set!"), sym("d1"), vec![sym("+"), sym("d1"), sym("c")]],
                vec![sym("set!"), sym("c"), vec![sym("shr"), sym("d1"), 26]],
                vec![sym("set!"), sym("h1"), vec![sym("and"), sym("d1"), 67108863]],
                vec![sym("set!"), sym("d2"), vec![sym("+"), sym("d2"), sym("c")]],
                vec![sym("set!"), sym("c"), vec![sym("shr"), sym("d2"), 26]],
                vec![sym("set!"), sym("h2"), vec![sym("and"), sym("d2"), 67108863]],
                vec![sym("set!"), sym("d3"), vec![sym("+"), sym("d3"), sym("c")]],
                vec![sym("set!"), sym("c"), vec![sym("shr"), sym("d3"), 26]],
                vec![sym("set!"), sym("h3"), vec![sym("and"), sym("d3"), 67108863]],
                vec![sym("set!"), sym("d4"), vec![sym("+"), sym("d4"), sym("c")]],
                vec![sym("set!"), sym("c"), vec![sym("shr"), sym("d4"), 26]],
                vec![sym("set!"), sym("h4"), vec![sym("and"), sym("d4"), 67108863]],
                vec![sym("set!"), sym("h0"), vec![sym("+"), sym("h0"), vec![sym("*"), sym("c"), 5]]],
                vec![sym("set!"), sym("c"), vec![sym("shr"), sym("h0"), 26]],
                vec![sym("set!"), sym("h0"), vec![sym("and"), sym("h0"), 67108863]],
                vec![sym("set!"), sym("h1"), vec![sym("+"), sym("h1"), sym("c")]],
                vec![sym("store"), sym("i64"), sym("st"), 0, sym("h0")],
                vec![sym("store"), sym("i64"), sym("st"), 8, sym("h1")],
                vec![sym("store"), sym("i64"), sym("st"), 16, sym("h2")],
                vec![sym("store"), sym("i64"), sym("st"), 24, sym("h3")],
                vec![sym("store"), sym("i64"), sym("st"), 32, sym("h4")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_poly1305_padded",
            vec![vec![sym("st"), sym("ptr")], vec![sym("bp"), sym("i64")], vec![sym("blen"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let"),
                vec![vec![sym("pos"), sym("i64"), 0], vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 16]]],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("+"), sym("pos"), 16], sym("blen")],
                    vec![
                        sym("call-void"),
                        "rt_w1d_poly1305_blk",
                        sym("st"),
                        vec![sym("+"), sym("bp"), sym("pos")],
                        16777216
                    ],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), 16]]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("pos"), sym("blen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("rem"), sym("i64"), vec![sym("and"), vec![sym("-"), sym("blen"), sym("pos")], 15]],
                            vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("bp"), sym("pos")]]],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![sym("store"), sym("i64"), sym("tmp"), 0, 0],
                        vec![sym("store"), sym("i64"), sym("tmp"), 8, 0],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("rem")],
                            vec![
                                sym("store"),
                                sym("i8"),
                                sym("tmp"),
                                sym("i"),
                                vec![sym("load"), sym("i8"), sym("sp"), sym("i")]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_poly1305_blk",
                            sym("st"),
                            vec![sym("ptr->i64"), sym("tmp")],
                            16777216
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_poly1305_aead",
            vec![
                vec![sym("otk"), sym("ptr")],
                vec![sym("ap"), sym("i64")],
                vec![sym("alen"), sym("i64")],
                vec![sym("cp"), sym("i64")],
                vec![sym("clen"), sym("i64")],
                vec![sym("tagp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 128]],
                    vec![sym("lb"), sym("ptr"), vec![sym("alloca"), 16]],
                    vec![
                        sym("t0"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("otk"), 0]],
                            268435455
                        ]
                    ],
                    vec![
                        sym("t1"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("otk"), 4]],
                            268435452
                        ]
                    ],
                    vec![
                        sym("t2"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("otk"), 8]],
                            268435452
                        ]
                    ],
                    vec![
                        sym("t3"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("otk"), 12]],
                            268435452
                        ]
                    ],
                    vec![sym("r0"), sym("i64"), vec![sym("and"), sym("t0"), 67108863]],
                    vec![
                        sym("r1"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("shr"), sym("t0"), 26], vec![sym("shl"), sym("t1"), 6]],
                            67108863
                        ]
                    ],
                    vec![
                        sym("r2"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("shr"), sym("t1"), 20], vec![sym("shl"), sym("t2"), 12]],
                            67108863
                        ]
                    ],
                    vec![
                        sym("r3"),
                        sym("i64"),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("shr"), sym("t2"), 14], vec![sym("shl"), sym("t3"), 18]],
                            67108863
                        ]
                    ],
                    vec![sym("r4"), sym("i64"), vec![sym("shr"), sym("t3"), 8]]
                ],
                vec![sym("store"), sym("i64"), sym("st"), 0, 0],
                vec![sym("store"), sym("i64"), sym("st"), 8, 0],
                vec![sym("store"), sym("i64"), sym("st"), 16, 0],
                vec![sym("store"), sym("i64"), sym("st"), 24, 0],
                vec![sym("store"), sym("i64"), sym("st"), 32, 0],
                vec![sym("store"), sym("i64"), sym("st"), 40, sym("r0")],
                vec![sym("store"), sym("i64"), sym("st"), 48, sym("r1")],
                vec![sym("store"), sym("i64"), sym("st"), 56, sym("r2")],
                vec![sym("store"), sym("i64"), sym("st"), 64, sym("r3")],
                vec![sym("store"), sym("i64"), sym("st"), 72, sym("r4")],
                vec![sym("store"), sym("i64"), sym("st"), 80, vec![sym("*"), sym("r1"), 5]],
                vec![sym("store"), sym("i64"), sym("st"), 88, vec![sym("*"), sym("r2"), 5]],
                vec![sym("store"), sym("i64"), sym("st"), 96, vec![sym("*"), sym("r3"), 5]],
                vec![sym("store"), sym("i64"), sym("st"), 104, vec![sym("*"), sym("r4"), 5]],
                vec![sym("call-void"), "rt_w1d_poly1305_padded", sym("st"), sym("ap"), sym("alen")],
                vec![sym("call-void"), "rt_w1d_poly1305_padded", sym("st"), sym("cp"), sym("clen")],
                vec![sym("store"), sym("i64"), sym("lb"), 0, sym("alen")],
                vec![sym("store"), sym("i64"), sym("lb"), 8, sym("clen")],
                vec![sym("call-void"), "rt_w1d_poly1305_blk", sym("st"), vec![sym("ptr->i64"), sym("lb")], 16777216],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("h0"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 0]],
                        vec![sym("h1"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 8]],
                        vec![sym("h2"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 16]],
                        vec![sym("h3"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 24]],
                        vec![sym("h4"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 32]],
                        vec![sym("c"), sym("i64"), vec![sym("shr"), sym("h1"), 26]]
                    ],
                    vec![sym("set!"), sym("h1"), vec![sym("and"), sym("h1"), 67108863]],
                    vec![sym("set!"), sym("h2"), vec![sym("+"), sym("h2"), sym("c")]],
                    vec![sym("set!"), sym("c"), vec![sym("shr"), sym("h2"), 26]],
                    vec![sym("set!"), sym("h2"), vec![sym("and"), sym("h2"), 67108863]],
                    vec![sym("set!"), sym("h3"), vec![sym("+"), sym("h3"), sym("c")]],
                    vec![sym("set!"), sym("c"), vec![sym("shr"), sym("h3"), 26]],
                    vec![sym("set!"), sym("h3"), vec![sym("and"), sym("h3"), 67108863]],
                    vec![sym("set!"), sym("h4"), vec![sym("+"), sym("h4"), sym("c")]],
                    vec![sym("set!"), sym("c"), vec![sym("shr"), sym("h4"), 26]],
                    vec![sym("set!"), sym("h4"), vec![sym("and"), sym("h4"), 67108863]],
                    vec![sym("set!"), sym("h0"), vec![sym("+"), sym("h0"), vec![sym("*"), sym("c"), 5]]],
                    vec![sym("set!"), sym("c"), vec![sym("shr"), sym("h0"), 26]],
                    vec![sym("set!"), sym("h0"), vec![sym("and"), sym("h0"), 67108863]],
                    vec![sym("set!"), sym("h1"), vec![sym("+"), sym("h1"), sym("c")]],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("g0"), sym("i64"), vec![sym("+"), sym("h0"), 5]],
                            vec![sym("gc"), sym("i64"), vec![sym("shr"), sym("g0"), 26]],
                            vec![sym("g1"), sym("i64"), vec![sym("+"), sym("h1"), sym("gc")]],
                            vec![sym("gc1"), sym("i64"), vec![sym("shr"), sym("g1"), 26]],
                            vec![sym("g2"), sym("i64"), vec![sym("+"), sym("h2"), sym("gc1")]],
                            vec![sym("gc2"), sym("i64"), vec![sym("shr"), sym("g2"), 26]],
                            vec![sym("g3"), sym("i64"), vec![sym("+"), sym("h3"), sym("gc2")]],
                            vec![sym("gc3"), sym("i64"), vec![sym("shr"), sym("g3"), 26]],
                            vec![sym("g4"), sym("i64"), vec![sym("-"), vec![sym("+"), sym("h4"), sym("gc3")], 67108864]],
                            vec![sym("mask"), sym("i64"), vec![sym("-"), vec![sym("shr"), sym("g4"), 63], 1]],
                            vec![sym("nmask"), sym("i64"), vec![sym("xor"), sym("mask"), -1]]
                        ],
                        vec![
                            sym("set!"),
                            sym("h0"),
                            vec![
                                sym("or"),
                                vec![sym("and"), sym("h0"), sym("nmask")],
                                vec![sym("and"), sym("g0"), vec![sym("and"), sym("mask"), 67108863]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h1"),
                            vec![
                                sym("or"),
                                vec![sym("and"), sym("h1"), sym("nmask")],
                                vec![sym("and"), sym("g1"), vec![sym("and"), sym("mask"), 67108863]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h2"),
                            vec![
                                sym("or"),
                                vec![sym("and"), sym("h2"), sym("nmask")],
                                vec![sym("and"), sym("g2"), vec![sym("and"), sym("mask"), 67108863]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h3"),
                            vec![
                                sym("or"),
                                vec![sym("and"), sym("h3"), sym("nmask")],
                                vec![sym("and"), sym("g3"), vec![sym("and"), sym("mask"), 67108863]]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("h4"),
                            vec![sym("or"), vec![sym("and"), sym("h4"), sym("nmask")], vec![sym("and"), sym("g4"), sym("mask")]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("f0"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("and"), vec![sym("or"), sym("h0"), vec![sym("shl"), sym("h1"), 26]], 4294967295],
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("otk"), 16]]
                                    ]
                                ],
                                vec![
                                    sym("f1"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("+"),
                                            vec![
                                                sym("and"),
                                                vec![sym("or"), vec![sym("shr"), sym("h1"), 6], vec![sym("shl"), sym("h2"), 20]],
                                                4294967295
                                            ],
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("otk"), 20]]
                                        ],
                                        vec![sym("shr"), sym("f0"), 32]
                                    ]
                                ],
                                vec![
                                    sym("f2"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("+"),
                                            vec![
                                                sym("and"),
                                                vec![sym("or"), vec![sym("shr"), sym("h2"), 12], vec![sym("shl"), sym("h3"), 14]],
                                                4294967295
                                            ],
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("otk"), 24]]
                                        ],
                                        vec![sym("shr"), sym("f1"), 32]
                                    ]
                                ],
                                vec![
                                    sym("f3"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("+"),
                                            vec![
                                                sym("and"),
                                                vec![sym("or"), vec![sym("shr"), sym("h3"), 18], vec![sym("shl"), sym("h4"), 8]],
                                                4294967295
                                            ],
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("otk"), 28]]
                                        ],
                                        vec![sym("shr"), sym("f2"), 32]
                                    ]
                                ],
                                vec![sym("tp"), sym("ptr"), vec![sym("i64->ptr"), sym("tagp")]]
                            ],
                            vec![sym("store"), sym("i32"), sym("tp"), 0, vec![sym("trunc"), sym("i32"), sym("f0")]],
                            vec![sym("store"), sym("i32"), sym("tp"), 4, vec![sym("trunc"), sym("i32"), sym("f1")]],
                            vec![sym("store"), sym("i32"), sym("tp"), 8, vec![sym("trunc"), sym("i32"), sym("f2")]],
                            vec![sym("store"), sym("i32"), sym("tp"), 12, vec![sym("trunc"), sym("i32"), sym("f3")]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 128],
                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("lb"), 16]
                ]
            ]
        ]
    ]
}

/// CT tag compare, GCM dispatch, and AES-128 ECB builtin entrypoint (`rt_w1d_aead_hw_flags` lives in `xa_air_rt_w1_data_zc_crypto.aln`).
// local
fn xa_air_rt_w1d_aead_aes_dispatch() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_aead_tag_eq",
            vec![vec![sym("a"), sym("i64")], vec![sym("b"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("pa"), sym("ptr"), vec![sym("i64->ptr"), sym("a")]],
                    vec![sym("pb"), sym("ptr"), vec![sym("i64->ptr"), sym("b")]],
                    vec![
                        sym("d"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            vec![
                                sym("xor"),
                                vec![sym("load"), sym("i64"), sym("pa"), 0],
                                vec![sym("load"), sym("i64"), sym("pb"), 0]
                            ],
                            vec![
                                sym("xor"),
                                vec![sym("load"), sym("i64"), sym("pa"), 8],
                                vec![sym("load"), sym("i64"), sym("pb"), 8]
                            ]
                        ]
                    ]
                ],
                vec![sym("ret"), vec![sym("select"), vec![sym("=="), sym("d"), 0], 1, 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_aes_gcm_dispatch",
            vec![vec![sym("ctx"), sym("ptr")], vec![sym("nr"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("store"), sym("i64"), sym("ctx"), 72, vec![sym("call"), "rt_w1d_aead_hw_flags"]],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("ctx"), 72], 2], 0],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("nr"), 14],
                    vec![sym("ret"), vec![sym("call"), "rt_aead_aes256_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]]],
                    vec![sym("ret"), vec![sym("call"), "rt_aead_aes128_gcm_hw", vec![sym("ptr->i64"), sym("ctx")]]]
                ]
            ],
            vec![sym("ret"), vec![sym("call"), "rt_w1d_aes_gcm_sw", sym("ctx"), sym("nr")]]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes128_ecb_block",
            vec![vec![sym("key"), sym("val")], vec![sym("blk"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("blk")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 2]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8],
                        16
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_key"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 2]], 8],
                        16
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_blk"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", 1]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 16]],
                        vec![
                            sym("kp"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16]
                        ],
                        vec![
                            sym("bp"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("blk")], 2], 16]
                        ],
                        vec![
                            sym("op"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                        ],
                        vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 40]]],
                            vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("bp")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("op")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 24, 0],
                            vec![sym("store"), sym("i64"), sym("ctx"), 32, 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("rc"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_aead_aes128_ecb_hw", vec![sym("ptr->i64"), sym("ctx")]]
                                    ]
                                ],
                                vec![sym("set!"), sym("rc"), sym("rc")]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_w1d_aes_ecb_enc_sw_run", sym("kp"), 10, sym("bp"), sym("op")],
                            vec![sym("call-void"), "rt_w1d_aes_scrub_stack"]
                        ]
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ]
    ]
}

/// AES-128/256-GCM seal/open shared helpers and strict-12-byte plus SP 800-38D §7.1 arbitrary-IV entrypoints.
// local
fn xa_air_rt_w1d_aead_aes_builtins() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_aes_gcm_seal_k",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("pt"), sym("val")],
                vec![sym("klen"), sym("i64")],
                vec![sym("anyiv"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nonce")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("aad")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pt")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wn"), 7], 2],
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("wa"), 7], 2],
                                vec![sym("!="), vec![sym("and"), sym("wp"), 7], 2]
                            ]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8],
                        sym("klen")
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_key"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("nlen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wn"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("anyiv"), 0],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("nlen"), 12],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("nlen"), 1], vec![sym(">"), sym("nlen"), 268435456]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("alen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                            ],
                            vec![
                                sym("plen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 2]], 8]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("plen"), 68719476704],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_too_long"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                vec![
                                    sym("+"),
                                    1,
                                    vec![sym("shr"), vec![sym("+"), sym("nlen"), vec![sym("+"), sym("alen"), sym("plen")]], 4]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", vec![sym("+"), sym("plen"), 16]]],
                                vec![
                                    sym("op"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                                ],
                                vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 112]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ctx"),
                                0,
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ctx"),
                                8,
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nonce")], 2], 16]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ctx"),
                                16,
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("aad")], 2], 16]
                            ],
                            vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("ctx"),
                                32,
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("pt")], 2], 16]
                            ],
                            vec![sym("store"), sym("i64"), sym("ctx"), 40, sym("plen")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 48, sym("op")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 56, vec![sym("+"), sym("op"), sym("plen")]],
                            vec![sym("store"), sym("i64"), sym("ctx"), 64, 0],
                            vec![sym("store"), sym("i64"), sym("ctx"), 80, sym("nlen")],
                            vec![sym("store"), sym("i64"), sym("ctx"), 88, 0],
                            vec![sym("store"), sym("i64"), sym("ctx"), 96, 0],
                            vec![sym("store"), sym("i64"), sym("ctx"), 104, 0],
                            vec![
                                sym("if"),
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_aes_gcm_dispatch",
                                        sym("ctx"),
                                        vec![sym("if"), vec![sym("=="), sym("klen"), 32], 14, 10]
                                    ],
                                    1
                                ],
                                vec![sym("ret"), sym("out")],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_aes_gcm_open_k",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("ct"), sym("val")],
                vec![sym("klen"), sym("i64")],
                vec![sym("anyiv"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nonce")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("aad")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("ct")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wn"), 7], 2],
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("wa"), 7], 2],
                                vec![sym("!="), vec![sym("and"), sym("wc"), 7], 2]
                            ]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8],
                        sym("klen")
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_key"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("nlen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wn"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("anyiv"), 0],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("nlen"), 12],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("nlen"), 1], vec![sym(">"), sym("nlen"), 268435456]],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                                vec![sym("ret"), vec![None]]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("alen"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                            ],
                            vec![
                                sym("clen0"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wc"), 2]], 8]
                            ]
                        ],
                        vec![sym("if"), vec![sym("<"), sym("clen0"), 16], vec![sym("ret"), vec![None]]],
                        vec![sym("if"), vec![sym(">"), sym("clen0"), 68719476720], vec![sym("ret"), vec![None]]],
                        vec![
                            sym("let"),
                            vec![vec![sym("clen"), sym("i64"), vec![sym("-"), sym("clen0"), 16]]],
                            vec![
                                sym("if"),
                                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_sb_charge",
                                    vec![
                                        sym("+"),
                                        1,
                                        vec![sym("shr"), vec![sym("+"), sym("nlen"), vec![sym("+"), sym("alen"), sym("clen")]], 4]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("clen")]],
                                    vec![sym("cp"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("ct")], 2], 16]],
                                    vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 112]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    0,
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    8,
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nonce")], 2], 16]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    16,
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("aad")], 2], 16]
                                ],
                                vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("cp")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 40, sym("clen")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("ctx"),
                                    48,
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                                ],
                                vec![sym("store"), sym("i64"), sym("ctx"), 56, vec![sym("+"), sym("cp"), sym("clen")]],
                                vec![sym("store"), sym("i64"), sym("ctx"), 64, 1],
                                vec![sym("store"), sym("i64"), sym("ctx"), 80, sym("nlen")],
                                vec![sym("store"), sym("i64"), sym("ctx"), 88, 0],
                                vec![sym("store"), sym("i64"), sym("ctx"), 96, 0],
                                vec![sym("store"), sym("i64"), sym("ctx"), 104, 0],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("call"),
                                            "rt_w1d_aes_gcm_dispatch",
                                            sym("ctx"),
                                            vec![sym("if"), vec![sym("=="), sym("klen"), 32], 14, 10]
                                        ],
                                        1
                                    ],
                                    vec![sym("ret"), sym("out")],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes128_gcm_seal",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("pt"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("tailcall"),
                "rt_w1d_aes_gcm_seal_k",
                sym("key"),
                sym("nonce"),
                sym("aad"),
                sym("pt"),
                16,
                0
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes128_gcm_open",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("ct"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("tailcall"),
                "rt_w1d_aes_gcm_open_k",
                sym("key"),
                sym("nonce"),
                sym("aad"),
                sym("ct"),
                16,
                0
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes256_gcm_seal",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("pt"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("tailcall"),
                "rt_w1d_aes_gcm_seal_k",
                sym("key"),
                sym("nonce"),
                sym("aad"),
                sym("pt"),
                32,
                0
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes256_gcm_open",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("ct"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("tailcall"),
                "rt_w1d_aes_gcm_open_k",
                sym("key"),
                sym("nonce"),
                sym("aad"),
                sym("ct"),
                32,
                0
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes128_gcm_seal_iv",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("pt"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("tailcall"),
                "rt_w1d_aes_gcm_seal_k",
                sym("key"),
                sym("nonce"),
                sym("aad"),
                sym("pt"),
                16,
                1
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes128_gcm_open_iv",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("ct"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("tailcall"),
                "rt_w1d_aes_gcm_open_k",
                sym("key"),
                sym("nonce"),
                sym("aad"),
                sym("ct"),
                16,
                1
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes256_gcm_seal_iv",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("pt"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("tailcall"),
                "rt_w1d_aes_gcm_seal_k",
                sym("key"),
                sym("nonce"),
                sym("aad"),
                sym("pt"),
                32,
                1
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_aes256_gcm_open_iv",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("ct"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("tailcall"),
                "rt_w1d_aes_gcm_open_k",
                sym("key"),
                sym("nonce"),
                sym("aad"),
                sym("ct"),
                32,
                1
            ]
        ]
    ]
}

/// ChaCha20-Poly1305 hardware-leaf adapter and seal/open builtin entrypoints.
// local
fn xa_air_rt_w1d_aead_cc_builtins() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_cc_aead_hw",
            vec![
                vec![sym("ctx"), sym("ptr")],
                vec![sym("inp"), sym("i64")],
                vec![sym("ilen"), sym("i64")],
                vec![sym("outp"), sym("i64")],
                vec![sym("isdec"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("store"), sym("i64"), sym("ctx"), 32, sym("inp")],
            vec![sym("store"), sym("i64"), sym("ctx"), 40, sym("ilen")],
            vec![sym("store"), sym("i64"), sym("ctx"), 48, sym("outp")],
            vec![
                sym("store"),
                sym("i64"),
                sym("ctx"),
                56,
                vec![
                    sym("if"),
                    vec![sym("=="), sym("isdec"), 0],
                    vec![sym("+"), sym("outp"), sym("ilen")],
                    vec![sym("+"), sym("inp"), sym("ilen")]
                ]
            ],
            vec![sym("store"), sym("i64"), sym("ctx"), 64, sym("isdec")],
            vec![sym("store"), sym("i64"), sym("ctx"), 72, 0],
            vec![
                sym("let"),
                vec![
                    vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_aead_hw_flags"]],
                    vec![sym("rc"), sym("i64"), -1]
                ],
                vec![sym("store"), sym("i64"), sym("ctx"), 80, sym("fl")],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), vec![sym("and"), sym("fl"), 16], 0],
                        vec![sym(">"), sym("ilen"), 512]
                    ],
                    vec![
                        sym("set!"),
                        sym("rc"),
                        vec![sym("call"), "rt_aead_chacha20_avx512", vec![sym("ptr->i64"), sym("ctx")]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("rc"), 0],
                    vec![
                        sym("set!"),
                        sym("rc"),
                        vec![sym("call"), "rt_aead_chacha20_avx2", vec![sym("ptr->i64"), sym("ctx")]]
                    ]
                ],
                vec![sym("ret"), sym("rc")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_cc_ctx_init",
            vec![
                vec![sym("ctx"), sym("ptr")],
                vec![sym("kp"), sym("i64")],
                vec![sym("np"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("alen"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard"), sym("no-tc")],
            vec![sym("store"), sym("i64"), sym("ctx"), 0, sym("kp")],
            vec![sym("store"), sym("i64"), sym("ctx"), 8, sym("np")],
            vec![sym("store"), sym("i64"), sym("ctx"), 16, sym("ap")],
            vec![sym("store"), sym("i64"), sym("ctx"), 24, sym("alen")]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_chacha20_poly1305_seal",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("pt"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nonce")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("aad")]],
                    vec![sym("wp"), sym("i64"), vec![sym("val->i64"), sym("pt")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wn"), 7], 2],
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("wa"), 7], 2],
                                vec![sym("!="), vec![sym("and"), sym("wp"), 7], 2]
                            ]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8],
                        32
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_key"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wn"), 2]], 8],
                        12
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("alen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                        ],
                        vec![
                            sym("plen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wp"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("plen"), 274877906880],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_too_long"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("alen"), sym("plen")], 5]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", vec![sym("+"), sym("plen"), 16]]],
                            vec![
                                sym("kp"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16]
                            ],
                            vec![
                                sym("np"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nonce")], 2], 16]
                            ],
                            vec![
                                sym("ap"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("aad")], 2], 16]
                            ],
                            vec![sym("pp"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("pt")], 2], 16]],
                            vec![
                                sym("op"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                            ],
                            vec![sym("otk"), sym("ptr"), vec![sym("alloca"), 64]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1d_aead_hw_flags"], 68], 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 88]]],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_cc_ctx_init",
                                    sym("ctx"),
                                    sym("kp"),
                                    sym("np"),
                                    sym("ap"),
                                    sym("alen")
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("pp"), sym("plen"), sym("op"), 0],
                                        1
                                    ],
                                    vec![sym("ret"), sym("out")],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")],
                        vec![
                            sym("if"),
                            vec![sym(">"), sym("plen"), 0],
                            vec![
                                sym("call-void"),
                                "rt_w1d_chacha20_xor_sw",
                                sym("kp"),
                                sym("np"),
                                1,
                                sym("pp"),
                                sym("plen"),
                                sym("op")
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_poly1305_aead",
                            sym("otk"),
                            sym("ap"),
                            sym("alen"),
                            sym("op"),
                            sym("plen"),
                            vec![sym("+"), sym("op"), sym("plen")]
                        ],
                        vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_chacha20_poly1305_open",
            vec![
                vec![sym("key"), sym("val")],
                vec![sym("nonce"), sym("val")],
                vec![sym("aad"), sym("val")],
                vec![sym("ct"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wk"), sym("i64"), vec![sym("val->i64"), sym("key")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("nonce")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("aad")]],
                    vec![sym("wc"), sym("i64"), vec![sym("val->i64"), sym("ct")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wk"), 7], 2],
                        vec![
                            sym("or"),
                            vec![sym("!="), vec![sym("and"), sym("wn"), 7], 2],
                            vec![
                                sym("or"),
                                vec![sym("!="), vec![sym("and"), sym("wa"), 7], 2],
                                vec![sym("!="), vec![sym("and"), sym("wc"), 7], 2]
                            ]
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wk"), 2]], 8],
                        32
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_key"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wn"), 2]], 8],
                        12
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_aead_bad_nonce"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("alen"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 2]], 8]
                        ],
                        vec![
                            sym("clen0"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wc"), 2]], 8]
                        ]
                    ],
                    vec![sym("if"), vec![sym("<"), sym("clen0"), 16], vec![sym("ret"), vec![None]]],
                    vec![sym("if"), vec![sym(">"), sym("clen0"), 274877906896], vec![sym("ret"), vec![None]]],
                    vec![
                        sym("let"),
                        vec![vec![sym("clen"), sym("i64"), vec![sym("-"), sym("clen0"), 16]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                            vec![
                                sym("call-void"),
                                "rt_w1d_sb_charge",
                                vec![sym("+"), 1, vec![sym("shr"), vec![sym("+"), sym("alen"), sym("clen")], 5]]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("clen")]],
                                vec![
                                    sym("kp"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("key")], 2], 16]
                                ],
                                vec![
                                    sym("np"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("nonce")], 2], 16]
                                ],
                                vec![
                                    sym("ap"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("aad")], 2], 16]
                                ],
                                vec![sym("cp"), sym("i64"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("ct")], 2], 16]],
                                vec![
                                    sym("op"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                                ],
                                vec![sym("otk"), sym("ptr"), vec![sym("alloca"), 64]],
                                vec![sym("tag"), sym("ptr"), vec![sym("alloca"), 16]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1d_aead_hw_flags"], 68], 0],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("ctx"), sym("ptr"), vec![sym("alloca"), 88]]],
                                    vec![
                                        sym("call-void"),
                                        "rt_w1d_cc_ctx_init",
                                        sym("ctx"),
                                        sym("kp"),
                                        sym("np"),
                                        sym("ap"),
                                        sym("alen")
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![
                                            sym("=="),
                                            vec![sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("cp"), sym("clen"), sym("op"), 1],
                                            1
                                        ],
                                        vec![sym("ret"), sym("out")],
                                        vec![sym("ret"), vec![None]]
                                    ]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0, sym("otk")],
                            vec![
                                sym("call-void"),
                                "rt_w1d_poly1305_aead",
                                sym("otk"),
                                sym("ap"),
                                sym("alen"),
                                sym("cp"),
                                sym("clen"),
                                vec![sym("ptr->i64"), sym("tag")]
                            ],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64],
                            vec![
                                sym("if"),
                                vec![
                                    sym("!="),
                                    vec![
                                        sym("call"),
                                        "rt_w1d_aead_tag_eq",
                                        vec![sym("ptr->i64"), sym("tag")],
                                        vec![sym("+"), sym("cp"), sym("clen")]
                                    ],
                                    1
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16],
                                    vec![sym("ret"), vec![None]]
                                ]
                            ],
                            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("clen"), 0],
                                vec![
                                    sym("call-void"),
                                    "rt_w1d_chacha20_xor_sw",
                                    sym("kp"),
                                    sym("np"),
                                    1,
                                    sym("cp"),
                                    sym("clen"),
                                    sym("op")
                                ]
                            ],
                            vec![sym("ret"), sym("out")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// FIPS 202 iota round constants RC[0..23] as (low32 high32) halves, so Stage-0 never builds a 64-bit literal.
pub fn xa_air_rt_w1d_kk_rc_halves() -> Val {
    vec![
        vec![1, 0],
        vec![32898, 0],
        vec![32906, 2147483648],
        vec![2147516416, 2147483648],
        vec![32907, 0],
        vec![2147483649, 0],
        vec![2147516545, 2147483648],
        vec![32777, 2147483648],
        vec![138, 0],
        vec![136, 0],
        vec![2147516425, 0],
        vec![2147483658, 0],
        vec![2147516555, 0],
        vec![139, 2147483648],
        vec![32905, 2147483648],
        vec![32771, 2147483648],
        vec![32770, 2147483648],
        vec![128, 2147483648],
        vec![32778, 0],
        vec![2147483658, 2147483648],
        vec![2147516545, 2147483648],
        vec![32896, 2147483648],
        vec![2147483649, 0],
        vec![2147516424, 2147483648]
    ]
}

/// Flatten (low high) round-constant halves into the little-endian byte list of the `rt_d_keccak_rc` table.
pub fn xa_air_rt_w1d_kk_rc_bytes(hs: Val, acc: Val) -> Val {
    if hs.is_none() {
        reverse(acc)
    } else {
        xa_air_rt_w1d_kk_rc_bytes(tail(hs), xa_macho_push_u32(nth(1, head(hs)), xa_macho_push_u32(head(head(hs)), acc)))
    }
}

/// Keccak rho rotation offsets for lane i = x + 5y.
pub fn xa_air_rt_w1d_kk_rho() -> Val {
    vec![0, 1, 62, 28, 27, 36, 44, 6, 55, 20, 3, 10, 43, 25, 39, 41, 45, 15, 21, 8, 18, 2, 61, 56, 14]
}

/// Local variable symbol `<p><i>` of the generated permutation.
pub fn xa_air_rt_w1d_kk_v(p: Val, i: Val) -> Val {
    string_to_symbol(concat(p, i.to_string()))
}

/// 64-bit left rotation of variable v by n (0..63) in the shl/shr/or idiom the backends fuse into one rotate.
pub fn xa_air_rt_w1d_kk_rotl(v: Val, n: Val) -> Val {
    if (n == 0) {
        v
    } else {
        vec![sym("or"), vec![sym("shl"), v, n], vec![sym("shr"), v, (64 - n)]]
    }
}

/// Lane loads `(kaI i64 (load i64 st 8I))` for I in i..24, appended to the reversed list acc.
pub fn xa_air_rt_w1d_kk_loads(i: Val, acc: Val) -> Val {
    if (i >= 25) {
        reverse(acc)
    } else {
        xa_air_rt_w1d_kk_loads((i + 1), cons(
            vec![xa_air_rt_w1d_kk_v("ka", i), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), (8 * i)]],
            acc
        ))
    }
}

/// Lane stores `(store i64 st 8I kaI)` for I in i..24.
pub fn xa_air_rt_w1d_kk_stores(i: Val, acc: Val) -> Val {
    if (i >= 25) {
        reverse(acc)
    } else {
        xa_air_rt_w1d_kk_stores((i + 1), cons(vec![sym("store"), sym("i64"), sym("st"), (8 * i), xa_air_rt_w1d_kk_v("ka", i)], acc))
    }
}

/// Theta bindings: column parities kcX, then kdX = kc(X-1) ^ rotl(kc(X+1), 1), for X in x..4.
pub fn xa_air_rt_w1d_kk_theta(x: Val, cs: Val, ds: Val) -> Val {
    if (x >= 5) {
        xa_append_fast(reverse(cs), reverse(ds))
    } else {
        let col = vec![
            sym("xor"),
            xa_air_rt_w1d_kk_v("ka", x),
            xa_air_rt_w1d_kk_v("ka", (x + 5)),
            xa_air_rt_w1d_kk_v("ka", (x + 10)),
            xa_air_rt_w1d_kk_v("ka", (x + 15)),
            xa_air_rt_w1d_kk_v("ka", (x + 20))
        ];
        let dx = vec![
            sym("xor"),
            xa_air_rt_w1d_kk_v("kc", al_mod((x + 4), 5)),
            xa_air_rt_w1d_kk_rotl(xa_air_rt_w1d_kk_v("kc", al_mod((x + 1), 5)), 1)
        ];
        xa_air_rt_w1d_kk_theta((x + 1), cons(vec![xa_air_rt_w1d_kk_v("kc", x), sym("i64"), col], cs), cons(vec![xa_air_rt_w1d_kk_v("kd", x), sym("i64"), dx], ds))
    }
}

/// Theta-apply plus rho and pi bindings: keI = kaI ^ kdX, then kbJ = rotl(keI, rho[I]) at J = y + 5((2x + 3y) mod 5).
pub fn xa_air_rt_w1d_kk_rhopi(i: Val, rho: Val, acc: Val) -> Val {
    if (i >= 25) {
        reverse(acc)
    } else {
        let x = al_mod(i, 5);
        let y = al_wrap(al_div((i - x), 5));
        let dst = (y + (5 * al_mod(((2 * x) + (3 * y)), 5)));
        let e = xa_air_rt_w1d_kk_v("ke", i);
        let be = vec![xa_air_rt_w1d_kk_v("kb", dst), sym("i64"), xa_air_rt_w1d_kk_rotl(e, head(rho))];
        xa_air_rt_w1d_kk_rhopi((i + 1), tail(rho), cons(
            be,
            cons(
                vec![e, sym("i64"), vec![sym("xor"), xa_air_rt_w1d_kk_v("ka", i), xa_air_rt_w1d_kk_v("kd", x)]],
                acc
            )
        ))
    }
}

/// Chi updates `(set! kaI (xor kbI (and (xor kb(I+1) -1) kb(I+2))))` within each row of 5 lanes.
pub fn xa_air_rt_w1d_kk_chi(i: Val, acc: Val) -> Val {
    if (i >= 25) {
        reverse(acc)
    } else {
        let x = al_mod(i, 5);
        let row = (i - x);
        let b1 = xa_air_rt_w1d_kk_v("kb", (row + al_mod((x + 1), 5)));
        let b2 = xa_air_rt_w1d_kk_v("kb", (row + al_mod((x + 2), 5)));
        xa_air_rt_w1d_kk_chi((i + 1), cons(
            vec![
                sym("set!"),
                xa_air_rt_w1d_kk_v("ka", i),
                vec![sym("xor"), xa_air_rt_w1d_kk_v("kb", i), vec![sym("and"), vec![sym("xor"), b1, -1], b2]]
            ],
            acc
        ))
    }
}

/// Constant-time portable `rt_w1d_keccak_f1600_sw(stp)`: 24 Keccak-f[1600] rounds in place over the 25
/// little-endian lanes at address stp, one generated round per loop iteration with iota read from `rt_d_keccak_rc`.
pub fn xa_air_rt_w1d_keccak_f1600_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1d_keccak_f1600_sw",
        vec![vec![sym("stp"), sym("i64")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("st"), sym("ptr"), vec![sym("i64->ptr"), sym("stp")]]],
            vec![
                sym("let"),
                xa_append_fast(
                    xa_air_rt_w1d_kk_loads(0, None),
                    vec![
                        vec![
                            sym("rcp"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_keccak_rc"]]]
                        ],
                        vec![sym("r"), sym("i64"), 0]
                    ]
                ),
                vec![
                    sym("while"),
                    vec![sym("<"), sym("r"), 24],
                    cons(
                        sym("let*"),
                        cons(
                            xa_append_fast(
                                xa_air_rt_w1d_kk_theta(0, None, None),
                                xa_air_rt_w1d_kk_rhopi(0, xa_air_rt_w1d_kk_rho(), None)
                            ),
                            xa_append_fast(
                                xa_air_rt_w1d_kk_chi(0, None),
                                vec![
                                    vec![
                                        sym("set!"),
                                        sym("ka0"),
                                        vec![sym("xor"), sym("ka0"), vec![sym("load"), sym("i64"), sym("rcp"), 0]]
                                    ],
                                    vec![sym("set!"), sym("rcp"), vec![sym("ptr+"), sym("rcp"), 8]],
                                    vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                                ]
                            )
                        )
                    )
                ],
                cons(sym("progn"), xa_air_rt_w1d_kk_stores(0, None))
            ]
        ]
    ]
}

/// Keccak sponge helpers: permutation dispatch, absorb with FIPS 202 pad10*1 plus domain byte, and squeeze.
// local
fn xa_air_rt_w1d_keccak_sponge_sw() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_keccak_p",
            vec![vec![sym("stp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_keccak_p_hw", sym("stp")], 0],
                vec![sym("call-void"), "rt_w1d_keccak_f1600_sw", sym("stp")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_keccak_absorb",
            vec![
                vec![sym("stp"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("rate"), sym("i64")],
                vec![sym("ds"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("i64->ptr"), sym("stp")]],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("pos"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 200],
                    vec![sym("store"), sym("i64"), sym("st"), sym("i"), 0],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![
                    sym("set!"),
                    sym("pos"),
                    vec![sym("call"), "rt_w1d_keccak_absorb_hw", sym("stp"), sym("mp"), sym("n"), sym("rate")]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("+"), sym("pos"), sym("rate")], sym("n")],
                    vec![
                        sym("let"),
                        vec![vec![sym("j"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), sym("rate")],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("st"),
                                sym("j"),
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), sym("st"), sym("j")],
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("mp"), vec![sym("+"), sym("pos"), sym("j")]]],
                                        0
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1d_keccak_p", sym("stp")],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), sym("rate")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("rem"), sym("i64"), vec![sym("-"), sym("n"), sym("pos")]],
                        vec![sym("k"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("k"), sym("rem")],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("st"),
                            sym("k"),
                            vec![
                                sym("trunc"),
                                sym("i8"),
                                vec![
                                    sym("xor"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("st"), sym("k")]],
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![
                                            sym("load"),
                                            sym("i8"),
                                            vec![sym("i64->ptr"), vec![sym("+"), sym("mp"), vec![sym("+"), sym("pos"), sym("k")]]],
                                            0
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        sym("rem"),
                        vec![
                            sym("trunc"),
                            sym("i8"),
                            vec![
                                sym("xor"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("st"), sym("rem")]],
                                sym("ds")
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("rem"), vec![sym("-"), sym("rate"), 1]],
                            vec![sym("!="), vec![sym("and"), sym("ds"), 128], 0]
                        ],
                        vec![sym("call-void"), "rt_w1d_keccak_p", sym("stp")]
                    ],
                    vec![
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        vec![sym("-"), sym("rate"), 1],
                        vec![
                            sym("trunc"),
                            sym("i8"),
                            vec![
                                sym("xor"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i8"), sym("st"), vec![sym("-"), sym("rate"), 1]]
                                ],
                                128
                            ]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_keccak_p", sym("stp")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_keccak_squeeze",
            vec![
                vec![sym("stp"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("outlen"), sym("i64")],
                vec![sym("rate"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("pos"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pos"), sym("outlen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("k"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), vec![sym("-"), sym("outlen"), sym("pos")], sym("rate")],
                                    sym("rate"),
                                    vec![sym("-"), sym("outlen"), sym("pos")]
                                ]
                            ]
                        ],
                        vec![
                            sym("memcpy"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("op"), sym("pos")]],
                            vec![sym("i64->ptr"), sym("stp")],
                            sym("k")
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), sym("k")]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("pos"), sym("outlen")],
                            vec![sym("call-void"), "rt_w1d_keccak_p", sym("stp")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_keccak_params_ok",
            vec![vec![sym("r"), sym("i64")], vec![sym("d"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u>"), vec![sym("-"), sym("r"), 8], 184],
                    vec![sym("!="), vec![sym("and"), sym("r"), 7], 0]
                ],
                vec![sym("ret"), 0]
            ],
            vec![sym("if"), vec![sym("u>"), vec![sym("-"), sym("d"), 1], 254], vec![sym("ret"), 0]],
            vec![sym("ret"), 1]
        ]
    ]
}

/// Keccak builtin entrypoints: `bytes-keccak-f1600`, `bytes-keccak-absorb` and `bytes-keccak-sponge`.
// local
fn xa_air_rt_w1d_keccak_builtins() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_bytes_keccak_f1600",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8],
                        200
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_keccak_bad"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", 4]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 200]],
                        vec![
                            sym("op"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                        ]
                    ],
                    vec![
                        sym("memcpy"),
                        vec![sym("i64->ptr"), sym("op")],
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]],
                        200
                    ],
                    vec![sym("call-void"), "rt_w1d_keccak_p", sym("op")],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_keccak_absorb",
            vec![vec![sym("msg"), sym("val")], vec![sym("rate"), sym("val")], vec![sym("ds"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("msg")]],
                    vec![sym("wr"), sym("i64"), vec![sym("val->i64"), sym("rate")]],
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("ds")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wm"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("or"), vec![sym("and"), sym("wr"), 7], vec![sym("and"), sym("wd"), 7]], 0],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("r"), sym("i64"), vec![sym("sar"), sym("wr"), 3]],
                        vec![sym("d"), sym("i64"), vec![sym("sar"), sym("wd"), 3]],
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wm"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("call"), "rt_w1d_keccak_params_ok", sym("r"), sym("d")], 0],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_keccak_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![sym("*"), 4, vec![sym("+"), vec![sym("udiv"), sym("n"), sym("r")], 2]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 200]],
                            vec![
                                sym("op"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_keccak_absorb",
                            sym("op"),
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2], 16],
                            sym("n"),
                            sym("r"),
                            sym("d")
                        ],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_keccak_sponge",
            vec![
                vec![sym("msg"), sym("val")],
                vec![sym("rate"), sym("val")],
                vec![sym("ds"), sym("val")],
                vec![sym("outlen"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("msg")]],
                    vec![sym("wr"), sym("i64"), vec![sym("val->i64"), sym("rate")]],
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("ds")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("outlen")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wm"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("or"),
                            vec![sym("and"), sym("wr"), 7],
                            vec![sym("or"), vec![sym("and"), sym("wd"), 7], vec![sym("and"), sym("wo"), 7]]
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("r"), sym("i64"), vec![sym("sar"), sym("wr"), 3]],
                        vec![sym("d"), sym("i64"), vec![sym("sar"), sym("wd"), 3]],
                        vec![sym("o"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wm"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), vec![sym("call"), "rt_w1d_keccak_params_ok", sym("r"), sym("d")], 0],
                            vec![sym("u>"), sym("o"), 4294967296]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_keccak_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![
                                sym("*"),
                                4,
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("udiv"), sym("n"), sym("r")], 2],
                                    vec![sym("udiv"), sym("o"), sym("r")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("o")]],
                            vec![sym("st"), sym("ptr"), vec![sym("alloca"), 200]]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_keccak_absorb",
                            vec![sym("ptr->i64"), sym("st")],
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2], 16],
                            sym("n"),
                            sym("r"),
                            sym("d")
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_keccak_squeeze",
                            vec![sym("ptr->i64"), sym("st")],
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16],
                            sym("o"),
                            sym("r")
                        ],
                        vec![sym("memset"), sym("st"), vec![sym("trunc"), sym("i8"), 0], 200],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// 4-way Keccak core over four interleaved 200-byte states (lane i of state j at byte 32 i + 8 j): the lazily probed
/// AVX2 leaf `rt_keccak4x_hw` (x86-64, unless ALIEN_NO_HW_PQC=1), else four portable scalar permutations.
// local
fn xa_air_rt_w1d_keccak4_sw() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_pqc_hw_flags",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_pqc_hw_flags"]]]
                    ],
                    vec![sym("f"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 0]]
                ],
                vec![sym("if"), vec![sym("!="), sym("f"), 0], vec![sym("ret"), sym("f")]],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), sym("i64"), vec![sym("call"), "rt_pqc_hw_probe", 0]]],
                    vec![sym("store"), sym("i64"), sym("p"), 0, sym("v")],
                    vec![sym("ret"), sym("v")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_keccak_p4",
            vec![vec![sym("stp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("tmp"), sym("ptr"), vec![sym("alloca"), 200]],
                    vec![sym("st"), sym("ptr"), vec![sym("i64->ptr"), sym("stp")]],
                    vec![sym("done"), sym("i64"), 0],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1d_pqc_hw_flags"], 2], 0],
                    vec![
                        sym("set!"),
                        sym("done"),
                        vec![
                            sym("call"),
                            "rt_keccak4x_hw",
                            sym("stp"),
                            vec![sym("val->i64"), vec![sym("data"), "rt_d_keccak_rc"]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("done"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 4],
                            vec![
                                sym("let"),
                                vec![vec![sym("i"), sym("i64"), 0], vec![sym("k"), sym("i64"), 0]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("i"), 25],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("tmp"),
                                        vec![sym("shl"), sym("i"), 3],
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            sym("st"),
                                            vec![sym("+"), vec![sym("shl"), sym("i"), 5], vec![sym("shl"), sym("j"), 3]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![sym("call-void"), "rt_w1d_keccak_f1600_sw", vec![sym("ptr->i64"), sym("tmp")]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("k"), 25],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("st"),
                                        vec![sym("+"), vec![sym("shl"), sym("k"), 5], vec![sym("shl"), sym("j"), 3]],
                                        vec![sym("load"), sym("i64"), sym("tmp"), vec![sym("shl"), sym("k"), 3]]
                                    ],
                                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![sym("memset"), sym("tmp"), vec![sym("trunc"), sym("i8"), 0], 200]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_keccak_absorb4",
            vec![
                vec![sym("stp"), sym("i64")],
                vec![sym("mp"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("rate"), sym("i64")],
                vec![sym("ds"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("i64->ptr"), sym("stp")]],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("pos"), sym("i64"), 0],
                    vec![sym("rem"), sym("i64"), 0],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 800],
                    vec![sym("store"), sym("i64"), sym("st"), sym("i"), 0],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), vec![sym("+"), sym("pos"), sym("rate")], sym("n")],
                    vec![
                        sym("let"),
                        vec![vec![sym("jb"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("jb"), 4],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("w"), sym("i64"), 0],
                                    vec![
                                        sym("src"),
                                        sym("i64"),
                                        vec![sym("+"), sym("mp"), vec![sym("+"), vec![sym("*"), sym("jb"), sym("n")], sym("pos")]]
                                    ]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("w"), sym("rate")],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("o"),
                                                sym("i64"),
                                                vec![sym("+"), vec![sym("shl"), sym("w"), 2], vec![sym("shl"), sym("jb"), 3]]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("st"),
                                            sym("o"),
                                            vec![
                                                sym("xor"),
                                                vec![sym("load"), sym("i64"), sym("st"), sym("o")],
                                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("+"), sym("src"), sym("w")]], 0]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("w"), vec![sym("+"), sym("w"), 8]]
                                ]
                            ],
                            vec![sym("set!"), sym("jb"), vec![sym("+"), sym("jb"), 1]]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1d_keccak_p4", sym("stp")],
                    vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), sym("rate")]]
                ],
                vec![sym("set!"), sym("rem"), vec![sym("-"), sym("n"), sym("pos")]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), 4],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("k"), sym("i64"), 0],
                            vec![
                                sym("src"),
                                sym("i64"),
                                vec![sym("+"), sym("mp"), vec![sym("+"), vec![sym("*"), sym("j"), sym("n")], sym("pos")]]
                            ],
                            vec![
                                sym("o1"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("shl"), vec![sym("shr"), sym("rem"), 3], 5], vec![sym("shl"), sym("j"), 3]],
                                    vec![sym("and"), sym("rem"), 7]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("k"), sym("rem")],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("o"),
                                        sym("i64"),
                                        vec![
                                            sym("+"),
                                            vec![sym("+"), vec![sym("shl"), vec![sym("shr"), sym("k"), 3], 5], vec![sym("shl"), sym("j"), 3]],
                                            vec![sym("and"), sym("k"), 7]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i8"),
                                    sym("st"),
                                    sym("o"),
                                    vec![
                                        sym("trunc"),
                                        sym("i8"),
                                        vec![
                                            sym("xor"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("st"), sym("o")]],
                                            vec![
                                                sym("zext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), vec![sym("+"), sym("src"), sym("k")]], 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("st"),
                            sym("o1"),
                            vec![
                                sym("trunc"),
                                sym("i8"),
                                vec![
                                    sym("xor"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("st"), sym("o1")]],
                                    sym("ds")
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("=="), sym("rem"), vec![sym("-"), sym("rate"), 1]],
                        vec![sym("!="), vec![sym("and"), sym("ds"), 128], 0]
                    ],
                    vec![sym("call-void"), "rt_w1d_keccak_p4", sym("stp")]
                ],
                vec![sym("set!"), sym("j"), 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), 4],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("o2"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![
                                        sym("+"),
                                        vec![sym("shl"), vec![sym("shr"), vec![sym("-"), sym("rate"), 1], 3], 5],
                                        vec![sym("shl"), sym("j"), 3]
                                    ],
                                    7
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i8"),
                            sym("st"),
                            sym("o2"),
                            vec![
                                sym("trunc"),
                                sym("i8"),
                                vec![
                                    sym("xor"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("st"), sym("o2")]],
                                    128
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![sym("call-void"), "rt_w1d_keccak_p4", sym("stp")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_keccak_squeeze4",
            vec![
                vec![sym("stp"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("outlen"), sym("i64")],
                vec![sym("rate"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("i64->ptr"), sym("stp")]],
                    vec![sym("pos"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("pos"), sym("outlen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("k"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym(">"), vec![sym("-"), sym("outlen"), sym("pos")], sym("rate")],
                                    sym("rate"),
                                    vec![sym("-"), sym("outlen"), sym("pos")]
                                ]
                            ],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 4],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("dp"),
                                        sym("i64"),
                                        vec![sym("+"), sym("op"), vec![sym("+"), vec![sym("*"), sym("j"), sym("outlen")], sym("pos")]]
                                    ],
                                    vec![sym("b"), sym("i64"), 0]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<="), vec![sym("+"), sym("b"), 8], sym("k")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("dp"), sym("b")]],
                                        0,
                                        vec![
                                            sym("load"),
                                            sym("i64"),
                                            sym("st"),
                                            vec![sym("+"), vec![sym("shl"), sym("b"), 2], vec![sym("shl"), sym("j"), 3]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 8]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("b"), sym("k")],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("dp"), sym("b")]],
                                        0,
                                        vec![
                                            sym("load"),
                                            sym("i8"),
                                            sym("st"),
                                            vec![
                                                sym("+"),
                                                vec![sym("+"), vec![sym("shl"), vec![sym("shr"), sym("b"), 3], 5], vec![sym("shl"), sym("j"), 3]],
                                                vec![sym("and"), sym("b"), 7]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("b"), vec![sym("+"), sym("b"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![sym("set!"), sym("pos"), vec![sym("+"), sym("pos"), sym("k")]],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("pos"), sym("outlen")],
                            vec![sym("call-void"), "rt_w1d_keccak_p4", sym("stp")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_keccak_il4",
            vec![vec![sym("il"), sym("i64")], vec![sym("src"), sym("i64")], vec![sym("dir"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ip"), sym("ptr"), vec![sym("i64->ptr"), sym("il")]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), sym("src")]],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), 4],
                    vec![
                        sym("let"),
                        vec![vec![sym("l"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("l"), 25],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("dir"), 0],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("ip"),
                                    vec![sym("+"), vec![sym("shl"), sym("l"), 5], vec![sym("shl"), sym("j"), 3]],
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        sym("sp"),
                                        vec![sym("+"), vec![sym("*"), sym("j"), 200], vec![sym("shl"), sym("l"), 3]]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("sp"),
                                    vec![sym("+"), vec![sym("*"), sym("j"), 200], vec![sym("shl"), sym("l"), 3]],
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        sym("ip"),
                                        vec![sym("+"), vec![sym("shl"), sym("l"), 5], vec![sym("shl"), sym("j"), 3]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("l"), vec![sym("+"), sym("l"), 1]]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ]
            ]
        ]
    ]
}

/// 4-way Keccak builtin entrypoints: `bytes-keccak-f1600-4x` and `bytes-keccak-xof4x`.
// local
fn xa_air_rt_w1d_keccak4_builtins() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_bytes_keccak_f1600_4x",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8],
                        800
                    ],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_keccak_bad"]],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("call-void"), "rt_w1d_sb_charge", 16]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", 800]],
                        vec![sym("st"), sym("ptr"), vec![sym("alloca"), 800]]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_keccak_il4",
                        vec![sym("ptr->i64"), sym("st")],
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16],
                        0
                    ],
                    vec![sym("call-void"), "rt_w1d_keccak_p4", vec![sym("ptr->i64"), sym("st")]],
                    vec![
                        sym("call-void"),
                        "rt_w1d_keccak_il4",
                        vec![sym("ptr->i64"), sym("st")],
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16],
                        1
                    ],
                    vec![sym("memset"), sym("st"), vec![sym("trunc"), sym("i8"), 0], 800],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_keccak_xof4x",
            vec![
                vec![sym("msg"), sym("val")],
                vec![sym("rate"), sym("val")],
                vec![sym("ds"), sym("val")],
                vec![sym("outlen"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("msg")]],
                    vec![sym("wr"), sym("i64"), vec![sym("val->i64"), sym("rate")]],
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("ds")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("outlen")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wm"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("or"),
                            vec![sym("and"), sym("wr"), 7],
                            vec![sym("or"), vec![sym("and"), sym("wd"), 7], vec![sym("and"), sym("wo"), 7]]
                        ],
                        0
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_num_val"]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("r"), sym("i64"), vec![sym("sar"), sym("wr"), 3]],
                        vec![sym("d"), sym("i64"), vec![sym("sar"), sym("wd"), 3]],
                        vec![sym("o"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![
                            sym("n4"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wm"), 2]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("=="), vec![sym("call"), "rt_w1d_keccak_params_ok", sym("r"), sym("d")], 0],
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("o"), 1073741824],
                                vec![sym("!="), vec![sym("and"), sym("n4"), 3], 0]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_keccak_bad"]],
                            vec![sym("ret"), vec![None]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![
                            sym("call-void"),
                            "rt_w1d_sb_charge",
                            vec![
                                sym("*"),
                                16,
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("udiv"), vec![sym("shr"), sym("n4"), 2], sym("r")], 2],
                                    vec![sym("udiv"), sym("o"), sym("r")]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("out"),
                                sym("val"),
                                vec![sym("call"), "rt_str_alloc", vec![sym("+"), vec![sym("shl"), sym("o"), 2], 800]]
                            ],
                            vec![sym("st"), sym("ptr"), vec![sym("alloca"), 800]],
                            vec![
                                sym("op"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16]
                            ]
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_keccak_absorb4",
                            vec![sym("ptr->i64"), sym("st")],
                            vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("msg")], 2], 16],
                            vec![sym("shr"), sym("n4"), 2],
                            sym("r"),
                            sym("d")
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_keccak_squeeze4",
                            vec![sym("ptr->i64"), sym("st")],
                            sym("op"),
                            sym("o"),
                            sym("r")
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_keccak_il4",
                            vec![sym("ptr->i64"), sym("st")],
                            vec![sym("+"), sym("op"), vec![sym("shl"), sym("o"), 2]],
                            1
                        ],
                        vec![sym("memset"), sym("st"), vec![sym("trunc"), sym("i8"), 0], 800],
                        vec![sym("ret"), sym("out")]
                    ]
                ]
            ]
        ]
    ]
}

/// Complete Keccak routine list merged into `xa-air-rt-w1d-aead-routines`.
pub fn xa_air_rt_w1d_keccak_routines() -> Val {
    cons(
        xa_air_rt_w1d_keccak_f1600_routine(),
        xa_append_fast(
            xa_air_rt_w1d_keccak_sponge_sw(),
            xa_append_fast(
                xa_air_rt_w1d_keccak_builtins(),
                xa_append_fast(xa_air_rt_w1d_keccak4_sw(), xa_air_rt_w1d_keccak4_builtins())
            )
        )
    )
}

/// FIPS 204 centered Montgomery twiddles 1753^BitRev8(i) * 2^32 mod q (index 0 unused), as in crypto_mldsa_ntt.
pub fn xa_air_rt_w1d_pq_mldsa_zetas() -> Val {
    vec![
        -4186625,
        25847,
        -2608894,
        -518909,
        237124,
        -777960,
        -876248,
        466468,
        1826347,
        2353451,
        -359251,
        -2091905,
        3119733,
        -2884855,
        3111497,
        2680103,
        2725464,
        1024112,
        -1079900,
        3585928,
        -549488,
        -1119584,
        2619752,
        -2108549,
        -2118186,
        -3859737,
        -1399561,
        -3277672,
        1757237,
        -19422,
        4010497,
        280005,
        2706023,
        95776,
        3077325,
        3530437,
        -1661693,
        -3592148,
        -2537516,
        3915439,
        -3861115,
        -3043716,
        3574422,
        -2867647,
        3539968,
        -300467,
        2348700,
        -539299,
        -1699267,
        -1643818,
        3505694,
        -3821735,
        3507263,
        -2140649,
        -1600420,
        3699596,
        811944,
        531354,
        954230,
        3881043,
        3900724,
        -2556880,
        2071892,
        -2797779,
        -3930395,
        -1528703,
        -3677745,
        -3041255,
        -1452451,
        3475950,
        2176455,
        -1585221,
        -1257611,
        1939314,
        -4083598,
        -1000202,
        -3190144,
        -3157330,
        -3632928,
        126922,
        3412210,
        -983419,
        2147896,
        2715295,
        -2967645,
        -3693493,
        -411027,
        -2477047,
        -671102,
        -1228525,
        -22981,
        -1308169,
        -381987,
        1349076,
        1852771,
        -1430430,
        -3343383,
        264944,
        508951,
        3097992,
        44288,
        -1100098,
        904516,
        3958618,
        -3724342,
        -8578,
        1653064,
        -3249728,
        2389356,
        -210977,
        759969,
        -1316856,
        189548,
        -3553272,
        3159746,
        -1851402,
        -2409325,
        -177440,
        1315589,
        1341330,
        1285669,
        -1584928,
        -812732,
        -1439742,
        -3019102,
        -3881060,
        -3628969,
        3839961,
        2091667,
        3407706,
        2316500,
        3817976,
        -3342478,
        2244091,
        -2446433,
        -3562462,
        266997,
        2434439,
        -1235728,
        3513181,
        -3520352,
        -3759364,
        -1197226,
        -3193378,
        900702,
        1859098,
        909542,
        819034,
        495491,
        -1613174,
        -43260,
        -522500,
        -655327,
        -3122442,
        2031748,
        3207046,
        -3556995,
        -525098,
        -768622,
        -3595838,
        342297,
        286988,
        -2437823,
        4108315,
        3437287,
        -3342277,
        1735879,
        203044,
        2842341,
        2691481,
        -2590150,
        1265009,
        4055324,
        1247620,
        2486353,
        1595974,
        -3767016,
        1250494,
        2635921,
        -3548272,
        -2994039,
        1869119,
        1903435,
        -1050970,
        -1333058,
        1237275,
        -3318210,
        -1430225,
        -451100,
        1312455,
        3306115,
        -1962642,
        -1279661,
        1917081,
        -2546312,
        -1374803,
        1500165,
        777191,
        2235880,
        3406031,
        -542412,
        -2831860,
        -1671176,
        -1846953,
        -2584293,
        -3724270,
        594136,
        -3776993,
        -2013608,
        2432395,
        2454455,
        -164721,
        1957272,
        3369112,
        185531,
        -1207385,
        -3183426,
        162844,
        1616392,
        3014001,
        810149,
        1652634,
        -3694233,
        -1799107,
        -3038916,
        3523897,
        3866901,
        269760,
        2213111,
        -975884,
        1717735,
        472078,
        -426683,
        1723600,
        -1803090,
        1910376,
        -1667432,
        -1104333,
        -260646,
        -3833893,
        -2939036,
        -2235985,
        -420899,
        -2286327,
        183443,
        -976891,
        1612842,
        -3545687,
        -554416,
        3919660,
        -48306,
        -1362209,
        3937738,
        1400424,
        -846154,
        1976782
    ]
}

/// FIPS 203 centered Montgomery twiddles 17^BitRev7(i) * 2^16 mod q, as in crypto_mlkem_ntt.
pub fn xa_air_rt_w1d_pq_mlkem_zetas() -> Val {
    vec![
        -1044,
        -758,
        -359,
        -1517,
        1493,
        1422,
        287,
        202,
        -171,
        622,
        1577,
        182,
        962,
        -1202,
        -1474,
        1468,
        573,
        -1325,
        264,
        383,
        -829,
        1458,
        -1602,
        -130,
        -681,
        1017,
        732,
        608,
        -1542,
        411,
        -205,
        -1571,
        1223,
        652,
        -552,
        1015,
        -1293,
        1491,
        -282,
        -1544,
        516,
        -8,
        -320,
        -666,
        -1618,
        -1162,
        126,
        1469,
        -853,
        -90,
        -271,
        830,
        107,
        -1421,
        -247,
        -951,
        -398,
        961,
        -1508,
        -725,
        448,
        -1065,
        677,
        -1275,
        -1103,
        430,
        555,
        843,
        -1251,
        871,
        1550,
        105,
        422,
        587,
        177,
        -235,
        -291,
        -460,
        1574,
        1653,
        -246,
        778,
        1159,
        -147,
        -777,
        1483,
        -602,
        1119,
        -1590,
        644,
        -872,
        349,
        418,
        329,
        -156,
        -75,
        817,
        1097,
        603,
        610,
        1322,
        -1285,
        -1465,
        384,
        -1215,
        -136,
        1218,
        -1335,
        -874,
        220,
        -1187,
        -1659,
        -1185,
        -1530,
        -1278,
        794,
        -1510,
        -854,
        -870,
        478,
        -108,
        -308,
        996,
        991,
        958,
        -1460,
        1522,
        1628
    ]
}

/// Little-endian i32 bytes of the signed integers xs, appended to the reversed byte list acc.
pub fn xa_air_rt_w1d_pq_i32_bytes(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        xa_air_rt_w1d_pq_i32_bytes(tail(xs), xa_macho_push_u32((if (head(xs) < 0) { (head(xs) + 4294967296) } else { head(xs) }), acc))
    }
}

/// The four twiddles (z0, z1, z2, z3) of one AVX2 small-step vector, appended reversed to acc.
pub fn xa_air_rt_w1d_pq_aux4(z0: Val, z1: Val, z2: Val, z3: Val, acc: Val) -> Val {
    cons(z3, cons(z2, cons(z1, cons(z0, acc))))
}

/// Signed twiddle s * zs[k] of the table zs.
pub fn xa_air_rt_w1d_pq_zs(zs: Val, k: Val, s: Val) -> Val {
    (s * nth(k, zs))
}

/// One 32-vector AVX2 small-step twiddle table (reversed onto acc): kind 0 = step 2 forward ([k k k+1 k+1] with
/// k = 64 + 2m), 1 = step 1 forward ([k k+2 k+1 k+3], k = 128 + 4m), 2 = step 1 inverse ([k k-2 k-1 k-3], k = 255 - 4m),
/// 3 = step 2 inverse ([k k k-1 k-1], k = 127 - 2m); s is the sign applied to every twiddle.
pub fn xa_air_rt_w1d_pq_aux_tbl(zs: Val, kind: Val, s: Val, m: Val, acc: Val) -> Val {
    if (m >= 32) {
        acc
    } else {
        xa_air_rt_w1d_pq_aux_tbl(zs, kind, s, (m + 1), (if (kind == 0) { {
            let k = (64 + (2 * m));
            xa_air_rt_w1d_pq_aux4(xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, (k + 1), s), xa_air_rt_w1d_pq_zs(zs, (k + 1), s), acc)
        } } else { (if (kind == 1) { {
            let k = (128 + (4 * m));
            xa_air_rt_w1d_pq_aux4(xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, (k + 2), s), xa_air_rt_w1d_pq_zs(zs, (k + 1), s), xa_air_rt_w1d_pq_zs(zs, (k + 3), s), acc)
        } } else { (if (kind == 2) { {
            let k = (255 - (4 * m));
            xa_air_rt_w1d_pq_aux4(xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, (k - 2), s), xa_air_rt_w1d_pq_zs(zs, (k - 1), s), xa_air_rt_w1d_pq_zs(zs, (k - 3), s), acc)
        } } else { {
            let k = (127 - (2 * m));
            xa_air_rt_w1d_pq_aux4(xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, k, s), xa_air_rt_w1d_pq_zs(zs, (k - 1), s), xa_air_rt_w1d_pq_zs(zs, (k - 1), s), acc)
        } }) }) }))
    }
}

/// The six 512-byte AVX2 small-step twiddle tables of `rt_ntt_avx2`, as i32 values in order: ML-DSA forward step 2
/// and step 1, ML-DSA inverse step 1 and step 2 (negated twiddles), ML-KEM forward step 2 and inverse step 2.
pub fn xa_air_rt_w1d_pq_aux_vals() -> Val {
    let d = xa_air_rt_w1d_pq_mldsa_zetas();
    let k = xa_air_rt_w1d_pq_mlkem_zetas();
    let __th_1 = None;
    let __th_2 = xa_air_rt_w1d_pq_aux_tbl(d, 0, 1, 0, __th_1);
    let __th_3 = xa_air_rt_w1d_pq_aux_tbl(d, 1, 1, 0, __th_2);
    let __th_4 = xa_air_rt_w1d_pq_aux_tbl(d, 2, -1, 0, __th_3);
    let __th_5 = xa_air_rt_w1d_pq_aux_tbl(d, 3, -1, 0, __th_4);
    let __th_6 = xa_air_rt_w1d_pq_aux_tbl(k, 0, 1, 0, __th_5);
    let __th_7 = xa_air_rt_w1d_pq_aux_tbl(k, 3, 1, 0, __th_6);
    reverse(__th_7)
}

/// The AVX2 ML-KEM BaseCaseMultiply twiddles (reversed onto acc): for each 4-coefficient vector v (pairs 2v, 2v + 1)
/// the lanes [z 0 -z 0] with z = zetas[64 + v].
pub fn xa_air_rt_w1d_pq_mul_zetas(zs: Val, v: Val, acc: Val) -> Val {
    if (v >= 64) {
        acc
    } else {
        xa_air_rt_w1d_pq_mul_zetas(zs, (v + 1), xa_air_rt_w1d_pq_aux4(nth((64 + v), zs), 0, (0 - nth((64 + v), zs)), 0, acc))
    }
}

/// NTT data: both twiddle tables and the AVX2 small-step tables as little-endian i32 slots, and the error string.
pub fn xa_air_rt_w1d_pq_data() -> Val {
    vec![
        vec![
            sym("data"),
            "rt_d_mldsa_zeta",
            "raw",
            xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_mldsa_zetas(), None)
        ],
        vec![
            sym("data"),
            "rt_d_mlkem_zeta",
            "raw",
            xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_mlkem_zetas(), None)
        ],
        vec![
            sym("data"),
            "rt_d_pq_ntt_aux",
            "raw",
            xa_air_rt_w1d_pq_i32_bytes(xa_air_rt_w1d_pq_aux_vals(), None)
        ],
        vec![
            sym("data"),
            "rt_d_pq_mul_zeta",
            "raw",
            xa_air_rt_w1d_pq_i32_bytes(reverse(xa_air_rt_w1d_pq_mul_zetas(xa_air_rt_w1d_pq_mlkem_zetas(), 0, None)), None)
        ],
        vec![
            sym("data"),
            "rt_d_pq_ntt_bad",
            "string",
            "i64-vec-ntt: invalid mode, offset or polynomial count\n"
        ],
        vec![sym("data"), "rt_d_pq_mul_bad", "string", "i64-vec-pqmul: invalid spec or polynomial index\n"]
    ]
}

/// Portable constant-time transforms over one 256-coefficient polynomial of raw i64 lanes at vp. Every loop bound,
/// index and twiddle depends only on public layer counters; the arithmetic is the exact sequence of the matching
/// crypto_mldsa_ntt / crypto_mlkem_ntt functions, so the results are bit-identical.
// local
fn xa_air_rt_w1d_pq_ntt_sw() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_mldsa_ntt",
            vec![vec![sym("vp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]],
                    vec![
                        sym("zt"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_mldsa_zeta"]]]
                    ],
                    vec![sym("k"), sym("i64"), 1],
                    vec![sym("step"), sym("i64"), 128]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("step"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("start"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("start"), 256],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("z"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), sym("zt"), vec![sym("shl"), sym("k"), 2]]
                                        ]
                                    ],
                                    vec![sym("j"), sym("i64"), sym("start")]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), vec![sym("+"), sym("start"), sym("step")]],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), sym("j"), 3]]],
                                            vec![
                                                sym("x"),
                                                sym("i64"),
                                                vec![
                                                    sym("*"),
                                                    sym("z"),
                                                    vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), vec![sym("+"), sym("j"), sym("step")], 3]]
                                                ]
                                            ],
                                            vec![
                                                sym("t0"),
                                                sym("i64"),
                                                vec![
                                                    sym("sext"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("trunc"),
                                                        sym("i32"),
                                                        vec![sym("*"), vec![sym("sext"), sym("i64"), vec![sym("trunc"), sym("i32"), sym("x")]], 58728449]
                                                    ]
                                                ]
                                            ],
                                            vec![
                                                sym("b"),
                                                sym("i64"),
                                                vec![sym("sar"), vec![sym("-"), sym("x"), vec![sym("*"), sym("t0"), 8380417]], 32]
                                            ],
                                            vec![sym("s"), sym("i64"), vec![sym("+"), sym("a"), sym("b")]],
                                            vec![sym("d"), sym("i64"), vec![sym("-"), sym("a"), sym("b")]]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            vec![sym("shl"), sym("j"), 3],
                                            vec![
                                                sym("-"),
                                                sym("s"),
                                                vec![sym("*"), vec![sym("sar"), vec![sym("+"), sym("s"), 4194304], 23], 8380417]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            vec![sym("shl"), vec![sym("+"), sym("j"), sym("step")], 3],
                                            vec![
                                                sym("-"),
                                                sym("d"),
                                                vec![sym("*"), vec![sym("sar"), vec![sym("+"), sym("d"), 4194304], 23], 8380417]
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("start"), vec![sym("+"), sym("start"), vec![sym("shl"), sym("step"), 1]]]
                        ]
                    ],
                    vec![sym("set!"), sym("step"), vec![sym("shr"), sym("step"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_mldsa_invntt",
            vec![vec![sym("vp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]],
                    vec![
                        sym("zt"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_mldsa_zeta"]]]
                    ],
                    vec![sym("k0"), sym("i64"), 255],
                    vec![sym("step"), sym("i64"), 1],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("step"), 256],
                    vec![
                        sym("let"),
                        vec![vec![sym("start"), sym("i64"), 0], vec![sym("k"), sym("i64"), sym("k0")]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("start"), 256],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("z"),
                                        sym("i64"),
                                        vec![
                                            sym("-"),
                                            0,
                                            vec![
                                                sym("sext"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i32"), sym("zt"), vec![sym("shl"), sym("k"), 2]]
                                            ]
                                        ]
                                    ],
                                    vec![sym("j"), sym("i64"), sym("start")]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), vec![sym("+"), sym("start"), sym("step")]],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), sym("j"), 3]]],
                                            vec![
                                                sym("b"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), vec![sym("+"), sym("j"), sym("step")], 3]]
                                            ],
                                            vec![sym("s"), sym("i64"), vec![sym("+"), sym("a"), sym("b")]],
                                            vec![sym("x"), sym("i64"), vec![sym("*"), sym("z"), vec![sym("-"), sym("a"), sym("b")]]],
                                            vec![
                                                sym("t0"),
                                                sym("i64"),
                                                vec![
                                                    sym("sext"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("trunc"),
                                                        sym("i32"),
                                                        vec![sym("*"), vec![sym("sext"), sym("i64"), vec![sym("trunc"), sym("i32"), sym("x")]], 58728449]
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            vec![sym("shl"), sym("j"), 3],
                                            vec![
                                                sym("-"),
                                                sym("s"),
                                                vec![sym("*"), vec![sym("sar"), vec![sym("+"), sym("s"), 4194304], 23], 8380417]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            vec![sym("shl"), vec![sym("+"), sym("j"), sym("step")], 3],
                                            vec![sym("sar"), vec![sym("-"), sym("x"), vec![sym("*"), sym("t0"), 8380417]], 32]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("start"), vec![sym("+"), sym("start"), vec![sym("shl"), sym("step"), 1]]]
                        ]
                    ],
                    vec![sym("set!"), sym("k0"), vec![sym("shr"), sym("k0"), 1]],
                    vec![sym("set!"), sym("step"), vec![sym("shl"), sym("step"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 256],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("x"),
                                sym("i64"),
                                vec![sym("*"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), sym("i"), 3]], 41978]
                            ],
                            vec![
                                sym("t0"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("trunc"),
                                        sym("i32"),
                                        vec![sym("*"), vec![sym("sext"), sym("i64"), vec![sym("trunc"), sym("i32"), sym("x")]], 58728449]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            vec![sym("shl"), sym("i"), 3],
                            vec![sym("sar"), vec![sym("-"), sym("x"), vec![sym("*"), sym("t0"), 8380417]], 32]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_mlkem_ntt",
            vec![vec![sym("vp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]],
                    vec![
                        sym("zt"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_mlkem_zeta"]]]
                    ],
                    vec![sym("k"), sym("i64"), 1],
                    vec![sym("step"), sym("i64"), 128],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("step"), 1],
                    vec![
                        sym("let"),
                        vec![vec![sym("start"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("start"), 256],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("z"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), sym("zt"), vec![sym("shl"), sym("k"), 2]]
                                        ]
                                    ],
                                    vec![sym("j"), sym("i64"), sym("start")]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), vec![sym("+"), sym("start"), sym("step")]],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), sym("j"), 3]]],
                                            vec![
                                                sym("x"),
                                                sym("i64"),
                                                vec![
                                                    sym("*"),
                                                    sym("z"),
                                                    vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), vec![sym("+"), sym("j"), sym("step")], 3]]
                                                ]
                                            ],
                                            vec![
                                                sym("tt"),
                                                sym("i64"),
                                                vec![
                                                    sym("sar"),
                                                    vec![
                                                        sym("-"),
                                                        sym("x"),
                                                        vec![
                                                            sym("*"),
                                                            vec![sym("sext"), sym("i64"), vec![sym("trunc"), sym("i16"), vec![sym("*"), sym("x"), 62209]]],
                                                            3329
                                                        ]
                                                    ],
                                                    16
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            vec![sym("shl"), sym("j"), 3],
                                            vec![sym("+"), sym("a"), sym("tt")]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            vec![sym("shl"), vec![sym("+"), sym("j"), sym("step")], 3],
                                            vec![sym("-"), sym("a"), sym("tt")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("start"), vec![sym("+"), sym("start"), vec![sym("shl"), sym("step"), 1]]]
                        ]
                    ],
                    vec![sym("set!"), sym("step"), vec![sym("shr"), sym("step"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 256],
                    vec![
                        sym("let"),
                        vec![vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), sym("i"), 3]]]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            vec![sym("shl"), sym("i"), 3],
                            vec![
                                sym("-"),
                                sym("x"),
                                vec![
                                    sym("*"),
                                    vec![sym("sar"), vec![sym("+"), vec![sym("*"), sym("x"), 20159], 33554432], 26],
                                    3329
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_mlkem_invntt",
            vec![vec![sym("vp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("vp")]],
                    vec![
                        sym("zt"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_mlkem_zeta"]]]
                    ],
                    vec![sym("k0"), sym("i64"), 127],
                    vec![sym("step"), sym("i64"), 2],
                    vec![sym("j"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("step"), 128],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("start"), sym("i64"), 0],
                            vec![sym("k"), sym("i64"), sym("k0")],
                            vec![
                                sym("red"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("or"), vec![sym("=="), sym("step"), 8], vec![sym("=="), sym("step"), 32]],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("start"), 256],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("z"),
                                        sym("i64"),
                                        vec![
                                            sym("sext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), sym("zt"), vec![sym("shl"), sym("k"), 2]]
                                        ]
                                    ],
                                    vec![sym("jj"), sym("i64"), sym("start")]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("jj"), vec![sym("+"), sym("start"), sym("step")]],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), sym("jj"), 3]]],
                                            vec![
                                                sym("b"),
                                                sym("i64"),
                                                vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), vec![sym("+"), sym("jj"), sym("step")], 3]]
                                            ],
                                            vec![sym("s"), sym("i64"), vec![sym("+"), sym("a"), sym("b")]],
                                            vec![sym("x"), sym("i64"), vec![sym("*"), sym("z"), vec![sym("-"), sym("b"), sym("a")]]]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            vec![sym("shl"), sym("jj"), 3],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("red"), 0],
                                                sym("s"),
                                                vec![
                                                    sym("-"),
                                                    sym("s"),
                                                    vec![
                                                        sym("*"),
                                                        vec![sym("sar"), vec![sym("+"), vec![sym("*"), sym("s"), 20159], 33554432], 26],
                                                        3329
                                                    ]
                                                ]
                                            ]
                                        ],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            vec![sym("shl"), vec![sym("+"), sym("jj"), sym("step")], 3],
                                            vec![
                                                sym("sar"),
                                                vec![
                                                    sym("-"),
                                                    sym("x"),
                                                    vec![
                                                        sym("*"),
                                                        vec![sym("sext"), sym("i64"), vec![sym("trunc"), sym("i16"), vec![sym("*"), sym("x"), 62209]]],
                                                        3329
                                                    ]
                                                ],
                                                16
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("jj"), vec![sym("+"), sym("jj"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("start"), vec![sym("+"), sym("start"), vec![sym("shl"), sym("step"), 1]]]
                        ]
                    ],
                    vec![sym("set!"), sym("k0"), vec![sym("shr"), sym("k0"), 1]],
                    vec![sym("set!"), sym("step"), vec![sym("shl"), sym("step"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), 128],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), sym("j"), 3]]],
                            vec![
                                sym("b"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), vec![sym("+"), sym("j"), 128], 3]]
                            ],
                            vec![sym("x"), sym("i64"), vec![sym("*"), 1441, vec![sym("+"), sym("a"), sym("b")]]],
                            vec![sym("y"), sym("i64"), vec![sym("*"), 1397, vec![sym("-"), sym("b"), sym("a")]]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            vec![sym("shl"), sym("j"), 3],
                            vec![
                                sym("sar"),
                                vec![
                                    sym("-"),
                                    sym("x"),
                                    vec![
                                        sym("*"),
                                        vec![sym("sext"), sym("i64"), vec![sym("trunc"), sym("i16"), vec![sym("*"), sym("x"), 62209]]],
                                        3329
                                    ]
                                ],
                                16
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("p"),
                            vec![sym("shl"), vec![sym("+"), sym("j"), 128], 3],
                            vec![
                                sym("sar"),
                                vec![
                                    sym("-"),
                                    sym("y"),
                                    vec![
                                        sym("*"),
                                        vec![sym("sext"), sym("i64"), vec![sym("trunc"), sym("i16"), vec![sym("*"), sym("y"), 62209]]],
                                        3329
                                    ]
                                ],
                                16
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ]
            ]
        ]
    ]
}

/// AVX2 NTT dispatch: the leaf's exact 32-bit lane arithmetic matches the scalar routines bit for bit while every input
/// lane x satisfies -2^b <= x < 2^b (b = 30, 29, 15, 13 for modes 0..3; valid FIPS 203 / 204 operands always do). The
/// leaf checks that range itself (OR-accumulated over all lanes, one branch on the aggregate) and returns 0 untouched
/// otherwise; its outputs are sign-extended in-range lanes, so they need no fixnum normalization.
// local
fn xa_air_rt_w1d_pq_ntt_hw() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_pq_ntt_run",
            vec![vec![sym("vp"), sym("i64")], vec![sym("mode"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("hw"), sym("i64"), vec![sym("and"), vec![sym("call"), "rt_w1d_pqc_hw_flags"], 2]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("q"), sym("i64"), vec![sym("+"), sym("vp"), vec![sym("shl"), sym("i"), 11]]],
                            vec![sym("done"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("hw"), 0],
                            vec![sym("set!"), sym("done"), vec![sym("call"), "rt_w1d_pq_ntt_hw", sym("q"), sym("mode")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("done"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("q")]], vec![sym("j"), sym("i64"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mode"), 0],
                                    vec![sym("call-void"), "rt_w1d_mldsa_ntt", sym("q")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mode"), 1],
                                    vec![sym("call-void"), "rt_w1d_mldsa_invntt", sym("q")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mode"), 2],
                                    vec![sym("call-void"), "rt_w1d_mlkem_ntt", sym("q")]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("mode"), 3],
                                    vec![sym("call-void"), "rt_w1d_mlkem_invntt", sym("q")]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("<"), sym("j"), 256],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("p"),
                                        vec![sym("shl"), sym("j"), 3],
                                        vec![
                                            sym("sar"),
                                            vec![sym("shl"), vec![sym("load"), sym("i64"), sym("p"), vec![sym("shl"), sym("j"), 3]], 3],
                                            3
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_pq_ntt_hw",
            vec![vec![sym("q"), sym("i64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("call"),
                    "rt_ntt_avx2",
                    sym("q"),
                    sym("mode"),
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("mode"), 2],
                        vec![sym("val->i64"), vec![sym("data"), "rt_d_mldsa_zeta"]],
                        vec![sym("val->i64"), vec![sym("data"), "rt_d_mlkem_zeta"]]
                    ],
                    vec![sym("val->i64"), vec![sym("data"), "rt_d_pq_ntt_aux"]]
                ]
            ]
        ]
    ]
}

/// `i64-vec-ntt` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form.
// local
fn xa_air_rt_w1d_pq_ntt_builtins() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_pq_ntt_chk",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("mode"), sym("val")],
                vec![sym("o"), sym("val")],
                vec![sym("n"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]],
                    vec![sym("wm"), sym("i64"), vec![sym("val->i64"), sym("mode")]],
                    vec![sym("wo"), sym("i64"), vec![sym("val->i64"), sym("o")]],
                    vec![sym("wn"), sym("i64"), vec![sym("val->i64"), sym("n")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv")], -5], 248],
                            136
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_i64v", sym("wv")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("and"), vec![sym("or"), sym("wm"), vec![sym("or"), sym("wo"), sym("wn")]], 7],
                        0
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("m"), sym("i64"), vec![sym("sar"), sym("wm"), 3]],
                        vec![sym("off"), sym("i64"), vec![sym("sar"), sym("wo"), 3]],
                        vec![sym("cnt"), sym("i64"), vec![sym("sar"), sym("wn"), 3]],
                        vec![sym("len"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv")], 3]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("m"), 3],
                            vec![
                                sym("or"),
                                vec![sym("u>"), sym("off"), sym("len")],
                                vec![sym("u>"), sym("cnt"), vec![sym("shr"), vec![sym("-"), sym("len"), sym("off")], 8]]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_pq_ntt_bad"]],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_i64v_inplace",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wv")], -5], 248],
                            136
                        ]
                    ],
                    vec![sym("ret"), 0]
                ],
                vec![sym("ret"), vec![sym("call"), "rt_w1d_vec_writable", vec![sym("-"), sym("wv"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_i64_vec_ntt",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("mode"), sym("val")],
                vec![sym("o"), sym("val")],
                vec![sym("n"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("call"), "rt_w1d_pq_ntt_chk", sym("v"), sym("mode"), sym("o"), sym("n")],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![
                    sym("call-void"),
                    "rt_w1d_sb_charge",
                    vec![sym("+"), 1, vec![sym("shl"), vec![sym("sar"), vec![sym("val->i64"), sym("n")], 3], 5]]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("cnt"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("v")]], 3]
                    ],
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("cnt"), 3]]],
                    vec![sym("pc"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), sym("pc")],
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                    sym("totb")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("pc")],
                    0,
                    vec![
                        sym("and"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("v")], 5]],
                            0
                        ],
                        -5
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_pq_ntt_run",
                    vec![
                        sym("+"),
                        vec![sym("+"), sym("pc"), 16],
                        vec![sym("shl"), vec![sym("sar"), vec![sym("val->i64"), sym("o")], 3], 3]
                    ],
                    vec![sym("sar"), vec![sym("val->i64"), sym("mode")], 3],
                    vec![sym("sar"), vec![sym("val->i64"), sym("n")], 3]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("pc"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_i64_vec_ntt",
            vec![
                vec![sym("v"), sym("val")],
                vec![sym("mode"), sym("val")],
                vec![sym("o"), sym("val")],
                vec![sym("n"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_i64v_inplace", sym("v")], 0],
                vec![sym("tailcall"), "rt_b_i64_vec_ntt", sym("v"), sym("mode"), sym("o"), sym("n")]
            ],
            vec![
                sym("if"),
                vec![
                    sym("=="),
                    vec![sym("call"), "rt_w1d_pq_ntt_chk", sym("v"), sym("mode"), sym("o"), sym("n")],
                    0
                ],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("call-void"),
                "rt_w1d_pq_ntt_run",
                vec![
                    sym("+"),
                    vec![sym("+"), vec![sym("val->i64"), sym("v")], 11],
                    vec![sym("shl"), vec![sym("sar"), vec![sym("val->i64"), sym("o")], 3], 3]
                ],
                vec![sym("sar"), vec![sym("val->i64"), sym("mode")], 3],
                vec![sym("sar"), vec![sym("val->i64"), sym("n")], 3]
            ],
            vec![sym("ret"), sym("v")]
        ]
    ]
}

/// NTT-domain products (`i64-vec-pqmul`): every i64 product and sum is wrapped to 61 bits (sar (shl x 3) 3) before each
/// shift, so the results equal the wrapping fixnum arithmetic of crypto_mldsa_ntt/product-at and the deferred
/// BaseCaseMultiply of crypto_mlkem_ntt/basemul-acc-at bit for bit on every input; loop bounds, offsets and twiddles
/// are public.
// local
fn xa_air_rt_w1d_pqmul_sw() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_pqmul_dsa",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("acc"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 2048],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("p"),
                                sym("i64"),
                                vec![
                                    sym("*"),
                                    vec![sym("load"), sym("i64"), sym("a"), sym("i")],
                                    vec![sym("load"), sym("i64"), sym("b"), sym("i")]
                                ]
                            ],
                            vec![
                                sym("s"),
                                sym("i64"),
                                vec![sym("-"), vec![sym("xor"), vec![sym("and"), sym("p"), 4294967295], 2147483648], 2147483648]
                            ],
                            vec![
                                sym("t0"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![sym("xor"), vec![sym("and"), vec![sym("*"), sym("s"), 58728449], 4294967295], 2147483648],
                                    2147483648
                                ]
                            ],
                            vec![
                                sym("m"),
                                sym("i64"),
                                vec![
                                    sym("sar"),
                                    vec![
                                        sym("sar"),
                                        vec![sym("shl"), vec![sym("-"), sym("p"), vec![sym("*"), sym("t0"), 8380417]], 3],
                                        3
                                    ],
                                    32
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("acc"), 0],
                            vec![sym("store"), sym("i64"), sym("d"), sym("i"), sym("m")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("x"),
                                        sym("i64"),
                                        vec![sym("+"), sym("m"), vec![sym("load"), sym("i64"), sym("d"), sym("i")]]
                                    ],
                                    vec![
                                        sym("q"),
                                        sym("i64"),
                                        vec![sym("sar"), vec![sym("sar"), vec![sym("shl"), vec![sym("+"), sym("x"), 4194304], 3], 3], 23]
                                    ]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("d"),
                                    sym("i"),
                                    vec![
                                        sym("sar"),
                                        vec![sym("shl"), vec![sym("-"), sym("x"), vec![sym("*"), sym("q"), 8380417]], 3],
                                        3
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_pqmul_kem",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("k"), sym("i64")],
                vec![sym("asb"), sym("i64")],
                vec![sym("zt"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("z"), sym("ptr"), vec![sym("i64->ptr"), sym("zt")]],
                    vec![sym("p"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("p"), 128],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("zz"),
                                sym("i64"),
                                vec![
                                    sym("sext"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i32"),
                                        sym("z"),
                                        vec![sym("shl"), vec![sym("+"), 64, vec![sym("shr"), sym("p"), 1]], 2]
                                    ]
                                ]
                            ],
                            vec![
                                sym("zv"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("p"), 1], 0],
                                    sym("zz"),
                                    vec![sym("-"), 0, sym("zz")]
                                ]
                            ],
                            vec![sym("off"), sym("i64"), vec![sym("shl"), sym("p"), 4]],
                            vec![sym("s00"), sym("i64"), 0],
                            vec![sym("s11"), sym("i64"), 0],
                            vec![sym("s01"), sym("i64"), 0],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), sym("k")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("aj"),
                                        sym("ptr"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![sym("+"), sym("ap"), vec![sym("+"), vec![sym("*"), sym("j"), sym("asb")], sym("off")]]
                                        ]
                                    ],
                                    vec![
                                        sym("bj"),
                                        sym("ptr"),
                                        vec![
                                            sym("i64->ptr"),
                                            vec![sym("+"), sym("bp"), vec![sym("+"), vec![sym("shl"), sym("j"), 11], sym("off")]]
                                        ]
                                    ],
                                    vec![sym("a0"), sym("i64"), vec![sym("load"), sym("i64"), sym("aj"), 0]],
                                    vec![sym("a1"), sym("i64"), vec![sym("load"), sym("i64"), sym("aj"), 8]],
                                    vec![sym("b0"), sym("i64"), vec![sym("load"), sym("i64"), sym("bj"), 0]],
                                    vec![sym("b1"), sym("i64"), vec![sym("load"), sym("i64"), sym("bj"), 8]]
                                ],
                                vec![sym("set!"), sym("s00"), vec![sym("+"), sym("s00"), vec![sym("*"), sym("a0"), sym("b0")]]],
                                vec![sym("set!"), sym("s11"), vec![sym("+"), sym("s11"), vec![sym("*"), sym("a1"), sym("b1")]]],
                                vec![
                                    sym("set!"),
                                    sym("s01"),
                                    vec![
                                        sym("+"),
                                        sym("s01"),
                                        vec![sym("+"), vec![sym("*"), sym("a0"), sym("b1")], vec![sym("*"), sym("a1"), sym("b0")]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("x1"), sym("i64"), vec![sym("sar"), vec![sym("shl"), sym("s01"), 3], 3]],
                                vec![
                                    sym("t1"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("xor"), vec![sym("and"), vec![sym("*"), sym("x1"), 62209], 65535], 32768],
                                        32768
                                    ]
                                ],
                                vec![sym("y"), sym("i64"), vec![sym("sar"), vec![sym("shl"), sym("s11"), 3], 3]],
                                vec![
                                    sym("ty"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("xor"), vec![sym("and"), vec![sym("*"), sym("y"), 62209], 65535], 32768],
                                        32768
                                    ]
                                ],
                                vec![
                                    sym("my"),
                                    sym("i64"),
                                    vec![
                                        sym("sar"),
                                        vec![sym("sar"), vec![sym("shl"), vec![sym("-"), sym("y"), vec![sym("*"), sym("ty"), 3329]], 3], 3],
                                        16
                                    ]
                                ],
                                vec![
                                    sym("x0"),
                                    sym("i64"),
                                    vec![
                                        sym("sar"),
                                        vec![sym("shl"), vec![sym("+"), sym("s00"), vec![sym("*"), sym("my"), sym("zv")]], 3],
                                        3
                                    ]
                                ],
                                vec![
                                    sym("t0"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("xor"), vec![sym("and"), vec![sym("*"), sym("x0"), 62209], 65535], 32768],
                                        32768
                                    ]
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                sym("off"),
                                vec![
                                    sym("sar"),
                                    vec![sym("sar"), vec![sym("shl"), vec![sym("-"), sym("x0"), vec![sym("*"), sym("t0"), 3329]], 3], 3],
                                    16
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                vec![sym("+"), sym("off"), 8],
                                vec![
                                    sym("sar"),
                                    vec![sym("sar"), vec![sym("shl"), vec![sym("-"), sym("x1"), vec![sym("*"), sym("t1"), 3329]], 3], 3],
                                    16
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_pqmul_run",
            vec![
                vec![sym("dl"), sym("i64")],
                vec![sym("al"), sym("i64")],
                vec![sym("bl"), sym("i64")],
                vec![sym("spec"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("mode"), sym("i64"), vec![sym("and"), sym("spec"), 3]],
                    vec![sym("k"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("spec"), 2], 7]],
                    vec![
                        sym("asb"),
                        sym("i64"),
                        vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("spec"), 21], 255], 11]
                    ],
                    vec![
                        sym("dp"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            sym("dl"),
                            vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("spec"), 5], 255], 11]
                        ]
                    ],
                    vec![
                        sym("ap"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            sym("al"),
                            vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("spec"), 13], 255], 11]
                        ]
                    ],
                    vec![
                        sym("bp"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            sym("bl"),
                            vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("spec"), 29], 255], 11]
                        ]
                    ],
                    vec![sym("done"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_w1d_pqc_hw_flags"], 2], 0],
                    vec![
                        sym("set!"),
                        sym("done"),
                        vec![
                            sym("call"),
                            "rt_pqmul_avx2",
                            sym("dp"),
                            sym("ap"),
                            sym("bp"),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("mode"), 2],
                                sym("mode"),
                                vec![sym("or"), 2, vec![sym("shl"), sym("k"), 2]]
                            ],
                            sym("asb"),
                            vec![sym("val->i64"), vec![sym("data"), "rt_d_pq_mul_zeta"]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("done"), 0],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("mode"), 2],
                        vec![sym("call-void"), "rt_w1d_pqmul_dsa", sym("dp"), sym("ap"), sym("bp"), sym("mode")],
                        vec![
                            sym("call-void"),
                            "rt_w1d_pqmul_kem",
                            sym("dp"),
                            sym("ap"),
                            sym("bp"),
                            sym("k"),
                            sym("asb"),
                            vec![sym("val->i64"), vec![sym("data"), "rt_d_mlkem_zeta"]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// `i64-vec-pqmul` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form.
// local
fn xa_air_rt_w1d_pqmul_builtins() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_pqmul_chk",
            vec![
                vec![sym("d"), sym("val")],
                vec![sym("a"), sym("val")],
                vec![sym("b"), sym("val")],
                vec![sym("spec"), sym("val")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wd"), sym("i64"), vec![sym("val->i64"), sym("d")]],
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]],
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("spec")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wd"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wd")], -5], 248],
                            136
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_i64v", sym("wd")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], -5], 248],
                            136
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_i64v", sym("wa")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                        vec![
                            sym("!="),
                            vec![sym("and"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], -5], 248],
                            136
                        ]
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_i64v", sym("wb")], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), 0]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sp"), sym("i64"), vec![sym("sar"), sym("ws"), 3]],
                        vec![sym("mode"), sym("i64"), vec![sym("and"), sym("sp"), 3]],
                        vec![
                            sym("k"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("mode"), 2],
                                1,
                                vec![sym("and"), vec![sym("shr"), sym("sp"), 2], 7]
                            ]
                        ],
                        vec![
                            sym("o"),
                            sym("i64"),
                            vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("sp"), 5], 255], 8]
                        ],
                        vec![
                            sym("ao"),
                            sym("i64"),
                            vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("sp"), 13], 255], 8]
                        ],
                        vec![
                            sym("as"),
                            sym("i64"),
                            vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("sp"), 21], 255], 8]
                        ],
                        vec![
                            sym("bo"),
                            sym("i64"),
                            vec![sym("shl"), vec![sym("and"), vec![sym("shr"), sym("sp"), 29], 255], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u>"), sym("sp"), 137438953471],
                            vec![sym("or"), vec![sym("=="), sym("mode"), 3], vec![sym("=="), sym("k"), 0]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_pq_mul_bad"]],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![
                                sym("u>"),
                                vec![sym("+"), sym("o"), 256],
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wd")], 3]
                            ],
                            vec![
                                sym("or"),
                                vec![
                                    sym("u>"),
                                    vec![
                                        sym("+"),
                                        sym("ao"),
                                        vec![sym("+"), vec![sym("*"), vec![sym("-"), sym("k"), 1], sym("as")], 256]
                                    ],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wa")], 3]
                                ],
                                vec![
                                    sym("u>"),
                                    vec![sym("+"), sym("bo"), vec![sym("shl"), sym("k"), 8]],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("wb")], 3]
                                ]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_pq_mul_bad"]],
                            vec![sym("ret"), 0]
                        ]
                    ],
                    vec![sym("ret"), 1]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_i64_vec_pqmul",
            vec![
                vec![sym("d"), sym("val")],
                vec![sym("a"), sym("val")],
                vec![sym("b"), sym("val")],
                vec![sym("spec"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_pqmul_chk", sym("d"), sym("a"), sym("b"), sym("spec")], 0],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("call-void"), "rt_w1d_sb_charge", 64]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("cnt"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("d")]], 3]
                    ],
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("cnt"), 3]]],
                    vec![sym("pc"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), sym("pc")],
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("d")], 5]],
                    sym("totb")
                ],
                vec![
                    sym("store"),
                    sym("i64"),
                    vec![sym("i64->ptr"), sym("pc")],
                    0,
                    vec![
                        sym("and"),
                        vec![
                            sym("load"),
                            sym("i64"),
                            vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("d")], 5]],
                            0
                        ],
                        -5
                    ]
                ],
                vec![
                    sym("call-void"),
                    "rt_w1d_pqmul_run",
                    vec![sym("+"), sym("pc"), 16],
                    vec![sym("+"), vec![sym("val->i64"), sym("a")], 11],
                    vec![sym("+"), vec![sym("val->i64"), sym("b")], 11],
                    vec![sym("sar"), vec![sym("val->i64"), sym("spec")], 3]
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("pc"), 5]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_i64_vec_pqmul",
            vec![
                vec![sym("d"), sym("val")],
                vec![sym("a"), sym("val")],
                vec![sym("b"), sym("val")],
                vec![sym("spec"), sym("val")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_i64v_inplace", sym("d")], 0],
                vec![sym("tailcall"), "rt_b_i64_vec_pqmul", sym("d"), sym("a"), sym("b"), sym("spec")]
            ],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("call"), "rt_w1d_pqmul_chk", sym("d"), sym("a"), sym("b"), sym("spec")], 0],
                vec![sym("ret"), vec![None]]
            ],
            vec![
                sym("call-void"),
                "rt_w1d_pqmul_run",
                vec![sym("+"), vec![sym("val->i64"), sym("d")], 11],
                vec![sym("+"), vec![sym("val->i64"), sym("a")], 11],
                vec![sym("+"), vec![sym("val->i64"), sym("b")], 11],
                vec![sym("sar"), vec![sym("val->i64"), sym("spec")], 3]
            ],
            vec![sym("ret"), sym("d")]
        ]
    ]
}

/// Complete NTT and NTT-domain product routine list merged into `xa-air-rt-w1d-aead-routines`.
pub fn xa_air_rt_w1d_pq_ntt_routines() -> Val {
    xa_append_fast(
        xa_air_rt_w1d_pq_ntt_sw(),
        xa_append_fast(
            xa_air_rt_w1d_pq_ntt_hw(),
            xa_append_fast(
                xa_air_rt_w1d_pq_ntt_builtins(),
                xa_append_fast(xa_air_rt_w1d_pqmul_sw(), xa_air_rt_w1d_pqmul_builtins())
            )
        )
    )
}

/// FIPS 180-4 SHA-512 round constants K[0..79] as (low32 high32) halves (Stage-0 never builds a 64-bit literal).
pub fn xa_air_rt_w1d_sha512_k_halves() -> Val {
    vec![
        vec![3609767458, 1116352408],
        vec![602891725, 1899447441],
        vec![3964484399, 3049323471],
        vec![2173295548, 3921009573],
        vec![4081628472, 961987163],
        vec![3053834265, 1508970993],
        vec![2937671579, 2453635748],
        vec![3664609560, 2870763221],
        vec![2734883394, 3624381080],
        vec![1164996542, 310598401],
        vec![1323610764, 607225278],
        vec![3590304994, 1426881987],
        vec![4068182383, 1925078388],
        vec![991336113, 2162078206],
        vec![633803317, 2614888103],
        vec![3479774868, 3248222580],
        vec![2666613458, 3835390401],
        vec![944711139, 4022224774],
        vec![2341262773, 264347078],
        vec![2007800933, 604807628],
        vec![1495990901, 770255983],
        vec![1856431235, 1249150122],
        vec![3175218132, 1555081692],
        vec![2198950837, 1996064986],
        vec![3999719339, 2554220882],
        vec![766784016, 2821834349],
        vec![2566594879, 2952996808],
        vec![3203337956, 3210313671],
        vec![1034457026, 3336571891],
        vec![2466948901, 3584528711],
        vec![3758326383, 113926993],
        vec![168717936, 338241895],
        vec![1188179964, 666307205],
        vec![1546045734, 773529912],
        vec![1522805485, 1294757372],
        vec![2643833823, 1396182291],
        vec![2343527390, 1695183700],
        vec![1014477480, 1986661051],
        vec![1206759142, 2177026350],
        vec![344077627, 2456956037],
        vec![1290863460, 2730485921],
        vec![3158454273, 2820302411],
        vec![3505952657, 3259730800],
        vec![106217008, 3345764771],
        vec![3606008344, 3516065817],
        vec![1432725776, 3600352804],
        vec![1467031594, 4094571909],
        vec![851169720, 275423344],
        vec![3100823752, 430227734],
        vec![1363258195, 506948616],
        vec![3750685593, 659060556],
        vec![3785050280, 883997877],
        vec![3318307427, 958139571],
        vec![3812723403, 1322822218],
        vec![2003034995, 1537002063],
        vec![3602036899, 1747873779],
        vec![1575990012, 1955562222],
        vec![1125592928, 2024104815],
        vec![2716904306, 2227730452],
        vec![442776044, 2361852424],
        vec![593698344, 2428436474],
        vec![3733110249, 2756734187],
        vec![2999351573, 3204031479],
        vec![3815920427, 3329325298],
        vec![3928383900, 3391569614],
        vec![566280711, 3515267271],
        vec![3454069534, 3940187606],
        vec![4000239992, 4118630271],
        vec![1914138554, 116418474],
        vec![2731055270, 174292421],
        vec![3203993006, 289380356],
        vec![320620315, 460393269],
        vec![587496836, 685471733],
        vec![1086792851, 852142971],
        vec![365543100, 1017036298],
        vec![2618297676, 1126000580],
        vec![3409855158, 1288033470],
        vec![4234509866, 1501505948],
        vec![987167468, 1607167915],
        vec![1246189591, 1816402316]
    ]
}

/// SHA-512 initial hash value H(0) as (low32 high32) halves.
pub fn xa_air_rt_w1d_sha512_iv_halves() -> Val {
    vec![
        vec![4089235720, 1779033703],
        vec![2227873595, 3144134277],
        vec![4271175723, 1013904242],
        vec![1595750129, 2773480762],
        vec![2917565137, 1359893119],
        vec![725511199, 2600822924],
        vec![4215389547, 528734635],
        vec![327033209, 1541459225]
    ]
}

/// SHA-384 initial hash value H(0) as (low32 high32) halves.
pub fn xa_air_rt_w1d_sha384_iv_halves() -> Val {
    vec![
        vec![3238371032, 3418070365],
        vec![914150663, 1654270250],
        vec![812702999, 2438529370],
        vec![4144912697, 355462360],
        vec![4290775857, 1731405415],
        vec![1750603025, 2394180231],
        vec![1694076839, 3675008525],
        vec![3204075428, 1203062813]
    ]
}

/// SHA-512 data: round constants, both initial hash values (little-endian u64 slots) and the lazy HW flag word.
pub fn xa_air_rt_w1d_sha512_data() -> Val {
    vec![
        vec![
            sym("data"),
            "rt_d_sha512_k",
            "raw",
            xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha512_k_halves(), None)
        ],
        vec![
            sym("data"),
            "rt_d_sha512_iv",
            "raw",
            xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha512_iv_halves(), None)
        ],
        vec![
            sym("data"),
            "rt_d_sha384_iv",
            "raw",
            xa_air_rt_w1d_kk_rc_bytes(xa_air_rt_w1d_sha384_iv_halves(), None)
        ],
        vec![sym("data"), "rt_d_sha512_hw_flags", "raw", vec![0, 0, 0, 0, 0, 0, 0, 0]]
    ]
}

/// 64-bit rotate right of the expression `x` by the constant `n`.
pub fn xa_air_rt_w1d_rotr64(x: Val, n: Val) -> Val {
    vec![sym("or"), vec![sym("shr"), x, n], vec![sym("shl"), x, (64 - n)]]
}

/// Bindings producing the message word `w0` for round position `idx` (0..15): a big-endian block load, or with
/// `is-sched` the schedule W[t] = s1(W[t-2]) + W[t-7] + s0(W[t-15]) + W[t-16] over the rolling 16-word buffer `wp`.
pub fn xa_air_rt_w1d_sha512_w(idx: Val, is_sched: Val) -> Val {
    if al_truthy(&(is_sched)) {
        vec![
            vec![sym("y15"), sym("i64"), vec![sym("load"), sym("i64"), sym("wp"), (8 * al_mod((idx + 1), 16))]],
            vec![sym("y2"), sym("i64"), vec![sym("load"), sym("i64"), sym("wp"), (8 * al_mod((idx + 14), 16))]],
            vec![
                sym("w0"),
                sym("i64"),
                vec![
                    sym("+"),
                    vec![sym("load"), sym("i64"), sym("wp"), (8 * idx)],
                    vec![sym("load"), sym("i64"), sym("wp"), (8 * al_mod((idx + 9), 16))],
                    vec![
                        sym("xor"),
                        xa_air_rt_w1d_rotr64(sym("y15"), 1),
                        xa_air_rt_w1d_rotr64(sym("y15"), 8),
                        vec![sym("shr"), sym("y15"), 7]
                    ],
                    vec![
                        sym("xor"),
                        xa_air_rt_w1d_rotr64(sym("y2"), 19),
                        xa_air_rt_w1d_rotr64(sym("y2"), 61),
                        vec![sym("shr"), sym("y2"), 6]
                    ]
                ]
            ]
        ]
    } else {
        vec![
            vec![
                sym("w0"),
                sym("i64"),
                vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("bp"), (8 * idx)]]
            ]
        ]
    }
}

/// One unrolled SHA-512 round at position `idx` over the rotating state variable names `sv` (a..h).
pub fn xa_air_rt_w1d_sha512_round_form(idx: Val, is_sched: Val, sv: Val) -> Val {
    let va = nth(0, sv);
    let vb = nth(1, sv);
    let vc = nth(2, sv);
    let vd = nth(3, sv);
    let ve = nth(4, sv);
    let vf = nth(5, sv);
    let vg = nth(6, sv);
    let vh = nth(7, sv);
    vec![
        sym("let*"),
        append(
            xa_air_rt_w1d_sha512_w(idx, is_sched),
            vec![
                vec![
                    sym("t1"),
                    sym("i64"),
                    vec![
                        sym("+"),
                        vh,
                        vec![
                            sym("xor"),
                            xa_air_rt_w1d_rotr64(ve, 14),
                            xa_air_rt_w1d_rotr64(ve, 18),
                            xa_air_rt_w1d_rotr64(ve, 41)
                        ]
                    ]
                ]
            ]
        ),
        vec![sym("store"), sym("i64"), sym("wp"), (idx * 8), sym("w0")],
        vec![
            sym("set!"),
            sym("t1"),
            vec![
                sym("+"),
                sym("t1"),
                vec![sym("xor"), vg, vec![sym("and"), ve, vec![sym("xor"), vf, vg]]],
                vec![sym("load"), sym("i64"), sym("kp"), (idx * 8)],
                sym("w0")
            ]
        ],
        vec![sym("set!"), vd, vec![sym("+"), vd, sym("t1")]],
        vec![
            sym("set!"),
            vh,
            vec![
                sym("+"),
                sym("t1"),
                vec![
                    sym("xor"),
                    xa_air_rt_w1d_rotr64(va, 28),
                    xa_air_rt_w1d_rotr64(va, 34),
                    xa_air_rt_w1d_rotr64(va, 39)
                ],
                vec![sym("or"), vec![sym("and"), va, vb], vec![sym("and"), vc, vec![sym("or"), va, vb]]]
            ]
        ]
    ]
}

/// 16 consecutive SHA-512 round forms from position `idx`, rotating the state variable names each round.
pub fn xa_air_rt_w1d_sha512_rounds(idx: Val, is_sched: Val, sv: Val, acc: Val) -> Val {
    if (idx >= 16) {
        reverse(acc)
    } else {
        xa_air_rt_w1d_sha512_rounds((idx + 1), is_sched, vec![nth(7, sv), nth(0, sv), nth(1, sv), nth(2, sv), nth(3, sv), nth(4, sv), nth(5, sv), nth(6, sv)], cons(xa_air_rt_w1d_sha512_round_form(idx, is_sched, sv), acc))
    }
}

/// Portable `rt_w1d_sha512_block_sw(st, blk, kp)`: one 128-byte block, rounds 0..15 from the block then 4 x 16
/// scheduled rounds, with the round constants at `kp`.
pub fn xa_air_rt_w1d_sha512_block_routine() -> Val {
    let sv = vec![sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g"), sym("h")];
    vec![
        sym("routine"),
        "rt_w1d_sha512_block_sw",
        vec![vec![sym("st"), sym("ptr")], vec![sym("blk"), sym("i64")], vec![sym("kp0"), sym("ptr")]],
        sym("->"),
        None,
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![
                vec![sym("wp"), sym("ptr"), vec![sym("alloca"), 128]],
                vec![sym("bp"), sym("ptr"), vec![sym("i64->ptr"), sym("blk")]],
                vec![sym("kp"), sym("ptr"), sym("kp0")],
                vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 0]],
                vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 8]],
                vec![sym("c"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 16]],
                vec![sym("d"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 24]],
                vec![sym("e"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 32]],
                vec![sym("f"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 40]],
                vec![sym("g"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 48]],
                vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), sym("st"), 56]],
                vec![sym("rem"), sym("i64"), 4]
            ],
            cons(sym("progn"), xa_air_rt_w1d_sha512_rounds(0, None, sv, None)),
            vec![
                sym("while"),
                vec![sym(">"), sym("rem"), 0],
                cons(
                    sym("progn"),
                    cons(
                        vec![sym("set!"), sym("kp"), vec![sym("ptr+"), sym("kp"), 128]],
                        append(
                            xa_air_rt_w1d_sha512_rounds(0, true, sv, None),
                            vec![vec![sym("set!"), sym("rem"), vec![sym("-"), sym("rem"), 1]]]
                        )
                    )
                )
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("st"),
                0,
                vec![sym("+"), vec![sym("load"), sym("i64"), sym("st"), 0], sym("a")]
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("st"),
                8,
                vec![sym("+"), vec![sym("load"), sym("i64"), sym("st"), 8], sym("b")]
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("st"),
                16,
                vec![sym("+"), vec![sym("load"), sym("i64"), sym("st"), 16], sym("c")]
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("st"),
                24,
                vec![sym("+"), vec![sym("load"), sym("i64"), sym("st"), 24], sym("d")]
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("st"),
                32,
                vec![sym("+"), vec![sym("load"), sym("i64"), sym("st"), 32], sym("e")]
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("st"),
                40,
                vec![sym("+"), vec![sym("load"), sym("i64"), sym("st"), 40], sym("f")]
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("st"),
                48,
                vec![sym("+"), vec![sym("load"), sym("i64"), sym("st"), 48], sym("g")]
            ],
            vec![
                sym("store"),
                sym("i64"),
                sym("st"),
                56,
                vec![sym("+"), vec![sym("load"), sym("i64"), sym("st"), 56], sym("h")]
            ],
            vec![sym("call-void"), "rt_w1d_aead_zero_buf", sym("wp"), 128]
        ]
    ]
}

/// SHA-512 multi-block driver, padding/finalization and the `bytes-sha512` / `bytes-sha384` builtin entrypoints.
// local
fn xa_air_rt_w1d_sha512_drivers() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_sha512_hw_flags",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha512_hw_flags"]]]
                    ],
                    vec![sym("f"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 0]]
                ],
                vec![sym("if"), vec![sym("!="), sym("f"), 0], vec![sym("ret"), sym("f")]],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), sym("i64"), vec![sym("call"), "rt_sha512_hw_probe", 0]]],
                    vec![sym("store"), sym("i64"), sym("p"), 0, sym("v")],
                    vec![sym("ret"), sym("v")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha512_blocks",
            vec![vec![sym("st"), sym("ptr")], vec![sym("blk"), sym("i64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("kp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_sha512_k"]]]
                    ],
                    vec![sym("fl"), sym("i64"), vec![sym("call"), "rt_w1d_sha512_hw_flags"]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym(">"), sym("n"), 0], vec![sym("!="), vec![sym("and"), sym("fl"), 4], 0]],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_sha512_blocks_avx512",
                                vec![sym("ptr->i64"), sym("st")],
                                sym("blk"),
                                sym("n"),
                                vec![sym("ptr->i64"), sym("kp")]
                            ],
                            1
                        ],
                        vec![sym("set!"), sym("i"), sym("n")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![sym("!="), vec![sym("and"), sym("fl"), 2], 0]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("call"),
                                "rt_sha512_blocks_hw",
                                vec![sym("ptr->i64"), sym("st")],
                                sym("blk"),
                                sym("n"),
                                vec![sym("ptr->i64"), sym("kp")]
                            ],
                            1
                        ],
                        vec![sym("set!"), sym("i"), sym("n")]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha512_block_sw",
                        sym("st"),
                        vec![sym("+"), sym("blk"), vec![sym("shl"), sym("i"), 7]],
                        sym("kp")
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha512_raw",
            vec![
                vec![sym("mp"), sym("i64")],
                vec![sym("mlen"), sym("i64")],
                vec![sym("op"), sym("i64")],
                vec![sym("olen"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("iv"),
                        sym("ptr"),
                        vec![
                            sym("i64->ptr"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("olen"), 48],
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_sha384_iv"]],
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_sha512_iv"]]
                            ]
                        ]
                    ],
                    vec![sym("scr"), sym("ptr"), vec![sym("alloca"), 320]],
                    vec![sym("st"), sym("ptr"), sym("scr")],
                    vec![sym("blk"), sym("ptr"), vec![sym("ptr+"), sym("scr"), 64]],
                    vec![sym("nfull"), sym("i64"), vec![sym("shr"), sym("mlen"), 7]],
                    vec![sym("rem"), sym("i64"), vec![sym("and"), sym("mlen"), 127]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("memcpy"), sym("st"), sym("iv"), 64],
                vec![sym("call-void"), "rt_w1d_sha512_blocks", sym("st"), sym("mp"), sym("nfull")],
                vec![sym("memset"), sym("blk"), vec![sym("trunc"), sym("i8"), 0], 256],
                vec![
                    sym("memcpy"),
                    sym("blk"),
                    vec![sym("i64->ptr"), vec![sym("+"), sym("mp"), vec![sym("shl"), sym("nfull"), 7]]],
                    sym("rem")
                ],
                vec![sym("store"), sym("i8"), sym("blk"), sym("rem"), vec![sym("trunc"), sym("i8"), 128]],
                vec![
                    sym("let"),
                    vec![vec![sym("nb"), sym("i64"), vec![sym("if"), vec![sym(">="), sym("rem"), 112], 2, 1]]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("blk"),
                        vec![sym("-"), vec![sym("shl"), sym("nb"), 7], 16],
                        vec![sym("bswap64"), vec![sym("shr"), sym("mlen"), 61]]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("blk"),
                        vec![sym("-"), vec![sym("shl"), sym("nb"), 7], 8],
                        vec![sym("bswap64"), vec![sym("shl"), sym("mlen"), 3]]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha512_blocks",
                        sym("st"),
                        vec![sym("ptr->i64"), sym("blk")],
                        sym("nb")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("o"), sym("ptr"), vec![sym("i64->ptr"), sym("op")]]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("olen")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("o"),
                            sym("i"),
                            vec![sym("bswap64"), vec![sym("load"), sym("i64"), sym("st"), sym("i")]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                    ]
                ],
                vec![sym("memset"), sym("scr"), vec![sym("trunc"), sym("i8"), 0], 320]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_sha512_str",
            vec![vec![sym("s"), sym("val")], vec![sym("olen"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 2],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_str"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        vec![
                            sym("+"),
                            1,
                            vec![
                                sym("shr"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 2]], 8],
                                7
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("olen")]],
                        vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_sha512_raw",
                        vec![sym("+"), sym("os"), 16],
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8],
                        vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 2], 16],
                        sym("olen")
                    ],
                    vec![sym("ret"), sym("out")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_sha512",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("tailcall"), "rt_w1d_sha512_str", sym("s"), 64]
        ],
        vec![
            sym("routine"),
            "rt_b_bytes_sha384",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("tailcall"), "rt_w1d_sha512_str", sym("s"), 48]
        ]
    ]
}

/// Complete SHA-512 / SHA-384 routine list merged into `xa-air-rt-w1d-aead-routines`.
pub fn xa_air_rt_w1d_sha512_routines() -> Val {
    cons(xa_air_rt_w1d_sha512_block_routine(), xa_air_rt_w1d_sha512_drivers())
}

/// The cached ECC HW flag word and the field VM error string.
pub fn xa_air_rt_w1d_ecc_data() -> Val {
    vec![
        vec![sym("data"), "rt_d_ecc_hw_flags", "raw", vec![0, 0, 0, 0, 0, 0, 0, 0]],
        vec![
            sym("data"),
            "rt_d_ecc_bad",
            "string",
            "i64-vec-ecc: invalid instruction, lane range or code range\n"
        ]
    ]
}

/// Portable 4 x 64-bit field arithmetic (part 1): 8-word schoolbook product and GF(2^255 - 19) fold/reduce.
// local
fn xa_air_rt_w1d_ecc_arith_lo() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_prod",
            vec![vec![sym("tp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![true, sym("ptr"), vec![sym("i64->ptr"), sym("tp")]],
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("store"), sym("i64"), true, 0, 0],
                vec![sym("store"), sym("i64"), true, 8, 0],
                vec![sym("store"), sym("i64"), true, 16, 0],
                vec![sym("store"), sym("i64"), true, 24, 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 32],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("bi"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), sym("i")]],
                            vec![sym("c"), sym("i64"), 0],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 32],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("aj"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), sym("j")]],
                                    vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), true, vec![sym("+"), sym("i"), sym("j")]]],
                                    vec![sym("s"), sym("i64"), vec![sym("+"), sym("x"), vec![sym("*"), sym("aj"), sym("bi")]]],
                                    vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s"), sym("c")]]
                                ],
                                vec![sym("store"), sym("i64"), true, vec![sym("+"), sym("i"), sym("j")], sym("s2")],
                                vec![
                                    sym("set!"),
                                    sym("c"),
                                    vec![
                                        sym("+"),
                                        vec![sym("umulh"), sym("aj"), sym("bi")],
                                        vec![
                                            sym("+"),
                                            vec![sym("select"), vec![sym("u<"), sym("s"), sym("x")], 1, 0],
                                            vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s")], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                        ],
                        vec![sym("store"), sym("i64"), true, vec![sym("+"), sym("i"), 32], sym("c")]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_fold25519",
            vec![vec![sym("dp"), sym("i64")], vec![sym("k"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("c"), sym("i64"), sym("k")],
                    vec![sym("r"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("r"), 2],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 32],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("s"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("load"), sym("i64"), sym("d"), sym("i")], sym("c")]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("d"), sym("i"), sym("s")],
                                vec![sym("set!"), sym("c"), vec![sym("select"), vec![sym("u<"), sym("s"), sym("c")], 1, 0]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                        ]
                    ],
                    vec![sym("set!"), sym("c"), vec![sym("*"), sym("c"), 38]],
                    vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_unfold25519",
            vec![vec![sym("dp"), sym("i64")], vec![sym("k"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("c"), sym("i64"), sym("k")],
                    vec![sym("r"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("r"), 2],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 32],
                            vec![
                                sym("let"),
                                vec![vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("d"), sym("i")]]],
                                vec![sym("store"), sym("i64"), sym("d"), sym("i"), vec![sym("-"), sym("x"), sym("c")]],
                                vec![sym("set!"), sym("c"), vec![sym("select"), vec![sym("u<"), sym("x"), sym("c")], 1, 0]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                        ]
                    ],
                    vec![sym("set!"), sym("c"), vec![sym("*"), sym("c"), 38]],
                    vec![sym("set!"), sym("r"), vec![sym("+"), sym("r"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_red25519",
            vec![vec![sym("dp"), sym("i64")], vec![sym("tp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![true, sym("ptr"), vec![sym("i64->ptr"), sym("tp")]],
                    vec![sym("c"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 32],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), true, vec![sym("+"), sym("i"), 32]]],
                            vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("i")]],
                            vec![sym("s"), sym("i64"), vec![sym("+"), sym("x"), vec![sym("*"), sym("h"), 38]]],
                            vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s"), sym("c")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("d"), sym("i"), sym("s2")],
                        vec![
                            sym("set!"),
                            sym("c"),
                            vec![
                                sym("+"),
                                vec![sym("umulh"), sym("h"), 38],
                                vec![
                                    sym("+"),
                                    vec![sym("select"), vec![sym("u<"), sym("s"), sym("x")], 1, 0],
                                    vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s")], 1, 0]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![sym("call-void"), "rt_w1d_ecc_fold25519", sym("dp"), vec![sym("*"), sym("c"), 38]]
            ]
        ]
    ]
}

/// Portable 4 x 64-bit field arithmetic (part 2): P-256 Montgomery reduction (m = t[i] since -p^-1 = 1 mod 2^64)
/// and portable add, sub, mul, sqr entrypoints.
// local
fn xa_air_rt_w1d_ecc_arith_hi() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_pw",
            vec![vec![sym("i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("select"),
                    vec![sym("=="), sym("i"), 0],
                    -1,
                    vec![
                        sym("select"),
                        vec![sym("=="), sym("i"), 1],
                        4294967295,
                        vec![sym("select"), vec![sym("=="), sym("i"), 2], 0, -4294967295]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_csubp",
            vec![vec![sym("dp"), sym("i64")], vec![sym("sp"), sym("i64")], vec![sym("top"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("s"), sym("ptr"), vec![sym("i64->ptr"), sym("sp")]],
                    vec![sym("u"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("w"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 4],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), vec![sym("shl"), sym("i"), 3]]],
                            vec![sym("pj"), sym("i64"), vec![sym("call"), "rt_w1d_ecc_pw", sym("i")]],
                            vec![sym("y"), sym("i64"), vec![sym("-"), sym("x"), sym("pj")]]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("u"),
                            vec![sym("shl"), sym("i"), 3],
                            vec![sym("-"), sym("y"), sym("w")]
                        ],
                        vec![
                            sym("set!"),
                            sym("w"),
                            vec![
                                sym("+"),
                                vec![sym("select"), vec![sym("u<"), sym("x"), sym("pj")], 1, 0],
                                vec![sym("select"), vec![sym("u<"), sym("y"), sym("w")], 1, 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("keep"),
                            sym("i64"),
                            vec![sym("-"), 0, vec![sym("select"), vec![sym("u<"), sym("top"), sym("w")], 1, 0]]
                        ],
                        vec![sym("j"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), 32],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), sym("j")]],
                                vec![sym("y"), sym("i64"), vec![sym("load"), sym("i64"), sym("u"), sym("j")]]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                sym("j"),
                                vec![sym("xor"), sym("y"), vec![sym("and"), sym("keep"), vec![sym("xor"), sym("x"), sym("y")]]]
                            ],
                            vec![sym("store"), sym("i64"), sym("u"), sym("j"), 0]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 8]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_redp256",
            vec![vec![sym("dp"), sym("i64")], vec![sym("tp"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![true, sym("ptr"), vec![sym("i64->ptr"), sym("tp")]],
                    vec![sym("top"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 4],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("m"), sym("i64"), vec![sym("load"), sym("i64"), true, vec![sym("shl"), sym("i"), 3]]],
                            vec![sym("c"), sym("i64"), 0],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 4],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("pj"), sym("i64"), vec![sym("call"), "rt_w1d_ecc_pw", sym("j")]],
                                    vec![sym("o"), sym("i64"), vec![sym("shl"), vec![sym("+"), sym("i"), sym("j")], 3]],
                                    vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), true, sym("o")]],
                                    vec![sym("s"), sym("i64"), vec![sym("+"), sym("x"), vec![sym("*"), sym("m"), sym("pj")]]],
                                    vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s"), sym("c")]]
                                ],
                                vec![sym("store"), sym("i64"), true, sym("o"), sym("s2")],
                                vec![
                                    sym("set!"),
                                    sym("c"),
                                    vec![
                                        sym("+"),
                                        vec![sym("umulh"), sym("m"), sym("pj")],
                                        vec![
                                            sym("+"),
                                            vec![sym("select"), vec![sym("u<"), sym("s"), sym("x")], 1, 0],
                                            vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s")], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("k"), sym("i64"), vec![sym("shl"), vec![sym("+"), sym("i"), 4], 3]]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("k"), 64],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("s"), sym("i64"), vec![sym("+"), vec![sym("load"), sym("i64"), true, sym("k")], sym("c")]]],
                                    vec![sym("store"), sym("i64"), true, sym("k"), sym("s")],
                                    vec![sym("set!"), sym("c"), vec![sym("select"), vec![sym("u<"), sym("s"), sym("c")], 1, 0]]
                                ],
                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 8]]
                            ]
                        ],
                        vec![sym("set!"), sym("top"), vec![sym("+"), sym("top"), sym("c")]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("call-void"), "rt_w1d_ecc_csubp", sym("dp"), vec![sym("+"), sym("tp"), 32], sym("top")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_add",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("f"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![sym("c"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 32],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), sym("i")]],
                            vec![
                                sym("s"),
                                sym("i64"),
                                vec![sym("+"), sym("x"), vec![sym("load"), sym("i64"), sym("b"), sym("i")]]
                            ],
                            vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s"), sym("c")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("d"), sym("i"), sym("s2")],
                        vec![
                            sym("set!"),
                            sym("c"),
                            vec![
                                sym("+"),
                                vec![sym("select"), vec![sym("u<"), sym("s"), sym("x")], 1, 0],
                                vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s")], 1, 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("f"), 0],
                    vec![sym("call-void"), "rt_w1d_ecc_fold25519", sym("dp"), vec![sym("*"), sym("c"), 38]],
                    vec![sym("call-void"), "rt_w1d_ecc_csubp", sym("dp"), sym("dp"), sym("c")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_sub",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("f"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![sym("w"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 32],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), sym("i")]],
                            vec![sym("y"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), sym("i")]],
                            vec![sym("z"), sym("i64"), vec![sym("-"), sym("x"), sym("y")]]
                        ],
                        vec![sym("store"), sym("i64"), sym("d"), sym("i"), vec![sym("-"), sym("z"), sym("w")]],
                        vec![
                            sym("set!"),
                            sym("w"),
                            vec![
                                sym("+"),
                                vec![sym("select"), vec![sym("u<"), sym("x"), sym("y")], 1, 0],
                                vec![sym("select"), vec![sym("u<"), sym("z"), sym("w")], 1, 0]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("f"), 0],
                    vec![sym("call-void"), "rt_w1d_ecc_unfold25519", sym("dp"), vec![sym("*"), sym("w"), 38]],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("m"), sym("i64"), vec![sym("-"), 0, sym("w")]],
                            vec![sym("c"), sym("i64"), 0],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 4],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("d"), vec![sym("shl"), sym("j"), 3]]],
                                    vec![
                                        sym("s"),
                                        sym("i64"),
                                        vec![sym("+"), sym("x"), vec![sym("and"), sym("m"), vec![sym("call"), "rt_w1d_ecc_pw", sym("j")]]]
                                    ],
                                    vec![sym("s2"), sym("i64"), vec![sym("+"), sym("s"), sym("c")]]
                                ],
                                vec![sym("store"), sym("i64"), sym("d"), vec![sym("shl"), sym("j"), 3], sym("s2")],
                                vec![
                                    sym("set!"),
                                    sym("c"),
                                    vec![
                                        sym("+"),
                                        vec![sym("select"), vec![sym("u<"), sym("s"), sym("x")], 1, 0],
                                        vec![sym("select"), vec![sym("u<"), sym("s2"), sym("s")], 1, 0]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_mul",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("f"), sym("i64")],
                vec![sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_w1d_ecc_prod", sym("tp"), sym("ap"), sym("bp")],
            vec![
                sym("if"),
                vec![sym("=="), sym("f"), 0],
                vec![sym("call-void"), "rt_w1d_ecc_red25519", sym("dp"), sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_redp256", sym("dp"), sym("tp")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_sqr",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("f"), sym("i64")],
                vec![sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("src"), sym("i64"), sym("ap")], vec![sym("k"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), sym("n")],
                    vec![sym("call-void"), "rt_w1d_ecc_prod", sym("tp"), sym("src"), sym("src")],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("f"), 0],
                        vec![sym("call-void"), "rt_w1d_ecc_red25519", sym("dp"), sym("tp")],
                        vec![sym("call-void"), "rt_w1d_ecc_redp256", sym("dp"), sym("tp")]
                    ],
                    vec![sym("set!"), sym("src"), sym("dp")],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ]
            ]
        ]
    ]
}

/// Slot moves and conversions of the field VM: masked swap / move / table scan, limb packing and canonical unpacking.
// local
fn xa_air_rt_w1d_ecc_moves() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_cswap",
            vec![
                vec![sym("ap"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("m"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("b"), sym("ptr"), vec![sym("i64->ptr"), sym("bp")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("n")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("o"), sym("i64"), vec![sym("shl"), sym("i"), 3]],
                            vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), sym("o")]],
                            vec![sym("y"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), sym("o")]],
                            vec![sym("z"), sym("i64"), vec![sym("and"), sym("m"), vec![sym("xor"), sym("x"), sym("y")]]]
                        ],
                        vec![sym("store"), sym("i64"), sym("a"), sym("o"), vec![sym("xor"), sym("x"), sym("z")]],
                        vec![sym("store"), sym("i64"), sym("b"), sym("o"), vec![sym("xor"), sym("y"), sym("z")]]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_cmov",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("m"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>"), sym("dp"), sym("ap")],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), sym("n")]],
                        vec![
                            sym("while"),
                            vec![sym(">"), sym("i"), 0],
                            vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("o"), sym("i64"), vec![sym("shl"), sym("i"), 3]],
                                    vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("d"), sym("o")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("d"),
                                    sym("o"),
                                    vec![
                                        sym("xor"),
                                        sym("x"),
                                        vec![
                                            sym("and"),
                                            sym("m"),
                                            vec![sym("xor"), sym("x"), vec![sym("load"), sym("i64"), sym("a"), sym("o")]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("i"), sym("i64"), 0]],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), sym("n")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("o"), sym("i64"), vec![sym("shl"), sym("i"), 3]],
                                    vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("d"), sym("o")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("d"),
                                    sym("o"),
                                    vec![
                                        sym("xor"),
                                        sym("x"),
                                        vec![
                                            sym("and"),
                                            sym("m"),
                                            vec![sym("xor"), sym("x"), vec![sym("load"), sym("i64"), sym("a"), sym("o")]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_lookup",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("tp"), sym("i64")],
                vec![sym("n"), sym("i64")],
                vec![sym("e"), sym("i64")],
                vec![sym("k"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]], vec![sym("j"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("j"), sym("n")],
                    vec![sym("store"), sym("i64"), sym("d"), vec![sym("shl"), sym("j"), 3], 0],
                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("i"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("e")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("x"), sym("i64"), vec![sym("xor"), sym("i"), sym("k")]],
                                vec![
                                    sym("m"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("shr"), vec![sym("or"), sym("x"), vec![sym("-"), 0, sym("x")]], 63], 1]
                                ],
                                vec![
                                    sym("a"),
                                    sym("ptr"),
                                    vec![
                                        sym("i64->ptr"),
                                        vec![sym("+"), sym("tp"), vec![sym("shl"), vec![sym("*"), sym("i"), sym("n")], 3]]
                                    ]
                                ],
                                vec![sym("q"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("q"), sym("n")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("o"), sym("i64"), vec![sym("shl"), sym("q"), 3]],
                                        vec![sym("v"), sym("i64"), vec![sym("load"), sym("i64"), sym("d"), sym("o")]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("d"),
                                        sym("o"),
                                        vec![
                                            sym("xor"),
                                            sym("v"),
                                            vec![
                                                sym("and"),
                                                sym("m"),
                                                vec![sym("xor"), sym("v"), vec![sym("load"), sym("i64"), sym("a"), sym("o")]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 1]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_pack",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("f"), sym("i64")],
                vec![sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("a"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("w"), sym("ptr"), vec![sym("i64->ptr"), sym("tp")]],
                    vec![sym("r"), sym("i64"), vec![sym("+"), 51, sym("f")]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("store"), sym("i64"), sym("w"), 0, 0],
                vec![sym("store"), sym("i64"), sym("w"), 8, 0],
                vec![sym("store"), sym("i64"), sym("w"), 16, 0],
                vec![sym("store"), sym("i64"), sym("w"), 24, 0],
                vec![sym("store"), sym("i64"), sym("w"), 32, 0],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 5],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("x"),
                                sym("i64"),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), sym("a"), vec![sym("shl"), sym("i"), 3]],
                                    4503599627370495
                                ]
                            ],
                            vec![sym("s"), sym("i64"), vec![sym("*"), sym("i"), sym("r")]],
                            vec![sym("o"), sym("i64"), vec![sym("and"), sym("s"), 63]],
                            vec![sym("k"), sym("i64"), vec![sym("shl"), vec![sym("shr"), sym("s"), 6], 3]],
                            vec![sym("lo"), sym("i64"), vec![sym("shl"), sym("x"), sym("o")]],
                            vec![
                                sym("hi"),
                                sym("i64"),
                                vec![sym("shr"), vec![sym("shr"), sym("x"), 1], vec![sym("-"), 63, sym("o")]]
                            ],
                            vec![sym("y"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), sym("k")]],
                            vec![sym("s1"), sym("i64"), vec![sym("+"), sym("y"), sym("lo")]],
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![sym("+"), sym("hi"), vec![sym("select"), vec![sym("u<"), sym("s1"), sym("y")], 1, 0]]
                            ],
                            vec![sym("q"), sym("i64"), vec![sym("+"), sym("k"), 8]]
                        ],
                        vec![sym("store"), sym("i64"), sym("w"), sym("k"), sym("s1")],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("q"), 40],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("z"),
                                        sym("i64"),
                                        vec![sym("+"), vec![sym("load"), sym("i64"), sym("w"), sym("q")], sym("c")]
                                    ]
                                ],
                                vec![sym("store"), sym("i64"), sym("w"), sym("q"), sym("z")],
                                vec![sym("set!"), sym("c"), vec![sym("select"), vec![sym("u<"), sym("z"), sym("c")], 1, 0]]
                            ],
                            vec![sym("set!"), sym("q"), vec![sym("+"), sym("q"), 8]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("f"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("h"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("shr"), vec![sym("load"), sym("i64"), sym("w"), 24], 63],
                                    vec![sym("shl"), vec![sym("load"), sym("i64"), sym("w"), 32], 1]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("w"),
                            24,
                            vec![sym("and"), vec![sym("load"), sym("i64"), sym("w"), 24], 9223372036854775807]
                        ],
                        vec![sym("call-void"), "rt_w1d_ecc_fold25519", sym("tp"), vec![sym("*"), sym("h"), 19]]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("h"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), 32]],
                            vec![sym("c"), sym("i64"), 0],
                            vec![sym("j"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("j"), 4],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("pj"), sym("i64"), vec![sym("call"), "rt_w1d_ecc_pw", sym("j")]],
                                    vec![sym("x"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), vec![sym("shl"), sym("j"), 3]]],
                                    vec![sym("lo"), sym("i64"), vec![sym("*"), sym("h"), sym("pj")]],
                                    vec![sym("y"), sym("i64"), vec![sym("-"), sym("x"), sym("lo")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("w"),
                                    vec![sym("shl"), sym("j"), 3],
                                    vec![sym("-"), sym("y"), sym("c")]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("c"),
                                    vec![
                                        sym("+"),
                                        vec![sym("umulh"), sym("h"), sym("pj")],
                                        vec![
                                            sym("+"),
                                            vec![sym("select"), vec![sym("u<"), sym("x"), sym("lo")], 1, 0],
                                            vec![sym("select"), vec![sym("u<"), sym("y"), sym("c")], 1, 0]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ],
                        vec![sym("call-void"), "rt_w1d_ecc_csubp", sym("tp"), sym("tp"), vec![sym("-"), sym("h"), sym("c")]]
                    ]
                ],
                vec![sym("memcpy"), sym("d"), sym("w"), 32],
                vec![sym("store"), sym("i64"), sym("w"), 32, 0]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_unpack",
            vec![
                vec![sym("dp"), sym("i64")],
                vec![sym("ap"), sym("i64")],
                vec![sym("f"), sym("i64")],
                vec![sym("tp"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("d"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("w"), sym("ptr"), vec![sym("i64->ptr"), sym("tp")]]
                ],
                vec![sym("memcpy"), sym("w"), vec![sym("i64->ptr"), sym("ap")], 32],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("f"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("h"), sym("i64"), vec![sym("shr"), vec![sym("load"), sym("i64"), sym("w"), 24], 63]]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("w"),
                            24,
                            vec![sym("and"), vec![sym("load"), sym("i64"), sym("w"), 24], 9223372036854775807]
                        ],
                        vec![sym("call-void"), "rt_w1d_ecc_fold25519", sym("tp"), vec![sym("*"), sym("h"), 19]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("v0"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), 0]],
                                vec![sym("v1"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), 8]],
                                vec![sym("v2"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), 16]],
                                vec![sym("v3"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), 24]],
                                vec![sym("s0"), sym("i64"), vec![sym("+"), sym("v0"), 19]],
                                vec![sym("c0"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s0"), sym("v0")], 1, 0]],
                                vec![sym("s1"), sym("i64"), vec![sym("+"), sym("v1"), sym("c0")]],
                                vec![sym("c1"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s1"), sym("v1")], 1, 0]],
                                vec![sym("s2"), sym("i64"), vec![sym("+"), sym("v2"), sym("c1")]],
                                vec![sym("c2"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("s2"), sym("v2")], 1, 0]],
                                vec![sym("s3"), sym("i64"), vec![sym("+"), sym("v3"), sym("c2")]],
                                vec![sym("m"), sym("i64"), vec![sym("-"), 0, vec![sym("shr"), sym("s3"), 63]]],
                                vec![
                                    sym("x0"),
                                    sym("i64"),
                                    vec![sym("xor"), sym("v0"), vec![sym("and"), sym("m"), vec![sym("xor"), sym("v0"), sym("s0")]]]
                                ],
                                vec![
                                    sym("x1"),
                                    sym("i64"),
                                    vec![sym("xor"), sym("v1"), vec![sym("and"), sym("m"), vec![sym("xor"), sym("v1"), sym("s1")]]]
                                ],
                                vec![
                                    sym("x2"),
                                    sym("i64"),
                                    vec![sym("xor"), sym("v2"), vec![sym("and"), sym("m"), vec![sym("xor"), sym("v2"), sym("s2")]]]
                                ],
                                vec![
                                    sym("x3"),
                                    sym("i64"),
                                    vec![
                                        sym("and"),
                                        vec![sym("xor"), sym("v3"), vec![sym("and"), sym("m"), vec![sym("xor"), sym("v3"), sym("s3")]]],
                                        9223372036854775807
                                    ]
                                ],
                                vec![sym("k"), sym("i64"), 2251799813685247]
                            ],
                            vec![sym("store"), sym("i64"), sym("d"), 0, vec![sym("and"), sym("x0"), sym("k")]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                8,
                                vec![
                                    sym("and"),
                                    vec![sym("or"), vec![sym("shr"), sym("x0"), 51], vec![sym("shl"), sym("x1"), 13]],
                                    sym("k")
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                16,
                                vec![
                                    sym("and"),
                                    vec![sym("or"), vec![sym("shr"), sym("x1"), 38], vec![sym("shl"), sym("x2"), 26]],
                                    sym("k")
                                ]
                            ],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("d"),
                                24,
                                vec![
                                    sym("and"),
                                    vec![sym("or"), vec![sym("shr"), sym("x2"), 25], vec![sym("shl"), sym("x3"), 39]],
                                    sym("k")
                                ]
                            ],
                            vec![sym("store"), sym("i64"), sym("d"), 32, vec![sym("shr"), sym("x3"), 12]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("v0"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), 0]],
                            vec![sym("v1"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), 8]],
                            vec![sym("v2"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), 16]],
                            vec![sym("v3"), sym("i64"), vec![sym("load"), sym("i64"), sym("w"), 24]],
                            vec![sym("k"), sym("i64"), 4503599627370495]
                        ],
                        vec![sym("store"), sym("i64"), sym("d"), 0, vec![sym("and"), sym("v0"), sym("k")]],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("d"),
                            8,
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("shr"), sym("v0"), 52], vec![sym("shl"), sym("v1"), 12]],
                                sym("k")
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("d"),
                            16,
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("shr"), sym("v1"), 40], vec![sym("shl"), sym("v2"), 24]],
                                sym("k")
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("d"),
                            24,
                            vec![
                                sym("and"),
                                vec![sym("or"), vec![sym("shr"), sym("v2"), 28], vec![sym("shl"), sym("v3"), 36]],
                                sym("k")
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("d"), 32, vec![sym("shr"), sym("v3"), 16]]
                    ]
                ]
            ]
        ]
    ]
}

/// Field VM HW flag cache and non-arithmetic op dispatcher (ops 4..11).
// local
fn xa_air_rt_w1d_ecc_vm_ops() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_hw_flags",
            None,
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("p"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ecc_hw_flags"]]]
                    ],
                    vec![sym("f"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 0]]
                ],
                vec![sym("if"), vec![sym("!="), sym("f"), 0], vec![sym("ret"), sym("f")]],
                vec![
                    sym("let"),
                    vec![vec![sym("v"), sym("i64"), vec![sym("call"), "rt_ecc_hw_probe", 0]]],
                    vec![sym("store"), sym("i64"), sym("p"), 0, sym("v")],
                    vec![sym("ret"), sym("v")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_ok",
            vec![vec![sym("w"), sym("i64")], vec![sym("n"), sym("i64")], vec![sym("cl"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("op"), sym("i64"), vec![sym("and"), sym("w"), 31]],
                    vec![sym("d"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 6], 8191]],
                    vec![sym("a"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 19], 65535]],
                    vec![sym("b"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 35], 8191]],
                    vec![sym("c0"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("w"), 48], 255]],
                    vec![sym("e"), sym("i64"), vec![sym("shr"), sym("w"), 56]],
                    vec![
                        sym("cn"),
                        sym("i64"),
                        vec![
                            sym("shl"),
                            vec![sym("+"), sym("c0"), vec![sym("select"), vec![sym("=="), sym("c0"), 0], 1, 0]],
                            2
                        ]
                    ],
                    vec![
                        sym("dn"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![sym("=="), sym("op"), 4],
                            1,
                            vec![
                                sym("select"),
                                vec![sym("=="), sym("op"), 7],
                                5,
                                vec![
                                    sym("select"),
                                    vec![
                                        sym("or"),
                                        vec![sym("=="), sym("op"), 5],
                                        vec![
                                            sym("or"),
                                            vec![sym("=="), sym("op"), 8],
                                            vec![sym("or"), vec![sym("=="), sym("op"), 9], vec![sym("=="), sym("op"), 10]]
                                        ]
                                    ],
                                    sym("cn"),
                                    4
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("an"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("op"), 4],
                                vec![sym("or"), vec![sym("=="), sym("op"), 5], vec![sym("=="), sym("op"), 10]]
                            ],
                            sym("cn"),
                            vec![sym("select"), vec![sym("=="), sym("op"), 6], 5, 4]
                        ]
                    ],
                    vec![
                        sym("bn"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![sym("=="), sym("op"), 4],
                            sym("cn"),
                            vec![
                                sym("select"),
                                vec![
                                    sym("or"),
                                    vec![sym("=="), sym("op"), 5],
                                    vec![sym("or"), vec![sym("=="), sym("op"), 9], vec![sym("=="), sym("op"), 11]]
                                ],
                                1,
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("cv"),
                        sym("i64"),
                        vec![
                            sym("shl"),
                            vec![
                                sym("+"),
                                sym("a"),
                                vec![
                                    sym("*"),
                                    vec![sym("shr"), sym("cn"), 2],
                                    vec![sym("select"), vec![sym("=="), sym("op"), 9], sym("e"), 1]
                                ]
                            ],
                            5
                        ]
                    ],
                    vec![
                        sym("aok"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![sym("or"), vec![sym("=="), sym("op"), 8], vec![sym("=="), sym("op"), 9]],
                            vec![sym("select"), vec![sym("u<="), sym("cv"), sym("cl")], 1, 0],
                            vec![sym("select"), vec![sym("u<="), vec![sym("+"), sym("a"), sym("an")], sym("n")], 1, 0]
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("and"),
                        vec![
                            sym("select"),
                            vec![sym("and"), vec![sym("u<"), sym("op"), 12], vec![sym("u>="), sym("op"), 4]],
                            1,
                            0
                        ],
                        vec![
                            sym("and"),
                            vec![sym("select"), vec![sym("u<="), vec![sym("+"), sym("d"), sym("dn")], sym("n")], 1, 0],
                            vec![
                                sym("and"),
                                sym("aok"),
                                vec![sym("select"), vec![sym("u<="), vec![sym("+"), sym("b"), sym("bn")], sym("n")], 1, 0]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Portable point-doubling and mixed-addition fallbacks for `pdbl` (op 12) and `pmadd` (op 13).
// local
fn xa_air_rt_w1d_ecc_pt_sw() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_p256_dbl_sw",
            vec![vec![sym("pp"), sym("i64")], vec![sym("cnt"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 288]],
                    vec![sym("t0"), sym("i64"), vec![sym("ptr->i64"), sym("st")]],
                    vec![sym("t1"), sym("i64"), vec![sym("+"), sym("t0"), 32]],
                    vec![sym("t2"), sym("i64"), vec![sym("+"), sym("t0"), 64]],
                    vec![sym("t3"), sym("i64"), vec![sym("+"), sym("t0"), 96]],
                    vec![sym("t4"), sym("i64"), vec![sym("+"), sym("t0"), 128]],
                    vec![sym("t5"), sym("i64"), vec![sym("+"), sym("t0"), 160]],
                    vec![sym("t6"), sym("i64"), vec![sym("+"), sym("t0"), 192]],
                    vec![sym("tp"), sym("i64"), vec![sym("+"), sym("t0"), 224]],
                    vec![sym("px"), sym("i64"), sym("pp")],
                    vec![sym("py"), sym("i64"), vec![sym("+"), sym("pp"), 32]],
                    vec![sym("pz"), sym("i64"), vec![sym("+"), sym("pp"), 64]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("t0"), sym("pz"), 1, 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("t1"), sym("py"), 1, 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t2"), sym("px"), sym("t1"), 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_sub", sym("t3"), sym("px"), sym("t0"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("px"), sym("t0"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t3"), sym("t3"), sym("t4"), 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("t3"), sym("t3"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("t3"), sym("t4"), sym("t3"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("t2"), sym("t2"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("t4"), sym("t4"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("t5"), sym("t4"), sym("t4"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("t6"), sym("t3"), 1, 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_sub", sym("px"), sym("t6"), sym("t5"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t5"), sym("py"), sym("pz"), 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("pz"), sym("t5"), sym("t5"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_sub", sym("t5"), sym("t4"), sym("px"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t5"), sym("t3"), sym("t5"), 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("t6"), sym("t1"), 1, 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t6"), sym("t6"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t6"), sym("t6"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t6"), sym("t6"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_sub", sym("py"), sym("t5"), sym("t6"), 1],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![sym("memset"), sym("st"), 0, 288]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p256_madd_sw",
            vec![
                vec![sym("pp"), sym("i64")],
                vec![sym("qp"), sym("i64")],
                vec![sym("neg"), sym("i64")],
                vec![sym("out_r"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 352]],
                    vec![sym("t0"), sym("i64"), vec![sym("ptr->i64"), sym("st")]],
                    vec![sym("t1"), sym("i64"), vec![sym("+"), sym("t0"), 32]],
                    vec![sym("t2"), sym("i64"), vec![sym("+"), sym("t0"), 64]],
                    vec![sym("t3"), sym("i64"), vec![sym("+"), sym("t0"), 96]],
                    vec![sym("t4"), sym("i64"), vec![sym("+"), sym("t0"), 128]],
                    vec![sym("t5"), sym("i64"), vec![sym("+"), sym("t0"), 160]],
                    vec![sym("t6"), sym("i64"), vec![sym("+"), sym("t0"), 192]],
                    vec![sym("qye"), sym("i64"), vec![sym("+"), sym("t0"), 224]],
                    vec![sym("z0"), sym("i64"), vec![sym("+"), sym("t0"), 256]],
                    vec![sym("tp"), sym("i64"), vec![sym("+"), sym("t0"), 288]],
                    vec![sym("px"), sym("i64"), sym("pp")],
                    vec![sym("py"), sym("i64"), vec![sym("+"), sym("pp"), 32]],
                    vec![sym("pz"), sym("i64"), vec![sym("+"), sym("pp"), 64]],
                    vec![sym("qx"), sym("i64"), sym("qp")],
                    vec![sym("qy"), sym("i64"), vec![sym("+"), sym("qp"), 32]],
                    vec![sym("m"), sym("i64"), vec![sym("-"), 0, vec![sym("and"), sym("neg"), 1]]]
                ],
                vec![sym("memset"), vec![sym("i64->ptr"), sym("z0")], 0, 32],
                vec![sym("call-void"), "rt_w1d_ecc_sub", sym("t0"), sym("z0"), sym("qy"), 1],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("qye")], vec![sym("i64->ptr"), sym("qy")], 32],
                vec![sym("call-void"), "rt_w1d_ecc_cmov", sym("qye"), sym("t0"), 4, sym("m")],
                vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("t0"), sym("pz"), 1, 1, sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t1"), sym("qx"), sym("t0"), 1, sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t2"), sym("pz"), sym("t0"), 1, sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t2"), sym("qye"), sym("t2"), 1, sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_sub", sym("t0"), sym("t1"), sym("px"), 1],
                vec![sym("call-void"), "rt_w1d_ecc_sub", sym("t1"), sym("t2"), sym("py"), 1],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("rnz"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("or"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("t1")], 0],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("t1")], 8]
                                ],
                                vec![
                                    sym("or"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("t1")], 16],
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("t1")], 24]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("t2"), sym("t0"), 1, 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t3"), sym("t0"), sym("t2"), 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t4"), sym("px"), sym("t2"), 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("t5"), sym("t1"), 1, 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_sub", sym("t5"), sym("t5"), sym("t3"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t4"), sym("t4"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_sub", sym("px"), sym("t5"), sym("t6"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_sub", sym("t5"), sym("t4"), sym("px"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t5"), sym("t1"), sym("t5"), 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("t6"), sym("py"), sym("t3"), 1, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_sub", sym("py"), sym("t5"), sym("t6"), 1],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("pz"), sym("pz"), sym("t0"), 1, sym("tp")],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("znz"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("or"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pz")], 0],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pz")], 8]
                                    ],
                                    vec![
                                        sym("or"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pz")], 16],
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("pz")], 24]
                                    ]
                                ]
                            ],
                            vec![
                                sym("zz"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("shr"), vec![sym("or"), sym("znz"), vec![sym("-"), 0, sym("znz")]], 63],
                                    1
                                ]
                            ],
                            vec![
                                sym("rz"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("shr"), vec![sym("or"), sym("rnz"), vec![sym("-"), 0, sym("rnz")]], 63],
                                    1
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("out_r")],
                            0,
                            vec![sym("or"), sym("zz"), vec![sym("shl"), sym("rz"), 1]]
                        ]
                    ]
                ],
                vec![sym("memset"), sym("st"), 0, 352]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_ed_dbl_sw",
            vec![vec![sym("pp"), sym("i64")], vec![sym("cnt"), sym("i64")], vec![sym("want_t"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 288]],
                    vec![sym("ta"), sym("i64"), vec![sym("ptr->i64"), sym("st")]],
                    vec![sym("tb"), sym("i64"), vec![sym("+"), sym("ta"), 32]],
                    vec![sym("tc"), sym("i64"), vec![sym("+"), sym("ta"), 64]],
                    vec![sym("te"), sym("i64"), vec![sym("+"), sym("ta"), 96]],
                    vec![sym("tf"), sym("i64"), vec![sym("+"), sym("ta"), 128]],
                    vec![sym("tg"), sym("i64"), vec![sym("+"), sym("ta"), 160]],
                    vec![sym("th"), sym("i64"), vec![sym("+"), sym("ta"), 192]],
                    vec![sym("tp"), sym("i64"), vec![sym("+"), sym("ta"), 224]],
                    vec![sym("px"), sym("i64"), sym("pp")],
                    vec![sym("py"), sym("i64"), vec![sym("+"), sym("pp"), 32]],
                    vec![sym("pz"), sym("i64"), vec![sym("+"), sym("pp"), 64]],
                    vec![sym("pt"), sym("i64"), vec![sym("+"), sym("pp"), 96]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("cnt")],
                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("ta"), sym("px"), 1, 0, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("tb"), sym("py"), 1, 0, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("tc"), sym("pz"), 1, 0, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("tc"), sym("tc"), sym("tc"), 0],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("th"), sym("ta"), sym("tb"), 0],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("te"), sym("px"), sym("py"), 0],
                    vec![sym("call-void"), "rt_w1d_ecc_sqr", sym("te"), sym("te"), 1, 0, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_sub", sym("te"), sym("th"), sym("te"), 0],
                    vec![sym("call-void"), "rt_w1d_ecc_sub", sym("tg"), sym("ta"), sym("tb"), 0],
                    vec![sym("call-void"), "rt_w1d_ecc_add", sym("tf"), sym("tc"), sym("tg"), 0],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("px"), sym("te"), sym("tf"), 0, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("py"), sym("tg"), sym("th"), 0, sym("tp")],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("pz"), sym("tf"), sym("tg"), 0, sym("tp")],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("want_t"), 0],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("pt"), sym("te"), sym("th"), 0, sym("tp")]
                ],
                vec![sym("memset"), sym("st"), 0, 288]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_ed_add_sw",
            vec![
                vec![sym("pp"), sym("i64")],
                vec![sym("qp"), sym("i64")],
                vec![sym("neg"), sym("i64")],
                vec![sym("flags"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 384]],
                    vec![sym("ta"), sym("i64"), vec![sym("ptr->i64"), sym("st")]],
                    vec![sym("tb"), sym("i64"), vec![sym("+"), sym("ta"), 32]],
                    vec![sym("tc"), sym("i64"), vec![sym("+"), sym("ta"), 64]],
                    vec![sym("td"), sym("i64"), vec![sym("+"), sym("ta"), 96]],
                    vec![sym("te"), sym("i64"), vec![sym("+"), sym("ta"), 128]],
                    vec![sym("tf"), sym("i64"), vec![sym("+"), sym("ta"), 160]],
                    vec![sym("tg"), sym("i64"), vec![sym("+"), sym("ta"), 192]],
                    vec![sym("th"), sym("i64"), vec![sym("+"), sym("ta"), 224]],
                    vec![sym("q0"), sym("i64"), vec![sym("+"), sym("ta"), 256]],
                    vec![sym("q1"), sym("i64"), vec![sym("+"), sym("ta"), 288]],
                    vec![sym("tp"), sym("i64"), vec![sym("+"), sym("ta"), 320]],
                    vec![sym("px"), sym("i64"), sym("pp")],
                    vec![sym("py"), sym("i64"), vec![sym("+"), sym("pp"), 32]],
                    vec![sym("pz"), sym("i64"), vec![sym("+"), sym("pp"), 64]],
                    vec![sym("pt"), sym("i64"), vec![sym("+"), sym("pp"), 96]],
                    vec![sym("m"), sym("i64"), vec![sym("-"), 0, vec![sym("and"), sym("neg"), 1]]]
                ],
                vec![sym("memcpy"), vec![sym("i64->ptr"), sym("q0")], vec![sym("i64->ptr"), sym("qp")], 32],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), sym("q1")],
                    vec![sym("i64->ptr"), vec![sym("+"), sym("qp"), 32]],
                    32
                ],
                vec![sym("call-void"), "rt_w1d_ecc_cswap", sym("q0"), sym("q1"), 4, sym("m")],
                vec![sym("call-void"), "rt_w1d_ecc_sub", sym("ta"), sym("py"), sym("px"), 0],
                vec![sym("call-void"), "rt_w1d_ecc_add", sym("tb"), sym("py"), sym("px"), 0],
                vec![sym("call-void"), "rt_w1d_ecc_mul", sym("ta"), sym("ta"), sym("q1"), 0, sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_mul", sym("tb"), sym("tb"), sym("q0"), 0, sym("tp")],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("flags"), 2], 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_w1d_ecc_mul",
                            sym("tc"),
                            sym("pt"),
                            vec![sym("+"), sym("qp"), 96],
                            0,
                            sym("tp")
                        ],
                        vec![
                            sym("call-void"),
                            "rt_w1d_ecc_mul",
                            sym("td"),
                            sym("pz"),
                            vec![sym("+"), sym("qp"), 64],
                            0,
                            sym("tp")
                        ]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("call-void"),
                            "rt_w1d_ecc_mul",
                            sym("tc"),
                            sym("pt"),
                            vec![sym("+"), sym("qp"), 64],
                            0,
                            sym("tp")
                        ],
                        vec![sym("call-void"), "rt_w1d_ecc_add", sym("td"), sym("pz"), sym("pz"), 0]
                    ]
                ],
                vec![sym("call-void"), "rt_w1d_ecc_sub", sym("te"), sym("tb"), sym("ta"), 0],
                vec![sym("call-void"), "rt_w1d_ecc_add", sym("th"), sym("tb"), sym("ta"), 0],
                vec![sym("call-void"), "rt_w1d_ecc_sub", sym("tf"), sym("td"), sym("tc"), 0],
                vec![sym("call-void"), "rt_w1d_ecc_add", sym("tg"), sym("td"), sym("tc"), 0],
                vec![sym("call-void"), "rt_w1d_ecc_cswap", sym("tf"), sym("tg"), 4, sym("m")],
                vec![sym("call-void"), "rt_w1d_ecc_mul", sym("px"), sym("te"), sym("tf"), 0, sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_mul", sym("py"), sym("tg"), sym("th"), 0, sym("tp")],
                vec![sym("call-void"), "rt_w1d_ecc_mul", sym("pz"), sym("tf"), sym("tg"), 0, sym("tp")],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("flags"), 1], 0],
                    vec![sym("call-void"), "rt_w1d_ecc_mul", sym("pt"), sym("te"), sym("th"), 0, sym("tp")]
                ],
                vec![sym("memset"), sym("st"), 0, 384]
            ]
        ]
    ]
}

/// Constant-time safegcd scalar inversion mod P-256 group order N (op 14).
// local
fn xa_air_rt_w1d_ecc_inv() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_inv_n",
            vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("st"), sym("ptr"), vec![sym("alloca"), 400]],
                    vec![sym("fp"), sym("ptr"), sym("st")],
                    vec![sym("gp"), sym("ptr"), vec![sym("ptr+"), sym("st"), 80]],
                    vec![sym("dv"), sym("ptr"), vec![sym("ptr+"), sym("st"), 160]],
                    vec![sym("ev"), sym("ptr"), vec![sym("ptr+"), sym("st"), 240]],
                    vec![sym("mp"), sym("ptr"), vec![sym("ptr+"), sym("st"), 320]],
                    vec![sym("src"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("mask"), sym("i64"), 67108863],
                    vec![sym("delta"), sym("i64"), 1],
                    vec![sym("k"), sym("i64"), 0]
                ],
                vec![sym("memset"), sym("st"), 0, 400],
                vec![sym("store"), sym("i64"), sym("mp"), 0, 6497617],
                vec![sym("store"), sym("i64"), sym("mp"), 8, 41070783],
                vec![sym("store"), sym("i64"), sym("mp"), 16, 32001851],
                vec![sym("store"), sym("i64"), sym("mp"), 24, 45522014],
                vec![sym("store"), sym("i64"), sym("mp"), 32, 62711546],
                vec![sym("store"), sym("i64"), sym("mp"), 40, sym("mask")],
                vec![sym("store"), sym("i64"), sym("mp"), 48, sym("mask")],
                vec![sym("store"), sym("i64"), sym("mp"), 56, 1023],
                vec![sym("store"), sym("i64"), sym("mp"), 64, 67043328],
                vec![sym("store"), sym("i64"), sym("mp"), 72, 4194303],
                vec![sym("memcpy"), sym("fp"), sym("mp"), 80],
                vec![sym("store"), sym("i64"), sym("ev"), 0, 1],
                vec![
                    sym("let"),
                    vec![vec![sym("j"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), 5],
                        vec![
                            sym("let"),
                            vec![
                                vec![sym("w"), sym("i64"), vec![sym("load"), sym("i64"), sym("src"), vec![sym("shl"), sym("j"), 3]]],
                                vec![sym("o"), sym("i64"), vec![sym("shl"), sym("j"), 4]]
                            ],
                            vec![sym("store"), sym("i64"), sym("gp"), sym("o"), vec![sym("and"), sym("w"), sym("mask")]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("gp"),
                                vec![sym("+"), sym("o"), 8],
                                vec![sym("and"), vec![sym("shr"), sym("w"), 26], sym("mask")]
                            ]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("k"), 23],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("f0"), sym("i64"), vec![sym("load"), sym("i64"), sym("fp"), 0]],
                            vec![sym("g0"), sym("i64"), vec![sym("load"), sym("i64"), sym("gp"), 0]],
                            vec![sym("u"), sym("i64"), 1],
                            vec![sym("v"), sym("i64"), 0],
                            vec![sym("q"), sym("i64"), 0],
                            vec![sym("r"), sym("i64"), 1],
                            vec![sym("i"), sym("i64"), 0]
                        ],
                        vec![
                            sym("while"),
                            vec![sym("<"), sym("i"), 26],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("x"),
                                        sym("i64"),
                                        vec![
                                            sym("and"),
                                            vec![sym("sar"), vec![sym("-"), 0, sym("delta")], 63],
                                            vec![sym("-"), 0, vec![sym("and"), sym("g0"), 1]]
                                        ]
                                    ],
                                    vec![
                                        sym("nf"),
                                        sym("i64"),
                                        vec![sym("xor"), sym("f0"), vec![sym("and"), sym("x"), vec![sym("xor"), sym("f0"), sym("g0")]]]
                                    ],
                                    vec![
                                        sym("ng"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            sym("g0"),
                                            vec![sym("and"), sym("x"), vec![sym("xor"), sym("g0"), vec![sym("-"), 0, sym("f0")]]]
                                        ]
                                    ],
                                    vec![
                                        sym("nu"),
                                        sym("i64"),
                                        vec![sym("xor"), sym("u"), vec![sym("and"), sym("x"), vec![sym("xor"), sym("u"), sym("q")]]]
                                    ],
                                    vec![
                                        sym("nv"),
                                        sym("i64"),
                                        vec![sym("xor"), sym("v"), vec![sym("and"), sym("x"), vec![sym("xor"), sym("v"), sym("r")]]]
                                    ],
                                    vec![
                                        sym("nq"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            sym("q"),
                                            vec![sym("and"), sym("x"), vec![sym("xor"), sym("q"), vec![sym("-"), 0, sym("u")]]]
                                        ]
                                    ],
                                    vec![
                                        sym("nr"),
                                        sym("i64"),
                                        vec![
                                            sym("xor"),
                                            sym("r"),
                                            vec![sym("and"), sym("x"), vec![sym("xor"), sym("r"), vec![sym("-"), 0, sym("v")]]]
                                        ]
                                    ],
                                    vec![sym("c"), sym("i64"), vec![sym("-"), 0, vec![sym("and"), sym("ng"), 1]]]
                                ],
                                vec![
                                    sym("set!"),
                                    sym("delta"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("xor"),
                                            sym("delta"),
                                            vec![sym("and"), sym("x"), vec![sym("xor"), sym("delta"), vec![sym("-"), 0, sym("delta")]]]
                                        ],
                                        2
                                    ]
                                ],
                                vec![sym("set!"), sym("f0"), sym("nf")],
                                vec![
                                    sym("set!"),
                                    sym("g0"),
                                    vec![sym("sar"), vec![sym("+"), sym("ng"), vec![sym("and"), sym("nf"), sym("c")]], 1]
                                ],
                                vec![sym("set!"), sym("u"), vec![sym("shl"), sym("nu"), 1]],
                                vec![sym("set!"), sym("v"), vec![sym("shl"), sym("nv"), 1]],
                                vec![sym("set!"), sym("q"), vec![sym("+"), sym("nq"), vec![sym("and"), sym("nu"), sym("c")]]],
                                vec![sym("set!"), sym("r"), vec![sym("+"), sym("nr"), vec![sym("and"), sym("nv"), sym("c")]]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("cf"),
                                    sym("i64"),
                                    vec![
                                        sym("sar"),
                                        vec![
                                            sym("+"),
                                            vec![sym("*"), sym("u"), vec![sym("load"), sym("i64"), sym("fp"), 0]],
                                            vec![sym("*"), sym("v"), vec![sym("load"), sym("i64"), sym("gp"), 0]]
                                        ],
                                        26
                                    ]
                                ],
                                vec![
                                    sym("cg"),
                                    sym("i64"),
                                    vec![
                                        sym("sar"),
                                        vec![
                                            sym("+"),
                                            vec![sym("*"), sym("q"), vec![sym("load"), sym("i64"), sym("fp"), 0]],
                                            vec![sym("*"), sym("r"), vec![sym("load"), sym("i64"), sym("gp"), 0]]
                                        ],
                                        26
                                    ]
                                ],
                                vec![sym("j"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), 9],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("o"), sym("i64"), vec![sym("shl"), sym("j"), 3]],
                                        vec![sym("o1"), sym("i64"), vec![sym("+"), sym("o"), 8]],
                                        vec![sym("fj"), sym("i64"), vec![sym("load"), sym("i64"), sym("fp"), sym("o1")]],
                                        vec![sym("gj"), sym("i64"), vec![sym("load"), sym("i64"), sym("gp"), sym("o1")]],
                                        vec![
                                            sym("af"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                vec![sym("+"), vec![sym("*"), sym("u"), sym("fj")], vec![sym("*"), sym("v"), sym("gj")]],
                                                sym("cf")
                                            ]
                                        ],
                                        vec![
                                            sym("ag"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                vec![sym("+"), vec![sym("*"), sym("q"), sym("fj")], vec![sym("*"), sym("r"), sym("gj")]],
                                                sym("cg")
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("fp"), sym("o"), vec![sym("and"), sym("af"), sym("mask")]],
                                    vec![sym("store"), sym("i64"), sym("gp"), sym("o"), vec![sym("and"), sym("ag"), sym("mask")]],
                                    vec![sym("set!"), sym("cf"), vec![sym("sar"), sym("af"), 26]],
                                    vec![sym("set!"), sym("cg"), vec![sym("sar"), sym("ag"), 26]]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ],
                            vec![sym("store"), sym("i64"), sym("fp"), 72, sym("cf")],
                            vec![sym("store"), sym("i64"), sym("gp"), 72, sym("cg")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("sd"), sym("i64"), vec![sym("sar"), vec![sym("load"), sym("i64"), sym("dv"), 72], 63]],
                                vec![sym("se"), sym("i64"), vec![sym("sar"), vec![sym("load"), sym("i64"), sym("ev"), 72], 63]],
                                vec![sym("d0"), sym("i64"), vec![sym("load"), sym("i64"), sym("dv"), 0]],
                                vec![sym("e0"), sym("i64"), vec![sym("load"), sym("i64"), sym("ev"), 0]],
                                vec![
                                    sym("md0"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("and"), sym("u"), sym("sd")], vec![sym("and"), sym("v"), sym("se")]]
                                ],
                                vec![
                                    sym("me0"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("and"), sym("q"), sym("sd")], vec![sym("and"), sym("r"), sym("se")]]
                                ],
                                vec![
                                    sym("ud0"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("*"), sym("u"), sym("d0")], vec![sym("*"), sym("v"), sym("e0")]]
                                ],
                                vec![
                                    sym("qd0"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("*"), sym("q"), sym("d0")], vec![sym("*"), sym("r"), sym("e0")]]
                                ],
                                vec![
                                    sym("md"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        sym("md0"),
                                        vec![
                                            sym("and"),
                                            vec![sym("+"), vec![sym("*"), 33506225, vec![sym("and"), sym("ud0"), sym("mask")]], sym("md0")],
                                            sym("mask")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("me"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        sym("me0"),
                                        vec![
                                            sym("and"),
                                            vec![sym("+"), vec![sym("*"), 33506225, vec![sym("and"), sym("qd0"), sym("mask")]], sym("me0")],
                                            sym("mask")
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("cd"),
                                    sym("i64"),
                                    vec![sym("sar"), vec![sym("+"), sym("ud0"), vec![sym("*"), sym("md"), 6497617]], 26]
                                ],
                                vec![
                                    sym("ce"),
                                    sym("i64"),
                                    vec![sym("sar"), vec![sym("+"), sym("qd0"), vec![sym("*"), sym("me"), 6497617]], 26]
                                ],
                                vec![sym("j"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), 9],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("o"), sym("i64"), vec![sym("shl"), sym("j"), 3]],
                                        vec![sym("o1"), sym("i64"), vec![sym("+"), sym("o"), 8]],
                                        vec![sym("dj"), sym("i64"), vec![sym("load"), sym("i64"), sym("dv"), sym("o1")]],
                                        vec![sym("ej"), sym("i64"), vec![sym("load"), sym("i64"), sym("ev"), sym("o1")]],
                                        vec![sym("mj"), sym("i64"), vec![sym("load"), sym("i64"), sym("mp"), sym("o1")]],
                                        vec![
                                            sym("ad"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                vec![sym("+"), vec![sym("*"), sym("u"), sym("dj")], vec![sym("*"), sym("v"), sym("ej")]],
                                                vec![sym("+"), vec![sym("*"), sym("md"), sym("mj")], sym("cd")]
                                            ]
                                        ],
                                        vec![
                                            sym("ae"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                vec![sym("+"), vec![sym("*"), sym("q"), sym("dj")], vec![sym("*"), sym("r"), sym("ej")]],
                                                vec![sym("+"), vec![sym("*"), sym("me"), sym("mj")], sym("ce")]
                                            ]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("dv"), sym("o"), vec![sym("and"), sym("ad"), sym("mask")]],
                                    vec![sym("store"), sym("i64"), sym("ev"), sym("o"), vec![sym("and"), sym("ae"), sym("mask")]],
                                    vec![sym("set!"), sym("cd"), vec![sym("sar"), sym("ad"), 26]],
                                    vec![sym("set!"), sym("ce"), vec![sym("sar"), sym("ae"), 26]]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ],
                            vec![sym("store"), sym("i64"), sym("dv"), 72, sym("cd")],
                            vec![sym("store"), sym("i64"), sym("ev"), 72, sym("ce")]
                        ]
                    ],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sf"), sym("i64"), vec![sym("sar"), vec![sym("load"), sym("i64"), sym("fp"), 72], 63]],
                        vec![sym("pass"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("pass"), 3],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("m"),
                                    sym("i64"),
                                    vec![
                                        sym("select"),
                                        vec![sym("=="), sym("pass"), 1],
                                        sym("sf"),
                                        vec![sym("sar"), vec![sym("load"), sym("i64"), sym("dv"), 72], 63]
                                    ]
                                ],
                                vec![sym("c"), sym("i64"), 0],
                                vec![sym("j"), sym("i64"), 0]
                            ],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), 10],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("o"), sym("i64"), vec![sym("shl"), sym("j"), 3]],
                                        vec![sym("dj"), sym("i64"), vec![sym("load"), sym("i64"), sym("dv"), sym("o")]],
                                        vec![
                                            sym("tv"),
                                            sym("i64"),
                                            vec![
                                                sym("+"),
                                                sym("c"),
                                                vec![
                                                    sym("select"),
                                                    vec![sym("=="), sym("pass"), 1],
                                                    vec![sym("-"), vec![sym("xor"), sym("dj"), sym("m")], sym("m")],
                                                    vec![
                                                        sym("+"),
                                                        sym("dj"),
                                                        vec![sym("and"), vec![sym("load"), sym("i64"), sym("mp"), sym("o")], sym("m")]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("dv"),
                                        sym("o"),
                                        vec![
                                            sym("select"),
                                            vec![sym("=="), sym("j"), 9],
                                            sym("tv"),
                                            vec![sym("and"), sym("tv"), sym("mask")]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("c"), vec![sym("sar"), sym("tv"), 26]]
                                ],
                                vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                            ]
                        ],
                        vec![sym("set!"), sym("pass"), vec![sym("+"), sym("pass"), 1]]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![vec![sym("j"), sym("i64"), 0]],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), 5],
                        vec![
                            sym("let"),
                            vec![vec![sym("o"), sym("i64"), vec![sym("shl"), sym("j"), 4]]],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("dst"),
                                vec![sym("shl"), sym("j"), 3],
                                vec![
                                    sym("or"),
                                    vec![sym("load"), sym("i64"), sym("dv"), sym("o")],
                                    vec![sym("shl"), vec![sym("load"), sym("i64"), sym("dv"), vec![sym("+"), sym("o"), 8]], 26]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                    ]
                ],
                vec![sym("memset"), sym("st"), 0, 400]
            ]
        ]
    ]
}

/// Public-data binary extended GCD mod P-256 order N (op 14, f = 0; verify only).
// local
fn xa_air_rt_w1d_ecc_inv_pub() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_halve_n",
            vec![vec![sym("p"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("x0"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 0]],
                    vec![sym("x1"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 8]],
                    vec![sym("x2"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 16]],
                    vec![sym("x3"), sym("i64"), vec![sym("load"), sym("i64"), sym("p"), 24]],
                    vec![sym("odd"), sym("i64"), vec![sym("and"), sym("x0"), 1]],
                    vec![
                        sym("r0"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("x0"), 1], vec![sym("shl"), sym("x1"), 63]]
                    ],
                    vec![
                        sym("r1"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("x1"), 1], vec![sym("shl"), sym("x2"), 63]]
                    ],
                    vec![
                        sym("r2"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("x2"), 1], vec![sym("shl"), sym("x3"), 63]]
                    ],
                    vec![sym("r3"), sym("i64"), vec![sym("shr"), sym("x3"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("odd"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("t0"),
                                sym("i64"),
                                vec![sym("+"), sym("r0"), vec![sym("or"), vec![sym("shl"), 2044519777, 32], 2117178025]]
                            ],
                            vec![sym("c0"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("t0"), sym("r0")], 1, 0]],
                            vec![
                                sym("t1a"),
                                sym("i64"),
                                vec![sym("+"), sym("r1"), vec![sym("or"), vec![sym("shl"), 3732110678, 32], 3549155138]]
                            ],
                            vec![sym("t1"), sym("i64"), vec![sym("+"), sym("t1a"), sym("c0")]],
                            vec![
                                sym("c1"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("select"), vec![sym("u<"), sym("t1a"), sym("r1")], 1, 0],
                                    vec![sym("select"), vec![sym("u<"), sym("t1"), sym("c0")], 1, 0]
                                ]
                            ],
                            vec![sym("t2a"), sym("i64"), vec![sym("+"), sym("r2"), vec![sym("shr"), -1, 1]]],
                            vec![sym("t2"), sym("i64"), vec![sym("+"), sym("t2a"), sym("c1")]],
                            vec![
                                sym("c2"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("select"), vec![sym("u<"), sym("t2a"), sym("r2")], 1, 0],
                                    vec![sym("select"), vec![sym("u<"), sym("t2"), sym("c1")], 1, 0]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("r0"), sym("t0")],
                        vec![sym("set!"), sym("r1"), sym("t1")],
                        vec![sym("set!"), sym("r2"), sym("t2")],
                        vec![
                            sym("set!"),
                            sym("r3"),
                            vec![
                                sym("+"),
                                vec![sym("+"), sym("r3"), vec![sym("or"), vec![sym("shl"), 2147483647, 32], 2147483648]],
                                sym("c2")
                            ]
                        ]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("p"), 0, sym("r0")],
                vec![sym("store"), sym("i64"), sym("p"), 8, sym("r1")],
                vec![sym("store"), sym("i64"), sym("p"), 16, sym("r2")],
                vec![sym("store"), sym("i64"), sym("p"), 24, sym("r3")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_sub_n",
            vec![vec![sym("a"), sym("ptr")], vec![sym("b"), sym("ptr")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("a0"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), 0]],
                    vec![sym("a1"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), 8]],
                    vec![sym("a2"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), 16]],
                    vec![sym("a3"), sym("i64"), vec![sym("load"), sym("i64"), sym("a"), 24]],
                    vec![sym("b0"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), 0]],
                    vec![sym("b1"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), 8]],
                    vec![sym("b2"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), 16]],
                    vec![sym("b3"), sym("i64"), vec![sym("load"), sym("i64"), sym("b"), 24]],
                    vec![sym("e0"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("a0"), sym("b0")], 1, 0]],
                    vec![sym("r0"), sym("i64"), vec![sym("-"), sym("a0"), sym("b0")]],
                    vec![sym("r1a"), sym("i64"), vec![sym("-"), sym("a1"), sym("b1")]],
                    vec![
                        sym("e1"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            vec![sym("select"), vec![sym("u<"), sym("a1"), sym("b1")], 1, 0],
                            vec![sym("select"), vec![sym("u<"), sym("r1a"), sym("e0")], 1, 0]
                        ]
                    ],
                    vec![sym("r1"), sym("i64"), vec![sym("-"), sym("r1a"), sym("e0")]],
                    vec![sym("r2a"), sym("i64"), vec![sym("-"), sym("a2"), sym("b2")]],
                    vec![
                        sym("e2"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            vec![sym("select"), vec![sym("u<"), sym("a2"), sym("b2")], 1, 0],
                            vec![sym("select"), vec![sym("u<"), sym("r2a"), sym("e1")], 1, 0]
                        ]
                    ],
                    vec![sym("r2"), sym("i64"), vec![sym("-"), sym("r2a"), sym("e1")]],
                    vec![sym("r3a"), sym("i64"), vec![sym("-"), sym("a3"), sym("b3")]],
                    vec![
                        sym("e3"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            vec![sym("select"), vec![sym("u<"), sym("a3"), sym("b3")], 1, 0],
                            vec![sym("select"), vec![sym("u<"), sym("r3a"), sym("e2")], 1, 0]
                        ]
                    ],
                    vec![sym("r3"), sym("i64"), vec![sym("-"), sym("r3a"), sym("e2")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("e3"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("t0"),
                                sym("i64"),
                                vec![sym("+"), sym("r0"), vec![sym("or"), vec![sym("shl"), 4089039554, 32], 4234356049]]
                            ],
                            vec![sym("c0"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("t0"), sym("r0")], 1, 0]],
                            vec![
                                sym("t1a"),
                                sym("i64"),
                                vec![sym("+"), sym("r1"), vec![sym("or"), vec![sym("shl"), 3169254061, 32], 2803342980]]
                            ],
                            vec![sym("t1"), sym("i64"), vec![sym("+"), sym("t1a"), sym("c0")]],
                            vec![
                                sym("c1"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("select"), vec![sym("u<"), sym("t1a"), sym("r1")], 1, 0],
                                    vec![sym("select"), vec![sym("u<"), sym("t1"), sym("c0")], 1, 0]
                                ]
                            ],
                            vec![sym("t2a"), sym("i64"), vec![sym("+"), sym("r2"), -1]],
                            vec![sym("t2"), sym("i64"), vec![sym("+"), sym("t2a"), sym("c1")]],
                            vec![
                                sym("c2"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("select"), vec![sym("u<"), sym("t2a"), sym("r2")], 1, 0],
                                    vec![sym("select"), vec![sym("u<"), sym("t2"), sym("c1")], 1, 0]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("r0"), sym("t0")],
                        vec![sym("set!"), sym("r1"), sym("t1")],
                        vec![sym("set!"), sym("r2"), sym("t2")],
                        vec![sym("set!"), sym("r3"), vec![sym("+"), vec![sym("+"), sym("r3"), -4294967296], sym("c2")]]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("a"), 0, sym("r0")],
                vec![sym("store"), sym("i64"), sym("a"), 8, sym("r1")],
                vec![sym("store"), sym("i64"), sym("a"), 16, sym("r2")],
                vec![sym("store"), sym("i64"), sym("a"), 24, sym("r3")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_inv_n_pub",
            vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("xy"), sym("ptr"), vec![sym("alloca"), 64]],
                    vec![sym("xp"), sym("ptr"), sym("xy")],
                    vec![sym("yp"), sym("ptr"), vec![sym("ptr+"), sym("xy"), 32]],
                    vec![sym("s"), sym("ptr"), vec![sym("i64->ptr"), sym("ap")]],
                    vec![sym("dst"), sym("ptr"), vec![sym("i64->ptr"), sym("dp")]],
                    vec![sym("a0"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), 0]],
                    vec![sym("a1"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), 8]],
                    vec![sym("a2"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), 16]],
                    vec![sym("a3"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), 24]],
                    vec![sym("a4"), sym("i64"), vec![sym("load"), sym("i64"), sym("s"), 32]],
                    vec![sym("u0"), sym("i64"), vec![sym("or"), sym("a0"), vec![sym("shl"), sym("a1"), 52]]],
                    vec![
                        sym("u1"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("a1"), 12], vec![sym("shl"), sym("a2"), 40]]
                    ],
                    vec![
                        sym("u2"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("a2"), 24], vec![sym("shl"), sym("a3"), 28]]
                    ],
                    vec![
                        sym("u3"),
                        sym("i64"),
                        vec![sym("or"), vec![sym("shr"), sym("a3"), 36], vec![sym("shl"), sym("a4"), 16]]
                    ],
                    vec![sym("v0"), sym("i64"), vec![sym("or"), vec![sym("shl"), 4089039554, 32], 4234356049]],
                    vec![sym("v1"), sym("i64"), vec![sym("or"), vec![sym("shl"), 3169254061, 32], 2803342980]],
                    vec![sym("v2"), sym("i64"), -1],
                    vec![sym("v3"), sym("i64"), -4294967296]
                ],
                vec![sym("memset"), sym("xy"), 0, 64],
                vec![sym("store"), sym("i64"), sym("xp"), 0, 1],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![sym("or"), sym("u0"), vec![sym("or"), sym("u1"), vec![sym("or"), sym("u2"), sym("u3")]]],
                        0
                    ],
                    vec![
                        sym("while"),
                        vec![
                            sym("and"),
                            vec![
                                sym("and"),
                                vec![
                                    sym("!="),
                                    vec![sym("or"), sym("u0"), vec![sym("or"), sym("u1"), vec![sym("or"), sym("u2"), sym("u3")]]],
                                    0
                                ],
                                vec![
                                    sym("!="),
                                    vec![sym("or"), sym("v0"), vec![sym("or"), sym("v1"), vec![sym("or"), sym("v2"), sym("v3")]]],
                                    0
                                ]
                            ],
                            vec![
                                sym("and"),
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("u0"), 1],
                                    vec![sym("!="), vec![sym("or"), sym("u1"), vec![sym("or"), sym("u2"), sym("u3")]], 0]
                                ],
                                vec![
                                    sym("or"),
                                    vec![sym("!="), sym("v0"), 1],
                                    vec![sym("!="), vec![sym("or"), sym("v1"), vec![sym("or"), sym("v2"), sym("v3")]], 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), sym("u0"), 1], 0],
                                vec![
                                    sym("!="),
                                    vec![sym("or"), sym("u0"), vec![sym("or"), sym("u1"), vec![sym("or"), sym("u2"), sym("u3")]]],
                                    0
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("u0"),
                                vec![sym("or"), vec![sym("shr"), sym("u0"), 1], vec![sym("shl"), sym("u1"), 63]]
                            ],
                            vec![
                                sym("set!"),
                                sym("u1"),
                                vec![sym("or"), vec![sym("shr"), sym("u1"), 1], vec![sym("shl"), sym("u2"), 63]]
                            ],
                            vec![
                                sym("set!"),
                                sym("u2"),
                                vec![sym("or"), vec![sym("shr"), sym("u2"), 1], vec![sym("shl"), sym("u3"), 63]]
                            ],
                            vec![sym("set!"), sym("u3"), vec![sym("shr"), sym("u3"), 1]],
                            vec![sym("call-void"), "rt_w1d_ecc_halve_n", sym("xp")]
                        ],
                        vec![
                            sym("while"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), sym("v0"), 1], 0],
                                vec![
                                    sym("!="),
                                    vec![sym("or"), sym("v0"), vec![sym("or"), sym("v1"), vec![sym("or"), sym("v2"), sym("v3")]]],
                                    0
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("v0"),
                                vec![sym("or"), vec![sym("shr"), sym("v0"), 1], vec![sym("shl"), sym("v1"), 63]]
                            ],
                            vec![
                                sym("set!"),
                                sym("v1"),
                                vec![sym("or"), vec![sym("shr"), sym("v1"), 1], vec![sym("shl"), sym("v2"), 63]]
                            ],
                            vec![
                                sym("set!"),
                                sym("v2"),
                                vec![sym("or"), vec![sym("shr"), sym("v2"), 1], vec![sym("shl"), sym("v3"), 63]]
                            ],
                            vec![sym("set!"), sym("v3"), vec![sym("shr"), sym("v3"), 1]],
                            vec![sym("call-void"), "rt_w1d_ecc_halve_n", sym("yp")]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ge"),
                                    sym("i64"),
                                    vec![
                                        sym("select"),
                                        vec![sym("!="), sym("u3"), sym("v3")],
                                        vec![sym("select"), vec![sym("u>"), sym("u3"), sym("v3")], 1, 0],
                                        vec![
                                            sym("select"),
                                            vec![sym("!="), sym("u2"), sym("v2")],
                                            vec![sym("select"), vec![sym("u>"), sym("u2"), sym("v2")], 1, 0],
                                            vec![
                                                sym("select"),
                                                vec![sym("!="), sym("u1"), sym("v1")],
                                                vec![sym("select"), vec![sym("u>"), sym("u1"), sym("v1")], 1, 0],
                                                vec![sym("select"), vec![sym("u>="), sym("u0"), sym("v0")], 1, 0]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("ge"), 0],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("b0"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("u0"), sym("v0")], 1, 0]],
                                        vec![sym("d0"), sym("i64"), vec![sym("-"), sym("u0"), sym("v0")]],
                                        vec![sym("d1a"), sym("i64"), vec![sym("-"), sym("u1"), sym("v1")]],
                                        vec![
                                            sym("b1"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                vec![sym("select"), vec![sym("u<"), sym("u1"), sym("v1")], 1, 0],
                                                vec![sym("select"), vec![sym("u<"), sym("d1a"), sym("b0")], 1, 0]
                                            ]
                                        ],
                                        vec![sym("d1"), sym("i64"), vec![sym("-"), sym("d1a"), sym("b0")]],
                                        vec![sym("d2a"), sym("i64"), vec![sym("-"), sym("u2"), sym("v2")]],
                                        vec![
                                            sym("b2"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                vec![sym("select"), vec![sym("u<"), sym("u2"), sym("v2")], 1, 0],
                                                vec![sym("select"), vec![sym("u<"), sym("d2a"), sym("b1")], 1, 0]
                                            ]
                                        ],
                                        vec![sym("d2"), sym("i64"), vec![sym("-"), sym("d2a"), sym("b1")]]
                                    ],
                                    vec![sym("set!"), sym("u0"), sym("d0")],
                                    vec![sym("set!"), sym("u1"), sym("d1")],
                                    vec![sym("set!"), sym("u2"), sym("d2")],
                                    vec![sym("set!"), sym("u3"), vec![sym("-"), vec![sym("-"), sym("u3"), sym("v3")], sym("b2")]],
                                    vec![sym("call-void"), "rt_w1d_ecc_sub_n", sym("xp"), sym("yp")]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("b0"), sym("i64"), vec![sym("select"), vec![sym("u<"), sym("v0"), sym("u0")], 1, 0]],
                                        vec![sym("d0"), sym("i64"), vec![sym("-"), sym("v0"), sym("u0")]],
                                        vec![sym("d1a"), sym("i64"), vec![sym("-"), sym("v1"), sym("u1")]],
                                        vec![
                                            sym("b1"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                vec![sym("select"), vec![sym("u<"), sym("v1"), sym("u1")], 1, 0],
                                                vec![sym("select"), vec![sym("u<"), sym("d1a"), sym("b0")], 1, 0]
                                            ]
                                        ],
                                        vec![sym("d1"), sym("i64"), vec![sym("-"), sym("d1a"), sym("b0")]],
                                        vec![sym("d2a"), sym("i64"), vec![sym("-"), sym("v2"), sym("u2")]],
                                        vec![
                                            sym("b2"),
                                            sym("i64"),
                                            vec![
                                                sym("or"),
                                                vec![sym("select"), vec![sym("u<"), sym("v2"), sym("u2")], 1, 0],
                                                vec![sym("select"), vec![sym("u<"), sym("d2a"), sym("b1")], 1, 0]
                                            ]
                                        ],
                                        vec![sym("d2"), sym("i64"), vec![sym("-"), sym("d2a"), sym("b1")]]
                                    ],
                                    vec![sym("set!"), sym("v0"), sym("d0")],
                                    vec![sym("set!"), sym("v1"), sym("d1")],
                                    vec![sym("set!"), sym("v2"), sym("d2")],
                                    vec![sym("set!"), sym("v3"), vec![sym("-"), vec![sym("-"), sym("v3"), sym("u3")], sym("b2")]],
                                    vec![sym("call-void"), "rt_w1d_ecc_sub_n", sym("yp"), sym("xp")]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("rp"),
                            sym("ptr"),
                            vec![
                                sym("select"),
                                vec![
                                    sym("and"),
                                    vec![sym("=="), sym("u0"), 1],
                                    vec![sym("=="), vec![sym("or"), sym("u1"), vec![sym("or"), sym("u2"), sym("u3")]], 0]
                                ],
                                sym("xp"),
                                sym("yp")
                            ]
                        ],
                        vec![sym("r0"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 0]],
                        vec![sym("r1"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 8]],
                        vec![sym("r2"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 16]],
                        vec![sym("r3"), sym("i64"), vec![sym("load"), sym("i64"), sym("rp"), 24]],
                        vec![sym("m52"), sym("i64"), 4503599627370495]
                    ],
                    vec![sym("store"), sym("i64"), sym("dst"), 0, vec![sym("and"), sym("r0"), sym("m52")]],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("dst"),
                        8,
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("shr"), sym("r0"), 52], vec![sym("shl"), sym("r1"), 12]],
                            sym("m52")
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("dst"),
                        16,
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("shr"), sym("r1"), 40], vec![sym("shl"), sym("r2"), 24]],
                            sym("m52")
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i64"),
                        sym("dst"),
                        24,
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("shr"), sym("r2"), 28], vec![sym("shl"), sym("r3"), 36]],
                            sym("m52")
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("dst"), 32, vec![sym("shr"), sym("r3"), 16]]
                ]
            ]
        ]
    ]
}

/// Public-data P-256 and Ed25519 double-scalar Straus loops (op 15).
// local
fn xa_air_rt_w1d_ecc_straus() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1d_ecc_wnaf52",
            vec![vec![sym("out"), sym("ptr")], vec![sym("lp"), sym("ptr")], vec![sym("w"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("l0"), sym("i64"), vec![sym("load"), sym("i64"), sym("lp"), 0]],
                    vec![sym("l1"), sym("i64"), vec![sym("load"), sym("i64"), sym("lp"), 8]],
                    vec![sym("l2"), sym("i64"), vec![sym("load"), sym("i64"), sym("lp"), 16]],
                    vec![sym("l3"), sym("i64"), vec![sym("load"), sym("i64"), sym("lp"), 24]],
                    vec![sym("l4"), sym("i64"), vec![sym("load"), sym("i64"), sym("lp"), 32]],
                    vec![sym("m52"), sym("i64"), 4503599627370495],
                    vec![sym("full"), sym("i64"), vec![sym("shl"), 1, sym("w")]],
                    vec![sym("half"), sym("i64"), vec![sym("shl"), 1, vec![sym("-"), sym("w"), 1]]],
                    vec![sym("mask"), sym("i64"), vec![sym("-"), vec![sym("shl"), 1, sym("w")], 1]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![sym("memset"), sym("out"), 0, 2064],
                vec![
                    sym("while"),
                    vec![
                        sym("and"),
                        vec![sym("<="), sym("i"), 256],
                        vec![
                            sym("!="),
                            vec![
                                sym("or"),
                                vec![sym("or"), sym("l0"), sym("l1")],
                                vec![sym("or"), sym("l2"), vec![sym("or"), sym("l3"), sym("l4")]]
                            ],
                            0
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("l0"), 1], 0],
                        vec![
                            sym("let"),
                            vec![vec![sym("u"), sym("i64"), vec![sym("and"), sym("l0"), sym("mask")]]],
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("u"), sym("half")],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("t0"), sym("i64"), vec![sym("+"), sym("l0"), vec![sym("-"), sym("full"), sym("u")]]],
                                        vec![sym("c0"), sym("i64"), vec![sym("shr"), sym("t0"), 52]],
                                        vec![sym("t1"), sym("i64"), vec![sym("+"), sym("l1"), sym("c0")]],
                                        vec![sym("c1"), sym("i64"), vec![sym("shr"), sym("t1"), 52]],
                                        vec![sym("t2"), sym("i64"), vec![sym("+"), sym("l2"), sym("c1")]],
                                        vec![sym("c2"), sym("i64"), vec![sym("shr"), sym("t2"), 52]],
                                        vec![sym("t3"), sym("i64"), vec![sym("+"), sym("l3"), sym("c2")]],
                                        vec![sym("c3"), sym("i64"), vec![sym("shr"), sym("t3"), 52]]
                                    ],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("out"),
                                        vec![sym("shl"), sym("i"), 3],
                                        vec![sym("-"), sym("u"), sym("full")]
                                    ],
                                    vec![sym("set!"), sym("l0"), vec![sym("and"), sym("t0"), sym("m52")]],
                                    vec![sym("set!"), sym("l1"), vec![sym("and"), sym("t1"), sym("m52")]],
                                    vec![sym("set!"), sym("l2"), vec![sym("and"), sym("t2"), sym("m52")]],
                                    vec![sym("set!"), sym("l3"), vec![sym("and"), sym("t3"), sym("m52")]],
                                    vec![sym("set!"), sym("l4"), vec![sym("+"), sym("l4"), sym("c3")]]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("out"), vec![sym("shl"), sym("i"), 3], sym("u")],
                                    vec![sym("set!"), sym("l0"), vec![sym("-"), sym("l0"), sym("u")]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("l0"),
                        vec![
                            sym("or"),
                            vec![sym("shr"), sym("l0"), 1],
                            vec![sym("shl"), vec![sym("and"), sym("l1"), 1], 51]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("l1"),
                        vec![
                            sym("or"),
                            vec![sym("shr"), sym("l1"), 1],
                            vec![sym("shl"), vec![sym("and"), sym("l2"), 1], 51]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("l2"),
                        vec![
                            sym("or"),
                            vec![sym("shr"), sym("l2"), 1],
                            vec![sym("shl"), vec![sym("and"), sym("l3"), 1], 51]
                        ]
                    ],
                    vec![
                        sym("set!"),
                        sym("l3"),
                        vec![
                            sym("or"),
                            vec![sym("shr"), sym("l3"), 1],
                            vec![sym("shl"), vec![sym("and"), sym("l4"), 1], 51]
                        ]
                    ],
                    vec![sym("set!"), sym("l4"), vec![sym("shr"), sym("l4"), 1]],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p256_set",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("qp"), sym("i64")],
                vec![sym("neg"), sym("i64")],
                vec![sym("z0"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![sym("memcpy"), vec![sym("i64->ptr"), sym("sb")], vec![sym("i64->ptr"), sym("qp")], 64],
            vec![
                sym("if"),
                vec![sym("!="), sym("neg"), 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("hw"), 0],
                    vec![
                        sym("call-void"),
                        "rt_p256_sub_hw",
                        vec![sym("+"), sym("sb"), 32],
                        sym("z0"),
                        vec![sym("+"), sym("sb"), 32]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_w1d_ecc_sub",
                        vec![sym("+"), sym("sb"), 32],
                        sym("z0"),
                        vec![sym("+"), sym("sb"), 32],
                        1
                    ]
                ]
            ],
            vec![
                sym("memcpy"),
                vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 64]],
                vec![sym("i64->ptr"), vec![sym("+"), sym("sb"), 672]],
                32
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_p256_straus",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("gp"), sym("i64")],
                vec![sym("u2p"), sym("i64")],
                vec![sym("u1p"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("wq"), sym("ptr"), vec![sym("alloca"), 2064]],
                    vec![sym("wg"), sym("ptr"), vec![sym("alloca"), 2064]],
                    vec![sym("z0"), sym("ptr"), vec![sym("alloca"), 32]],
                    vec![sym("z0i"), sym("i64"), vec![sym("ptr->i64"), sym("z0")]],
                    vec![sym("stf"), sym("i64"), vec![sym("+"), sym("sb"), 320]],
                    vec![sym("inf"), sym("i64"), 1],
                    vec![sym("drun"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 256]
                ],
                vec![sym("call-void"), "rt_w1d_ecc_wnaf52", sym("wq"), vec![sym("i64->ptr"), sym("u2p")], 5],
                vec![sym("call-void"), "rt_w1d_ecc_wnaf52", sym("wg"), vec![sym("i64->ptr"), sym("u1p")], 8],
                vec![sym("memset"), sym("z0"), 0, 32],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("i"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("dq"), sym("i64"), vec![sym("load"), sym("i64"), sym("wq"), vec![sym("shl"), sym("i"), 3]]],
                            vec![sym("dg"), sym("i64"), vec![sym("load"), sym("i64"), sym("wg"), vec![sym("shl"), sym("i"), 3]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("dq"), 0], vec![sym("=="), sym("dg"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("inf"), 0],
                                vec![sym("set!"), sym("drun"), vec![sym("+"), sym("drun"), 1]]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("inf"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("dn"), sym("i64"), vec![sym("+"), sym("drun"), 1]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("hw"), 0],
                                            vec![sym("call-void"), "rt_p256_dbl_hw", sym("sb"), sym("dn")],
                                            vec![sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), sym("dn")]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("drun"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("dq"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("neg"), sym("i64"), vec![sym("select"), vec![sym("<"), sym("dq"), 0], 1, 0]],
                                            vec![
                                                sym("idx"),
                                                sym("i64"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("shr"),
                                                        vec![sym("select"), vec![sym("<"), sym("dq"), 0], vec![sym("-"), 0, sym("dq")], sym("dq")],
                                                        1
                                                    ],
                                                    7
                                                ]
                                            ],
                                            vec![
                                                sym("qp"),
                                                sym("i64"),
                                                vec![sym("+"), sym("sb"), vec![sym("shl"), vec![sym("+"), 100, vec![sym("*"), 12, sym("idx")]], 3]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("inf"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_w1d_ecc_p256_set",
                                                    sym("sb"),
                                                    sym("qp"),
                                                    sym("neg"),
                                                    sym("z0i"),
                                                    sym("hw")
                                                ],
                                                vec![sym("set!"), sym("inf"), 0]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("hw"), 0],
                                                    vec![sym("call-void"), "rt_p256_madd_hw", sym("sb"), sym("qp"), sym("neg"), sym("stf")],
                                                    vec![sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("sb"), sym("qp"), sym("neg"), sym("stf")]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("s"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stf")], 0]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), vec![sym("and"), sym("s"), 1], 0],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("s"), 3],
                                                            vec![
                                                                sym("progn"),
                                                                vec![
                                                                    sym("call-void"),
                                                                    "rt_w1d_ecc_p256_set",
                                                                    sym("sb"),
                                                                    sym("qp"),
                                                                    sym("neg"),
                                                                    sym("z0i"),
                                                                    sym("hw")
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("!="), sym("hw"), 0],
                                                                    vec![sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 1],
                                                                    vec![sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 1]
                                                                ]
                                                            ],
                                                            vec![sym("set!"), sym("inf"), 1]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("dg"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("neg"), sym("i64"), vec![sym("select"), vec![sym("<"), sym("dg"), 0], 1, 0]],
                                            vec![
                                                sym("idx"),
                                                sym("i64"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("shr"),
                                                        vec![sym("select"), vec![sym("<"), sym("dg"), 0], vec![sym("-"), 0, sym("dg")], sym("dg")],
                                                        1
                                                    ],
                                                    63
                                                ]
                                            ],
                                            vec![sym("qp"), sym("i64"), vec![sym("+"), sym("gp"), vec![sym("shl"), sym("idx"), 6]]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("inf"), 0],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("call-void"),
                                                    "rt_w1d_ecc_p256_set",
                                                    sym("sb"),
                                                    sym("qp"),
                                                    sym("neg"),
                                                    sym("z0i"),
                                                    sym("hw")
                                                ],
                                                vec![sym("set!"), sym("inf"), 0]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("!="), sym("hw"), 0],
                                                    vec![sym("call-void"), "rt_p256_madd_hw", sym("sb"), sym("qp"), sym("neg"), sym("stf")],
                                                    vec![sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("sb"), sym("qp"), sym("neg"), sym("stf")]
                                                ],
                                                vec![
                                                    sym("let"),
                                                    vec![vec![sym("s"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("stf")], 0]]],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), vec![sym("and"), sym("s"), 1], 0],
                                                        vec![
                                                            sym("if"),
                                                            vec![sym("=="), sym("s"), 3],
                                                            vec![
                                                                sym("progn"),
                                                                vec![
                                                                    sym("call-void"),
                                                                    "rt_w1d_ecc_p256_set",
                                                                    sym("sb"),
                                                                    sym("qp"),
                                                                    sym("neg"),
                                                                    sym("z0i"),
                                                                    sym("hw")
                                                                ],
                                                                vec![
                                                                    sym("if"),
                                                                    vec![sym("!="), sym("hw"), 0],
                                                                    vec![sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 1],
                                                                    vec![sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 1]
                                                                ]
                                                            ],
                                                            vec![sym("set!"), sym("inf"), 1]
                                                        ]
                                                    ]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("inf"), 0], vec![sym(">"), sym("drun"), 0]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hw"), 0],
                        vec![sym("call-void"), "rt_p256_dbl_hw", sym("sb"), sym("drun")],
                        vec![sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), sym("drun")]
                    ]
                ],
                vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("sb")], 2024, sym("inf")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1d_ecc_ed_straus",
            vec![
                vec![sym("sb"), sym("i64")],
                vec![sym("bp"), sym("i64")],
                vec![sym("nsp"), sym("i64")],
                vec![sym("nkp"), sym("i64")],
                vec![sym("hw"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ns"), sym("ptr"), vec![sym("i64->ptr"), sym("nsp")]],
                    vec![sym("nk"), sym("ptr"), vec![sym("i64->ptr"), sym("nkp")]],
                    vec![sym("first"), sym("i64"), 1],
                    vec![sym("drun"), sym("i64"), 0],
                    vec![sym("i"), sym("i64"), 255]
                ],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("i"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("ds"), sym("i64"), vec![sym("load"), sym("i64"), sym("ns"), vec![sym("shl"), sym("i"), 3]]],
                            vec![sym("dk"), sym("i64"), vec![sym("load"), sym("i64"), sym("nk"), vec![sym("shl"), sym("i"), 3]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("ds"), 0], vec![sym("=="), sym("dk"), 0]],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("first"), 0],
                                vec![sym("set!"), sym("drun"), vec![sym("+"), sym("drun"), 1]]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("first"), 0],
                                    vec![
                                        sym("let"),
                                        vec![vec![sym("dn"), sym("i64"), vec![sym("+"), sym("drun"), 1]]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("hw"), 0],
                                            vec![sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("sb"), sym("dn"), 1],
                                            vec![sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("sb"), sym("dn"), 1]
                                        ]
                                    ]
                                ],
                                vec![sym("set!"), sym("first"), 0],
                                vec![sym("set!"), sym("drun"), 0],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("ds"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("neg"), sym("i64"), vec![sym("select"), vec![sym("<"), sym("ds"), 0], 1, 0]],
                                            vec![
                                                sym("idx"),
                                                sym("i64"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("shr"),
                                                        vec![sym("select"), vec![sym("<"), sym("ds"), 0], vec![sym("-"), 0, sym("ds")], sym("ds")],
                                                        1
                                                    ],
                                                    31
                                                ]
                                            ],
                                            vec![sym("qp"), sym("i64"), vec![sym("+"), sym("bp"), vec![sym("*"), sym("idx"), 96]]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("hw"), 0],
                                            vec![sym("call-void"), "rt_fe25519_ed_add_hw", sym("sb"), sym("qp"), sym("neg"), 1],
                                            vec![sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("sb"), sym("qp"), sym("neg"), 1]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("dk"), 0],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("neg"), sym("i64"), vec![sym("select"), vec![sym("<"), sym("dk"), 0], 1, 0]],
                                            vec![
                                                sym("idx"),
                                                sym("i64"),
                                                vec![
                                                    sym("and"),
                                                    vec![
                                                        sym("shr"),
                                                        vec![sym("select"), vec![sym("<"), sym("dk"), 0], vec![sym("-"), 0, sym("dk")], sym("dk")],
                                                        1
                                                    ],
                                                    7
                                                ]
                                            ],
                                            vec![
                                                sym("qp"),
                                                sym("i64"),
                                                vec![sym("+"), sym("sb"), vec![sym("shl"), vec![sym("+"), 120, vec![sym("shl"), sym("idx"), 4]], 3]]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("hw"), 0],
                                            vec![sym("call-void"), "rt_fe25519_ed_add_hw", sym("sb"), sym("qp"), sym("neg"), 2],
                                            vec![sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("sb"), sym("qp"), sym("neg"), 2]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("-"), sym("i"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("first"), 0], vec![sym(">"), sym("drun"), 0]],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("hw"), 0],
                        vec![sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("sb"), sym("drun"), 0],
                        vec![sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("sb"), sym("drun"), 0]
                    ]
                ]
            ]
        ]
    ]
}

/// Core 256-bit field VM routine list merged into `xa-air-rt-w1d-aead-routines` (VM dispatcher, fuel, and entrypoints live in `xa_air_rt_w1_data_modexp.aln`).
pub fn xa_air_rt_w1d_ecc_routines() -> Val {
    xa_append_fast(
        xa_air_rt_w1d_ecc_arith_lo(),
        xa_append_fast(
            xa_air_rt_w1d_ecc_arith_hi(),
            xa_append_fast(
                xa_air_rt_w1d_ecc_moves(),
                xa_append_fast(
                    xa_air_rt_w1d_ecc_vm_ops(),
                    xa_append_fast(
                        xa_air_rt_w1d_ecc_pt_sw(),
                        xa_append_fast(
                            xa_air_rt_w1d_ecc_inv(),
                            xa_append_fast(xa_air_rt_w1d_ecc_inv_pub(), xa_air_rt_w1d_ecc_straus())
                        )
                    )
                )
            )
        )
    )
}

/// Portable stubs for the 24 x86-64 HW leaf labels on targets without hand-written leaves (Apple, WASM, Windows).
pub fn xa_air_rt_w1d_aead_nonx64_stubs() -> Val {
    xa_append_fast(
        xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(None)),
        vec![
            vec![
                sym("routine"),
                "rt_sha512_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_sha512_blocks_hw",
                vec![
                    vec![sym("st"), sym("i64")],
                    vec![sym("blk"), sym("i64")],
                    vec![sym("n"), sym("i64")],
                    vec![sym("kp"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes128_ecb_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes128_gcm_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes256_gcm_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_chacha20_avx2",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_pqc_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_keccak4x_hw",
                vec![vec![sym("stp"), sym("i64")], vec![sym("rcp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_keccak1x_hw",
                vec![vec![sym("stp"), sym("i64")], vec![sym("rcp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_ntt_avx2",
                vec![
                    vec![sym("vp"), sym("i64")],
                    vec![sym("mode"), sym("i64")],
                    vec![sym("zt"), sym("i64")],
                    vec![sym("aux"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_pqmul_avx2",
                vec![
                    vec![sym("dp"), sym("i64")],
                    vec![sym("ap"), sym("i64")],
                    vec![sym("bp"), sym("i64")],
                    vec![sym("ctl"), sym("i64")],
                    vec![sym("asb"), sym("i64")],
                    vec![sym("zt"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_ecc_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_mul_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_sq_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("n"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_mont_mul_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_mont_sq_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("n"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_add_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_sub_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_add_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_sub_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_dbl_hw",
                vec![vec![sym("pp"), sym("i64")], vec![sym("cnt"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_madd_hw",
                vec![
                    vec![sym("pp"), sym("i64")],
                    vec![sym("qp"), sym("i64")],
                    vec![sym("neg"), sym("i64")],
                    vec![sym("rp"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_ed_dbl_hw",
                vec![vec![sym("pp"), sym("i64")], vec![sym("cnt"), sym("i64")], vec![sym("wt"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_ed_add_hw",
                vec![
                    vec![sym("pp"), sym("i64")],
                    vec![sym("qp"), sym("i64")],
                    vec![sym("neg"), sym("i64")],
                    vec![sym("fl"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_ecc_lookup_hw",
                vec![
                    vec![sym("dp"), sym("i64")],
                    vec![sym("tp"), sym("i64")],
                    vec![sym("c"), sym("i64")],
                    vec![sym("e"), sym("i64")],
                    vec![sym("k"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ]
        ]
    )
}

/// Linux AArch64 HW leaf stubs: the `a64-aead-hw` attribute makes the AArch64 backend replace each body with the
/// hand-written AESE/AESMC + PMULL/PMULL2, NEON ChaCha20 or SHA512H leaf from `xa_comp_aead_a64.aln` (tree-shaken
/// with the builtins that call them).
pub fn xa_air_rt_w1d_aead_a64_stubs() -> Val {
    xa_append_fast(
        xa_append_fast(xa_air_rt_w1d_simd_x64_stubs(), xa_air_rt_w1d_aes_blk_stubs(true)),
        vec![
            vec![
                sym("routine"),
                "rt_sha512_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_sha512_blocks_hw",
                vec![
                    vec![sym("st"), sym("i64")],
                    vec![sym("blk"), sym("i64")],
                    vec![sym("n"), sym("i64")],
                    vec![sym("kp"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes128_ecb_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes128_gcm_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_aes256_gcm_hw",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_aead_chacha20_avx2",
                vec![vec![sym("ctx"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_pqc_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_keccak4x_hw",
                vec![vec![sym("stp"), sym("i64")], vec![sym("rcp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_keccak1x_hw",
                vec![vec![sym("stp"), sym("i64")], vec![sym("rcp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_ntt_avx2",
                vec![
                    vec![sym("vp"), sym("i64")],
                    vec![sym("mode"), sym("i64")],
                    vec![sym("zt"), sym("i64")],
                    vec![sym("aux"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_pqmul_avx2",
                vec![
                    vec![sym("dp"), sym("i64")],
                    vec![sym("ap"), sym("i64")],
                    vec![sym("bp"), sym("i64")],
                    vec![sym("ctl"), sym("i64")],
                    vec![sym("asb"), sym("i64")],
                    vec![sym("zt"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard"), sym("no-tc"), sym("noinline"), sym("a64-aead-hw")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_ecc_hw_probe",
                vec![vec![sym("dummy"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 1]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_mul_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_sq_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("n"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_mont_mul_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_mont_sq_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("n"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_add_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_sub_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_add_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_sub_hw",
                vec![vec![sym("dp"), sym("i64")], vec![sym("ap"), sym("i64")], vec![sym("bp"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_dbl_hw",
                vec![vec![sym("pp"), sym("i64")], vec![sym("cnt"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_p256_madd_hw",
                vec![
                    vec![sym("pp"), sym("i64")],
                    vec![sym("qp"), sym("i64")],
                    vec![sym("neg"), sym("i64")],
                    vec![sym("rp"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_ed_dbl_hw",
                vec![vec![sym("pp"), sym("i64")], vec![sym("cnt"), sym("i64")], vec![sym("wt"), sym("i64")]],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_fe25519_ed_add_hw",
                vec![
                    vec![sym("pp"), sym("i64")],
                    vec![sym("qp"), sym("i64")],
                    vec![sym("neg"), sym("i64")],
                    vec![sym("fl"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ],
            vec![
                sym("routine"),
                "rt_ecc_lookup_hw",
                vec![
                    vec![sym("dp"), sym("i64")],
                    vec![sym("tp"), sym("i64")],
                    vec![sym("c"), sym("i64")],
                    vec![sym("e"), sym("i64")],
                    vec![sym("k"), sym("i64")]
                ],
                sym("->"),
                vec![sym("i64")],
                vec![sym("attrs"), sym("noguard")],
                vec![sym("ret"), 0]
            ]
        ]
    )
}

/// Complete AEAD routine list merged into `xa-air-rt-w1d-routines`.
pub fn xa_air_rt_w1d_aead_routines() -> Val {
    xa_append_fast(
        xa_air_rt_w1d_aead_aes_sw(),
        xa_append_fast(
            xa_air_rt_w1d_aead_ghash_sw(),
            xa_append_fast(
                xa_air_rt_w1d_aead_gcm_sw(),
                xa_append_fast(
                    xa_air_rt_w1d_aead_chacha_sw(),
                    xa_append_fast(
                        xa_air_rt_w1d_aead_poly1305(),
                        xa_append_fast(
                            xa_air_rt_w1d_aead_aes_dispatch(),
                            xa_append_fast(
                                xa_air_rt_w1d_aead_aes_builtins(),
                                xa_append_fast(
                                    xa_air_rt_w1d_aead_cc_builtins(),
                                    xa_append_fast(
                                        xa_air_rt_w1d_keccak_routines(),
                                        xa_append_fast(
                                            xa_air_rt_w1d_pq_ntt_routines(),
                                            xa_append_fast(xa_air_rt_w1d_sha512_routines(), xa_air_rt_w1d_ecc_routines())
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

