// [Alien pure view (rust) | 56 fns, 0 structs | 0 effectful]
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

/// Stage-0 tail-recursive helper extracting fixed-width little-endian bytes from an integer.
pub fn xa_air_rt_w1n_u64_bytes(v: Val, k: Val, acc: Val) -> Val {
    if (k <= 0) {
        reverse(acc)
    } else {
        let q = al_div(v, 256);
        xa_air_rt_w1n_u64_bytes(q, (k - 1), cons((v - (q * 256)), acc))
    }
}

/// Flattens a list of 64-bit unsigned table entries into contiguous little-endian raw bytes.
pub fn xa_air_rt_w1n_u64s_bytes(xs: Val, acc: Val) -> Val {
    if xs.is_none() {
        reverse(acc)
    } else {
        let bs = xa_air_rt_w1n_u64_bytes(head(xs), 8, None);
        xa_air_rt_w1n_u64s_bytes(tail(xs), xa_rev_prepend(bs, acc))
    }
}

/// Returns the Ryu compressed 128-bit positive power-of-5 base table (26 u64 words) for f64 formatting.
pub fn xa_air_rt_w1n_ryu_bsp_list() -> Val {
    vec![
        0,
        1152921504606846976,
        0,
        1490116119384765625,
        1032610780636961552,
        1925929944387235853,
        7910200175544436838,
        1244603055572228341,
        16941905809032713930i128,
        1608611746708759036,
        13024893955298202172i128,
        2079081953128979843,
        6607496772837067824,
        1343575221513417750,
        17332926989895652603i128,
        1736530273035216783,
        13037379183483547984i128,
        2244412773384604712,
        1605989338741628675,
        1450417759929778918,
        9630225068416591280i128,
        1874621017369538693,
        665883850346957067,
        1211445438634777304,
        14931890668723713708i128,
        1565756531257009982
    ]
}

/// Returns the Ryu compressed 128-bit inverse power-of-5 base table (30 u64 words) for f64 formatting.
pub fn xa_air_rt_w1n_ryu_binv_list() -> Val {
    vec![
        1,
        2305843009213693952,
        5955668970331000884,
        1784059615882449851,
        8982663654677661702,
        1380349269358112757,
        7286864317269821294,
        2135987035920910082,
        7005857020398200553,
        1652639921975621497,
        17965325103354776697i128,
        1278668206209430417,
        8928596168509315048,
        1978643211784836272,
        10075671573058298858i128,
        1530901034580419511,
        597001226353042382,
        1184477304306571148,
        1527430471115325346,
        1832889850782397517,
        12533209867169019542i128,
        1418129833677084982,
        5577825024675947042,
        2194449627517475473,
        11006974540203867551i128,
        1697873161311732311,
        10313493231639821582i128,
        1313665730009899186,
        12701016819766672773i128,
        2032799256770390445
    ]
}

/// Returns the Ryu carry/correction words used to reconstruct full-precision positive power-of-5 factors.
pub fn xa_air_rt_w1n_ryu_csp_list() -> Val {
    vec![
        0,
        0,
        6442779239488946176,
        6220972010396472661,
        4635703820235900164,
        4922510535042617669,
        4611756388334785872,
        6149196236022088768,
        4617668810500292677,
        5854773340573897045,
        261
    ]
}

/// Returns the Ryu carry/correction words used to reconstruct full-precision inverse power-of-5 factors.
pub fn xa_air_rt_w1n_ryu_cinv_list() -> Val {
    vec![
        289731507291178324,
        18018882724040704,
        4689748411610628096,
        281767034487892,
        4899916674825715712,
        6148821228368249936,
        4611756388537161044,
        286972551626753,
        384307163839943697,
        4612811919680673024,
        84148496
    ]
}

/// Generates exact 64-bit powers of 5 (5^0..5^(n-1)) for Ryu scaling and Eisel-Lemire decimal parsing.
pub fn xa_air_rt_w1n_p5_list_loop(n: Val, cur: Val, acc: Val) -> Val {
    if (n <= 0) {
        reverse(acc)
    } else {
        xa_air_rt_w1n_p5_list_loop((n - 1), (cur * 5), cons(cur, acc))
    }
}

/// Cache the first 64 exact Ryu factors per direction. e is the leading power of two in 5^q.
/// Larger exponents still use the compact tables; both paths return the same 125-bit factor.
pub fn xa_air_rt_w1n_ryu_hot(q: Val, p: Val, e: Val, inv: Val, acc: Val) -> Val {
    if (q >= 64) {
        reverse(acc)
    } else {
        let v = if al_truthy(&(inv)) {
            (al_div((e * 42535295865117307932921825928971026432i128), p) + 1)
        } else {
            al_div((p * 21267647932558653966460912964485513216i128), e)
        };
        let u = 18446744073709551616i128;
        let next = (p * 5);
        let e4 = (e * 4);
        xa_air_rt_w1n_ryu_hot((q + 1), next, (if (next >= (e4 * 2)) { (e4 * 2) } else { e4 }), inv, cons(al_div(v, u), cons(al_mod(v, u), acc)))
    }
}

/// Multiplicative-inverse divisibility pairs for 5^p, p = 0..23: (inv(5)^p mod 2^64, floor((2^64 - 1) / 5^p)). A u64 v is
/// a multiple of 5^p exactly when (v * inv) mod 2^64 <= the bound, the O(1) form of Ryu's 5^q trailing-zero loops.
pub fn xa_air_rt_w1n_p5div_list(p: Val, inv: Val, p5: Val, acc: Val) -> Val {
    if (p > 23) {
        reverse(acc)
    } else {
        xa_air_rt_w1n_p5div_list((p + 1), al_mod((inv * 14757395258967641293i128), 18446744073709551616i128), (p5 * 5), cons(al_div(18446744073709551615i128, p5), cons(inv, acc)))
    }
}

/// Returns IEEE-754 bit patterns for exact f64 powers of 10 (10^0..10^22) for fast float conversion.
pub fn xa_air_rt_w1n_f64_pow10_list() -> Val {
    vec![
        4607182418800017408,
        4621819117588971520,
        4636737291354636288,
        4652007308841189376,
        4666723172467343360,
        4681608360884174848,
        4696837146684686336,
        4711630319722168320,
        4726483295884279808,
        4741671816366391296,
        4756540486875873280,
        4771362005757984768,
        4786511204640096256,
        4801453603149578240,
        4816244402031689728,
        4831355200913801216,
        4846369599423283200,
        4861130398305394688,
        4876203697187506176,
        4891288408196988160,
        4906019910204099648,
        4921056587992461136,
        4936209963552724370
    ]
}

/// Returns the 20 unsigned 64-bit powers of ten (10^0..10^19) emitted into `rt_d_ryu_pow10_u64`: Ryu digit counts,
/// fraction splits and the floor(log10) of any u64 interval width index it directly.
pub fn xa_air_rt_w1n_pow10_u64_list() -> Val {
    vec![
        1,
        10,
        100,
        1000,
        10000,
        100000,
        1000000,
        10000000,
        100000000,
        1000000000,
        10000000000,
        100000000000,
        1000000000000,
        10000000000000,
        100000000000000,
        1000000000000000,
        10000000000000000,
        100000000000000000,
        1000000000000000000,
        10000000000000000000i128
    ]
}

/// Builds the raw byte table of 100 pre-allocated 24-byte Alien string heap objects ("0".."99")
/// so rt_b_number_to_string returns static immutable strings with zero nursery allocation for 0..99.
pub fn xa_air_rt_w1n_i100_strs_rev(n: Val, acc: Val) -> Val {
    if (n < 0) {
        acc
    } else {
        let two = (n >= 10);
        let q = (if al_truthy(&(two)) { al_div(n, 10) } else { 0 });
        let b0 = ((if al_truthy(&(two)) { q } else { n }) + 48);
        let b1 = (if al_truthy(&(two)) { ((n - (q * 10)) + 48) } else { 0 });
        let slen = (if al_truthy(&(two)) { 2 } else { 1 });
        let __th_1 = acc;
        let __th_2 = cons(0, __th_1);
        let __th_3 = cons(0, __th_2);
        let __th_4 = cons(0, __th_3);
        let __th_5 = cons(0, __th_4);
        let __th_6 = cons(0, __th_5);
        let __th_7 = cons(0, __th_6);
        let __th_8 = cons(b1, __th_7);
        let __th_9 = cons(b0, __th_8);
        let __th_10 = cons(0, __th_9);
        let __th_11 = cons(0, __th_10);
        let __th_12 = cons(0, __th_11);
        let __th_13 = cons(0, __th_12);
        let __th_14 = cons(0, __th_13);
        let __th_15 = cons(0, __th_14);
        let __th_16 = cons(0, __th_15);
        let __th_17 = cons(slen, __th_16);
        let __th_18 = cons(0, __th_17);
        let __th_19 = cons(0, __th_18);
        let __th_20 = cons(0, __th_19);
        let __th_21 = cons(0, __th_20);
        let __th_22 = cons(0, __th_21);
        let __th_23 = cons(0, __th_22);
        let __th_24 = cons(24, __th_23);
        let __th_25 = cons(16, __th_24);
        xa_air_rt_w1n_i100_strs_rev((n - 1), __th_25)
    }
}

/// Public export returning Wave 1 Numerics static (data ...) forms: special-float/error strings,
/// cached 0..99 string table, 2-digit decimal pair table, exact f64 powers of 10, and compressed Ryu tables.
pub fn xa_air_rt_w1n_data() -> Val {
    vec![
        vec![
            sym("data"),
            "rt_d_msg_f64_int",
            "string",
            "f64->int: value is NaN, infinite, or outside the 64-bit integer range\n"
        ],
        vec![
            sym("data"),
            "rt_d_msg_bits_f64",
            "string",
            "bits->f64 expects an integer from 0 to 18446744073709551615\n"
        ],
        vec![sym("data"), "rt_d_nan", "string", "nan"],
        vec![sym("data"), "rt_d_inf", "string", "inf"],
        vec![sym("data"), "rt_d_neg_inf", "string", "-inf"],
        vec![sym("data"), "rt_d_pos_zero", "string", "0.0"],
        vec![sym("data"), "rt_d_neg_zero", "string", "-0.0"],
        vec![sym("data"), "rt_d_zero_str", "string", "0"],
        vec![sym("data"), "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"],
        vec![
            sym("data"),
            "rt_d_digits100",
            "string",
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
        ],
        vec![sym("data"), "rt_d_w1n_i100_strs", "raw", xa_air_rt_w1n_i100_strs_rev(99, None)],
        vec![
            sym("data"),
            "rt_d_f64_pow10",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_f64_pow10_list(), None)
        ],
        vec![
            sym("data"),
            "rt_d_w1n_ryu_hot_pos",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, None, None), None)
        ],
        vec![
            sym("data"),
            "rt_d_w1n_ryu_hot_inv",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, true, None), None)
        ],
        vec![
            sym("data"),
            "rt_d_ryu_pow10_u64",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_pow10_u64_list(), None)
        ],
        vec![
            sym("data"),
            "rt_d_w1n_p5div",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5div_list(0, 1, 1, None), None)
        ],
        vec![
            sym("data"),
            "rt_d_ryu_p5",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5_list_loop(26, 1, None), None)
        ],
        vec![
            sym("data"),
            "rt_d_ryu_bsp",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_bsp_list(), None)
        ],
        vec![
            sym("data"),
            "rt_d_ryu_binv",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_binv_list(), None)
        ],
        vec![
            sym("data"),
            "rt_d_ryu_csp",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_csp_list(), None)
        ],
        vec![
            sym("data"),
            "rt_d_ryu_cinv",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_cinv_list(), None)
        ]
    ]
}

/// Scan a bounded byte span once (with 8-byte SWAR chunks for long fixnums). A non-fixnum result encodes the first digit's offset and the minus flag.
pub fn xa_air_rt_w1n_parse_fixnum_fast_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1n_parse_fixnum_fast",
        vec![vec![sym("buf"), sym("i64")], vec![sym("n"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![sym("if"), vec![sym("<="), sym("n"), 0], vec![sym("ret"), 0]],
        vec![
            sym("let*"),
            vec![
                vec![sym("end"), sym("i64"), vec![sym("+"), sym("buf"), sym("n")]],
                vec![sym("p"), sym("i64"), sym("buf")],
                vec![
                    sym("c"),
                    sym("i64"),
                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], 0]]
                ],
                vec![sym("mask"), sym("i64"), 0]
            ],
            vec![
                sym("if"),
                vec![sym("u<="), sym("c"), 32],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("p"), sym("end")],
                    vec![
                        sym("set!"),
                        sym("c"),
                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], 0]]
                    ],
                    vec![sym("if"), vec![sym("u>"), sym("c"), 32], vec![sym("break")]],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("!="), sym("c"), 32],
                            vec![sym("!="), sym("c"), 10],
                            vec![sym("!="), sym("c"), 9],
                            vec![sym("!="), sym("c"), 13]
                        ],
                        vec![sym("break")]
                    ],
                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                ]
            ],
            vec![sym("if"), vec![sym("u>="), sym("p"), sym("end")], vec![sym("ret"), 0]],
            vec![
                sym("if"),
                vec![sym("=="), sym("c"), 45],
                vec![
                    sym("progn"),
                    vec![sym("set!"), sym("mask"), -1],
                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("c"), 43],
                    vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("u>"), vec![sym("-"), sym("end"), sym("p")], 18],
                vec![
                    sym("ret"),
                    vec![
                        sym("or"),
                        vec![sym("shl"), vec![sym("-"), sym("p"), sym("buf")], 2],
                        vec![sym("select"), vec![sym("=="), sym("mask"), 0], 1, 3]
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![vec![sym("acc"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("u<="), vec![sym("+"), sym("p"), 8], sym("end")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("v0"),
                                sym("i64"),
                                vec![
                                    sym("xor"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("p")], 0],
                                    3472328296227680304
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![sym("or"), sym("v0"), vec![sym("+"), sym("v0"), 434041037028460038]],
                                    -1085102592571150096
                                ],
                                0
                            ],
                            vec![sym("break")]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("v1"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v0"), 2561], 8], 71777214294589695]
                                ],
                                vec![
                                    sym("v2"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v1"), 6553601], 16], 281470681808895]
                                ],
                                vec![sym("d8"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("v2"), 42949672960001], 32]]
                            ],
                            vec![sym("set!"), sym("acc"), vec![sym("+"), vec![sym("*"), sym("acc"), 100000000], sym("d8")]],
                            vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 8]]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("u<"), sym("p"), sym("end")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), vec![sym("i64->ptr"), sym("p")], 0]],
                                    48
                                ]
                            ]
                        ],
                        vec![sym("if"), vec![sym("u>"), sym("d"), 9], vec![sym("break")]],
                        vec![sym("set!"), sym("acc"), vec![sym("+"), vec![sym("*"), sym("acc"), 10], sym("d")]],
                        vec![sym("set!"), sym("p"), vec![sym("+"), sym("p"), 1]]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![sym("shl"), vec![sym("-"), vec![sym("xor"), sym("acc"), sym("mask")], sym("mask")], 3]
                ]
            ]
        ]
    ]
}

/// Typed Alien-S decimal exponent scanner leaf (`(slice u8) pos -> i64`, `noguard`, checked `at` proven in bounds).
/// Shared by `rt_el_scan` and `rt_f64_parse_exact`; parses `e`/`E`, optional sign, and digits clamped once `e_val > 10^14`.
pub fn xa_air_rt_w1n_scan_dec_exp_routine() -> Val {
    xa_air_rt_s_expand(
        vec![
            sym("def"),
            sym("rt_w1n_scan_dec_exp"),
            vec![vec![sym("s"), vec![sym("slice"), sym("u8")]], vec![sym("pos"), sym("i64")]],
            sym("->"),
            sym("i64"),
            vec![
                sym("let*"),
                vec![
                    vec![sym("n"), sym("i64"), vec![sym("len"), sym("s")]],
                    vec![sym("i"), sym("i64"), sym("pos")],
                    vec![sym("e_val"), sym("i64"), 0],
                    vec![sym("e_neg"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("n")]],
                    vec![sym("return"), 0]
                ],
                vec![
                    sym("let*"),
                    vec![vec![sym("ce"), sym("i64"), vec![sym("at"), sym("s"), sym("i")]]],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("!="), sym("ce"), 101], vec![sym("!="), sym("ce"), 69]],
                        vec![sym("return"), 0]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let*"),
                            vec![vec![sym("ce1"), sym("i64"), vec![sym("at"), sym("s"), sym("i")]]],
                            vec![
                                sym("if"),
                                vec![sym("="), sym("ce1"), 45],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("e_neg"), 1],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("="), sym("ce1"), 43],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("n")],
                        vec![
                            sym("let*"),
                            vec![vec![sym("d"), sym("i64"), vec![sym("-"), vec![sym("at"), sym("s"), sym("i")], 48]]],
                            vec![
                                sym("if"),
                                vec![sym("u>"), sym("d"), 9],
                                vec![
                                    sym("return"),
                                    vec![sym("if"), vec![sym("!="), sym("e_neg"), 0], vec![sym("-"), 0, sym("e_val")], sym("e_val")]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("e_val"), 100000000000000],
                                vec![sym("set!"), sym("e_val"), vec![sym("+"), vec![sym("*"), sym("e_val"), 10], sym("d")]]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("return"),
                        vec![sym("if"), vec![sym("!="), sym("e_neg"), 0], vec![sym("-"), 0, sym("e_val")], sym("e_val")]
                    ]
                ]
            ]
        ]
    )
}

/// Alien-S let* bindings converting r (< 10^8) into its eight ASCII digits as the i64 `out`, first digit in the low byte,
/// with no table loads: 4+4 digits into 32-bit lanes, 2+2 into 16-bit lanes, then tens/ones bytes plus '0'. Lane
/// products stay below their lane width, so no carry crosses lanes.
pub fn xa_air_rt_w1n_swar8_binds(r: Val, out: Val) -> Val {
    vec![
        vec![sym("sw_h"), sym("i64"), vec![sym("shr"), vec![sym("*"), r, 109951163], 40]],
        vec![
            sym("sw_v"),
            sym("i64"),
            vec![
                sym("or"),
                sym("sw_h"),
                vec![sym("shl"), vec![sym("-"), r, vec![sym("*"), sym("sw_h"), 10000]], 32]
            ]
        ],
        vec![
            sym("sw_t"),
            sym("i64"),
            vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("sw_v"), 10486], 20], 545460846719]
        ],
        vec![
            sym("sw_w"),
            sym("i64"),
            vec![sym("+"), vec![sym("shl"), sym("sw_v"), 16], vec![sym("*"), sym("sw_t"), -6553599]]
        ],
        vec![
            sym("sw_d"),
            sym("i64"),
            vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("sw_w"), 103], 10], 4222189076152335]
        ],
        vec![
            out,
            sym("i64"),
            vec![
                sym("+"),
                vec![sym("+"), vec![sym("shl"), sym("sw_w"), 8], vec![sym("*"), sym("sw_d"), -2559]],
                3472328296227680304
            ]
        ]
    ]
}

/// Alien-S expression for exact decimal digit count (`1..8`) of `x` (`0 <= x < 10^8`) in 3 comparisons.
pub fn xa_air_rt_w1n_dlen8(x: Val) -> Val {
    vec![
        sym("if"),
        vec![sym("u<"), x, 10000],
        vec![
            sym("if"),
            vec![sym("u<"), x, 100],
            vec![sym("if"), vec![sym("u<"), x, 10], 1, 2],
            vec![sym("if"), vec![sym("u<"), x, 1000], 3, 4]
        ],
        vec![
            sym("if"),
            vec![sym("u<"), x, 1000000],
            vec![sym("if"), vec![sym("u<"), x, 100000], 5, 6],
            vec![sym("if"), vec![sym("u<"), x, 10000000], 7, 8]
        ]
    ]
}

/// Alien-S statement storing exact `d` (`1..8`) decimal digits of `x` (`0 <= x < 10^8`) at `dst[0..d)` via SWAR8.
pub fn xa_air_rt_w1n_put_d8(dst: Val, x: Val, d: Val) -> Val {
    vec![
        sym("if"),
        vec![sym("=="), d, 1],
        vec![sym("store"), sym("i8"), dst, 0, vec![sym("trunc"), sym("i8"), vec![sym("+"), x, 48]]],
        vec![
            sym("let*"),
            append(
                xa_air_rt_w1n_swar8_binds(x, sym("sw_o")),
                vec![
                    vec![
                        sym("sw_r"),
                        sym("i64"),
                        vec![sym("shr"), sym("sw_o"), vec![sym("shl"), vec![sym("-"), 8, d], 3]]
                    ]
                ]
            ),
            vec![
                sym("if"),
                vec![sym("=="), d, 8],
                vec![sym("store"), sym("i64"), dst, 0, sym("sw_r")],
                vec![
                    sym("if"),
                    vec![sym("u>="), d, 4],
                    vec![
                        sym("let"),
                        vec![vec![sym("sh4"), sym("i64"), vec![sym("shl"), vec![sym("-"), d, 4], 3]]],
                        vec![sym("store"), sym("i32"), dst, 0, vec![sym("trunc"), sym("i32"), sym("sw_r")]],
                        vec![
                            sym("store"),
                            sym("i32"),
                            dst,
                            vec![sym("-"), d, 4],
                            vec![sym("trunc"), sym("i32"), vec![sym("shr"), sym("sw_r"), sym("sh4")]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("sh2"), sym("i64"), vec![sym("shl"), vec![sym("-"), d, 2], 3]]],
                        vec![sym("store"), sym("i16"), dst, 0, vec![sym("trunc"), sym("i16"), sym("sw_r")]],
                        vec![
                            sym("store"),
                            sym("i16"),
                            dst,
                            vec![sym("-"), d, 2],
                            vec![sym("trunc"), sym("i16"), vec![sym("shr"), sym("sw_r"), sym("sh2")]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Returns both `rt_ryu_format` (call-free leaf checking ieee_exp in [872, 1292] upfront to kill abs_bits/sign immediately)
/// and `rt_ryu` (general subnormal/cold-exponent path) as one static quoted bundle (>= 128 cells, zero init-prefix heap).
pub fn xa_air_rt_w1n_ryu_format_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ryu_format",
            vec![vec![sym("abs_bits"), sym("i64")], vec![sym("sign"), sym("i64")], vec![sym("buf"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("ieee_exp"), sym("i64"), vec![sym("shr"), sym("abs_bits"), 52]]],
                vec![
                    sym("if"),
                    vec![sym("u>="), vec![sym("-"), sym("ieee_exp"), 872], 421],
                    vec![sym("tailcall"), "rt_ryu", sym("abs_bits"), sym("sign"), sym("buf")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ieee_mant"), sym("i64"), vec![sym("and"), sym("abs_bits"), 4503599627370495]],
                        vec![sym("m2"), sym("i64"), vec![sym("or"), sym("ieee_mant"), 4503599627370496]],
                        vec![sym("e2"), sym("i64"), vec![sym("-"), sym("ieee_exp"), 1077]],
                        vec![sym("mm_shift"), sym("i64"), vec![sym("select"), vec![sym("!="), sym("ieee_mant"), 0], 1, 0]],
                        vec![sym("even"), sym("i64"), vec![sym("xor"), vec![sym("and"), sym("ieee_mant"), 1], 1]],
                        vec![sym("mv"), sym("i64"), vec![sym("shl"), sym("m2"), 2]],
                        vec![sym("ix"), sym("i64"), 0],
                        vec![sym("tbl"), sym("i64"), 0],
                        vec![
                            sym("jf"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                vec![sym("shl"), sym("sign"), 8],
                                vec![sym("or"), vec![sym("shl"), sym("even"), 9], vec![sym("shl"), sym("mm_shift"), 13]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">="), sym("e2"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("q"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("shr"), vec![sym("*"), sym("e2"), 78913], 18],
                                        vec![sym("select"), vec![sym(">"), sym("e2"), 3], 1, 0]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("ix"), sym("q")],
                            vec![sym("set!"), sym("tbl"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1n_ryu_hot_inv"]]],
                            vec![
                                sym("set!"),
                                sym("jf"),
                                vec![
                                    sym("or"),
                                    sym("jf"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("+"),
                                            vec![
                                                sym("-"),
                                                vec![sym("+"), vec![sym("shr"), vec![sym("*"), sym("q"), 1217359], 19], sym("q")],
                                                sym("e2")
                                            ],
                                            61
                                        ],
                                        vec![sym("shl"), sym("q"), 16]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("q"), 21],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![
                                            sym("dp"),
                                            sym("ptr"),
                                            vec![
                                                sym("ptr+"),
                                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1n_p5div"]]],
                                                vec![sym("shl"), sym("q"), 4]
                                            ]
                                        ],
                                        vec![sym("inv"), sym("i64"), vec![sym("load"), sym("i64"), sym("dp"), 0]],
                                        vec![sym("lim"), sym("i64"), vec![sym("load"), sym("i64"), sym("dp"), 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<="), vec![sym("*"), sym("mv"), -3689348814741910323], 3689348814741910323],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<="), vec![sym("*"), sym("mv"), sym("inv")], sym("lim")],
                                            vec![sym("set!"), sym("jf"), vec![sym("or"), sym("jf"), 1024]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("even"), 0],
                                            vec![
                                                sym("if"),
                                                vec![
                                                    sym("u<="),
                                                    vec![sym("*"), vec![sym("-"), sym("mv"), vec![sym("+"), 1, sym("mm_shift")]], sym("inv")],
                                                    sym("lim")
                                                ],
                                                vec![sym("set!"), sym("jf"), vec![sym("or"), sym("jf"), 2048]]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("u<="), vec![sym("*"), vec![sym("+"), sym("mv"), 2], sym("inv")], sym("lim")],
                                                vec![sym("set!"), sym("jf"), vec![sym("or"), sym("jf"), 4096]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("ae2"), sym("i64"), vec![sym("-"), 0, sym("e2")]],
                                vec![
                                    sym("q"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("shr"), vec![sym("*"), sym("ae2"), 732923], 20],
                                        vec![sym("select"), vec![sym(">"), sym("ae2"), 1], 1, 0]
                                    ]
                                ],
                                vec![sym("ii"), sym("i64"), vec![sym("-"), sym("ae2"), sym("q")]]
                            ],
                            vec![sym("set!"), sym("ix"), sym("ii")],
                            vec![sym("set!"), sym("tbl"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1n_ryu_hot_pos"]]],
                            vec![
                                sym("set!"),
                                sym("jf"),
                                vec![
                                    sym("or"),
                                    sym("jf"),
                                    vec![
                                        sym("or"),
                                        vec![
                                            sym("+"),
                                            vec![sym("-"), sym("q"), vec![sym("shr"), vec![sym("*"), sym("ii"), 1217359], 19]],
                                            60
                                        ],
                                        vec![sym("shl"), vec![sym("+"), sym("q"), sym("e2")], 16]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), sym("q"), 1],
                                vec![
                                    sym("set!"),
                                    sym("jf"),
                                    vec![sym("or"), sym("jf"), vec![sym("select"), vec![sym("!="), sym("even"), 0], 3072, 5120]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("q"), 63],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), vec![sym("and"), sym("mv"), vec![sym("-"), vec![sym("shl"), 1, sym("q")], 1]], 0],
                                        vec![sym("set!"), sym("jf"), vec![sym("or"), sym("jf"), 1024]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("ep"),
                                sym("ptr"),
                                vec![sym("ptr+"), vec![sym("i64->ptr"), sym("tbl")], vec![sym("shl"), sym("ix"), 4]]
                            ],
                            vec![sym("elo"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                            vec![sym("ehi"), sym("i64"), vec![sym("load"), sym("i64"), sym("ep"), 8]],
                            vec![sym("jj"), sym("i64"), vec![sym("and"), sym("jf"), 63]],
                            vec![sym("sh"), sym("i64"), vec![sym("-"), 64, sym("jj")]],
                            vec![sym("rl"), sym("i64"), vec![sym("*"), sym("mv"), sym("ehi")]],
                            vec![sym("rh"), sym("i64"), vec![sym("umulh"), sym("mv"), sym("ehi")]],
                            vec![sym("rm"), sym("i64"), vec![sym("+"), sym("rl"), vec![sym("umulh"), sym("mv"), sym("elo")]]],
                            vec![
                                sym("vr"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("shr"), sym("rm"), sym("jj")],
                                    vec![
                                        sym("shl"),
                                        vec![sym("+"), sym("rh"), vec![sym("select"), vec![sym("u<"), sym("rm"), sym("rl")], 1, 0]],
                                        sym("sh")
                                    ]
                                ]
                            ],
                            vec![sym("mp"), sym("i64"), vec![sym("+"), sym("mv"), 2]],
                            vec![sym("pl"), sym("i64"), vec![sym("*"), sym("mp"), sym("ehi")]],
                            vec![sym("ph"), sym("i64"), vec![sym("umulh"), sym("mp"), sym("ehi")]],
                            vec![sym("pm"), sym("i64"), vec![sym("+"), sym("pl"), vec![sym("umulh"), sym("mp"), sym("elo")]]],
                            vec![
                                sym("vp"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![
                                        sym("or"),
                                        vec![sym("shr"), sym("pm"), sym("jj")],
                                        vec![
                                            sym("shl"),
                                            vec![sym("+"), sym("ph"), vec![sym("select"), vec![sym("u<"), sym("pm"), sym("pl")], 1, 0]],
                                            sym("sh")
                                        ]
                                    ],
                                    vec![sym("and"), vec![sym("shr"), sym("jf"), 12], 1]
                                ]
                            ],
                            vec![
                                sym("mn"),
                                sym("i64"),
                                vec![sym("-"), sym("mv"), vec![sym("+"), 1, vec![sym("and"), vec![sym("shr"), sym("jf"), 13], 1]]]
                            ],
                            vec![sym("nl"), sym("i64"), vec![sym("*"), sym("mn"), sym("ehi")]],
                            vec![sym("nh"), sym("i64"), vec![sym("umulh"), sym("mn"), sym("ehi")]],
                            vec![sym("nm"), sym("i64"), vec![sym("+"), sym("nl"), vec![sym("umulh"), sym("mn"), sym("elo")]]]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1n_ryu_shorten",
                            sym("vr"),
                            sym("vp"),
                            vec![
                                sym("or"),
                                vec![sym("shr"), sym("nm"), sym("jj")],
                                vec![
                                    sym("shl"),
                                    vec![sym("+"), sym("nh"), vec![sym("select"), vec![sym("u<"), sym("nm"), sym("nl")], 1, 0]],
                                    sym("sh")
                                ]
                            ],
                            sym("jf"),
                            sym("buf")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ryu",
            vec![vec![sym("abs_bits"), sym("i64")], vec![sym("sign"), sym("i64")], vec![sym("buf"), sym("ptr")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("ieee_exp"), sym("i64"), vec![sym("shr"), sym("abs_bits"), 52]],
                    vec![sym("ieee_mant"), sym("i64"), vec![sym("and"), sym("abs_bits"), 4503599627370495]],
                    vec![
                        sym("m2"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![sym("=="), sym("ieee_exp"), 0],
                            sym("ieee_mant"),
                            vec![sym("or"), sym("ieee_mant"), 4503599627370496]
                        ]
                    ],
                    vec![
                        sym("e2"),
                        sym("i64"),
                        vec![sym("-"), vec![sym("select"), vec![sym("=="), sym("ieee_exp"), 0], 1, sym("ieee_exp")], 1077]
                    ],
                    vec![
                        sym("mm_shift"),
                        sym("i64"),
                        vec![
                            sym("select"),
                            vec![sym("or"), vec![sym("!="), sym("ieee_mant"), 0], vec![sym("u<="), sym("ieee_exp"), 1]],
                            1,
                            0
                        ]
                    ],
                    vec![sym("even"), sym("i64"), vec![sym("xor"), vec![sym("and"), sym("ieee_mant"), 1], 1]],
                    vec![sym("mv"), sym("i64"), vec![sym("shl"), sym("m2"), 2]],
                    vec![sym("ix"), sym("i64"), 0],
                    vec![
                        sym("jf"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            vec![sym("shl"), sym("sign"), 8],
                            vec![sym("or"), vec![sym("shl"), sym("even"), 9], vec![sym("shl"), sym("mm_shift"), 13]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("e2"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("q"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![sym("shr"), vec![sym("*"), sym("e2"), 78913], 18],
                                    vec![sym("select"), vec![sym(">"), sym("e2"), 3], 1, 0]
                                ]
                            ]
                        ],
                        vec![sym("set!"), sym("ix"), sym("q")],
                        vec![
                            sym("set!"),
                            sym("jf"),
                            vec![
                                sym("or"),
                                sym("jf"),
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("+"),
                                        vec![
                                            sym("-"),
                                            vec![sym("+"), vec![sym("shr"), vec![sym("*"), sym("q"), 1217359], 19], sym("q")],
                                            sym("e2")
                                        ],
                                        61
                                    ],
                                    vec![sym("shl"), sym("q"), 16]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("q"), 21],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("dp"),
                                        sym("ptr"),
                                        vec![
                                            sym("ptr+"),
                                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_w1n_p5div"]]],
                                            vec![sym("shl"), sym("q"), 4]
                                        ]
                                    ],
                                    vec![sym("inv"), sym("i64"), vec![sym("load"), sym("i64"), sym("dp"), 0]],
                                    vec![sym("lim"), sym("i64"), vec![sym("load"), sym("i64"), sym("dp"), 8]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), vec![sym("*"), sym("mv"), -3689348814741910323], 3689348814741910323],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<="), vec![sym("*"), sym("mv"), sym("inv")], sym("lim")],
                                        vec![sym("set!"), sym("jf"), vec![sym("or"), sym("jf"), 1024]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("even"), 0],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("u<="),
                                                vec![sym("*"), vec![sym("-"), sym("mv"), vec![sym("+"), 1, sym("mm_shift")]], sym("inv")],
                                                sym("lim")
                                            ],
                                            vec![sym("set!"), sym("jf"), vec![sym("or"), sym("jf"), 2048]]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<="), vec![sym("*"), vec![sym("+"), sym("mv"), 2], sym("inv")], sym("lim")],
                                            vec![sym("set!"), sym("jf"), vec![sym("or"), sym("jf"), 4096]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ae2"), sym("i64"), vec![sym("-"), 0, sym("e2")]],
                            vec![
                                sym("q"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![sym("shr"), vec![sym("*"), sym("ae2"), 732923], 20],
                                    vec![sym("select"), vec![sym(">"), sym("ae2"), 1], 1, 0]
                                ]
                            ],
                            vec![sym("ii"), sym("i64"), vec![sym("-"), sym("ae2"), sym("q")]]
                        ],
                        vec![sym("set!"), sym("ix"), sym("ii")],
                        vec![
                            sym("set!"),
                            sym("jf"),
                            vec![
                                sym("or"),
                                sym("jf"),
                                vec![
                                    sym("or"),
                                    vec![
                                        sym("+"),
                                        vec![sym("-"), sym("q"), vec![sym("shr"), vec![sym("*"), sym("ii"), 1217359], 19]],
                                        60
                                    ],
                                    vec![sym("shl"), vec![sym("+"), sym("q"), sym("e2")], 16]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<="), sym("q"), 1],
                            vec![
                                sym("set!"),
                                sym("jf"),
                                vec![sym("or"), sym("jf"), vec![sym("select"), vec![sym("!="), sym("even"), 0], 3072, 5120]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("q"), 63],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), vec![sym("and"), sym("mv"), vec![sym("-"), vec![sym("shl"), 1, sym("q")], 1]], 0],
                                    vec![sym("set!"), sym("jf"), vec![sym("or"), sym("jf"), 1024]]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let-mv"),
                    vec![vec![sym("elo"), sym("i64")], vec![sym("ehi"), sym("i64")]],
                    vec![
                        sym("call"),
                        "rt_ryu_ent_mv",
                        sym("ix"),
                        vec![sym("select"), vec![sym(">="), sym("e2"), 0], 1, 0]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("jj"), sym("i64"), vec![sym("and"), sym("jf"), 63]],
                            vec![sym("sh"), sym("i64"), vec![sym("-"), 64, sym("jj")]],
                            vec![sym("rl"), sym("i64"), vec![sym("*"), sym("mv"), sym("ehi")]],
                            vec![sym("rh"), sym("i64"), vec![sym("umulh"), sym("mv"), sym("ehi")]],
                            vec![sym("rm"), sym("i64"), vec![sym("+"), sym("rl"), vec![sym("umulh"), sym("mv"), sym("elo")]]],
                            vec![
                                sym("vr"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    vec![sym("shr"), sym("rm"), sym("jj")],
                                    vec![
                                        sym("shl"),
                                        vec![sym("+"), sym("rh"), vec![sym("select"), vec![sym("u<"), sym("rm"), sym("rl")], 1, 0]],
                                        sym("sh")
                                    ]
                                ]
                            ],
                            vec![sym("mp"), sym("i64"), vec![sym("+"), sym("mv"), 2]],
                            vec![sym("pl"), sym("i64"), vec![sym("*"), sym("mp"), sym("ehi")]],
                            vec![sym("ph"), sym("i64"), vec![sym("umulh"), sym("mp"), sym("ehi")]],
                            vec![sym("pm"), sym("i64"), vec![sym("+"), sym("pl"), vec![sym("umulh"), sym("mp"), sym("elo")]]],
                            vec![
                                sym("vp"),
                                sym("i64"),
                                vec![
                                    sym("-"),
                                    vec![
                                        sym("or"),
                                        vec![sym("shr"), sym("pm"), sym("jj")],
                                        vec![
                                            sym("shl"),
                                            vec![sym("+"), sym("ph"), vec![sym("select"), vec![sym("u<"), sym("pm"), sym("pl")], 1, 0]],
                                            sym("sh")
                                        ]
                                    ],
                                    vec![sym("and"), vec![sym("shr"), sym("jf"), 12], 1]
                                ]
                            ],
                            vec![
                                sym("mn"),
                                sym("i64"),
                                vec![sym("-"), sym("mv"), vec![sym("+"), 1, vec![sym("and"), vec![sym("shr"), sym("jf"), 13], 1]]]
                            ],
                            vec![sym("nl"), sym("i64"), vec![sym("*"), sym("mn"), sym("ehi")]],
                            vec![sym("nh"), sym("i64"), vec![sym("umulh"), sym("mn"), sym("ehi")]],
                            vec![sym("nm"), sym("i64"), vec![sym("+"), sym("nl"), vec![sym("umulh"), sym("mn"), sym("elo")]]]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1n_ryu_shorten",
                            sym("vr"),
                            sym("vp"),
                            vec![
                                sym("or"),
                                vec![sym("shr"), sym("nm"), sym("jj")],
                                vec![
                                    sym("shl"),
                                    vec![sym("+"), sym("nh"), vec![sym("select"), vec![sym("u<"), sym("nm"), sym("nl")], 1, 0]],
                                    sym("sh")
                                ]
                            ],
                            sym("jf"),
                            sym("buf")
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Frameless zero-divq Ryu digit emitters (vr < 10^8 positional + scientific) as one static quoted bundle (>= 128 cells).
/// Buffer contract: callers supply at least 7 bytes before `buf` and 28 bytes from `buf` onward (callers give 32) and vr < 10^17.
pub fn xa_air_rt_w1n_ryu_emit_fast_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_ryu_emit_digits",
            vec![
                vec![sym("vr"), sym("i64")],
                vec![sym("e10_tot"), sym("i64")],
                vec![sym("sign"), sym("i64")],
                vec![sym("buf"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>="), sym("vr"), 100000000],
                vec![sym("tailcall"), "rt_w1n_ryu_emit_long", sym("vr"), sym("e10_tot"), sym("sign"), sym("buf")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("olen"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("vr"), 10000],
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("vr"), 100],
                                vec![sym("select"), vec![sym("u<"), sym("vr"), 10], 1, 2],
                                vec![sym("select"), vec![sym("u<"), sym("vr"), 1000], 3, 4]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("vr"), 1000000],
                                vec![sym("select"), vec![sym("u<"), sym("vr"), 100000], 5, 6],
                                vec![sym("select"), vec![sym("u<"), sym("vr"), 10000000], 7, 8]
                            ]
                        ]
                    ],
                    vec![sym("exp"), sym("i64"), vec![sym("-"), vec![sym("+"), sym("e10_tot"), sym("olen")], 1]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), vec![sym("+"), sym("exp"), 4], 19],
                    vec![
                        sym("tailcall"),
                        "rt_w1n_ryu_emit_sci",
                        sym("vr"),
                        sym("olen"),
                        sym("exp"),
                        sym("sign"),
                        sym("buf")
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("p"), sym("ptr"), vec![sym("ptr+"), sym("buf"), sym("sign")]],
                        vec![sym("sw_h"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("vr"), 109951163], 40]],
                        vec![
                            sym("sw_v"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                sym("sw_h"),
                                vec![sym("shl"), vec![sym("-"), sym("vr"), vec![sym("*"), sym("sw_h"), 10000]], 32]
                            ]
                        ],
                        vec![
                            sym("sw_t"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("sw_v"), 10486], 20], 545460846719]
                        ],
                        vec![
                            sym("sw_w"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("shl"), sym("sw_v"), 16], vec![sym("*"), sym("sw_t"), -6553599]]
                        ],
                        vec![
                            sym("sw_d"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("sw_w"), 103], 10], 4222189076152335]
                        ],
                        vec![
                            sym("sw_o"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("shl"), sym("sw_w"), 8], vec![sym("*"), sym("sw_d"), -2559]],
                                3472328296227680304
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("exp"), 15],
                        vec![
                            sym("let"),
                            vec![vec![sym("int_d"), sym("i64"), vec![sym("+"), sym("exp"), 1]]],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("olen"), sym("int_d")],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("p"), vec![sym("-"), sym("olen"), 8], sym("sw_o")],
                                    vec![sym("store"), sym("i64"), sym("p"), sym("olen"), 3472328296227680304],
                                    vec![sym("store"), sym("i64"), sym("p"), vec![sym("+"), sym("olen"), 8], 3472328296227680304],
                                    vec![sym("store"), sym("i16"), sym("p"), sym("int_d"), vec![sym("trunc"), sym("i16"), 12334]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("sign"), 0],
                                        vec![sym("store"), sym("i8"), sym("buf"), 0, vec![sym("trunc"), sym("i8"), 45]]
                                    ],
                                    vec![sym("ret"), vec![sym("+"), vec![sym("+"), sym("sign"), sym("int_d")], 2]]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d0"),
                                            sym("i64"),
                                            vec![sym("shr"), sym("sw_o"), vec![sym("shl"), vec![sym("-"), 8, sym("olen")], 3]]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("p"), 0, sym("d0")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("p"),
                                        vec![sym("+"), sym("int_d"), 1],
                                        vec![sym("shr"), sym("d0"), vec![sym("shl"), sym("int_d"), 3]]
                                    ],
                                    vec![sym("store"), sym("i8"), sym("p"), sym("int_d"), vec![sym("trunc"), sym("i8"), 46]],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("sign"), 0],
                                        vec![sym("store"), sym("i8"), sym("buf"), 0, vec![sym("trunc"), sym("i8"), 45]]
                                    ],
                                    vec![sym("ret"), vec![sym("+"), vec![sym("+"), sym("sign"), sym("olen")], 1]]
                                ]
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("p"), 0, 3472328296227680304],
                            vec![
                                sym("store"),
                                sym("i64"),
                                sym("p"),
                                vec![sym("-"), vec![sym("-"), vec![sym("+"), sym("olen"), 1], sym("exp")], 8],
                                sym("sw_o")
                            ],
                            vec![sym("store"), sym("i16"), sym("p"), 0, vec![sym("trunc"), sym("i16"), 11824]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("sign"), 0],
                                vec![sym("store"), sym("i8"), sym("buf"), 0, vec![sym("trunc"), sym("i8"), 45]]
                            ],
                            vec![
                                sym("ret"),
                                vec![sym("-"), vec![sym("+"), vec![sym("+"), sym("sign"), sym("olen")], 1], sym("exp")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_ryu_emit_sci",
            vec![
                vec![sym("vr"), sym("i64")],
                vec![sym("olen"), sym("i64")],
                vec![sym("exp"), sym("i64")],
                vec![sym("sign"), sym("i64")],
                vec![sym("buf"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("ptr+"), sym("buf"), sym("sign")]],
                    vec![sym("kk"), sym("i64"), vec![sym("select"), vec![sym("=="), sym("olen"), 1], 2, sym("olen")]],
                    vec![
                        sym("xx"),
                        sym("i64"),
                        vec![sym("select"), vec![sym("=="), sym("olen"), 1], vec![sym("*"), sym("vr"), 10], sym("vr")]
                    ],
                    vec![
                        sym("aexp"),
                        sym("i64"),
                        vec![sym("select"), vec![sym("<"), sym("exp"), 0], vec![sym("-"), 0, sym("exp")], sym("exp")]
                    ],
                    vec![
                        sym("ew"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            101,
                            vec![sym("shl"), vec![sym("select"), vec![sym("<"), sym("exp"), 0], 45, 43], 8]
                        ]
                    ],
                    vec![sym("el"), sym("i64"), 3]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("aexp"), 10],
                    vec![
                        sym("set!"),
                        sym("ew"),
                        vec![sym("or"), sym("ew"), vec![sym("shl"), vec![sym("+"), sym("aexp"), 48], 16]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("aexp"), 100],
                        vec![
                            sym("let"),
                            vec![vec![true, sym("i64"), vec![sym("shr"), vec![sym("*"), sym("aexp"), 103], 10]]],
                            vec![
                                sym("set!"),
                                sym("ew"),
                                vec![
                                    sym("or"),
                                    sym("ew"),
                                    vec![
                                        sym("or"),
                                        vec![sym("shl"), vec![sym("+"), true, 48], 16],
                                        vec![sym("shl"), vec![sym("+"), vec![sym("-"), sym("aexp"), vec![sym("*"), true, 10]], 48], 24]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("el"), 4]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("h"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("aexp"), 5243], 19]],
                                vec![sym("r"), sym("i64"), vec![sym("-"), sym("aexp"), vec![sym("*"), sym("h"), 100]]],
                                vec![true, sym("i64"), vec![sym("shr"), vec![sym("*"), sym("r"), 103], 10]]
                            ],
                            vec![
                                sym("set!"),
                                sym("ew"),
                                vec![
                                    sym("or"),
                                    sym("ew"),
                                    vec![
                                        sym("or"),
                                        vec![sym("shl"), vec![sym("+"), sym("h"), 48], 16],
                                        vec![
                                            sym("or"),
                                            vec![sym("shl"), vec![sym("+"), true, 48], 24],
                                            vec![sym("shl"), vec![sym("+"), vec![sym("-"), sym("r"), vec![sym("*"), true, 10]], 48], 32]
                                        ]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("el"), 5]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("rx"), sym("i64"), sym("xx")],
                        vec![sym("rk"), sym("i64"), sym("kk")],
                        vec![sym("re"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), sym("kk"), 1]]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("rk"), 0],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("q"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("umulh"), sym("rx"), -6067343680855748867], 26]
                                ],
                                vec![sym("rr"), sym("i64"), vec![sym("-"), sym("rx"), vec![sym("*"), sym("q"), 100000000]]],
                                vec![sym("sw_h"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("rr"), 109951163], 40]],
                                vec![
                                    sym("sw_v"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        sym("sw_h"),
                                        vec![sym("shl"), vec![sym("-"), sym("rr"), vec![sym("*"), sym("sw_h"), 10000]], 32]
                                    ]
                                ],
                                vec![
                                    sym("sw_t"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("sw_v"), 10486], 20], 545460846719]
                                ],
                                vec![
                                    sym("sw_w"),
                                    sym("i64"),
                                    vec![sym("+"), vec![sym("shl"), sym("sw_v"), 16], vec![sym("*"), sym("sw_t"), -6553599]]
                                ],
                                vec![
                                    sym("sw_d"),
                                    sym("i64"),
                                    vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("sw_w"), 103], 10], 4222189076152335]
                                ],
                                vec![
                                    sym("dw"),
                                    sym("i64"),
                                    vec![
                                        sym("+"),
                                        vec![sym("+"), vec![sym("shl"), sym("sw_w"), 8], vec![sym("*"), sym("sw_d"), -2559]],
                                        3472328296227680304
                                    ]
                                ]
                            ],
                            vec![sym("store"), sym("i64"), sym("re"), -8, sym("dw")],
                            vec![sym("set!"), sym("rx"), sym("q")],
                            vec![sym("set!"), sym("re"), vec![sym("ptr+"), sym("re"), -8]],
                            vec![sym("set!"), sym("rk"), vec![sym("-"), sym("rk"), 8]]
                        ]
                    ]
                ],
                vec![
                    sym("store"),
                    sym("i16"),
                    sym("p"),
                    0,
                    vec![
                        sym("trunc"),
                        sym("i16"),
                        vec![sym("or"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 1]], 11776]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("p"), vec![sym("+"), sym("kk"), 1], sym("ew")],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("sign"), 0],
                    vec![sym("store"), sym("i8"), sym("buf"), 0, vec![sym("trunc"), sym("i8"), 45]]
                ],
                vec![
                    sym("ret"),
                    vec![sym("+"), vec![sym("+"), vec![sym("+"), sym("sign"), sym("kk")], 1], sym("el")]
                ]
            ]
        ]
    ]
}

/// Loop-free, zero-divq, zero-readback positional Ryu formatters for 9..16 digit (rt_w1n_ryu_emit_long) and 17-digit
/// (rt_w1n_ryu_emit_d17) values as one static quoted bundle (>= 128 cells, eliminating store-to-load forwarding stalls).
pub fn xa_air_rt_w1n_ryu_emit_long_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1n_ryu_emit_long",
            vec![
                vec![sym("vr"), sym("i64")],
                vec![sym("e10_tot"), sym("i64")],
                vec![sym("sign"), sym("i64")],
                vec![sym("buf"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("hi"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("umulh"), sym("vr"), -6067343680855748867], 26]
                    ],
                    vec![sym("lo"), sym("i64"), vec![sym("-"), sym("vr"), vec![sym("*"), sym("hi"), 100000000]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("hi"), 100000000],
                    vec![
                        sym("tailcall"),
                        "rt_w1n_ryu_emit_d17",
                        sym("vr"),
                        sym("hi"),
                        sym("lo"),
                        sym("e10_tot"),
                        sym("sign"),
                        sym("buf")
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("hi_len"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("hi"), 10000],
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), sym("hi"), 100],
                                    vec![sym("select"), vec![sym("u<"), sym("hi"), 10], 1, 2],
                                    vec![sym("select"), vec![sym("u<"), sym("hi"), 1000], 3, 4]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("u<"), sym("hi"), 1000000],
                                    vec![sym("select"), vec![sym("u<"), sym("hi"), 100000], 5, 6],
                                    vec![sym("select"), vec![sym("u<"), sym("hi"), 10000000], 7, 8]
                                ]
                            ]
                        ],
                        vec![sym("olen"), sym("i64"), vec![sym("+"), sym("hi_len"), 8]],
                        vec![sym("exp"), sym("i64"), vec![sym("-"), vec![sym("+"), sym("e10_tot"), sym("olen")], 1]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>="), vec![sym("+"), sym("exp"), 4], 19],
                        vec![
                            sym("tailcall"),
                            "rt_w1n_ryu_emit_sci",
                            sym("vr"),
                            sym("olen"),
                            sym("exp"),
                            sym("sign"),
                            sym("buf")
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("p"), sym("ptr"), vec![sym("ptr+"), sym("buf"), sym("sign")]],
                            vec![sym("h1"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("hi"), 109951163], 40]],
                            vec![
                                sym("hv"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    sym("h1"),
                                    vec![sym("shl"), vec![sym("-"), sym("hi"), vec![sym("*"), sym("h1"), 10000]], 32]
                                ]
                            ],
                            vec![
                                sym("ht"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("hv"), 10486], 20], 545460846719]
                            ],
                            vec![
                                sym("hw"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("shl"), sym("hv"), 16], vec![sym("*"), sym("ht"), -6553599]]
                            ],
                            vec![
                                sym("hd"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("hw"), 103], 10], 4222189076152335]
                            ],
                            vec![
                                sym("sw_hi"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("shl"), sym("hw"), 8], vec![sym("*"), sym("hd"), -2559]],
                                    3472328296227680304
                                ]
                            ],
                            vec![
                                sym("d_hi"),
                                sym("i64"),
                                vec![sym("shr"), sym("sw_hi"), vec![sym("shl"), vec![sym("-"), 8, sym("hi_len")], 3]]
                            ],
                            vec![sym("l1"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("lo"), 109951163], 40]],
                            vec![
                                sym("lv"),
                                sym("i64"),
                                vec![
                                    sym("or"),
                                    sym("l1"),
                                    vec![sym("shl"), vec![sym("-"), sym("lo"), vec![sym("*"), sym("l1"), 10000]], 32]
                                ]
                            ],
                            vec![
                                sym("lt"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("lv"), 10486], 20], 545460846719]
                            ],
                            vec![
                                sym("lw"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("shl"), sym("lv"), 16], vec![sym("*"), sym("lt"), -6553599]]
                            ],
                            vec![
                                sym("ld"),
                                sym("i64"),
                                vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("lw"), 103], 10], 4222189076152335]
                            ],
                            vec![
                                sym("sw_lo"),
                                sym("i64"),
                                vec![
                                    sym("+"),
                                    vec![sym("+"), vec![sym("shl"), sym("lw"), 8], vec![sym("*"), sym("ld"), -2559]],
                                    3472328296227680304
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("exp"), 15],
                            vec![
                                sym("let"),
                                vec![vec![sym("int_d"), sym("i64"), vec![sym("+"), sym("exp"), 1]]],
                                vec![
                                    sym("if"),
                                    vec![sym("u<="), sym("olen"), sym("int_d")],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), sym("p"), 0, sym("d_hi")],
                                        vec![sym("store"), sym("i64"), sym("p"), sym("hi_len"), sym("sw_lo")],
                                        vec![sym("store"), sym("i64"), sym("p"), sym("olen"), 3472328296227680304],
                                        vec![sym("store"), sym("i16"), sym("p"), sym("int_d"), vec![sym("trunc"), sym("i16"), 12334]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("sign"), 0],
                                            vec![sym("store"), sym("i8"), sym("buf"), 0, vec![sym("trunc"), sym("i8"), 45]]
                                        ],
                                        vec![sym("ret"), vec![sym("+"), vec![sym("+"), sym("sign"), sym("int_d")], 2]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("store"), sym("i64"), sym("p"), 0, sym("d_hi")],
                                        vec![
                                            sym("if"),
                                            vec![sym("u<="), sym("int_d"), sym("hi_len")],
                                            vec![
                                                sym("progn"),
                                                vec![
                                                    sym("if"),
                                                    vec![sym("u<"), sym("int_d"), sym("hi_len")],
                                                    vec![
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("p"),
                                                        vec![sym("+"), sym("int_d"), 1],
                                                        vec![sym("shr"), sym("d_hi"), vec![sym("shl"), sym("int_d"), 3]]
                                                    ]
                                                ],
                                                vec![sym("store"), sym("i64"), sym("p"), vec![sym("+"), sym("hi_len"), 1], sym("sw_lo")]
                                            ],
                                            vec![
                                                sym("progn"),
                                                vec![sym("store"), sym("i64"), sym("p"), sym("hi_len"), sym("sw_lo")],
                                                vec![
                                                    sym("store"),
                                                    sym("i64"),
                                                    sym("p"),
                                                    vec![sym("+"), sym("int_d"), 1],
                                                    vec![sym("shr"), sym("sw_lo"), vec![sym("shl"), vec![sym("-"), sym("int_d"), sym("hi_len")], 3]]
                                                ]
                                            ]
                                        ],
                                        vec![sym("store"), sym("i8"), sym("p"), sym("int_d"), vec![sym("trunc"), sym("i8"), 46]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("sign"), 0],
                                            vec![sym("store"), sym("i8"), sym("buf"), 0, vec![sym("trunc"), sym("i8"), 45]]
                                        ],
                                        vec![sym("ret"), vec![sym("+"), vec![sym("+"), sym("sign"), sym("olen")], 1]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("store"), sym("i64"), sym("p"), 0, 3472328296227680304],
                                vec![sym("store"), sym("i64"), sym("p"), vec![sym("-"), 1, sym("exp")], sym("d_hi")],
                                vec![
                                    sym("store"),
                                    sym("i64"),
                                    sym("p"),
                                    vec![sym("+"), vec![sym("-"), 1, sym("exp")], sym("hi_len")],
                                    sym("sw_lo")
                                ],
                                vec![sym("store"), sym("i16"), sym("p"), 0, vec![sym("trunc"), sym("i16"), 11824]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("sign"), 0],
                                    vec![sym("store"), sym("i8"), sym("buf"), 0, vec![sym("trunc"), sym("i8"), 45]]
                                ],
                                vec![
                                    sym("ret"),
                                    vec![sym("-"), vec![sym("+"), vec![sym("+"), sym("sign"), sym("olen")], 1], sym("exp")]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_ryu_emit_d17",
            vec![
                vec![sym("vr"), sym("i64")],
                vec![sym("q1"), sym("i64")],
                vec![sym("r0"), sym("i64")],
                vec![sym("e10_tot"), sym("i64")],
                vec![sym("sign"), sym("i64")],
                vec![sym("buf"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("exp"), sym("i64"), vec![sym("+"), sym("e10_tot"), 16]]],
                vec![
                    sym("if"),
                    vec![sym("u>="), vec![sym("+"), sym("exp"), 4], 19],
                    vec![sym("tailcall"), "rt_w1n_ryu_emit_sci", sym("vr"), 17, sym("exp"), sym("sign"), sym("buf")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("p"), sym("ptr"), vec![sym("ptr+"), sym("buf"), sym("sign")]],
                        vec![
                            sym("d0"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("q1"), -6067343680855748867], 26]
                        ],
                        vec![sym("r1"), sym("i64"), vec![sym("-"), sym("q1"), vec![sym("*"), sym("d0"), 100000000]]],
                        vec![sym("m1"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("r1"), 109951163], 40]],
                        vec![
                            sym("mv"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                sym("m1"),
                                vec![sym("shl"), vec![sym("-"), sym("r1"), vec![sym("*"), sym("m1"), 10000]], 32]
                            ]
                        ],
                        vec![
                            sym("mt"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("mv"), 10486], 20], 545460846719]
                        ],
                        vec![
                            sym("mw"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("shl"), sym("mv"), 16], vec![sym("*"), sym("mt"), -6553599]]
                        ],
                        vec![
                            sym("md"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("mw"), 103], 10], 4222189076152335]
                        ],
                        vec![
                            sym("sw_mid"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("shl"), sym("mw"), 8], vec![sym("*"), sym("md"), -2559]],
                                3472328296227680304
                            ]
                        ],
                        vec![sym("l1"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("r0"), 109951163], 40]],
                        vec![
                            sym("lv"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                sym("l1"),
                                vec![sym("shl"), vec![sym("-"), sym("r0"), vec![sym("*"), sym("l1"), 10000]], 32]
                            ]
                        ],
                        vec![
                            sym("lt"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("lv"), 10486], 20], 545460846719]
                        ],
                        vec![
                            sym("lw"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("shl"), sym("lv"), 16], vec![sym("*"), sym("lt"), -6553599]]
                        ],
                        vec![
                            sym("ld"),
                            sym("i64"),
                            vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("lw"), 103], 10], 4222189076152335]
                        ],
                        vec![
                            sym("sw_lo"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                vec![sym("+"), vec![sym("shl"), sym("lw"), 8], vec![sym("*"), sym("ld"), -2559]],
                                3472328296227680304
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("exp"), 15],
                        vec![
                            sym("let"),
                            vec![vec![sym("int_d"), sym("i64"), vec![sym("+"), sym("exp"), 1]]],
                            vec![
                                sym("store"),
                                sym("i8"),
                                sym("p"),
                                0,
                                vec![sym("trunc"), sym("i8"), vec![sym("+"), sym("d0"), 48]]
                            ],
                            vec![sym("store"), sym("i64"), sym("p"), 1, sym("sw_mid")],
                            vec![
                                sym("if"),
                                vec![sym("u<="), sym("int_d"), 9],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("mid_k"), sym("i64"), vec![sym("-"), sym("int_d"), 1]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("u<"), sym("mid_k"), 8],
                                        vec![
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            vec![sym("+"), sym("int_d"), 1],
                                            vec![sym("shr"), sym("sw_mid"), vec![sym("shl"), sym("mid_k"), 3]]
                                        ]
                                    ],
                                    vec![sym("store"), sym("i64"), sym("p"), 10, sym("sw_lo")]
                                ],
                                vec![
                                    sym("progn"),
                                    vec![sym("store"), sym("i64"), sym("p"), 9, sym("sw_lo")],
                                    vec![
                                        sym("store"),
                                        sym("i64"),
                                        sym("p"),
                                        vec![sym("+"), sym("int_d"), 1],
                                        vec![sym("shr"), sym("sw_lo"), vec![sym("shl"), vec![sym("-"), sym("int_d"), 9], 3]]
                                    ]
                                ]
                            ],
                            vec![sym("store"), sym("i8"), sym("p"), sym("int_d"), vec![sym("trunc"), sym("i8"), 46]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("sign"), 0],
                                vec![sym("store"), sym("i8"), sym("buf"), 0, vec![sym("trunc"), sym("i8"), 45]]
                            ],
                            vec![sym("ret"), vec![sym("+"), sym("sign"), 18]]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("store"), sym("i64"), sym("p"), 0, 3472328296227680304],
                            vec![
                                sym("store"),
                                sym("i8"),
                                sym("p"),
                                vec![sym("-"), 1, sym("exp")],
                                vec![sym("trunc"), sym("i8"), vec![sym("+"), sym("d0"), 48]]
                            ],
                            vec![sym("store"), sym("i64"), sym("p"), vec![sym("-"), 2, sym("exp")], sym("sw_mid")],
                            vec![sym("store"), sym("i64"), sym("p"), vec![sym("-"), 10, sym("exp")], sym("sw_lo")],
                            vec![sym("store"), sym("i16"), sym("p"), 0, vec![sym("trunc"), sym("i16"), 11824]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("sign"), 0],
                                vec![sym("store"), sym("i8"), sym("buf"), 0, vec![sym("trunc"), sym("i8"), 45]]
                            ],
                            vec![sym("ret"), vec![sym("-"), vec![sym("+"), sym("sign"), 18], sym("exp")]]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Emit one binary f64 operation. The common fixnum/boxed-f64 pair needs no calls
/// to the coercer; cold cases still perform the original left-to-right coercions.
pub fn xa_air_rt_w1n_f64_binop(name: Val, slow_name: Val, op: Val, pred: Val) -> Val {
    let apply_op = if al_truthy(&(pred)) {
        vec![sym("ret"), vec![sym("if"), vec![op, sym("fa"), sym("fb")], vec![sym("true")], vec![None]]]
    } else {
        vec![sym("tailcall"), "rt_f64_box", vec![op, sym("fa"), sym("fb")]]
    };
    vec![
        vec![
            sym("routine"),
            name,
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("fa"), sym("f64"), vec![sym("f"), 0.0]],
                        vec![sym("fb"), sym("f64"), vec![sym("f"), 0.0]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("wa"), 7], 0],
                        vec![sym("set!"), sym("fa"), vec![sym("i64->f64"), vec![sym("sar"), sym("wa"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), sym("wa"), 7], 5],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 0],
                                        248
                                    ],
                                    216
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("fa"),
                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 8]
                            ],
                            vec![sym("tailcall"), slow_name, sym("a"), sym("b")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("and"), sym("wb"), 7], 0],
                        vec![sym("set!"), sym("fb"), vec![sym("i64->f64"), vec![sym("sar"), sym("wb"), 3]]],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("=="), vec![sym("and"), sym("wb"), 7], 5],
                                vec![
                                    sym("=="),
                                    vec![
                                        sym("and"),
                                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 0],
                                        248
                                    ],
                                    216
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("fb"),
                                vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 8]
                            ],
                            vec![sym("tailcall"), slow_name, sym("a"), sym("b")]
                        ]
                    ],
                    apply_op
                ]
            ]
        ],
        vec![
            sym("routine"),
            slow_name,
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("fa"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("a")]],
                    vec![sym("fb"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("b")]]
                ],
                apply_op
            ]
        ]
    ]
}

/// Keep the arithmetic and ordered predicates on the same dispatch path.
pub fn xa_air_rt_w1n_f64_binops() -> Val {
    append(
        xa_air_rt_w1n_f64_binop("rt_b_f64_add", "rt_w1n_f64_add_slow", sym("fadd"), None),
        append(
            xa_air_rt_w1n_f64_binop("rt_b_f64_sub", "rt_w1n_f64_sub_slow", sym("fsub"), None),
            append(
                xa_air_rt_w1n_f64_binop("rt_b_f64_mul", "rt_w1n_f64_mul_slow", sym("fmul"), None),
                append(
                    xa_air_rt_w1n_f64_binop("rt_b_f64_div", "rt_w1n_f64_div_slow", sym("fdiv"), None),
                    append(
                        xa_air_rt_w1n_f64_binop("rt_b_f64_lt", "rt_w1n_f64_lt_slow", sym("f<"), true),
                        append(
                            xa_air_rt_w1n_f64_binop("rt_b_f64_gt", "rt_w1n_f64_gt_slow", sym("f>"), true),
                            xa_air_rt_w1n_f64_binop("rt_b_f64_eq", "rt_w1n_f64_eq_slow", sym("f=="), true)
                        )
                    )
                )
            )
        )
    )
}

/// Alien-S statement writing the 8 decimal digits of r (< 10^8) directly to `dst` in one 8-byte SWAR8 store
/// (zero table loads, zero 16-bit load-masking, zero umulh, zero spills).
pub fn xa_air_rt_w1n_store_d8_stmt(r: Val, tbl_i: Val, dst: Val, off: Val) -> Val {
    vec![
        sym("let*"),
        xa_air_rt_w1n_swar8_binds(r, sym("d8_w")),
        vec![sym("store"), sym("i64"), dst, off, sym("d8_w")]
    ]
}

/// Alien-S statement writing the 1..4 decimal digits of x (1 <= x < 10000) directly to `dst` via i8/i16 table stores.
pub fn xa_air_rt_w1n_store_d4_stmt(x: Val, tbl_i: Val, dst: Val) -> Val {
    vec![
        sym("if"),
        vec![sym("u<"), x, 100],
        vec![
            sym("if"),
            vec![sym("u<"), x, 10],
            vec![sym("store"), sym("i8"), dst, 0, vec![sym("trunc"), sym("i8"), vec![sym("+"), x, 48]]],
            vec![
                sym("store"),
                sym("i16"),
                dst,
                0,
                vec![
                    sym("load"),
                    sym("i16"),
                    vec![sym("i64->ptr"), vec![sym("+"), tbl_i, vec![sym("shl"), x, 1]]],
                    0
                ]
            ]
        ],
        vec![
            sym("let*"),
            vec![
                vec![sym("d4_h"), sym("i64"), vec![sym("shr"), vec![sym("*"), x, 5243], 19]],
                vec![sym("d4_l"), sym("i64"), vec![sym("-"), x, vec![sym("*"), sym("d4_h"), 100]]]
            ],
            vec![
                sym("if"),
                vec![sym("u<"), sym("d4_h"), 10],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i8"),
                        dst,
                        0,
                        vec![sym("trunc"), sym("i8"), vec![sym("+"), sym("d4_h"), 48]]
                    ],
                    vec![
                        sym("store"),
                        sym("i16"),
                        dst,
                        1,
                        vec![
                            sym("load"),
                            sym("i16"),
                            vec![sym("i64->ptr"), vec![sym("+"), tbl_i, vec![sym("shl"), sym("d4_l"), 1]]],
                            0
                        ]
                    ]
                ],
                vec![
                    sym("progn"),
                    vec![
                        sym("store"),
                        sym("i16"),
                        dst,
                        0,
                        vec![
                            sym("load"),
                            sym("i16"),
                            vec![sym("i64->ptr"), vec![sym("+"), tbl_i, vec![sym("shl"), sym("d4_h"), 1]]],
                            0
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i16"),
                        dst,
                        2,
                        vec![
                            sym("load"),
                            sym("i16"),
                            vec![sym("i64->ptr"), vec![sym("+"), tbl_i, vec![sym("shl"), sym("d4_l"), 1]]],
                            0
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Frameless 5..8 digit integer formatter (positive and negative) straight into the nursery: uses the two-digit lookup
/// table for 5..6 digits (u < 1,000,000, guaranteed slen <= 7) and branchless SWAR8 for 7..8 digits (static quoted >= 128 cells).
pub fn xa_air_rt_w1n_fmt_u64_d8_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1n_fmt_u64_d8",
        vec![vec![sym("u"), sym("i64")], vec![sym("neg"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("if"),
            vec![sym("u<"), sym("u"), 1000000],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("tbl_i"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_digits100"]], 14]
                    ],
                    vec![sym("q"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("u"), 109951163], 40]],
                    vec![sym("r"), sym("i64"), vec![sym("-"), sym("u"), vec![sym("*"), sym("q"), 10000]]],
                    vec![sym("rhi"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("r"), 5243], 19]],
                    vec![sym("rlo"), sym("i64"), vec![sym("-"), sym("r"), vec![sym("*"), sym("rhi"), 100]]],
                    vec![
                        sym("lo4"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![
                                    sym("load"),
                                    sym("i16"),
                                    vec![sym("i64->ptr"), vec![sym("+"), sym("tbl_i"), vec![sym("shl"), sym("rhi"), 1]]],
                                    0
                                ]
                            ],
                            vec![
                                sym("shl"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i16"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tbl_i"), vec![sym("shl"), sym("rlo"), 1]]],
                                        0
                                    ]
                                ],
                                16
                            ]
                        ]
                    ],
                    vec![sym("out_d"), sym("i64"), 0],
                    vec![sym("slen"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("q"), 10],
                    vec![
                        sym("progn"),
                        vec![
                            sym("set!"),
                            sym("out_d"),
                            vec![sym("or"), vec![sym("+"), sym("q"), 48], vec![sym("shl"), sym("lo4"), 8]]
                        ],
                        vec![sym("set!"), sym("slen"), 5]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("set!"),
                            sym("out_d"),
                            vec![
                                sym("or"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i16"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("tbl_i"), vec![sym("shl"), sym("q"), 1]]],
                                        0
                                    ]
                                ],
                                vec![sym("shl"), sym("lo4"), 16]
                            ]
                        ],
                        vec![sym("set!"), sym("slen"), 6]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("neg"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("set!"), sym("out_d"), vec![sym("or"), vec![sym("shl"), sym("out_d"), 8], 45]],
                        vec![sym("set!"), sym("slen"), vec![sym("+"), sym("slen"), 1]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("end"), sym("i64"), vec![sym("+"), sym("hp"), 24]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym("u<"), sym("end"), sym("hp")],
                            vec![sym("u>"), sym("end"), vec![sym("hl-get")]]
                        ],
                        vec![sym("tailcall"), "rt_w1n_fmt_short_slow", sym("out_d"), sym("slen")]
                    ],
                    vec![sym("hp-set"), sym("end")],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]]],
                        vec![sym("store"), sym("i64"), sym("p"), 0, 6160],
                        vec![sym("store"), sym("i64"), sym("p"), 8, sym("slen")],
                        vec![sym("store"), sym("i64"), sym("p"), 16, sym("out_d")],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]]
                    ]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sw_h"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("u"), 109951163], 40]],
                    vec![
                        sym("sw_v"),
                        sym("i64"),
                        vec![
                            sym("or"),
                            sym("sw_h"),
                            vec![sym("shl"), vec![sym("-"), sym("u"), vec![sym("*"), sym("sw_h"), 10000]], 32]
                        ]
                    ],
                    vec![
                        sym("sw_t"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("sw_v"), 10486], 20], 545460846719]
                    ],
                    vec![
                        sym("sw_w"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("shl"), sym("sw_v"), 16], vec![sym("*"), sym("sw_t"), -6553599]]
                    ],
                    vec![
                        sym("sw_d"),
                        sym("i64"),
                        vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("sw_w"), 103], 10], 4222189076152335]
                    ],
                    vec![
                        sym("sw_o"),
                        sym("i64"),
                        vec![
                            sym("+"),
                            vec![sym("+"), vec![sym("shl"), sym("sw_w"), 8], vec![sym("*"), sym("sw_d"), -2559]],
                            3472328296227680304
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("u"), 10000000],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("digits"), sym("i64"), vec![sym("shr"), sym("sw_o"), 8]],
                            vec![sym("hp"), sym("i64"), vec![sym("hp-get")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("neg"), 0],
                            vec![
                                sym("let"),
                                vec![vec![sym("end"), sym("i64"), vec![sym("+"), sym("hp"), 24]]],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u<"), sym("end"), sym("hp")],
                                        vec![sym("u>"), sym("end"), vec![sym("hl-get")]]
                                    ],
                                    vec![sym("tailcall"), "rt_w1n_fmt_short_slow", sym("digits"), 7]
                                ],
                                vec![sym("hp-set"), sym("end")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]]],
                                    vec![sym("store"), sym("i64"), sym("p"), 0, 6160],
                                    vec![sym("store"), sym("i64"), sym("p"), 8, 7],
                                    vec![sym("store"), sym("i64"), sym("p"), 16, sym("digits")],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("out_d"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("digits"), 8], 45]],
                                    vec![sym("end"), sym("i64"), vec![sym("+"), sym("hp"), 32]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u<"), sym("end"), sym("hp")],
                                        vec![sym("u>"), sym("end"), vec![sym("hl-get")]]
                                    ],
                                    vec![sym("tailcall"), "rt_w1n_fmt_short_slow", sym("out_d"), 8]
                                ],
                                vec![sym("hp-set"), sym("end")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]]],
                                    vec![sym("store"), sym("i64"), sym("p"), 0, 8208],
                                    vec![sym("store"), sym("i64"), sym("p"), 8, 8],
                                    vec![sym("store"), sym("i64"), sym("p"), 16, sym("out_d")],
                                    vec![sym("store"), sym("i64"), sym("p"), 24, 0],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("end"), sym("i64"), vec![sym("+"), sym("hp"), 32]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("neg"), 0],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u<"), sym("end"), sym("hp")],
                                        vec![sym("u>"), sym("end"), vec![sym("hl-get")]]
                                    ],
                                    vec![sym("tailcall"), "rt_w1n_fmt_short_slow", sym("sw_o"), 8]
                                ],
                                vec![sym("hp-set"), sym("end")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]]],
                                    vec![sym("store"), sym("i64"), sym("p"), 0, 8208],
                                    vec![sym("store"), sym("i64"), sym("p"), 8, 8],
                                    vec![sym("store"), sym("i64"), sym("p"), 16, sym("sw_o")],
                                    vec![sym("store"), sym("i64"), sym("p"), 24, 0],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("u<"), sym("end"), sym("hp")],
                                        vec![sym("u>"), sym("end"), vec![sym("hl-get")]]
                                    ],
                                    vec![sym("tailcall"), "rt_w1n_fmt_neg8_slow", sym("sw_o")]
                                ],
                                vec![sym("hp-set"), sym("end")],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]]],
                                    vec![sym("store"), sym("i64"), sym("p"), 0, 8208],
                                    vec![sym("store"), sym("i64"), sym("p"), 8, 9],
                                    vec![sym("store"), sym("i64"), sym("p"), 24, 0],
                                    vec![sym("store"), sym("i8"), sym("p"), 16, vec![sym("trunc"), sym("i8"), 45]],
                                    vec![sym("store"), sym("i64"), sym("p"), 17, sym("sw_o")],
                                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Frameless 9..12 digit integer formatter (u in 10^8..10^12-1): tot_len is always 9..13 so totb is always 32 B
/// (header 8208). Writes q1 (1..4 digits) and r0 (8 digits) directly into the nursery with zero frame and zero spills;
/// values >= 10^12 tail-call rt_w1n_fmt_u64_d16 (13..16 digits) or rt_w1n_fmt_u64_d20 (17..20 digits).
pub fn xa_air_rt_w1n_fmt_u64_long_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1n_fmt_u64_long",
        vec![vec![sym("u"), sym("i64")], vec![sym("neg"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("q1"),
                    sym("i64"),
                    vec![sym("shr"), vec![sym("umulh"), sym("u"), -6067343680855748867], 26]
                ],
                vec![sym("r0"), sym("i64"), vec![sym("-"), sym("u"), vec![sym("*"), sym("q1"), 100000000]]]
            ],
            vec![
                sym("if"),
                vec![sym("u>="), sym("q1"), 10000],
                vec![
                    sym("if"),
                    vec![sym("u<"), sym("q1"), 100000000],
                    vec![sym("tailcall"), "rt_w1n_fmt_u64_d16", sym("q1"), sym("r0"), sym("neg")],
                    vec![sym("tailcall"), "rt_w1n_fmt_u64_d20", sym("q1"), sym("r0"), sym("neg")]
                ]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![
                        sym("hi_len"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("u<"), sym("q1"), 100],
                            vec![sym("select"), vec![sym("u<"), sym("q1"), 10], 1, 2],
                            vec![sym("select"), vec![sym("u<"), sym("q1"), 1000], 3, 4]
                        ]
                    ],
                    vec![sym("tot_len"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("hi_len"), 8], sym("neg")]],
                    vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                    vec![sym("end"), sym("i64"), vec![sym("+"), sym("hp"), 32]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u<"), sym("end"), sym("hp")],
                        vec![sym("u>"), sym("end"), vec![sym("hl-get")]]
                    ],
                    vec![sym("tailcall"), "rt_w1n_fmt_d16_slow", sym("q1"), sym("r0"), sym("hi_len"), sym("neg")]
                ],
                vec![sym("hp-set"), sym("end")],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]],
                        vec![sym("p0"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), 16, sym("neg")]]],
                        vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("p0"), sym("hi_len")]],
                        vec![
                            sym("tbl_i"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_digits100"]], 14]
                        ]
                    ],
                    vec![sym("store"), sym("i64"), sym("p"), 0, 8208],
                    vec![sym("store"), sym("i64"), sym("p"), 8, sym("tot_len")],
                    vec![sym("store"), sym("i64"), sym("p"), 24, 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("neg"), 0],
                        vec![sym("store"), sym("i8"), sym("p"), 16, vec![sym("trunc"), sym("i8"), 45]]
                    ],
                    xa_air_rt_w1n_store_d4_stmt(sym("q1"), sym("tbl_i"), sym("p0")),
                    xa_air_rt_w1n_store_d8_stmt(sym("r0"), sym("tbl_i"), sym("dst"), 0),
                    vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]]
                ]
            ]
        ]
    ]
}

/// Frameless 13..16 digit integer formatter (q1 in 10^4..10^8-1, r0 = u mod 10^8): splits q1 via 32-bit imul
/// (109951163 >> 40) and writes qa (1..4 digits), qb (4 digits), and r0 (8 digits) straight into the nursery (0 spills).
pub fn xa_air_rt_w1n_fmt_u64_d16_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1n_fmt_u64_d16",
        vec![vec![sym("q1"), sym("i64")], vec![sym("r0"), sym("i64")], vec![sym("neg"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![sym("qa"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("q1"), 109951163], 40]],
                vec![sym("qb"), sym("i64"), vec![sym("-"), sym("q1"), vec![sym("*"), sym("qa"), 10000]]],
                vec![
                    sym("qal"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("qa"), 100],
                        vec![sym("select"), vec![sym("u<"), sym("qa"), 10], 1, 2],
                        vec![sym("select"), vec![sym("u<"), sym("qa"), 1000], 3, 4]
                    ]
                ],
                vec![sym("tot_len"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("qal"), 12], sym("neg")]],
                vec![sym("totb"), sym("i64"), vec![sym("select"), vec![sym("u<="), sym("tot_len"), 15], 32, 40]],
                vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                vec![sym("end"), sym("i64"), vec![sym("+"), sym("hp"), sym("totb")]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u<"), sym("end"), sym("hp")],
                    vec![sym("u>"), sym("end"), vec![sym("hl-get")]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1n_fmt_d16_slow",
                    sym("q1"),
                    sym("r0"),
                    vec![sym("+"), sym("qal"), 4],
                    sym("neg")
                ]
            ],
            vec![sym("hp-set"), sym("end")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]],
                    vec![sym("p0"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), 16, sym("neg")]]],
                    vec![sym("pb"), sym("ptr"), vec![sym("ptr+"), sym("p0"), sym("qal")]],
                    vec![
                        sym("tbl_i"),
                        sym("i64"),
                        vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_digits100"]], 14]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("p"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                vec![sym("store"), sym("i64"), sym("p"), 8, sym("tot_len")],
                vec![sym("store"), sym("i64"), sym("p"), vec![sym("-"), sym("totb"), 8], 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("neg"), 0],
                    vec![sym("store"), sym("i8"), sym("p"), 16, vec![sym("trunc"), sym("i8"), 45]]
                ],
                xa_air_rt_w1n_store_d4_stmt(sym("qa"), sym("tbl_i"), sym("p0")),
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("qbh"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("qb"), 5243], 19]],
                        vec![sym("qbl"), sym("i64"), vec![sym("-"), sym("qb"), vec![sym("*"), sym("qbh"), 100]]]
                    ],
                    vec![
                        sym("store"),
                        sym("i16"),
                        sym("pb"),
                        0,
                        vec![
                            sym("load"),
                            sym("i16"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tbl_i"), vec![sym("shl"), sym("qbh"), 1]]],
                            0
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i16"),
                        sym("pb"),
                        2,
                        vec![
                            sym("load"),
                            sym("i16"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tbl_i"), vec![sym("shl"), sym("qbl"), 1]]],
                            0
                        ]
                    ]
                ],
                xa_air_rt_w1n_store_d8_stmt(sym("r0"), sym("tbl_i"), sym("pb"), 4),
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]]
            ]
        ]
    ]
}

/// Frameless 17..20 digit integer formatter (q1 = u / 10^8 >= 10^8, r0 = u mod 10^8): computes tlen from q2 early,
/// bumps 40-byte nursery string (header 10256), and writes top, r1, r0 directly via i8/i16 table copies (0 spills).
pub fn xa_air_rt_w1n_fmt_u64_d20_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1n_fmt_u64_d20",
        vec![vec![sym("q1"), sym("i64")], vec![sym("r0"), sym("i64")], vec![sym("neg"), sym("i64")]],
        sym("->"),
        vec![sym("val")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let*"),
            vec![
                vec![
                    sym("q2"),
                    sym("i64"),
                    vec![sym("shr"), vec![sym("umulh"), sym("q1"), -6067343680855748867], 26]
                ],
                vec![sym("r1"), sym("i64"), vec![sym("-"), sym("q1"), vec![sym("*"), sym("q2"), 100000000]]],
                vec![
                    sym("tlen"),
                    sym("i64"),
                    vec![
                        sym("if"),
                        vec![sym("u<"), sym("q2"), 100],
                        vec![sym("select"), vec![sym("u<"), sym("q2"), 10], 1, 2],
                        vec![sym("select"), vec![sym("u<"), sym("q2"), 1000], 3, 4]
                    ]
                ],
                vec![sym("tot_len"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("tlen"), 16], sym("neg")]],
                vec![sym("hp"), sym("i64"), vec![sym("hp-get")]],
                vec![sym("end"), sym("i64"), vec![sym("+"), sym("hp"), 40]]
            ],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("u<"), sym("end"), sym("hp")],
                    vec![sym("u>"), sym("end"), vec![sym("hl-get")]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_w1n_fmt_d20_slow",
                    sym("q2"),
                    sym("r1"),
                    sym("r0"),
                    sym("tlen"),
                    sym("neg")
                ]
            ],
            vec![sym("hp-set"), sym("end")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), sym("hp")]],
                    vec![sym("p0"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), 16, sym("neg")]]],
                    vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("p0"), sym("tlen")]]
                ],
                vec![sym("store"), sym("i64"), sym("p"), 0, 10256],
                vec![sym("store"), sym("i64"), sym("p"), 8, sym("tot_len")],
                vec![sym("store"), sym("i64"), sym("p"), 32, 0],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("neg"), 0],
                    vec![sym("store"), sym("i8"), sym("p"), 16, vec![sym("trunc"), sym("i8"), 45]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("tbl_i"),
                            sym("i64"),
                            vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_digits100"]], 14]
                        ]
                    ],
                    xa_air_rt_w1n_store_d4_stmt(sym("q2"), sym("tbl_i"), sym("p0")),
                    xa_air_rt_w1n_store_d8_stmt(sym("r1"), sym("tbl_i"), sym("dst"), 0),
                    xa_air_rt_w1n_store_d8_stmt(sym("r0"), sym("tbl_i"), sym("dst"), 8)
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("hp"), 2]]]
            ]
        ]
    ]
}

/// Nursery-full fallback for 9..16 digit integers: allocates via rt_str_alloc then writes q1 and r0 via table copies.
pub fn xa_air_rt_w1n_fmt_d16_slow_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1n_fmt_d16_slow",
        vec![
            vec![sym("q1"), sym("i64")],
            vec![sym("r0"), sym("i64")],
            vec![sym("hi_len"), sym("i64")],
            vec![sym("neg"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("tot_len"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("hi_len"), 8], sym("neg")]],
                vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("tot_len")]],
                vec![
                    sym("p"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]
                ],
                vec![sym("p0"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), 16, sym("neg")]]],
                vec![
                    sym("tbl_i"),
                    sym("i64"),
                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_digits100"]], 14]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("neg"), 0],
                vec![sym("store"), sym("i8"), sym("p"), 16, vec![sym("trunc"), sym("i8"), 45]]
            ],
            vec![
                sym("if"),
                vec![sym("u<"), sym("q1"), 10000],
                xa_air_rt_w1n_store_d4_stmt(sym("q1"), sym("tbl_i"), sym("p0")),
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("qa"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("q1"), 109951163], 40]],
                        vec![sym("qb"), sym("i64"), vec![sym("-"), sym("q1"), vec![sym("*"), sym("qa"), 10000]]],
                        vec![sym("qbh"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("qb"), 5243], 19]],
                        vec![sym("qbl"), sym("i64"), vec![sym("-"), sym("qb"), vec![sym("*"), sym("qbh"), 100]]],
                        vec![sym("pb"), sym("ptr"), vec![sym("ptr+"), sym("p0"), vec![sym("-"), sym("hi_len"), 4]]]
                    ],
                    xa_air_rt_w1n_store_d4_stmt(sym("qa"), sym("tbl_i"), sym("p0")),
                    vec![
                        sym("store"),
                        sym("i16"),
                        sym("pb"),
                        0,
                        vec![
                            sym("load"),
                            sym("i16"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tbl_i"), vec![sym("shl"), sym("qbh"), 1]]],
                            0
                        ]
                    ],
                    vec![
                        sym("store"),
                        sym("i16"),
                        sym("pb"),
                        2,
                        vec![
                            sym("load"),
                            sym("i16"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("tbl_i"), vec![sym("shl"), sym("qbl"), 1]]],
                            0
                        ]
                    ]
                ]
            ],
            xa_air_rt_w1n_store_d8_stmt(sym("r0"), sym("tbl_i"), vec![sym("ptr+"), sym("p0"), sym("hi_len")], 0),
            vec![sym("ret"), sym("s")]
        ]
    ]
}

/// Nursery-full fallback for 17..20 digit integers: allocates via rt_str_alloc then writes q2, r1, r0 via table copies.
pub fn xa_air_rt_w1n_fmt_d20_slow_routine() -> Val {
    vec![
        sym("routine"),
        "rt_w1n_fmt_d20_slow",
        vec![
            vec![sym("q2"), sym("i64")],
            vec![sym("r1"), sym("i64")],
            vec![sym("r0"), sym("i64")],
            vec![sym("tlen"), sym("i64")],
            vec![sym("neg"), sym("i64")]
        ],
        sym("->"),
        vec![sym("val")],
        vec![
            sym("let*"),
            vec![
                vec![sym("tot_len"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("tlen"), 16], sym("neg")]],
                vec![sym("s"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("tot_len")]],
                vec![
                    sym("p"),
                    sym("ptr"),
                    vec![sym("i64->ptr"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]]
                ],
                vec![sym("p0"), sym("ptr"), vec![sym("ptr+"), sym("p"), vec![sym("+"), 16, sym("neg")]]],
                vec![sym("dst"), sym("ptr"), vec![sym("ptr+"), sym("p0"), sym("tlen")]],
                vec![
                    sym("tbl_i"),
                    sym("i64"),
                    vec![sym("+"), vec![sym("val->i64"), vec![sym("data"), "rt_d_digits100"]], 14]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("!="), sym("neg"), 0],
                vec![sym("store"), sym("i8"), sym("p"), 16, vec![sym("trunc"), sym("i8"), 45]]
            ],
            xa_air_rt_w1n_store_d4_stmt(sym("q2"), sym("tbl_i"), sym("p0")),
            xa_air_rt_w1n_store_d8_stmt(sym("r1"), sym("tbl_i"), sym("dst"), 0),
            xa_air_rt_w1n_store_d8_stmt(sym("r0"), sym("tbl_i"), sym("dst"), 8),
            vec![sym("ret"), sym("s")]
        ]
    ]
}

/// Wave 1 numeric routines rt_f64_unbox through rt_f64_pow10 (part 1 of 10 of xa-air-rt-w1n-flt-routines).
// local
fn xa_air_rt_w1n_flt_part_1() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_f64_unbox",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![sym("ret"), vec![sym("i64->f64"), vec![sym("sar"), sym("w"), 3]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            216
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_f64_unbox_slow", sym("x")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_f64_unbox_slow",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 6],
                    vec![
                        sym("progn"),
                        vec![sym("call-void"), "rt_err_not_num"],
                        vec![sym("ret"), vec![sym("bits->f64"), 0]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 6]],
                        vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                        vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16]],
                        vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 24]]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("nl"), 0],
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), sym("lp"), vec![sym("*"), vec![sym("-"), sym("nl"), 1], 4]]
                                ],
                                0
                            ],
                            vec![sym("break")],
                            vec![sym("set!"), sym("nl"), vec![sym("-"), sym("nl"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<="), sym("nl"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("zbits"),
                                    sym("i64"),
                                    vec![sym("if"), vec![sym("<"), sym("sign"), 0], -9223372036854775808, 0]
                                ]
                            ],
                            vec![sym("ret"), vec![sym("bits->f64"), sym("zbits")]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("top_idx"), sym("i64"), vec![sym("-"), sym("nl"), 1]],
                            vec![
                                sym("l0"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), sym("lp"), vec![sym("*"), sym("top_idx"), 4]]
                                ]
                            ],
                            vec![sym("hi64"), sym("i64"), vec![sym("shl"), sym("l0"), 32]],
                            vec![sym("lo32"), sym("i64"), 0],
                            vec![sym("sticky"), sym("i64"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("top_idx"), 1],
                            vec![
                                sym("set!"),
                                sym("hi64"),
                                vec![
                                    sym("or"),
                                    sym("hi64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), sym("lp"), vec![sym("*"), vec![sym("-"), sym("top_idx"), 1], 4]]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("top_idx"), 2],
                            vec![
                                sym("set!"),
                                sym("lo32"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), sym("lp"), vec![sym("*"), vec![sym("-"), sym("top_idx"), 2], 4]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("si"), sym("i64"), vec![sym("-"), sym("top_idx"), 2]]],
                            vec![
                                sym("while"),
                                vec![sym(">"), sym("si"), 0],
                                vec![sym("set!"), sym("si"), vec![sym("-"), sym("si"), 1]],
                                vec![
                                    sym("set!"),
                                    sym("sticky"),
                                    vec![
                                        sym("or"),
                                        sym("sticky"),
                                        vec![
                                            sym("zext"),
                                            sym("i64"),
                                            vec![sym("load"), sym("i32"), sym("lp"), vec![sym("*"), sym("si"), 4]]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("lz"), sym("i64"), vec![sym("clz"), sym("hi64")]],
                                vec![
                                    sym("norm64"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("lz"), 0],
                                        vec![
                                            sym("or"),
                                            vec![sym("shl"), sym("hi64"), sym("lz")],
                                            vec![sym("shr"), sym("lo32"), vec![sym("-"), 32, sym("lz")]]
                                        ],
                                        sym("hi64")
                                    ]
                                ],
                                vec![
                                    sym("rem_lo32"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("lz"), 0],
                                        vec![sym("and"), vec![sym("shl"), sym("lo32"), sym("lz")], 4294967295],
                                        sym("lo32")
                                    ]
                                ],
                                vec![
                                    sym("exp"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("+"), vec![sym("shl"), sym("top_idx"), 5], 31], sym("lz")]
                                ],
                                vec![sym("mant"), sym("i64"), vec![sym("shr"), sym("norm64"), 11]],
                                vec![sym("rem11"), sym("i64"), vec![sym("and"), sym("norm64"), 2047]],
                                vec![sym("rnd"), sym("i64"), vec![sym("shr"), sym("rem11"), 10]],
                                vec![
                                    sym("stk"),
                                    sym("i64"),
                                    vec![
                                        sym("or"),
                                        vec![sym("and"), sym("rem11"), 1023],
                                        vec![sym("or"), sym("rem_lo32"), sym("sticky")]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("rnd"), 0],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("or"),
                                        vec![sym("!="), sym("stk"), 0],
                                        vec![sym("!="), vec![sym("and"), sym("mant"), 1], 0]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("mant"), vec![sym("+"), sym("mant"), 1]],
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), vec![sym("shr"), sym("mant"), 53], 0],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("mant"), vec![sym("shr"), sym("mant"), 1]],
                                                vec![sym("set!"), sym("exp"), vec![sym("+"), sym("exp"), 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("bexp"), sym("i64"), vec![sym("+"), sym("exp"), 1023]],
                                    vec![
                                        sym("fbits"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("bexp"), 2047],
                                            9218868437227405312,
                                            vec![sym("or"), vec![sym("shl"), sym("bexp"), 52], vec![sym("and"), sym("mant"), 4503599627370495]]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("sign"), 0],
                                    vec![sym("set!"), sym("fbits"), vec![sym("xor"), sym("fbits"), -9223372036854775808]]
                                ],
                                vec![sym("ret"), vec![sym("bits->f64"), sym("fbits")]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64p",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![sym("if"), vec![sym("!="), vec![sym("and"), sym("w"), 7], 5], vec![sym("ret"), vec![None]]],
                vec![
                    sym("if"),
                    vec![
                        sym("=="),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                            248
                        ],
                        216
                    ],
                    vec![sym("ret"), vec![sym("true")]],
                    vec![sym("ret"), vec![None]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_sqrt",
            vec![vec![sym("a"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("fa"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("a")]]],
                vec![sym("tailcall"), "rt_f64_box", vec![sym("fsqrt"), sym("fa")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_floor",
            vec![vec![sym("a"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("fa"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("a")]]],
                vec![sym("tailcall"), "rt_f64_box", vec![sym("ffloor"), sym("fa")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_ceil",
            vec![vec![sym("a"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("fa"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("a")]]],
                vec![sym("tailcall"), "rt_f64_box", vec![sym("fceil"), sym("fa")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_trunc",
            vec![vec![sym("a"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("fa"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("a")]]],
                vec![sym("tailcall"), "rt_f64_box", vec![sym("ftrunc"), sym("fa")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_to_int",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("f"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("x")]],
                    vec![sym("bits"), sym("i64"), vec![sym("f64->bits"), sym("f")]],
                    vec![sym("abs_bits"), sym("i64"), vec![sym("and"), sym("bits"), 9223372036854775807]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), sym("abs_bits"), 4890909195324358656],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("bits"), -4332462841530417152],
                            vec![sym("tailcall"), "rt_i64_to_val", -9223372036854775808]
                        ],
                        vec![sym("call-void"), "rt_err_f64_int"],
                        vec![sym("ret"), vec![None]]
                    ]
                ],
                vec![sym("tailcall"), "rt_i64_to_val", vec![sym("f64->i64"), sym("f")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_f64_pow10",
            vec![vec![sym("e"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u<="), sym("e"), 22],
                vec![
                    sym("ret"),
                    vec![
                        sym("loadx"),
                        sym("f64"),
                        vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_f64_pow10"]]],
                        sym("e"),
                        8,
                        0
                    ]
                ]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("res"), sym("f64"), vec![sym("bits->f64"), 4607182418800017408]],
                    vec![sym("cur"), sym("f64"), vec![sym("bits->f64"), 4621819117588971520]],
                    vec![sym("n"), sym("i64"), sym("e")]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("n"), 0],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("n"), 1], 0],
                        vec![sym("set!"), sym("res"), vec![sym("fmul"), sym("res"), sym("cur")]]
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("shr"), sym("n"), 1]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("n"), 0],
                        vec![sym("set!"), sym("cur"), vec![sym("fmul"), sym("cur"), sym("cur")]]
                    ]
                ],
                vec![sym("ret"), sym("res")]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_b_f64 through rt_w1n_ryu_shorten (part 2 of 10 of xa-air-rt-w1n-flt-routines).
// local
fn xa_air_rt_w1n_flt_part_2() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_f64",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![sym("tailcall"), "rt_f64_box", vec![sym("i64->f64"), vec![sym("sar"), sym("w"), 3]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                    248
                                ],
                                216
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("ret"), sym("x")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![
                        sym("let"),
                        vec![vec![sym("f"), sym("f64"), vec![sym("call"), "rt_w1d_big_to_f64", sym("x")]]],
                        vec![sym("tailcall"), "rt_f64_box", sym("f")]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("tg"), 2], vec![sym("tailcall"), "rt_f64_parse_str", sym("x")]],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_f64_from_i64_u",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![sym("ret"), vec![sym("i64->f64"), vec![sym("sar"), sym("w"), 3]]]
                ],
                vec![sym("if"), vec![sym("=="), sym("tg"), 6], vec![sym("tailcall"), "rt_w1d_big_to_f64", sym("x")]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("if"),
                        vec![
                            sym("=="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            216
                        ],
                        vec![
                            sym("ret"),
                            vec![sym("load"), sym("f64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                        ]
                    ]
                ],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("ret"), vec![sym("bits->f64"), 0]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_i64",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![sym("tailcall"), "rt_f64_box", vec![sym("i64->f64"), vec![sym("sar"), sym("w"), 3]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![
                        sym("let"),
                        vec![vec![sym("f"), sym("f64"), vec![sym("call"), "rt_w1d_big_to_f64", sym("x")]]],
                        vec![sym("tailcall"), "rt_f64_box", sym("f")]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("!="),
                                vec![
                                    sym("and"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                    248
                                ],
                                216
                            ],
                            vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![sym("ret"), sym("x")]
                    ]
                ],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ryu_ent_mv",
            vec![vec![sym("q"), sym("i64")], vec![sym("is_inv"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u<"), sym("q"), 64],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("base"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("is_inv"), 0],
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_w1n_ryu_hot_pos"]],
                                vec![sym("val->i64"), vec![sym("data"), "rt_d_w1n_ryu_hot_inv"]]
                            ]
                        ],
                        vec![
                            sym("p"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("+"), sym("base"), vec![sym("shl"), sym("q"), 4]]]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("load"), sym("i64"), sym("p"), 0],
                        vec![sym("load"), sym("i64"), sym("p"), 8]
                    ]
                ]
            ],
            vec![sym("tailcall"), "rt_w1n_ryu_ent_cold", sym("q"), sym("is_inv")]
        ],
        vec![
            sym("routine"),
            "rt_w1n_ryu_ent_cold",
            vec![vec![sym("q"), sym("i64")], vec![sym("is_inv"), sym("i64")]],
            sym("->"),
            vec![sym("i64"), sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("rem"), sym("i64"), 0],
                    vec![sym("blo"), sym("i64"), 0],
                    vec![sym("bhi"), sym("i64"), 0],
                    vec![sym("delta"), sym("i64"), 0],
                    vec![sym("corr"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("is_inv"), 0],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("bsp_a"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ryu_bsp"]]],
                            vec![sym("bsp_p"), sym("ptr"), vec![sym("i64->ptr"), sym("bsp_a")]],
                            vec![sym("bi"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("q"), 2521], 16]],
                            vec![sym("bq"), sym("i64"), vec![sym("*"), sym("bi"), 26]]
                        ],
                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("q"), sym("bq")]],
                        vec![
                            sym("set!"),
                            sym("blo"),
                            vec![sym("load"), sym("i64"), sym("bsp_p"), vec![sym("*"), sym("bi"), 16]]
                        ],
                        vec![
                            sym("set!"),
                            sym("bhi"),
                            vec![sym("load"), sym("i64"), sym("bsp_p"), vec![sym("+"), vec![sym("*"), sym("bi"), 16], 8]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rem"), 0], vec![sym("ret"), sym("blo"), sym("bhi")]],
                        vec![
                            sym("set!"),
                            sym("delta"),
                            vec![
                                sym("-"),
                                vec![sym("shr"), vec![sym("*"), sym("q"), 1217359], 19],
                                vec![sym("shr"), vec![sym("*"), sym("bq"), 1217359], 19]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("csp_a"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ryu_csp"]]],
                                vec![
                                    sym("cw"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("csp_a")],
                                        vec![sym("*"), vec![sym("shr"), sym("q"), 5], 8]
                                    ]
                                ],
                                vec![sym("sh"), sym("i64"), vec![sym("shl"), vec![sym("and"), sym("q"), 31], 1]]
                            ],
                            vec![sym("set!"), sym("corr"), vec![sym("and"), vec![sym("shr"), sym("cw"), sym("sh")], 3]]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("binv_a"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ryu_binv"]]],
                            vec![sym("binv_p"), sym("ptr"), vec![sym("i64->ptr"), sym("binv_a")]],
                            vec![
                                sym("bi"),
                                sym("i64"),
                                vec![sym("shr"), vec![sym("*"), vec![sym("+"), sym("q"), 25], 2521], 16]
                            ],
                            vec![sym("bq"), sym("i64"), vec![sym("*"), sym("bi"), 26]]
                        ],
                        vec![sym("set!"), sym("rem"), vec![sym("-"), sym("bq"), sym("q")]],
                        vec![
                            sym("set!"),
                            sym("blo"),
                            vec![sym("load"), sym("i64"), sym("binv_p"), vec![sym("*"), sym("bi"), 16]]
                        ],
                        vec![
                            sym("set!"),
                            sym("bhi"),
                            vec![sym("load"), sym("i64"), sym("binv_p"), vec![sym("+"), vec![sym("*"), sym("bi"), 16], 8]]
                        ],
                        vec![sym("if"), vec![sym("=="), sym("rem"), 0], vec![sym("ret"), sym("blo"), sym("bhi")]],
                        vec![
                            sym("set!"),
                            sym("delta"),
                            vec![
                                sym("-"),
                                vec![sym("shr"), vec![sym("*"), sym("bq"), 1217359], 19],
                                vec![sym("shr"), vec![sym("*"), sym("q"), 1217359], 19]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("blo"), 0],
                            vec![sym("set!"), sym("bhi"), vec![sym("-"), sym("bhi"), 1]]
                        ],
                        vec![sym("set!"), sym("blo"), vec![sym("-"), sym("blo"), 1]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("cinv_a"), sym("i64"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ryu_cinv"]]],
                                vec![
                                    sym("cw"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), sym("cinv_a")],
                                        vec![sym("*"), vec![sym("shr"), sym("q"), 5], 8]
                                    ]
                                ],
                                vec![sym("sh"), sym("i64"), vec![sym("shl"), vec![sym("and"), sym("q"), 31], 1]]
                            ],
                            vec![
                                sym("set!"),
                                sym("corr"),
                                vec![sym("+"), vec![sym("and"), vec![sym("shr"), sym("cw"), sym("sh")], 3], 1]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("p5_p"),
                            sym("ptr"),
                            vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ryu_p5"]]]
                        ],
                        vec![sym("p5"), sym("i64"), vec![sym("loadx"), sym("i64"), sym("p5_p"), sym("rem"), 8, 0]],
                        vec![sym("p0_lo"), sym("i64"), vec![sym("*"), sym("blo"), sym("p5")]],
                        vec![sym("p0_hi"), sym("i64"), vec![sym("umulh"), sym("blo"), sym("p5")]],
                        vec![sym("p1_lo"), sym("i64"), vec![sym("*"), sym("bhi"), sym("p5")]],
                        vec![sym("p1_hi"), sym("i64"), vec![sym("umulh"), sym("bhi"), sym("p5")]],
                        vec![sym("mid"), sym("i64"), vec![sym("+"), sym("p0_hi"), sym("p1_lo")]],
                        vec![sym("carry"), sym("i64"), vec![sym("if"), vec![sym("u<"), sym("mid"), sym("p0_hi")], 1, 0]],
                        vec![sym("top"), sym("i64"), vec![sym("+"), sym("p1_hi"), sym("carry")]],
                        vec![sym("sh_inv"), sym("i64"), vec![sym("-"), 64, sym("delta")]],
                        vec![
                            sym("r_lo"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                vec![sym("shr"), sym("p0_lo"), sym("delta")],
                                vec![sym("shl"), sym("mid"), sym("sh_inv")]
                            ]
                        ],
                        vec![
                            sym("r_hi"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                vec![sym("shr"), sym("mid"), sym("delta")],
                                vec![sym("shl"), sym("top"), sym("sh_inv")]
                            ]
                        ],
                        vec![sym("f_lo"), sym("i64"), vec![sym("+"), sym("r_lo"), sym("corr")]],
                        vec![
                            sym("f_hi"),
                            sym("i64"),
                            vec![sym("+"), sym("r_hi"), vec![sym("if"), vec![sym("u<"), sym("f_lo"), sym("r_lo")], 1, 0]]
                        ]
                    ],
                    vec![sym("ret"), sym("f_lo"), sym("f_hi")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_ryu_shorten",
            vec![
                vec![sym("vr"), sym("i64")],
                vec![sym("vp"), sym("i64")],
                vec![sym("vm"), sym("i64")],
                vec![sym("jf"), sym("i64")],
                vec![sym("buf"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("!="), vec![sym("and"), sym("jf"), 3072], 0],
                vec![sym("tailcall"), "rt_ryu_shorten_slow", sym("vr"), sym("vp"), sym("vm"), sym("jf"), sym("buf")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("qvp0"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("umulh"), sym("vp"), -3689348814741910323], 3]
                    ],
                    vec![
                        sym("qvm0"),
                        sym("i64"),
                        vec![sym("shr"), vec![sym("umulh"), sym("vm"), -3689348814741910323], 3]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("u<="), sym("qvp0"), sym("qvm0")],
                    vec![
                        sym("tailcall"),
                        "rt_ryu_emit_digits",
                        vec![sym("+"), sym("vr"), vec![sym("select"), vec![sym("=="), sym("vr"), sym("vm")], 1, 0]],
                        vec![sym("sar"), sym("jf"), 16],
                        vec![sym("and"), vec![sym("shr"), sym("jf"), 8], 1],
                        sym("buf")
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("qvp1"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("qvp0"), -3689348814741910323], 3]
                        ],
                        vec![
                            sym("qvm1"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("qvm0"), -3689348814741910323], 3]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u<="), sym("qvp1"), sym("qvm1")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("qvr0"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("umulh"), sym("vr"), -3689348814741910323], 3]
                                ],
                                vec![
                                    sym("ru0"),
                                    sym("i64"),
                                    vec![
                                        sym("select"),
                                        vec![sym("u>="), vec![sym("-"), sym("vr"), vec![sym("*"), sym("qvr0"), 10]], 5],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_ryu_emit_digits",
                                vec![
                                    sym("+"),
                                    sym("qvr0"),
                                    vec![sym("select"), vec![sym("=="), sym("qvr0"), sym("qvm0")], 1, sym("ru0")]
                                ],
                                vec![sym("+"), vec![sym("sar"), sym("jf"), 16], 1],
                                vec![sym("and"), vec![sym("shr"), sym("jf"), 8], 1],
                                sym("buf")
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("qvp2"),
                                sym("i64"),
                                vec![sym("shr"), vec![sym("umulh"), sym("qvp1"), -3689348814741910323], 3]
                            ],
                            vec![
                                sym("qvm2"),
                                sym("i64"),
                                vec![sym("shr"), vec![sym("umulh"), sym("qvm1"), -3689348814741910323], 3]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u<="), sym("qvp2"), sym("qvm2")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("qvr1"),
                                        sym("i64"),
                                        vec![sym("shr"), vec![sym("umulh"), vec![sym("shr"), sym("vr"), 2], 2951479051793528259], 2]
                                    ],
                                    vec![
                                        sym("ru1"),
                                        sym("i64"),
                                        vec![
                                            sym("select"),
                                            vec![sym("u>="), vec![sym("-"), sym("vr"), vec![sym("*"), sym("qvr1"), 100]], 50],
                                            1,
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_ryu_emit_digits",
                                    vec![
                                        sym("+"),
                                        sym("qvr1"),
                                        vec![sym("select"), vec![sym("=="), sym("qvr1"), sym("qvm1")], 1, sym("ru1")]
                                    ],
                                    vec![sym("+"), vec![sym("sar"), sym("jf"), 16], 2],
                                    vec![sym("and"), vec![sym("shr"), sym("jf"), 8], 1],
                                    sym("buf")
                                ]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1n_ryu_shorten_long",
                            sym("vr"),
                            sym("qvp2"),
                            sym("qvm2"),
                            vec![sym("+"), vec![sym("and"), sym("jf"), -16], 196608],
                            sym("buf")
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_w1n_ryu_shorten_long through rt_ryu_shorten_slow (part 3 of 10 of xa-air-rt-w1n-flt-routines).
// local
fn xa_air_rt_w1n_flt_part_3() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1n_ryu_shorten_long",
            vec![
                vec![sym("vr_in"), sym("i64")],
                vec![sym("vp_in"), sym("i64")],
                vec![sym("vm_in"), sym("i64")],
                vec![sym("jf_in"), sym("i64")],
                vec![sym("buf"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("vp"), sym("i64"), sym("vp_in")],
                    vec![sym("vm"), sym("i64"), sym("vm_in")],
                    vec![sym("jf"), sym("i64"), sym("jf_in")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("qvp"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vp"), -6067343680855748867], 26]
                        ],
                        vec![
                            sym("qvm"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vm"), -6067343680855748867], 26]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("qvp"), sym("qvm")],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("vp"), sym("qvp")],
                            vec![sym("set!"), sym("vm"), sym("qvm")],
                            vec![sym("set!"), sym("jf"), vec![sym("+"), sym("jf"), 524296]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("qvp"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vp"), 3777893186295716171], 11]
                        ],
                        vec![
                            sym("qvm"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vm"), 3777893186295716171], 11]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("qvp"), sym("qvm")],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("vp"), sym("qvp")],
                            vec![sym("set!"), sym("vm"), sym("qvm")],
                            vec![sym("set!"), sym("jf"), vec![sym("+"), sym("jf"), 262148]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("qvp"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), vec![sym("shr"), sym("vp"), 2], 2951479051793528259], 2]
                        ],
                        vec![
                            sym("qvm"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), vec![sym("shr"), sym("vm"), 2], 2951479051793528259], 2]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("qvp"), sym("qvm")],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("vp"), sym("qvp")],
                            vec![sym("set!"), sym("vm"), sym("qvm")],
                            vec![sym("set!"), sym("jf"), vec![sym("+"), sym("jf"), 131074]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("qvp"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vp"), -3689348814741910323], 3]
                        ],
                        vec![
                            sym("qvm"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vm"), -3689348814741910323], 3]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("qvp"), sym("qvm")],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("vp"), sym("qvp")],
                            vec![sym("set!"), sym("vm"), sym("qvm")],
                            vec![sym("set!"), sym("jf"), vec![sym("+"), sym("jf"), 65537]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("vr"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), vec![sym("shr"), sym("vr_in"), 3], 2361183241434822607], 4]
                        ],
                        vec![sym("rem"), sym("i64"), vec![sym("and"), sym("jf"), 15]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("rem"), 8], 0],
                        vec![
                            sym("set!"),
                            sym("vr"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vr"), -6067343680855748867], 26]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("rem"), 4], 0],
                        vec![
                            sym("set!"),
                            sym("vr"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vr"), 3777893186295716171], 11]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("rem"), 2], 0],
                        vec![
                            sym("set!"),
                            sym("vr"),
                            vec![sym("shr"), vec![sym("umulh"), vec![sym("shr"), sym("vr"), 2], 2951479051793528259], 2]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("rem"), 1], 0],
                        vec![
                            sym("set!"),
                            sym("vr"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vr"), -3689348814741910323], 3]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("p10"),
                                sym("i64"),
                                vec![
                                    sym("loadx"),
                                    sym("i64"),
                                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_ryu_pow10_u64"]]],
                                    vec![sym("+"), sym("rem"), 3],
                                    8,
                                    0
                                ]
                            ],
                            vec![
                                sym("ru"),
                                sym("i64"),
                                vec![
                                    sym("select"),
                                    vec![
                                        sym("u>="),
                                        vec![sym("-"), sym("vr_in"), vec![sym("*"), sym("vr"), sym("p10")]],
                                        vec![sym("shr"), sym("p10"), 1]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_ryu_emit_digits",
                            vec![sym("+"), sym("vr"), vec![sym("select"), vec![sym("=="), sym("vr"), sym("vm")], 1, sym("ru")]],
                            vec![sym("sar"), sym("jf"), 16],
                            vec![sym("and"), vec![sym("shr"), sym("jf"), 8], 1],
                            sym("buf")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_ryu_shorten_slow",
            vec![
                vec![sym("vr_in"), sym("i64")],
                vec![sym("vp_in"), sym("i64")],
                vec![sym("vm_in"), sym("i64")],
                vec![sym("jf"), sym("i64")],
                vec![sym("buf"), sym("ptr")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("vr"), sym("i64"), sym("vr_in")],
                    vec![sym("vp"), sym("i64"), sym("vp_in")],
                    vec![sym("vm"), sym("i64"), sym("vm_in")],
                    vec![sym("even"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("jf"), 9], 1]],
                    vec![sym("vr_tz"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("jf"), 10], 1]],
                    vec![sym("vm_tz"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("jf"), 11], 1]],
                    vec![sym("removed"), sym("i64"), 0],
                    vec![sym("last_rem"), sym("i64"), 0],
                    vec![sym("m10"), sym("i64"), -3689348814741910323]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("qvp"),
                                sym("i64"),
                                vec![sym("shr"), vec![sym("umulh"), sym("vp"), -6067343680855748867], 26]
                            ],
                            vec![
                                sym("qvm"),
                                sym("i64"),
                                vec![sym("shr"), vec![sym("umulh"), sym("vm"), -6067343680855748867], 26]
                            ]
                        ],
                        vec![sym("if"), vec![sym("u<="), sym("qvp"), sym("qvm")], vec![sym("break")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("qvr"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("umulh"), sym("vr"), -6067343680855748867], 26]
                                ],
                                vec![sym("rvr"), sym("i64"), vec![sym("-"), sym("vr"), vec![sym("*"), sym("qvr"), 100000000]]],
                                vec![sym("top"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("rvr"), 112589991], 50]]
                            ],
                            vec![
                                sym("set!"),
                                sym("vm_tz"),
                                vec![
                                    sym("select"),
                                    vec![sym("=="), sym("vm"), vec![sym("*"), sym("qvm"), 100000000]],
                                    sym("vm_tz"),
                                    0
                                ]
                            ],
                            vec![
                                sym("set!"),
                                sym("vr_tz"),
                                vec![
                                    sym("select"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("last_rem"), 0],
                                        vec![sym("=="), sym("rvr"), vec![sym("*"), sym("top"), 10000000]]
                                    ],
                                    sym("vr_tz"),
                                    0
                                ]
                            ],
                            vec![sym("set!"), sym("last_rem"), sym("top")],
                            vec![sym("set!"), sym("vr"), sym("qvr")],
                            vec![sym("set!"), sym("vp"), sym("qvp")],
                            vec![sym("set!"), sym("vm"), sym("qvm")],
                            vec![sym("set!"), sym("removed"), vec![sym("+"), sym("removed"), 8]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("qvp4"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vp"), 3777893186295716171], 11]
                        ],
                        vec![
                            sym("qvm4"),
                            sym("i64"),
                            vec![sym("shr"), vec![sym("umulh"), sym("vm"), 3777893186295716171], 11]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>"), sym("qvp4"), sym("qvm4")],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("qvr4"),
                                    sym("i64"),
                                    vec![sym("shr"), vec![sym("umulh"), sym("vr"), 3777893186295716171], 11]
                                ],
                                vec![sym("rvr4"), sym("i64"), vec![sym("-"), sym("vr"), vec![sym("*"), sym("qvr4"), 10000]]],
                                vec![sym("top4"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("rvr4"), 67109], 26]]
                            ],
                            vec![
                                sym("set!"),
                                sym("vm_tz"),
                                vec![sym("select"), vec![sym("=="), sym("vm"), vec![sym("*"), sym("qvm4"), 10000]], sym("vm_tz"), 0]
                            ],
                            vec![
                                sym("set!"),
                                sym("vr_tz"),
                                vec![
                                    sym("select"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("last_rem"), 0],
                                        vec![sym("=="), sym("rvr4"), vec![sym("*"), sym("top4"), 1000]]
                                    ],
                                    sym("vr_tz"),
                                    0
                                ]
                            ],
                            vec![sym("set!"), sym("last_rem"), sym("top4")],
                            vec![sym("set!"), sym("vr"), sym("qvr4")],
                            vec![sym("set!"), sym("vp"), sym("qvp4")],
                            vec![sym("set!"), sym("vm"), sym("qvm4")],
                            vec![sym("set!"), sym("removed"), vec![sym("+"), sym("removed"), 4]]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("=="), 1, 1],
                    vec![
                        sym("let"),
                        vec![
                            vec![sym("qvp"), sym("i64"), vec![sym("shr"), vec![sym("umulh"), sym("vp"), sym("m10")], 3]],
                            vec![sym("qvm"), sym("i64"), vec![sym("shr"), vec![sym("umulh"), sym("vm"), sym("m10")], 3]]
                        ],
                        vec![sym("if"), vec![sym("u<="), sym("qvp"), sym("qvm")], vec![sym("break")]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("vm_rem"), sym("i64"), vec![sym("-"), sym("vm"), vec![sym("*"), sym("qvm"), 10]]],
                                vec![sym("qvr"), sym("i64"), vec![sym("shr"), vec![sym("umulh"), sym("vr"), sym("m10")], 3]],
                                vec![sym("vr_rem"), sym("i64"), vec![sym("-"), sym("vr"), vec![sym("*"), sym("qvr"), 10]]]
                            ],
                            vec![
                                sym("set!"),
                                sym("vm_tz"),
                                vec![sym("select"), vec![sym("=="), sym("vm_rem"), 0], sym("vm_tz"), 0]
                            ],
                            vec![
                                sym("set!"),
                                sym("vr_tz"),
                                vec![sym("select"), vec![sym("=="), sym("last_rem"), 0], sym("vr_tz"), 0]
                            ],
                            vec![sym("set!"), sym("last_rem"), sym("vr_rem")],
                            vec![sym("set!"), sym("vr"), sym("qvr")],
                            vec![sym("set!"), sym("vp"), sym("qvp")],
                            vec![sym("set!"), sym("vm"), sym("qvm")],
                            vec![sym("set!"), sym("removed"), vec![sym("+"), sym("removed"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), sym("vm_tz"), 0],
                    vec![
                        sym("while"),
                        vec![sym("=="), 1, 1],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("qvm"), sym("i64"), vec![sym("shr"), vec![sym("umulh"), sym("vm"), sym("m10")], 3]],
                                vec![sym("vm_rem"), sym("i64"), vec![sym("-"), sym("vm"), vec![sym("*"), sym("qvm"), 10]]]
                            ],
                            vec![sym("if"), vec![sym("!="), sym("vm_rem"), 0], vec![sym("break")]],
                            vec![
                                sym("set!"),
                                sym("vr_tz"),
                                vec![sym("select"), vec![sym("=="), sym("last_rem"), 0], sym("vr_tz"), 0]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("qvr"), sym("i64"), vec![sym("shr"), vec![sym("umulh"), sym("vr"), sym("m10")], 3]],
                                    vec![sym("vr_rem"), sym("i64"), vec![sym("-"), sym("vr"), vec![sym("*"), sym("qvr"), 10]]],
                                    vec![sym("qvp"), sym("i64"), vec![sym("shr"), vec![sym("umulh"), sym("vp"), sym("m10")], 3]]
                                ],
                                vec![sym("set!"), sym("last_rem"), sym("vr_rem")],
                                vec![sym("set!"), sym("vr"), sym("qvr")],
                                vec![sym("set!"), sym("vp"), sym("qvp")],
                                vec![sym("set!"), sym("vm"), sym("qvm")],
                                vec![sym("set!"), sym("removed"), vec![sym("+"), sym("removed"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("!="), sym("vr_tz"), 0],
                        vec![sym("=="), sym("last_rem"), 5],
                        vec![sym("=="), vec![sym("and"), sym("vr"), 1], 0]
                    ],
                    vec![sym("set!"), sym("last_rem"), 4]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![
                            sym("and"),
                            vec![sym("=="), sym("vr"), sym("vm")],
                            vec![sym("or"), vec![sym("=="), sym("even"), 0], vec![sym("=="), sym("vm_tz"), 0]]
                        ],
                        vec![sym("u>="), sym("last_rem"), 5]
                    ],
                    vec![sym("set!"), sym("vr"), vec![sym("+"), sym("vr"), 1]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_ryu_emit_digits",
                    sym("vr"),
                    vec![sym("+"), vec![sym("sar"), sym("jf"), 16], sym("removed")],
                    vec![sym("and"), vec![sym("shr"), sym("jf"), 8], 1],
                    sym("buf")
                ]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_f64_to_str_raw through rt_el_core (part 4 of 10 of xa-air-rt-w1n-flt-routines).
// local
fn xa_air_rt_w1n_flt_part_4() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_f64_to_str_raw",
            vec![vec![sym("f"), sym("f64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bits"), sym("i64"), vec![sym("f64->bits"), sym("f")]],
                    vec![sym("sign"), sym("i64"), vec![sym("shr"), sym("bits"), 63]],
                    vec![sym("abs_bits"), sym("i64"), vec![sym("and"), sym("bits"), 9223372036854775807]]
                ],
                vec![
                    sym("if"),
                    vec![sym("u>="), vec![sym("-"), sym("abs_bits"), 1], 9218868437227405311],
                    vec![sym("tailcall"), "rt_w1n_f64_str_special", sym("abs_bits"), sym("sign")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                        vec![sym("chk"), sym("i64"), vec![sym("+"), sym("cur"), 48]]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("u>="), sym("chk"), sym("cur")],
                            vec![sym("u<="), sym("chk"), vec![sym("hl-get")]]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![
                                    sym("len"),
                                    sym("i64"),
                                    vec![
                                        sym("call"),
                                        "rt_ryu_format",
                                        sym("abs_bits"),
                                        sym("sign"),
                                        vec![sym("i64->ptr"), vec![sym("+"), sym("cur"), 16]]
                                    ]
                                ],
                                vec![sym("totb"), sym("i64"), vec![sym("and"), vec![sym("+"), sym("len"), 24], -8]],
                                vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("cur")]]
                            ],
                            vec![sym("hp-set"), vec![sym("+"), sym("cur"), sym("totb")]],
                            vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 16]],
                            vec![sym("store"), sym("i64"), sym("pp"), 8, sym("len")],
                            vec![sym("store"), sym("i64"), sym("pp"), vec![sym("+"), 16, sym("len")], 0],
                            vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 2]]]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_w1n_f64_str_slow", sym("abs_bits"), sym("sign")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_f64_str_special",
            vec![vec![sym("abs_bits"), sym("i64")], vec![sym("sign"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>"), sym("abs_bits"), 9218868437227405312],
                vec![sym("ret"), vec![sym("data"), "rt_d_nan"]]
            ],
            vec![
                sym("if"),
                vec![sym("=="), sym("abs_bits"), 9218868437227405312],
                vec![
                    sym("ret"),
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("sign"), 0],
                        vec![sym("data"), "rt_d_neg_inf"],
                        vec![sym("data"), "rt_d_inf"]
                    ]
                ]
            ],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("!="), sym("sign"), 0],
                    vec![sym("data"), "rt_d_neg_zero"],
                    vec![sym("data"), "rt_d_pos_zero"]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_f64_str_slow",
            vec![vec![sym("abs_bits"), sym("i64")], vec![sym("sign"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("buf"), sym("ptr"), vec![sym("ptr+"), vec![sym("alloca"), 48], 8]],
                    vec![sym("buf_i"), sym("i64"), vec![sym("ptr->i64"), sym("buf")]],
                    vec![
                        sym("len"),
                        sym("i64"),
                        vec![sym("call"), "rt_ryu_format", sym("abs_bits"), sym("sign"), sym("buf")]
                    ],
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("len")]],
                    vec![sym("src"), sym("ptr"), vec![sym("i64->ptr"), sym("buf_i")]]
                ],
                vec![
                    sym("memcpy"),
                    vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("out")], 14]],
                    sym("src"),
                    sym("len")
                ],
                vec![sym("ret"), sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_to_str",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 5],
                    vec![
                        sym("let"),
                        vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), vec![sym("and"), vec![sym("load"), sym("i64"), sym("p"), 0], 248], 216],
                            vec![sym("tailcall"), "rt_f64_to_str_raw", vec![sym("load"), sym("f64"), sym("p"), 8]]
                        ],
                        vec![sym("tailcall"), "rt_w1n_fmt_bad"]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![sym("tailcall"), "rt_f64_to_str_raw", vec![sym("i64->f64"), vec![sym("sar"), sym("w"), 3]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![sym("tailcall"), "rt_w1n_f64_str_big", sym("x")]
                ],
                vec![sym("tailcall"), "rt_w1n_fmt_bad"]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_f64_str_big",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("tailcall"), "rt_f64_to_str_raw", vec![sym("call"), "rt_f64_unbox", sym("x")]]
        ],
        vec![
            sym("routine"),
            "rt_el_core",
            vec![vec![sym("w0"), sym("i64")], vec![sym("q"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("u>="), vec![sym("+"), sym("q"), 63], 127],
                vec![sym("tailcall"), "rt_w1n_el_core_cold", sym("w0"), sym("q")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("lz"), sym("i64"), vec![sym("clz"), sym("w0")]],
                    vec![sym("w"), sym("i64"), vec![sym("shl"), sym("w0"), sym("lz")]],
                    vec![sym("exp2_base"), sym("i64"), 0],
                    vec![sym("elo"), sym("i64"), 0],
                    vec![sym("ehi"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("q"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("k"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("shr"), vec![sym("*"), sym("q"), 1217359], 19], 1]
                            ],
                            vec![
                                sym("ep"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![sym("val->i64"), vec![sym("data"), "rt_d_w1n_ryu_hot_pos"]],
                                        vec![sym("shl"), sym("q"), 4]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("exp2_base"),
                            vec![sym("+"), vec![sym("-"), vec![sym("+"), sym("k"), sym("q")], sym("lz")], 10]
                        ],
                        vec![sym("set!"), sym("elo"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                        vec![sym("set!"), sym("ehi"), vec![sym("load"), sym("i64"), sym("ep"), 8]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ae"), sym("i64"), vec![sym("-"), 0, sym("q")]],
                            vec![
                                sym("k"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("shr"), vec![sym("*"), sym("ae"), 1217359], 19], 1]
                            ],
                            vec![
                                sym("ep"),
                                sym("ptr"),
                                vec![
                                    sym("i64->ptr"),
                                    vec![
                                        sym("+"),
                                        vec![sym("val->i64"), vec![sym("data"), "rt_d_w1n_ryu_hot_inv"]],
                                        vec![sym("shl"), sym("ae"), 4]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("exp2_base"),
                            vec![sym("-"), vec![sym("-"), vec![sym("-"), 11, sym("lz")], sym("ae")], sym("k")]
                        ],
                        vec![sym("set!"), sym("elo"), vec![sym("load"), sym("i64"), sym("ep"), 0]],
                        vec![sym("set!"), sym("ehi"), vec![sym("load"), sym("i64"), sym("ep"), 8]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("hi_w"),
                            sym("i64"),
                            vec![sym("or"), vec![sym("shl"), sym("ehi"), 3], vec![sym("shr"), sym("elo"), 61]]
                        ],
                        vec![sym("lo_w"), sym("i64"), vec![sym("shl"), sym("elo"), 3]],
                        vec![sym("p0_hi"), sym("i64"), vec![sym("umulh"), sym("w"), sym("lo_w")]],
                        vec![sym("p1_lo"), sym("i64"), vec![sym("*"), sym("w"), sym("hi_w")]],
                        vec![sym("p1_hi"), sym("i64"), vec![sym("umulh"), sym("w"), sym("hi_w")]],
                        vec![sym("mid_sum"), sym("i64"), vec![sym("+"), sym("p1_lo"), sym("p0_hi")]],
                        vec![
                            sym("carry"),
                            sym("i64"),
                            vec![sym("select"), vec![sym("u<"), sym("mid_sum"), sym("p1_lo")], 1, 0]
                        ],
                        vec![sym("upper"), sym("i64"), vec![sym("+"), sym("p1_hi"), sym("carry")]],
                        vec![sym("u_low9"), sym("i64"), vec![sym("and"), sym("upper"), 511]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("u_low9"), 511], vec![sym("u>="), sym("mid_sum"), -16]],
                        vec![sym("ret"), -1]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("u_low9"), 0], vec![sym("u<"), sym("mid_sum"), 16]],
                        vec![sym("ret"), -1]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("msb"), sym("i64"), vec![sym("shr"), sym("upper"), 63]],
                            vec![sym("bexp"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("exp2_base"), sym("msb")], 1075]]
                        ],
                        vec![sym("if"), vec![sym("<="), sym("bexp"), 0], vec![sym("ret"), -1]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("mant"), sym("i64"), vec![sym("shr"), sym("upper"), vec![sym("+"), 9, sym("msb")]]],
                                vec![sym("half_bit"), sym("i64"), vec![sym("and"), sym("mant"), 1]]
                            ],
                            vec![sym("set!"), sym("mant"), vec![sym("shr"), vec![sym("+"), sym("mant"), sym("half_bit")], 1]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("shr"), sym("mant"), 53], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("mant"), vec![sym("shr"), sym("mant"), 1]],
                                    vec![sym("set!"), sym("bexp"), vec![sym("+"), sym("bexp"), 1]]
                                ]
                            ],
                            vec![sym("if"), vec![sym(">="), sym("bexp"), 2047], vec![sym("ret"), 9218868437227405312]],
                            vec![
                                sym("ret"),
                                vec![sym("or"), vec![sym("shl"), sym("bexp"), 52], vec![sym("and"), sym("mant"), 4503599627370495]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_el_scan through rt_big_pow (part 5 of 10 of xa-air-rt-w1n-flt-routines).
// local
fn xa_air_rt_w1n_flt_part_5() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_el_scan",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("os"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os")], 8]],
                    vec![sym("sp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("os"), 16]]],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("neg"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("c"), 32],
                                vec![sym("=="), sym("c"), 10],
                                vec![sym("=="), sym("c"), 9],
                                vec![sym("=="), sym("c"), 13]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                            vec![sym("break")]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym(">="), sym("i"), sym("slen")], vec![sym("ret"), -1]],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("c0"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("c0"), 45],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("neg"), 1],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("c0"), 43],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("w"), sym("i64"), 0],
                        vec![sym("nd"), sym("i64"), 0],
                        vec![sym("exp_adj"), sym("i64"), 0],
                        vec![sym("trunc_f"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("slen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("d"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                vec![sym("break")]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("!="), sym("nd"), 0], vec![sym("!="), sym("d"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("nd"), 19],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("w"), vec![sym("+"), vec![sym("*"), sym("w"), 10], sym("d")]],
                                        vec![sym("set!"), sym("nd"), vec![sym("+"), sym("nd"), 1]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("exp_adj"), vec![sym("+"), sym("exp_adj"), 1]],
                                        vec![sym("if"), vec![sym("!="), sym("d"), 0], vec![sym("set!"), sym("trunc_f"), 1]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("<"), sym("i"), sym("slen")],
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]],
                                46
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("slen")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d"),
                                            sym("i64"),
                                            vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                        vec![sym("break")]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("!="), sym("nd"), 0], vec![sym("!="), sym("d"), 0]],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("nd"), 19],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("w"), vec![sym("+"), vec![sym("*"), sym("w"), 10], sym("d")]],
                                                vec![sym("set!"), sym("nd"), vec![sym("+"), sym("nd"), 1]],
                                                vec![sym("set!"), sym("exp_adj"), vec![sym("-"), sym("exp_adj"), 1]]
                                            ],
                                            vec![sym("if"), vec![sym("!="), sym("d"), 0], vec![sym("set!"), sym("trunc_f"), 1]]
                                        ],
                                        vec![sym("set!"), sym("exp_adj"), vec![sym("-"), sym("exp_adj"), 1]]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("e_val"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1n_scan_dec_exp", vec![sym("+"), sym("os"), 16], sym("slen"), sym("i")]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("q"), sym("i64"), vec![sym("+"), sym("exp_adj"), sym("e_val")]]],
                            vec![sym("if"), vec![sym("=="), sym("w"), 0], vec![sym("ret"), -1]],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("q"), 308],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("neg"), 0],
                                        vec![sym("xor"), 9218868437227405312, -9223372036854775808],
                                        9218868437227405312
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("q"), -342],
                                vec![sym("ret"), vec![sym("if"), vec![sym("!="), sym("neg"), 0], -9223372036854775808, 0]]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("res"), sym("i64"), vec![sym("call"), "rt_el_core", sym("w"), sym("q")]]],
                                vec![sym("if"), vec![sym("=="), sym("res"), -1], vec![sym("ret"), -1]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("trunc_f"), 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("res2"),
                                                sym("i64"),
                                                vec![sym("call"), "rt_el_core", vec![sym("+"), sym("w"), 1], sym("q")]
                                            ]
                                        ],
                                        vec![sym("if"), vec![sym("!="), sym("res"), sym("res2")], vec![sym("ret"), -1]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("neg"), 0],
                                    vec![sym("set!"), sym("res"), vec![sym("xor"), sym("res"), -9223372036854775808]]
                                ],
                                vec![sym("ret"), sym("res")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_big_bitlen",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![
                        sym("let"),
                        vec![vec![sym("v"), sym("i64"), vec![sym("sar"), sym("w"), 3]]],
                        vec![sym("if"), vec![sym("<="), sym("v"), 0], vec![sym("ret"), 0]],
                        vec![sym("ret"), vec![sym("-"), 64, vec![sym("clz"), sym("v")]]]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("obj"), sym("i64"), vec![sym("-"), sym("w"), 6]],
                        vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16]],
                        vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 24]]]
                    ],
                    vec![
                        sym("while"),
                        vec![sym(">"), sym("nl"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("top"),
                                    sym("i64"),
                                    vec![
                                        sym("zext"),
                                        sym("i64"),
                                        vec![sym("load"), sym("i32"), sym("lp"), vec![sym("*"), vec![sym("-"), sym("nl"), 1], 4]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("top"), 0],
                                vec![
                                    sym("ret"),
                                    vec![
                                        sym("+"),
                                        vec![sym("shl"), vec![sym("-"), sym("nl"), 1], 5],
                                        vec![sym("-"), 64, vec![sym("clz"), sym("top")]]
                                    ]
                                ],
                                vec![sym("set!"), sym("nl"), vec![sym("-"), sym("nl"), 1]]
                            ]
                        ]
                    ],
                    vec![sym("ret"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_big_shl",
            vec![vec![sym("x"), sym("val")], vec![sym("shift"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![
                    sym("or"),
                    vec![sym("<="), sym("shift"), 0],
                    vec![sym("=="), vec![sym("val->i64"), sym("x")], 0]
                ],
                vec![sym("ret"), sym("x")]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bx"), sym("val"), vec![sym("call"), "rt_to_big", sym("x")]],
                    vec![sym("ob0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("bx")], 6]],
                    vec![sym("nx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob0")], 16]],
                    vec![sym("sx"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("ob0")], 8]],
                    vec![sym("ws"), sym("i64"), vec![sym("shr"), sym("shift"), 5]],
                    vec![sym("bs"), sym("i64"), vec![sym("and"), sym("shift"), 31]],
                    vec![sym("out_n"), sym("i64"), vec![sym("+"), sym("nx"), vec![sym("+"), sym("ws"), 1]]],
                    vec![sym("out"), sym("val"), vec![sym("call"), "rt_alloc_big", sym("out_n"), sym("sx")]],
                    vec![
                        sym("lx"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("bx")], 6], 24]]
                    ],
                    vec![
                        sym("lo"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("out")], 6], 24]]
                    ],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("carry"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("bs"), 0],
                    vec![
                        sym("while"),
                        vec![sym("u<"), sym("i"), sym("nx")],
                        vec![
                            sym("store"),
                            sym("i32"),
                            sym("lo"),
                            vec![sym("*"), vec![sym("+"), sym("i"), sym("ws")], 4],
                            vec![sym("load"), sym("i32"), sym("lx"), vec![sym("*"), sym("i"), 4]]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ],
                    vec![
                        sym("progn"),
                        vec![
                            sym("while"),
                            vec![sym("u<"), sym("i"), sym("nx")],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![
                                        sym("v"),
                                        sym("i64"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lx"), vec![sym("*"), sym("i"), 4]]]
                                    ],
                                    vec![sym("nv"), sym("i64"), vec![sym("or"), vec![sym("shl"), sym("v"), sym("bs")], sym("carry")]]
                                ],
                                vec![
                                    sym("store"),
                                    sym("i32"),
                                    sym("lo"),
                                    vec![sym("*"), vec![sym("+"), sym("i"), sym("ws")], 4],
                                    vec![sym("trunc"), sym("i32"), sym("nv")]
                                ],
                                vec![sym("set!"), sym("carry"), vec![sym("shr"), sym("v"), vec![sym("-"), 32, sym("bs")]]],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            sym("lo"),
                            vec![sym("*"), vec![sym("+"), sym("nx"), sym("ws")], 4],
                            vec![sym("trunc"), sym("i32"), sym("carry")]
                        ]
                    ]
                ],
                vec![sym("tailcall"), "rt_big_norm", sym("out")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_big_pow",
            vec![vec![sym("base"), sym("i64")], vec![sym("exp"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![
                    vec![sym("acc"), sym("val"), vec![sym("i64->val"), 8]],
                    vec![sym("b"), sym("val"), vec![sym("i64->val"), vec![sym("shl"), sym("base"), 3]]],
                    vec![sym("n"), sym("i64"), sym("exp")]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("n"), 0],
                    vec![sym("call-void"), "rt_w1n_sb_charge", 1],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("n"), 1], 0],
                        vec![sym("set!"), sym("acc"), vec![sym("call"), "rt_mul2", sym("acc"), sym("b")]]
                    ],
                    vec![sym("set!"), sym("n"), vec![sym("shr"), sym("n"), 1]],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("n"), 0],
                        vec![sym("set!"), sym("b"), vec![sym("call"), "rt_mul2", sym("b"), sym("b")]]
                    ]
                ],
                vec![sym("ret"), sym("acc")]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_f64_ldexp and rt_w1n_el_core_cold (part 6 of 10 of xa-air-rt-w1n-flt-routines).
// local
fn xa_air_rt_w1n_flt_part_6() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1n_el_core_cold",
            vec![vec![sym("w0"), sym("i64")], vec![sym("q"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("lz"), sym("i64"), vec![sym("clz"), sym("w0")]],
                    vec![sym("w"), sym("i64"), vec![sym("shl"), sym("w0"), sym("lz")]],
                    vec![sym("exp2_base"), sym("i64"), 0],
                    vec![sym("elo"), sym("i64"), 0],
                    vec![sym("ehi"), sym("i64"), 0]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("q"), 0],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("k"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("shr"), vec![sym("*"), sym("q"), 1217359], 19], 1]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("exp2_base"),
                            vec![sym("+"), vec![sym("-"), vec![sym("+"), sym("k"), sym("q")], sym("lz")], 10]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("rlo"), sym("i64")], vec![sym("rhi"), sym("i64")]],
                            vec![sym("call"), "rt_w1n_ryu_ent_cold", sym("q"), 0],
                            vec![sym("set!"), sym("elo"), sym("rlo")],
                            vec![sym("set!"), sym("ehi"), sym("rhi")]
                        ]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("ae"), sym("i64"), vec![sym("-"), 0, sym("q")]],
                            vec![
                                sym("k"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("shr"), vec![sym("*"), sym("ae"), 1217359], 19], 1]
                            ]
                        ],
                        vec![
                            sym("set!"),
                            sym("exp2_base"),
                            vec![sym("-"), vec![sym("-"), vec![sym("-"), 11, sym("lz")], sym("ae")], sym("k")]
                        ],
                        vec![
                            sym("let-mv"),
                            vec![vec![sym("rlo"), sym("i64")], vec![sym("rhi"), sym("i64")]],
                            vec![sym("call"), "rt_w1n_ryu_ent_cold", sym("ae"), 1],
                            vec![sym("set!"), sym("elo"), sym("rlo")],
                            vec![sym("set!"), sym("ehi"), sym("rhi")]
                        ]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("hi_w"),
                            sym("i64"),
                            vec![sym("or"), vec![sym("shl"), sym("ehi"), 3], vec![sym("shr"), sym("elo"), 61]]
                        ],
                        vec![sym("lo_w"), sym("i64"), vec![sym("shl"), sym("elo"), 3]],
                        vec![sym("p0_hi"), sym("i64"), vec![sym("umulh"), sym("w"), sym("lo_w")]],
                        vec![sym("p1_lo"), sym("i64"), vec![sym("*"), sym("w"), sym("hi_w")]],
                        vec![sym("p1_hi"), sym("i64"), vec![sym("umulh"), sym("w"), sym("hi_w")]],
                        vec![sym("mid_sum"), sym("i64"), vec![sym("+"), sym("p1_lo"), sym("p0_hi")]],
                        vec![
                            sym("carry"),
                            sym("i64"),
                            vec![sym("select"), vec![sym("u<"), sym("mid_sum"), sym("p1_lo")], 1, 0]
                        ],
                        vec![sym("upper"), sym("i64"), vec![sym("+"), sym("p1_hi"), sym("carry")]],
                        vec![sym("u_low9"), sym("i64"), vec![sym("and"), sym("upper"), 511]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("u_low9"), 511], vec![sym("u>="), sym("mid_sum"), -16]],
                        vec![sym("ret"), -1]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("and"), vec![sym("=="), sym("u_low9"), 0], vec![sym("u<"), sym("mid_sum"), 16]],
                        vec![sym("ret"), -1]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("msb"), sym("i64"), vec![sym("shr"), sym("upper"), 63]],
                            vec![sym("bexp"), sym("i64"), vec![sym("+"), vec![sym("+"), sym("exp2_base"), sym("msb")], 1075]]
                        ],
                        vec![sym("if"), vec![sym("<="), sym("bexp"), 0], vec![sym("ret"), -1]],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("mant"), sym("i64"), vec![sym("shr"), sym("upper"), vec![sym("+"), 9, sym("msb")]]],
                                vec![sym("half_bit"), sym("i64"), vec![sym("and"), sym("mant"), 1]]
                            ],
                            vec![sym("set!"), sym("mant"), vec![sym("shr"), vec![sym("+"), sym("mant"), sym("half_bit")], 1]],
                            vec![
                                sym("if"),
                                vec![sym("!="), vec![sym("shr"), sym("mant"), 53], 0],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("mant"), vec![sym("shr"), sym("mant"), 1]],
                                    vec![sym("set!"), sym("bexp"), vec![sym("+"), sym("bexp"), 1]]
                                ]
                            ],
                            vec![sym("if"), vec![sym(">="), sym("bexp"), 2047], vec![sym("ret"), 9218868437227405312]],
                            vec![
                                sym("ret"),
                                vec![sym("or"), vec![sym("shl"), sym("bexp"), 52], vec![sym("and"), sym("mant"), 4503599627370495]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_f64_ldexp",
            vec![vec![sym("x_in"), sym("f64")], vec![sym("k_in"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("x"), sym("f64"), sym("x_in")],
                    vec![sym("k"), sym("i64"), sym("k_in")],
                    vec![sym("two64"), sym("f64"), vec![sym("bits->f64"), 4895412794951729152]],
                    vec![sym("two"), sym("f64"), vec![sym("bits->f64"), 4611686018427387904]]
                ],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("k"), 64],
                    vec![sym("set!"), sym("x"), vec![sym("fdiv"), sym("x"), sym("two64")]],
                    vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 64]]
                ],
                vec![
                    sym("while"),
                    vec![sym(">="), sym("k"), 1],
                    vec![sym("set!"), sym("x"), vec![sym("fdiv"), sym("x"), sym("two")]],
                    vec![sym("set!"), sym("k"), vec![sym("-"), sym("k"), 1]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), sym("k"), -64],
                    vec![sym("set!"), sym("x"), vec![sym("fmul"), sym("x"), sym("two64")]],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 64]]
                ],
                vec![
                    sym("while"),
                    vec![sym("<="), sym("k"), -1],
                    vec![sym("set!"), sym("x"), vec![sym("fmul"), sym("x"), sym("two")]],
                    vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                ],
                vec![sym("ret"), sym("x")]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_f64_parse_exact (part 7 of 10 of xa-air-rt-w1n-flt-routines).
// local
fn xa_air_rt_w1n_flt_part_7() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_f64_parse_exact",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("os0"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2]],
                    vec![sym("slen"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("os0")], 8]],
                    vec![sym("sp0"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("os0"), 16]]],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("neg"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("i")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("c"), 32],
                                vec![sym("=="), sym("c"), 10],
                                vec![sym("=="), sym("c"), 9],
                                vec![sym("=="), sym("c"), 13]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                            vec![sym("break")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("i"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c0"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("i")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("c0"), 45],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("neg"), 1],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("c0"), 43],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("sig"), sym("i64"), 0],
                        vec![sym("frac_len"), sym("i64"), 0],
                        vec![sym("saw_nz"), sym("i64"), 0],
                        vec![sym("saw_digit"), sym("i64"), 0],
                        vec![sym("sticky_800"), sym("i64"), 0],
                        vec![sym("j"), sym("i64"), sym("i")]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("j"), sym("slen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("d"),
                                    sym("i64"),
                                    vec![
                                        sym("-"),
                                        vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("j")]],
                                        48
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                vec![sym("break")]
                            ],
                            vec![sym("set!"), sym("saw_digit"), 1],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("!="), sym("saw_nz"), 0], vec![sym("!="), sym("d"), 0]],
                                vec![
                                    sym("progn"),
                                    vec![sym("set!"), sym("saw_nz"), 1],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("sig"), 800],
                                        vec![sym("if"), vec![sym("!="), sym("d"), 0], vec![sym("set!"), sym("sticky_800"), 1]]
                                    ],
                                    vec![sym("set!"), sym("sig"), vec![sym("+"), sym("sig"), 1]]
                                ]
                            ],
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("<"), sym("j"), sym("slen")],
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("j")]],
                                46
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("j"), sym("slen")],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d"),
                                            sym("i64"),
                                            vec![
                                                sym("-"),
                                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp0"), sym("j")]],
                                                48
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                        vec![sym("break")]
                                    ],
                                    vec![sym("set!"), sym("saw_digit"), 1],
                                    vec![sym("set!"), sym("frac_len"), vec![sym("+"), sym("frac_len"), 1]],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("!="), sym("saw_nz"), 0], vec![sym("!="), sym("d"), 0]],
                                        vec![
                                            sym("progn"),
                                            vec![sym("set!"), sym("saw_nz"), 1],
                                            vec![
                                                sym("if"),
                                                vec![sym(">="), sym("sig"), 800],
                                                vec![sym("if"), vec![sym("!="), sym("d"), 0], vec![sym("set!"), sym("sticky_800"), 1]]
                                            ],
                                            vec![sym("set!"), sym("sig"), vec![sym("+"), sym("sig"), 1]]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("j"), vec![sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("e_val"),
                                sym("i64"),
                                vec![sym("call"), "rt_w1n_scan_dec_exp", vec![sym("+"), sym("os0"), 16], sym("slen"), sym("j")]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("saw_nz"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("z_neg"),
                                        sym("i64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("and"), vec![sym("!="), sym("neg"), 0], vec![sym("!="), sym("saw_digit"), 0]],
                                            1,
                                            0
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("tailcall"),
                                    "rt_f64_box",
                                    vec![sym("bits->f64"), vec![sym("if"), vec![sym("!="), sym("z_neg"), 0], -9223372036854775808, 0]]
                                ]
                            ]
                        ],
                        vec![
                            sym("let*"),
                            vec![
                                vec![sym("keep_sig"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("sig"), 800], 801, sym("sig")]],
                                vec![sym("e"), sym("i64"), vec![sym("-"), sym("e_val"), sym("frac_len")]],
                                vec![
                                    sym("e_adj"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym(">"), sym("sig"), 800],
                                        vec![sym("+"), sym("e"), vec![sym("-"), sym("sig"), 801]],
                                        sym("e")
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym(">="), vec![sym("+"), vec![sym("-"), sym("keep_sig"), 1], sym("e_adj")], 309],
                                vec![
                                    sym("tailcall"),
                                    "rt_f64_box",
                                    vec![
                                        sym("bits->f64"),
                                        vec![
                                            sym("if"),
                                            vec![sym("!="), sym("neg"), 0],
                                            vec![sym("xor"), 9218868437227405312, -9223372036854775808],
                                            9218868437227405312
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("<="), vec![sym("+"), sym("keep_sig"), sym("e_adj")], -326],
                                vec![
                                    sym("tailcall"),
                                    "rt_f64_box",
                                    vec![sym("bits->f64"), vec![sym("if"), vec![sym("!="), sym("neg"), 0], -9223372036854775808, 0]]
                                ]
                            ],
                            vec![
                                sym("let*"),
                                vec![
                                    vec![sym("digbuf"), sym("val"), vec![sym("call"), "rt_str_alloc", sym("keep_sig")]],
                                    vec![
                                        sym("sp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("s")], 2], 16]]
                                    ],
                                    vec![
                                        sym("dp"),
                                        sym("ptr"),
                                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("-"), vec![sym("val->i64"), sym("digbuf")], 2], 16]]
                                    ],
                                    vec![sym("k"), sym("i64"), sym("i")],
                                    vec![sym("wp"), sym("i64"), 0],
                                    vec![sym("nz2"), sym("i64"), 0],
                                    vec![sym("max_fill"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("sig"), 800], 800, sym("sig")]]
                                ],
                                vec![
                                    sym("while"),
                                    vec![sym("and"), vec![sym("<"), sym("k"), sym("slen")], vec![sym("<"), sym("wp"), sym("max_fill")]],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("d"),
                                                sym("i64"),
                                                vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("k")]], 48]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                            vec![sym("break")]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym("or"), vec![sym("!="), sym("nz2"), 0], vec![sym("!="), sym("d"), 0]],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("nz2"), 1],
                                                vec![
                                                    sym("store"),
                                                    sym("i8"),
                                                    sym("dp"),
                                                    sym("wp"),
                                                    vec![sym("trunc"), sym("i8"), vec![sym("+"), sym("d"), 48]]
                                                ],
                                                vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 1]]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("<"), sym("k"), sym("slen")],
                                        vec![
                                            sym("=="),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("k")]],
                                            46
                                        ],
                                        vec![sym("<"), sym("wp"), sym("max_fill")]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]],
                                        vec![
                                            sym("while"),
                                            vec![sym("and"), vec![sym("<"), sym("k"), sym("slen")], vec![sym("<"), sym("wp"), sym("max_fill")]],
                                            vec![
                                                sym("let"),
                                                vec![
                                                    vec![
                                                        sym("d"),
                                                        sym("i64"),
                                                        vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("k")]], 48]
                                                    ]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("or"), vec![sym("<"), sym("d"), 0], vec![sym(">"), sym("d"), 9]],
                                                    vec![sym("break")]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("or"), vec![sym("!="), sym("nz2"), 0], vec![sym("!="), sym("d"), 0]],
                                                    vec![
                                                        sym("progn"),
                                                        vec![sym("set!"), sym("nz2"), 1],
                                                        vec![
                                                            sym("store"),
                                                            sym("i8"),
                                                            sym("dp"),
                                                            sym("wp"),
                                                            vec![sym("trunc"), sym("i8"), vec![sym("+"), sym("d"), 48]]
                                                        ],
                                                        vec![sym("set!"), sym("wp"), vec![sym("+"), sym("wp"), 1]]
                                                    ]
                                                ],
                                                vec![sym("set!"), sym("k"), vec![sym("+"), sym("k"), 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("sig"), 800],
                                    vec![
                                        sym("store"),
                                        sym("i8"),
                                        sym("dp"),
                                        800,
                                        vec![sym("trunc"), sym("i8"), vec![sym("if"), vec![sym("!="), sym("sticky_800"), 0], 49, 48]]
                                    ]
                                ],
                                vec![
                                    sym("let*"),
                                    vec![
                                        vec![sym("dval"), sym("val"), vec![sym("call"), "rt_b_string_to_number", sym("digbuf")]],
                                        vec![sym("num"), sym("val"), sym("dval")],
                                        vec![sym("den"), sym("val"), vec![sym("i64->val"), 8]]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym(">="), sym("e_adj"), 0],
                                        vec![
                                            sym("let"),
                                            vec![vec![sym("p10"), sym("val"), vec![sym("call"), "rt_big_pow", 10, sym("e_adj")]]],
                                            vec![sym("set!"), sym("num"), vec![sym("call"), "rt_mul2", sym("dval"), sym("p10")]]
                                        ],
                                        vec![sym("set!"), sym("den"), vec![sym("call"), "rt_big_pow", 10, vec![sym("-"), 0, sym("e_adj")]]]
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![sym("bl_n"), sym("i64"), vec![sym("call"), "rt_big_bitlen", sym("num")]],
                                            vec![sym("bl_d"), sym("i64"), vec![sym("call"), "rt_big_bitlen", sym("den")]],
                                            vec![sym("k0"), sym("i64"), vec![sym("-"), 52, vec![sym("-"), sym("bl_n"), sym("bl_d")]]],
                                            vec![sym("nn"), sym("val"), sym("num")],
                                            vec![sym("dd"), sym("val"), sym("den")]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![sym(">="), sym("k0"), 0],
                                            vec![sym("set!"), sym("nn"), vec![sym("call"), "rt_big_shl", sym("num"), sym("k0")]],
                                            vec![
                                                sym("set!"),
                                                sym("dd"),
                                                vec![sym("call"), "rt_big_shl", sym("den"), vec![sym("-"), 0, sym("k0")]]
                                            ]
                                        ],
                                        vec![
                                            sym("let*"),
                                            vec![
                                                vec![sym("q0"), sym("val"), vec![sym("call"), "rt_div2", sym("nn"), sym("dd")]],
                                                vec![
                                                    sym("k1"),
                                                    sym("i64"),
                                                    vec![
                                                        sym("if"),
                                                        vec![
                                                            sym("<"),
                                                            vec![sym("call"), "rt_cmp", sym("q0"), vec![sym("i64->val"), vec![sym("shl"), 4503599627370496, 3]]],
                                                            0
                                                        ],
                                                        vec![sym("+"), sym("k0"), 1],
                                                        sym("k0")
                                                    ]
                                                ],
                                                vec![sym("kf"), sym("i64"), vec![sym("if"), vec![sym(">"), sym("k1"), 1074], 1074, sym("k1")]],
                                                vec![sym("nn2"), sym("val"), sym("num")],
                                                vec![sym("dd2"), sym("val"), sym("den")]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym(">="), sym("kf"), 0],
                                                vec![sym("set!"), sym("nn2"), vec![sym("call"), "rt_big_shl", sym("num"), sym("kf")]],
                                                vec![
                                                    sym("set!"),
                                                    sym("dd2"),
                                                    vec![sym("call"), "rt_big_shl", sym("den"), vec![sym("-"), 0, sym("kf")]]
                                                ]
                                            ],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![sym("q"), sym("val"), vec![sym("call"), "rt_div2", sym("nn2"), sym("dd2")]],
                                                    vec![sym("rem"), sym("val"), vec![sym("call"), "rt_mod2", sym("nn2"), sym("dd2")]],
                                                    vec![sym("r2"), sym("val"), vec![sym("call"), "rt_mul2", sym("rem"), vec![sym("i64->val"), 16]]],
                                                    vec![sym("c"), sym("i64"), vec![sym("call"), "rt_cmp", sym("r2"), sym("dd2")]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![
                                                        sym("or"),
                                                        vec![sym(">"), sym("c"), 0],
                                                        vec![
                                                            sym("and"),
                                                            vec![sym("=="), sym("c"), 0],
                                                            vec![sym("!="), vec![sym("and"), vec![sym("call"), "rt_val_to_i64", sym("q")], 1], 0]
                                                        ]
                                                    ],
                                                    vec![sym("set!"), sym("q"), vec![sym("call"), "rt_add2", sym("q"), vec![sym("i64->val"), 8]]]
                                                ],
                                                vec![
                                                    sym("let*"),
                                                    vec![
                                                        vec![sym("qi"), sym("i64"), vec![sym("call"), "rt_val_to_i64", sym("q")]],
                                                        vec![sym("bl_q"), sym("i64"), vec![sym("-"), 64, vec![sym("clz"), sym("qi")]]],
                                                        vec![
                                                            sym("res"),
                                                            sym("f64"),
                                                            vec![
                                                                sym("if"),
                                                                vec![sym(">"), vec![sym("-"), sym("bl_q"), sym("kf")], 1024],
                                                                vec![sym("bits->f64"), 9218868437227405312],
                                                                vec![sym("call"), "rt_f64_ldexp", vec![sym("i64->f64"), sym("qi")], sym("kf")]
                                                            ]
                                                        ],
                                                        vec![sym("rbits"), sym("i64"), vec![sym("f64->bits"), sym("res")]]
                                                    ],
                                                    vec![
                                                        sym("if"),
                                                        vec![sym("!="), sym("neg"), 0],
                                                        vec![sym("set!"), sym("rbits"), vec![sym("xor"), sym("rbits"), -9223372036854775808]]
                                                    ],
                                                    vec![sym("tailcall"), "rt_f64_box", vec![sym("bits->f64"), sym("rbits")]]
                                                ]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Returns the optional e/E exponent step of rt_f64_parse_fast_raw, spliced into it: at most four exponent digits, else tailcall general.
// local
fn xa_air_rt_w1n_parse_fast_exp_step() -> Val {
    vec![
        sym("if"),
        vec![sym("<"), sym("i"), sym("slen")],
        vec![
            sym("if"),
            vec![
                sym("=="),
                vec![sym("or"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]], 32],
                101
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("e_neg"), sym("i64"), 0],
                    vec![sym("e_val"), sym("i64"), 0],
                    vec![sym("e_dig"), sym("i64"), 0]
                ],
                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("i"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("ce1"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("ce1"), 45],
                            vec![
                                sym("progn"),
                                vec![sym("set!"), sym("e_neg"), 1],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ce1"), 43],
                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("d"),
                                sym("i64"),
                                vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]], 48]
                            ]
                        ],
                        vec![sym("if"), vec![sym("u>="), sym("d"), 10], vec![sym("break")]],
                        vec![
                            sym("if"),
                            vec![sym(">="), sym("e_dig"), 4],
                            vec![sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]
                        ],
                        vec![sym("set!"), sym("e_val"), vec![sym("+"), vec![sym("*"), sym("e_val"), 10], sym("d")]],
                        vec![sym("set!"), sym("e_dig"), vec![sym("+"), sym("e_dig"), 1]],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("e_dig"), 0],
                    vec![sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")],
                    vec![
                        sym("set!"),
                        sym("exp"),
                        vec![
                            sym("+"),
                            sym("exp"),
                            vec![sym("select"), vec![sym("!="), sym("e_neg"), 0], vec![sym("-"), 0, sym("e_val")], sym("e_val")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_f64_parse_fast_raw (part 8 of 10 of xa-air-rt-w1n-flt-routines).
// local
fn xa_air_rt_w1n_flt_part_8() -> Val {
    vec![vec![sym("routine"), "rt_f64_parse_fast_raw", vec![vec![sym("s"), sym("val")], vec![sym("slen"), sym("i64")]], sym("->"), vec![sym("val")], vec![sym("attrs"), sym("noguard")], vec![sym("if"), vec![sym("or"), vec![sym("<="), sym("slen"), 0], vec![sym(">"), sym("slen"), 32]], vec![sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]], vec![sym("let*"), vec![vec![sym("p"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("s")], 14]]], vec![sym("first"), sym("i64"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 0]]], vec![sym("is_d0"), sym("i64"), vec![sym("select"), vec![sym("u<"), vec![sym("-"), sym("first"), 48], 10], 1, 0]]], vec![sym("if"), vec![sym("or"), vec![sym("!="), sym("is_d0"), 0], vec![sym("=="), sym("first"), 45], vec![sym("=="), sym("first"), 43]], vec![sym("let"), vec![vec![sym("i"), sym("i64"), vec![sym("select"), vec![sym("!="), sym("is_d0"), 0], 0, 1]], vec![sym("w"), sym("i64"), 0], vec![sym("sig"), sym("i64"), 0], vec![sym("saw_digit"), sym("i64"), 0], vec![sym("exp"), sym("i64"), 0], vec![sym("in_frac"), sym("i64"), 0]], vec![sym("if"), vec![sym("<"), sym("i"), sym("slen")], vec![sym("progn"), vec![sym("let"), vec![vec![sym("d0"), sym("i64"), vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]], 48]]], vec![sym("if"), vec![sym("and"), vec![sym("u<"), sym("d0"), 10], vec![sym("<"), vec![sym("+"), sym("i"), 1], sym("slen")], vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), vec![sym("+"), sym("i"), 1]]], 46]], vec![sym("progn"), vec![sym("set!"), sym("saw_digit"), 1], vec![sym("set!"), sym("w"), sym("d0")], vec![sym("set!"), sym("sig"), vec![sym("select"), vec![sym("!="), sym("d0"), 0], 1, 0]], vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 2]], vec![sym("set!"), sym("in_frac"), 1]], vec![sym("progn"), vec![sym("while"), vec![sym("and"), vec![sym("<"), sym("i"), sym("slen")], vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]], 48]], vec![sym("set!"), sym("saw_digit"), 1], vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]], vec![sym("while"), vec![sym("and"), vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("slen")], vec![sym("<="), sym("sig"), 11]], vec![sym("let"), vec![vec![sym("v0"), sym("i64"), vec![sym("xor"), vec![sym("load"), sym("i64"), sym("p"), sym("i")], 3472328296227680304]]], vec![sym("if"), vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("v0"), vec![sym("+"), sym("v0"), 434041037028460038]], -1085102592571150096], 0], vec![sym("break")]], vec![sym("let*"), vec![vec![sym("v1"), sym("i64"), vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v0"), 2561], 8], 71777214294589695]], vec![sym("v2"), sym("i64"), vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v1"), 6553601], 16], 281470681808895]], vec![sym("d8"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("v2"), 42949672960001], 32]]], vec![sym("set!"), sym("saw_digit"), 1], vec![sym("set!"), sym("w"), vec![sym("+"), vec![sym("*"), sym("w"), 100000000], sym("d8")]], vec![sym("set!"), sym("sig"), vec![sym("+"), sym("sig"), 8]], vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]]]], vec![sym("while"), vec![sym("<"), sym("i"), sym("slen")], vec![sym("let"), vec![vec![sym("d"), sym("i64"), vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]], 48]]], vec![sym("if"), vec![sym("u>="), sym("d"), 10], vec![sym("break")]], vec![sym("set!"), sym("saw_digit"), 1], vec![sym("if"), vec![sym(">="), sym("sig"), 19], vec![sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]], vec![sym("set!"), sym("w"), vec![sym("+"), vec![sym("*"), sym("w"), 10], sym("d")]], vec![sym("set!"), sym("sig"), vec![sym("+"), sym("sig"), 1]], vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]]], vec![sym("if"), vec![sym("and"), vec![sym("<"), sym("i"), sym("slen")], vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]], 46]], vec![sym("progn"), vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]], vec![sym("set!"), sym("in_frac"), 1]]]]]], vec![sym("if"), vec![sym("!="), sym("in_frac"), 0], vec![sym("let"), vec![vec![sym("frac_start"), sym("i64"), sym("i")]], vec![sym("if"), vec![sym("=="), sym("sig"), 0], vec![sym("while"), vec![sym("and"), vec![sym("<"), sym("i"), sym("slen")], vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]], 48]], vec![sym("set!"), sym("saw_digit"), 1], vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]]], vec![sym("let"), vec![vec![sym("sig_rem"), sym("i64"), vec![sym("-"), 19, sym("sig")]]], vec![sym("while"), vec![sym("and"), vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("slen")], vec![sym(">="), sym("sig_rem"), 8]], vec![sym("let"), vec![vec![sym("v0"), sym("i64"), vec![sym("xor"), vec![sym("load"), sym("i64"), sym("p"), sym("i")], 3472328296227680304]]], vec![sym("if"), vec![sym("!="), vec![sym("and"), vec![sym("or"), sym("v0"), vec![sym("+"), sym("v0"), 434041037028460038]], -1085102592571150096], 0], vec![sym("break")]], vec![sym("let*"), vec![vec![sym("v1"), sym("i64"), vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v0"), 2561], 8], 71777214294589695]], vec![sym("v2"), sym("i64"), vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v1"), 6553601], 16], 281470681808895]], vec![sym("d8"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("v2"), 42949672960001], 32]]], vec![sym("set!"), sym("saw_digit"), 1], vec![sym("set!"), sym("w"), vec![sym("+"), vec![sym("*"), sym("w"), 100000000], sym("d8")]], vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]], vec![sym("set!"), sym("sig_rem"), vec![sym("-"), sym("sig_rem"), 8]]]]], vec![sym("if"), vec![sym("and"), vec![sym("<="), vec![sym("+"), sym("i"), 4], sym("slen")], vec![sym(">="), sym("sig_rem"), 4]], vec![sym("let*"), vec![vec![sym("ch4"), sym("i64"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("p"), sym("i")]]], vec![sym("mask4"), sym("i64"), 4042322160], vec![sym("ascii4"), sym("i64"), 808464432]], vec![sym("if"), vec![sym("=="), vec![sym("or"), vec![sym("xor"), vec![sym("and"), sym("ch4"), sym("mask4")], sym("ascii4")], vec![sym("xor"), vec![sym("and"), vec![sym("+"), sym("ch4"), 101058054], sym("mask4")], sym("ascii4")]], 0], vec![sym("let*"), vec![vec![sym("v0"), sym("i64"), vec![sym("and"), sym("ch4"), 252645135]], vec![sym("v1"), sym("i64"), vec![sym("+"), vec![sym("*"), vec![sym("and"), sym("v0"), 16711935], 10], vec![sym("and"), vec![sym("shr"), sym("v0"), 8], 16711935]]], vec![sym("d4"), sym("i64"), vec![sym("+"), vec![sym("*"), vec![sym("and"), sym("v1"), 65535], 100], vec![sym("shr"), sym("v1"), 16]]]], vec![sym("set!"), sym("saw_digit"), 1], vec![sym("set!"), sym("w"), vec![sym("+"), vec![sym("*"), sym("w"), 10000], sym("d4")]], vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 4]], vec![sym("set!"), sym("sig_rem"), vec![sym("-"), sym("sig_rem"), 4]]]]]], vec![sym("while"), vec![sym("<"), sym("i"), sym("slen")], vec![sym("let"), vec![vec![sym("d"), sym("i64"), vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), sym("i")]], 48]]], vec![sym("if"), vec![sym("u>="), sym("d"), 10], vec![sym("break")]], vec![sym("set!"), sym("saw_digit"), 1], vec![sym("if"), vec![sym("<="), sym("sig_rem"), 0], vec![sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]], vec![sym("set!"), sym("w"), vec![sym("+"), vec![sym("*"), sym("w"), 10], sym("d")]], vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]], vec![sym("set!"), sym("sig_rem"), vec![sym("-"), sym("sig_rem"), 1]]]], vec![sym("set!"), sym("exp"), vec![sym("-"), sym("frac_start"), sym("i")]]]]], xa_air_rt_w1n_parse_fast_exp_step(), vec![sym("if"), vec![sym("and"), vec![sym("=="), sym("i"), sym("slen")], vec![sym("!="), sym("saw_digit"), 0]], vec![sym("let"), vec![vec![sym("neg"), sym("i64"), vec![sym("select"), vec![sym("=="), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("p"), 0]], 45], -9223372036854775808, 0]]], vec![sym("if"), vec![sym("=="), sym("w"), 0], vec![sym("tailcall"), "rt_f64_box", vec![sym("bits->f64"), sym("neg")]]], vec![sym("if"), vec![sym("and"), vec![sym("u<="), sym("w"), 9007199254740992], vec![sym("u<="), vec![sym("+"), sym("exp"), 22], 44]], vec![sym("let"), vec![vec![sym("f"), sym("f64"), vec![sym("i64->f64"), sym("w")]]], vec![sym("if"), vec![sym(">"), sym("exp"), 0], vec![sym("set!"), sym("f"), vec![sym("fmul"), sym("f"), vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_f64_pow10"]]], sym("exp"), 8, 0]]], vec![sym("if"), vec![sym("<"), sym("exp"), 0], vec![sym("set!"), sym("f"), vec![sym("fdiv"), sym("f"), vec![sym("loadx"), sym("f64"), vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_f64_pow10"]]], vec![sym("-"), 0, sym("exp")], 8, 0]]]]], vec![sym("tailcall"), "rt_f64_box", vec![sym("bits->f64"), vec![sym("or"), vec![sym("f64->bits"), sym("f")], sym("neg")]]]]], vec![sym("if"), vec![sym("and"), vec![sym(">="), sym("exp"), -342], vec![sym("<="), sym("exp"), 308]], vec![sym("tailcall"), "rt_w1n_f64_parse_el", sym("s"), sym("w"), sym("exp"), sym("neg")]]]]]]]]], vec![sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]]]
}

/// Wave 1 numeric routines rt_w1n_f64_parse_general (part 9 of 10 of xa-air-rt-w1n-flt-routines).
// local
fn xa_air_rt_w1n_flt_part_9() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1n_f64_parse_general",
            vec![vec![sym("s"), sym("val")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("sp"),
                        sym("ptr"),
                        vec![sym("i64->ptr"), vec![sym("+"), vec![sym("val->i64"), sym("s")], 14]]
                    ],
                    vec![sym("i"), sym("i64"), 0],
                    vec![sym("neg"), sym("i64"), 0],
                    vec![sym("saw_digit"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), sym("slen")],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]]
                            ]
                        ],
                        vec![sym("if"), vec![sym(">"), sym("c"), 32], vec![sym("break")]],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("c"), 32],
                                vec![sym("=="), sym("c"), 10],
                                vec![sym("=="), sym("c"), 9],
                                vec![sym("=="), sym("c"), 13]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                            vec![sym("break")]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("i"), sym("slen")],
                    vec![sym("tailcall"), "rt_f64_box", vec![sym("bits->f64"), 0]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("c0"),
                            sym("i64"),
                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("c0"), 45],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("neg"), 1],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("c0"), 43],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), vec![sym("-"), sym("slen"), sym("i")], 3],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("c0n"),
                                sym("i64"),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("u>="), vec![sym("-"), sym("c0n"), 48], 10],
                                vec![sym("!="), sym("c0n"), 46]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![sym("c1"), sym("i64"), vec![sym("or"), sym("c0n"), 32]],
                                    vec![
                                        sym("c2"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), vec![sym("+"), sym("i"), 1]]],
                                            32
                                        ]
                                    ],
                                    vec![
                                        sym("c3"),
                                        sym("i64"),
                                        vec![
                                            sym("or"),
                                            vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), vec![sym("+"), sym("i"), 2]]],
                                            32
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("c1"), 110],
                                        vec![sym("=="), sym("c2"), 97],
                                        vec![sym("=="), sym("c3"), 110]
                                    ],
                                    vec![sym("tailcall"), "rt_f64_box", vec![sym("bits->f64"), 9221120237041090560]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("c1"), 105],
                                        vec![sym("=="), sym("c2"), 110],
                                        vec![sym("=="), sym("c3"), 102]
                                    ],
                                    vec![
                                        sym("tailcall"),
                                        "rt_f64_box",
                                        vec![
                                            sym("bits->f64"),
                                            vec![
                                                sym("if"),
                                                vec![sym("!="), sym("neg"), 0],
                                                vec![sym("xor"), 9218868437227405312, -9223372036854775808],
                                                9218868437227405312
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![sym("mant"), sym("i64"), 0],
                        vec![sym("sig_cnt"), sym("i64"), 0],
                        vec![sym("dec_exp"), sym("i64"), 0],
                        vec![sym("trunc_f"), sym("i64"), 0]
                    ],
                    vec![
                        sym("while"),
                        vec![sym("<"), sym("i"), sym("slen")],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym(">"), sym("sig_cnt"), 0],
                                vec![sym("<="), sym("sig_cnt"), 11],
                                vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("slen")]
                            ],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("v0"),
                                        sym("i64"),
                                        vec![sym("xor"), vec![sym("load"), sym("i64"), sym("sp"), sym("i")], 3472328296227680304]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("=="),
                                        vec![
                                            sym("and"),
                                            vec![sym("or"), sym("v0"), vec![sym("+"), sym("v0"), 434041037028460038]],
                                            -1085102592571150096
                                        ],
                                        0
                                    ],
                                    vec![
                                        sym("let*"),
                                        vec![
                                            vec![
                                                sym("v1"),
                                                sym("i64"),
                                                vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v0"), 2561], 8], 71777214294589695]
                                            ],
                                            vec![
                                                sym("v2"),
                                                sym("i64"),
                                                vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v1"), 6553601], 16], 281470681808895]
                                            ],
                                            vec![sym("d8"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("v2"), 42949672960001], 32]]
                                        ],
                                        vec![sym("set!"), sym("mant"), vec![sym("+"), vec![sym("*"), sym("mant"), 100000000], sym("d8")]],
                                        vec![sym("set!"), sym("sig_cnt"), vec![sym("+"), sym("sig_cnt"), 8]],
                                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]],
                                        vec![sym("continue")]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("d"),
                                    sym("i64"),
                                    vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                ]
                            ],
                            vec![sym("if"), vec![sym("u>="), sym("d"), 10], vec![sym("break")]],
                            vec![sym("set!"), sym("saw_digit"), 1],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("!="), sym("sig_cnt"), 0], vec![sym("!="), sym("d"), 0]],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("sig_cnt"), 19],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("mant"), vec![sym("+"), vec![sym("*"), sym("mant"), 10], sym("d")]],
                                        vec![sym("set!"), sym("sig_cnt"), vec![sym("+"), sym("sig_cnt"), 1]]
                                    ],
                                    vec![
                                        sym("progn"),
                                        vec![sym("set!"), sym("dec_exp"), vec![sym("+"), sym("dec_exp"), 1]],
                                        vec![sym("if"), vec![sym("!="), sym("d"), 0], vec![sym("set!"), sym("trunc_f"), 1]]
                                    ]
                                ]
                            ],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("<"), sym("i"), sym("slen")],
                            vec![
                                sym("=="),
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]],
                                46
                            ]
                        ],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                            vec![
                                sym("while"),
                                vec![sym("<"), sym("i"), sym("slen")],
                                vec![
                                    sym("if"),
                                    vec![
                                        sym("and"),
                                        vec![sym(">"), sym("sig_cnt"), 0],
                                        vec![sym("<="), sym("sig_cnt"), 11],
                                        vec![sym("<="), vec![sym("+"), sym("i"), 8], sym("slen")]
                                    ],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("v0"),
                                                sym("i64"),
                                                vec![sym("xor"), vec![sym("load"), sym("i64"), sym("sp"), sym("i")], 3472328296227680304]
                                            ]
                                        ],
                                        vec![
                                            sym("if"),
                                            vec![
                                                sym("=="),
                                                vec![
                                                    sym("and"),
                                                    vec![sym("or"), sym("v0"), vec![sym("+"), sym("v0"), 434041037028460038]],
                                                    -1085102592571150096
                                                ],
                                                0
                                            ],
                                            vec![
                                                sym("let*"),
                                                vec![
                                                    vec![
                                                        sym("v1"),
                                                        sym("i64"),
                                                        vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v0"), 2561], 8], 71777214294589695]
                                                    ],
                                                    vec![
                                                        sym("v2"),
                                                        sym("i64"),
                                                        vec![sym("and"), vec![sym("shr"), vec![sym("*"), sym("v1"), 6553601], 16], 281470681808895]
                                                    ],
                                                    vec![sym("d8"), sym("i64"), vec![sym("shr"), vec![sym("*"), sym("v2"), 42949672960001], 32]]
                                                ],
                                                vec![sym("set!"), sym("saw_digit"), 1],
                                                vec![sym("set!"), sym("mant"), vec![sym("+"), vec![sym("*"), sym("mant"), 100000000], sym("d8")]],
                                                vec![sym("set!"), sym("sig_cnt"), vec![sym("+"), sym("sig_cnt"), 8]],
                                                vec![sym("set!"), sym("dec_exp"), vec![sym("-"), sym("dec_exp"), 8]],
                                                vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]],
                                                vec![sym("continue")]
                                            ]
                                        ]
                                    ]
                                ],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("d"),
                                            sym("i64"),
                                            vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                        ]
                                    ],
                                    vec![sym("if"), vec![sym("u>="), sym("d"), 10], vec![sym("break")]],
                                    vec![sym("set!"), sym("saw_digit"), 1],
                                    vec![
                                        sym("if"),
                                        vec![sym("or"), vec![sym("!="), sym("sig_cnt"), 0], vec![sym("!="), sym("d"), 0]],
                                        vec![
                                            sym("if"),
                                            vec![sym("<"), sym("sig_cnt"), 19],
                                            vec![
                                                sym("progn"),
                                                vec![sym("set!"), sym("mant"), vec![sym("+"), vec![sym("*"), sym("mant"), 10], sym("d")]],
                                                vec![sym("set!"), sym("sig_cnt"), vec![sym("+"), sym("sig_cnt"), 1]],
                                                vec![sym("set!"), sym("dec_exp"), vec![sym("-"), sym("dec_exp"), 1]]
                                            ],
                                            vec![sym("if"), vec![sym("!="), sym("d"), 0], vec![sym("set!"), sym("trunc_f"), 1]]
                                        ],
                                        vec![sym("set!"), sym("dec_exp"), vec![sym("-"), sym("dec_exp"), 1]]
                                    ],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("i"), sym("slen")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("ce"),
                                    sym("i64"),
                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]]
                                ]
                            ],
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("ce"), 101], vec![sym("=="), sym("ce"), 69]],
                                vec![
                                    sym("let"),
                                    vec![vec![sym("e_neg"), sym("i64"), 0], vec![sym("e_val"), sym("i64"), 0]],
                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]],
                                    vec![
                                        sym("if"),
                                        vec![sym("<"), sym("i"), sym("slen")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("ce1"),
                                                    sym("i64"),
                                                    vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]]
                                                ]
                                            ],
                                            vec![
                                                sym("if"),
                                                vec![sym("=="), sym("ce1"), 45],
                                                vec![
                                                    sym("progn"),
                                                    vec![sym("set!"), sym("e_neg"), 1],
                                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                                ],
                                                vec![
                                                    sym("if"),
                                                    vec![sym("=="), sym("ce1"), 43],
                                                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                                ]
                                            ]
                                        ]
                                    ],
                                    vec![
                                        sym("while"),
                                        vec![sym("<"), sym("i"), sym("slen")],
                                        vec![
                                            sym("let"),
                                            vec![
                                                vec![
                                                    sym("d"),
                                                    sym("i64"),
                                                    vec![sym("-"), vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                                ]
                                            ],
                                            vec![sym("if"), vec![sym("u>="), sym("d"), 10], vec![sym("break")]],
                                            vec![
                                                sym("if"),
                                                vec![sym("<="), sym("e_val"), 100000000000000],
                                                vec![sym("set!"), sym("e_val"), vec![sym("+"), vec![sym("*"), sym("e_val"), 10], sym("d")]]
                                            ],
                                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                                        ]
                                    ],
                                    vec![
                                        sym("if"),
                                        vec![sym("!="), sym("e_neg"), 0],
                                        vec![sym("set!"), sym("e_val"), vec![sym("-"), 0, sym("e_val")]]
                                    ],
                                    vec![sym("set!"), sym("dec_exp"), vec![sym("+"), sym("dec_exp"), sym("e_val")]]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), sym("mant"), 0],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("z_neg"),
                                    sym("i64"),
                                    vec![
                                        sym("if"),
                                        vec![sym("and"), vec![sym("!="), sym("neg"), 0], vec![sym("!="), sym("saw_digit"), 0]],
                                        1,
                                        0
                                    ]
                                ]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_f64_box",
                                vec![sym("bits->f64"), vec![sym("if"), vec![sym("!="), sym("z_neg"), 0], -9223372036854775808, 0]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("<="), sym("sig_cnt"), 15],
                            vec![sym("<="), sym("dec_exp"), 22],
                            vec![sym(">="), sym("dec_exp"), -22]
                        ],
                        vec![
                            sym("let"),
                            vec![vec![sym("f"), sym("f64"), vec![sym("i64->f64"), sym("mant")]]],
                            vec![
                                sym("if"),
                                vec![sym(">"), sym("dec_exp"), 0],
                                vec![
                                    sym("let"),
                                    vec![
                                        vec![
                                            sym("p"),
                                            sym("f64"),
                                            vec![
                                                sym("loadx"),
                                                sym("f64"),
                                                vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_f64_pow10"]]],
                                                sym("dec_exp"),
                                                8,
                                                0
                                            ]
                                        ]
                                    ],
                                    vec![sym("set!"), sym("f"), vec![sym("fmul"), sym("f"), sym("p")]]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("<"), sym("dec_exp"), 0],
                                    vec![
                                        sym("let"),
                                        vec![
                                            vec![
                                                sym("p"),
                                                sym("f64"),
                                                vec![
                                                    sym("loadx"),
                                                    sym("f64"),
                                                    vec![sym("i64->ptr"), vec![sym("val->i64"), vec![sym("data"), "rt_d_f64_pow10"]]],
                                                    vec![sym("-"), 0, sym("dec_exp")],
                                                    8,
                                                    0
                                                ]
                                            ]
                                        ],
                                        vec![sym("set!"), sym("f"), vec![sym("fdiv"), sym("f"), sym("p")]]
                                    ]
                                ]
                            ],
                            vec![
                                sym("let"),
                                vec![vec![sym("fb"), sym("i64"), vec![sym("f64->bits"), sym("f")]]],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("neg"), 0],
                                    vec![sym("set!"), sym("fb"), vec![sym("xor"), sym("fb"), -9223372036854775808]]
                                ],
                                vec![sym("tailcall"), "rt_f64_box", vec![sym("bits->f64"), sym("fb")]]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("dec_exp"), 308],
                        vec![
                            sym("tailcall"),
                            "rt_f64_box",
                            vec![
                                sym("bits->f64"),
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("neg"), 0],
                                    vec![sym("xor"), 9218868437227405312, -9223372036854775808],
                                    9218868437227405312
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("<"), sym("dec_exp"), -342],
                        vec![
                            sym("tailcall"),
                            "rt_f64_box",
                            vec![sym("bits->f64"), vec![sym("if"), vec![sym("!="), sym("neg"), 0], -9223372036854775808, 0]]
                        ]
                    ],
                    vec![
                        sym("let"),
                        vec![vec![sym("res"), sym("i64"), vec![sym("call"), "rt_el_core", sym("mant"), sym("dec_exp")]]],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("res"), -1],
                            vec![sym("tailcall"), "rt_f64_parse_exact", sym("s")]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("trunc_f"), 0],
                            vec![
                                sym("let"),
                                vec![
                                    vec![
                                        sym("res2"),
                                        sym("i64"),
                                        vec![sym("call"), "rt_el_core", vec![sym("+"), sym("mant"), 1], sym("dec_exp")]
                                    ]
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("!="), sym("res"), sym("res2")],
                                    vec![sym("tailcall"), "rt_f64_parse_exact", sym("s")]
                                ]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("neg"), 0],
                            vec![sym("set!"), sym("res"), vec![sym("xor"), sym("res"), -9223372036854775808]]
                        ],
                        vec![sym("tailcall"), "rt_f64_box", vec![sym("bits->f64"), sym("res")]]
                    ]
                ]
            ]
        ]
    ]
}

/// Wave 1 numeric routines rt_w1n_f64_parse_sb through rt_vref_i64s (part 10 of 10 of xa-air-rt-w1n-flt-routines).
// local
fn xa_air_rt_w1n_flt_part_10() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_w1n_f64_parse_el",
            vec![
                vec![sym("s"), sym("val")],
                vec![sym("w"), sym("i64")],
                vec![sym("exp"), sym("i64")],
                vec![sym("neg"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("res"), sym("i64"), vec![sym("call"), "rt_el_core", sym("w"), sym("exp")]]],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("res"), -1],
                    vec![sym("tailcall"), "rt_f64_parse_exact", sym("s")]
                ],
                vec![sym("tailcall"), "rt_f64_box", vec![sym("bits->f64"), vec![sym("or"), sym("res"), sym("neg")]]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_f64_parse_sb",
            vec![vec![sym("s"), sym("val")], vec![sym("slen"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("call-void"), "rt_w1n_sb_charge", vec![sym("+"), vec![sym("shr"), sym("slen"), 4], 1]],
            vec![sym("tailcall"), "rt_f64_parse_fast_raw", sym("s"), sym("slen")]
        ],
        vec![
            sym("routine"),
            "rt_f64_parse_str",
            vec![vec![sym("s"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("slen"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("val->i64"), sym("s")]], 6]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                    vec![sym("tailcall"), "rt_w1n_f64_parse_sb", sym("s"), sym("slen")]
                ],
                vec![sym("tailcall"), "rt_f64_parse_fast_raw", sym("s"), sym("slen")]
            ]
        ],
        vec![
            sym("routine"),
            "rt_vref_f64s",
            vec![vec![sym("s"), sym("val")], vec![sym("idx"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 5],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("hdr"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("hdr"), 248], 120],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                            vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8], 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("i"), 0],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("n")]],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("i"), 0],
                            vec![
                                sym("ret"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]], 8]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("f"),
                                    sym("f64"),
                                    vec![
                                        sym("load"),
                                        sym("f64"),
                                        vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]],
                                        vec![sym("+"), 8, vec![sym("*"), sym("i"), 8]]
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_f64_box", sym("f")]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_vref_i64s",
            vec![vec![sym("s"), sym("val")], vec![sym("idx"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("ws"), sym("i64"), vec![sym("val->i64"), sym("s")]],
                    vec![sym("wi"), sym("i64"), vec![sym("val->i64"), sym("idx")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("wi"), 7], 0],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_num"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("ws"), 7], 5],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("hdr"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]], 0]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), vec![sym("and"), sym("hdr"), 248], 152],
                        vec![sym("progn"), vec![sym("call-void"), "rt_err_type"], vec![sym("ret"), vec![None]]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("i"), sym("i64"), vec![sym("sar"), sym("wi"), 3]],
                            vec![sym("n"), sym("i64"), vec![sym("shr"), vec![sym("-"), vec![sym("shr"), sym("hdr"), 8], 8], 3]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("<"), sym("i"), 0],
                            vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), sym("n")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("or"), vec![sym("<"), sym("i"), 0], vec![sym(">="), sym("i"), sym("n")]],
                            vec![sym("progn"), vec![sym("call-void"), "rt_prim_oob"], vec![sym("ret"), vec![None]]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("=="), sym("i"), 0],
                            vec![
                                sym("ret"),
                                vec![sym("load"), sym("val"), vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]], 8]
                            ]
                        ],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("v"),
                                    sym("i64"),
                                    vec![
                                        sym("load"),
                                        sym("i64"),
                                        vec![sym("i64->ptr"), vec![sym("-"), sym("ws"), 5]],
                                        vec![sym("+"), 8, vec![sym("*"), sym("i"), 8]]
                                    ]
                                ]
                            ],
                            vec![sym("tailcall"), "rt_i64_to_val", sym("v")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Wave 1 IEEE-754 bit casts, both pure: `f64->bits` returns the unsigned 64-bit pattern of an f64 exactly (a fixnum
/// below 2^60, else a two-limb BigInt) and `bits->f64` takes any exact integer in [0, 2^64 - 1] back to the f64 with that
/// pattern, so every pattern (signed zeros, subnormals, infinities, NaN payloads) round-trips bit for bit.
// local
fn xa_air_rt_w1n_bits_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_f64_to_bits",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]]],
                vec![
                    sym("if"),
                    vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f64", sym("w")], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("!="),
                        vec![
                            sym("and"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                            248
                        ],
                        216
                    ],
                    vec![sym("progn"), vec![sym("call-void"), "rt_err_not_f64", sym("w")], vec![sym("ret"), vec![None]]]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("u"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("shr"), sym("u"), 60], 0],
                        vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("u"), 3]]]
                    ],
                    vec![sym("tailcall"), "rt_w1d_alloc_big2", 1, sym("u")]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_bits_to_f64",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("tg"), sym("i64"), vec![sym("and"), sym("w"), 7]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("<"), sym("w"), 0], vec![sym("tailcall"), "rt_w1n_err_bits_f64"]],
                        vec![sym("tailcall"), "rt_f64_box", vec![sym("bits->f64"), vec![sym("sar"), sym("w"), 3]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("tg"), 6],
                    vec![sym("tailcall"), "rt_w1n_bits_f64_big", sym("x")]
                ],
                vec![sym("call-void"), "rt_err_not_num"],
                vec![sym("ret"), vec![None]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_bits_f64_big",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("obj"), sym("i64"), vec![sym("-"), vec![sym("val->i64"), sym("x")], 6]],
                    vec![sym("sign"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 8]],
                    vec![sym("nl"), sym("i64"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("obj")], 16]],
                    vec![sym("lp"), sym("ptr"), vec![sym("i64->ptr"), vec![sym("+"), sym("obj"), 24]]]
                ],
                vec![
                    sym("while"),
                    vec![sym(">"), sym("nl"), 0],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            vec![
                                sym("zext"),
                                sym("i64"),
                                vec![sym("load"), sym("i32"), sym("lp"), vec![sym("*"), vec![sym("-"), sym("nl"), 1], 4]]
                            ],
                            0
                        ],
                        vec![sym("break")],
                        vec![sym("set!"), sym("nl"), vec![sym("-"), sym("nl"), 1]]
                    ]
                ],
                vec![sym("if"), vec![sym(">"), sym("nl"), 2], vec![sym("tailcall"), "rt_w1n_err_bits_f64"]],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("sign"), 0],
                    vec![sym("if"), vec![sym(">"), sym("nl"), 0], vec![sym("tailcall"), "rt_w1n_err_bits_f64"]]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("lo"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("nl"), 1],
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lp"), 0]],
                                0
                            ]
                        ],
                        vec![
                            sym("hi"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("nl"), 2],
                                vec![sym("zext"), sym("i64"), vec![sym("load"), sym("i32"), sym("lp"), 4]],
                                0
                            ]
                        ]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_f64_box",
                        vec![sym("bits->f64"), vec![sym("or"), sym("lo"), vec![sym("shl"), sym("hi"), 32]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_err_bits_f64",
            None,
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_fatal_str", vec![sym("data"), "rt_d_msg_bits_f64"]],
            vec![sym("ret"), vec![None]]
        ]
    ]
}

/// Build the integer accumulator helpers for a single round-to-nearest-even FMA.
// local
fn xa_air_rt_w1n_fmx_acc_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_fmx_src_word",
            vec![vec![sym("lo"), sym("i64")], vec![sym("hi"), sym("i64")], vec![sym("i"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("if"),
                    vec![sym("=="), sym("i"), 0],
                    sym("lo"),
                    vec![sym("if"), vec![sym("=="), sym("i"), 1], sym("hi"), 0]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fmx_align",
            vec![
                vec![sym("dst"), sym("ptr")],
                vec![sym("lo"), sym("i64")],
                vec![sym("hi"), sym("i64")],
                vec![sym("shift"), sym("i64")]
            ],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("words"), sym("i64"), vec![sym("sar"), sym("shift"), 6]],
                    vec![sym("bits"), sym("i64"), vec![sym("and"), sym("shift"), 63]],
                    vec![sym("i"), sym("i64"), 0]
                ],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 3],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("k"), sym("i64"), vec![sym("-"), sym("i"), sym("words")]],
                            vec![
                                sym("here"),
                                sym("i64"),
                                vec![sym("shl"), vec![sym("call"), "rt_fmx_src_word", sym("lo"), sym("hi"), sym("k")], sym("bits")]
                            ],
                            vec![
                                sym("prev"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("bits"), 0],
                                    0,
                                    vec![
                                        sym("shr"),
                                        vec![sym("call"), "rt_fmx_src_word", sym("lo"), sym("hi"), vec![sym("-"), sym("k"), 1]],
                                        vec![sym("-"), 64, sym("bits")]
                                    ]
                                ]
                            ]
                        ],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("dst"),
                            vec![sym("shl"), sym("i"), 3],
                            vec![sym("or"), sym("here"), sym("prev")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ]
            ],
            vec![
                sym("if"),
                vec![sym("<"), sym("shift"), 0],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("d"), sym("i64"), vec![sym("-"), 0, sym("shift")]],
                        vec![
                            sym("lost"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym(">="), sym("d"), 128],
                                vec![sym("or"), sym("lo"), sym("hi")],
                                vec![
                                    sym("if"),
                                    vec![sym(">"), sym("d"), 64],
                                    vec![sym("or"), sym("lo"), vec![sym("shl"), sym("hi"), vec![sym("-"), 128, sym("d")]]],
                                    vec![
                                        sym("if"),
                                        vec![sym("=="), sym("d"), 64],
                                        sym("lo"),
                                        vec![sym("shl"), sym("lo"), vec![sym("-"), 64, sym("d")]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("!="), sym("lost"), 0],
                        vec![
                            sym("store"),
                            sym("i64"),
                            sym("dst"),
                            0,
                            vec![sym("or"), vec![sym("load"), sym("i64"), sym("dst"), 0], 1]
                        ]
                    ]
                ]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_fmx_combine",
            vec![vec![sym("x"), sym("ptr")], vec![sym("y"), sym("ptr")], vec![sym("sub"), sym("i64")]],
            sym("->"),
            None,
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0], vec![sym("carry"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 24],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("a"), sym("i64"), vec![sym("load"), sym("i64"), sym("x"), sym("i")]],
                            vec![sym("b"), sym("i64"), vec![sym("load"), sym("i64"), sym("y"), sym("i")]],
                            vec![
                                sym("mid"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 0],
                                    vec![sym("+"), sym("a"), sym("b")],
                                    vec![sym("-"), sym("a"), sym("b")]
                                ]
                            ],
                            vec![
                                sym("out"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 0],
                                    vec![sym("+"), sym("mid"), sym("carry")],
                                    vec![sym("-"), sym("mid"), sym("carry")]
                                ]
                            ],
                            vec![
                                sym("wrap"),
                                sym("i64"),
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("sub"), 0],
                                    vec![
                                        sym("select"),
                                        vec![sym("or"), vec![sym("u<"), sym("mid"), sym("a")], vec![sym("u<"), sym("out"), sym("mid")]],
                                        1,
                                        0
                                    ],
                                    vec![
                                        sym("select"),
                                        vec![sym("or"), vec![sym("u<"), sym("a"), sym("b")], vec![sym("u<"), sym("mid"), sym("carry")]],
                                        1,
                                        0
                                    ]
                                ]
                            ]
                        ],
                        vec![sym("store"), sym("i64"), sym("x"), sym("i"), sym("out")],
                        vec![sym("set!"), sym("carry"), sym("wrap")],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 8]]
                    ]
                ]
            ],
            vec![sym("ret")]
        ],
        vec![
            sym("routine"),
            "rt_fmx_round",
            vec![
                vec![sym("x"), sym("ptr")],
                vec![sym("top_exp"), sym("i64")],
                vec![sym("frac"), sym("i64")],
                vec![sym("bias"), sym("i64")],
                vec![sym("sign"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("lo"), sym("i64"), vec![sym("load"), sym("i64"), sym("x"), 0]],
                    vec![sym("mid"), sym("i64"), vec![sym("load"), sym("i64"), sym("x"), 8]],
                    vec![sym("hi"), sym("i64"), vec![sym("load"), sym("i64"), sym("x"), 16]],
                    vec![
                        sym("lead"),
                        sym("i64"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("hi"), 0],
                            vec![sym("-"), 191, vec![sym("clz"), sym("hi")]],
                            vec![
                                sym("if"),
                                vec![sym("!="), sym("mid"), 0],
                                vec![sym("-"), 127, vec![sym("clz"), sym("mid")]],
                                vec![sym("-"), 63, vec![sym("clz"), sym("lo")]]
                            ]
                        ]
                    ],
                    vec![sym("exp"), sym("i64"), vec![sym("+"), sym("top_exp"), vec![sym("-"), sym("lead"), 190]]],
                    vec![sym("emin"), sym("i64"), vec![sym("-"), 1, sym("bias")]],
                    vec![
                        sym("e"),
                        sym("i64"),
                        vec![sym("if"), vec![sym("<"), sym("exp"), sym("emin")], sym("emin"), sym("exp")]
                    ],
                    vec![
                        sym("shift"),
                        sym("i64"),
                        vec![sym("-"), vec![sym("+"), 190, vec![sym("-"), sym("e"), sym("top_exp")]], sym("frac")]
                    ],
                    vec![sym("hidden"), sym("i64"), vec![sym("shl"), 1, sym("frac")]]
                ],
                vec![
                    sym("if"),
                    vec![sym(">"), sym("exp"), sym("bias")],
                    vec![
                        sym("ret"),
                        vec![
                            sym("or"),
                            sym("sign"),
                            vec![sym("shl"), vec![sym("+"), vec![sym("*"), sym("bias"), 2], 1], sym("frac")]
                        ]
                    ]
                ],
                vec![sym("if"), vec![sym(">"), sym("shift"), 192], vec![sym("ret"), sym("sign")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("gidx"), sym("i64"), vec![sym("-"), sym("shift"), 1]],
                        vec![sym("word"), sym("i64"), vec![sym("sar"), sym("gidx"), 6]],
                        vec![sym("k"), sym("i64"), vec![sym("and"), sym("gidx"), 63]],
                        vec![
                            sym("cur"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), sym("x"), vec![sym("shl"), sym("word"), 3]]
                        ],
                        vec![
                            sym("above"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("<"), sym("word"), 2],
                                vec![sym("load"), sym("i64"), sym("x"), vec![sym("shl"), vec![sym("+"), sym("word"), 1], 3]],
                                0
                            ]
                        ],
                        vec![
                            sym("q"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("k"), 63],
                                sym("above"),
                                vec![
                                    sym("or"),
                                    vec![sym("shr"), sym("cur"), vec![sym("+"), sym("k"), 1]],
                                    vec![sym("shl"), sym("above"), vec![sym("-"), 63, sym("k")]]
                                ]
                            ]
                        ],
                        vec![sym("guard"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("cur"), sym("k")], 1]],
                        vec![
                            sym("sticky"),
                            sym("i64"),
                            vec![
                                sym("or"),
                                vec![sym("and"), sym("cur"), vec![sym("-"), vec![sym("shl"), 1, sym("k")], 1]],
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("word"), 2],
                                    vec![sym("or"), sym("lo"), sym("mid")],
                                    vec![sym("if"), vec![sym("=="), sym("word"), 1], sym("lo"), 0]
                                ]
                            ]
                        ],
                        vec![
                            sym("r"),
                            sym("i64"),
                            vec![
                                sym("+"),
                                sym("q"),
                                vec![
                                    sym("and"),
                                    sym("guard"),
                                    vec![
                                        sym("select"),
                                        vec![
                                            sym("or"),
                                            vec![sym("!="), sym("sticky"), 0],
                                            vec![sym("!="), vec![sym("and"), sym("q"), 1], 0]
                                        ],
                                        1,
                                        0
                                    ]
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("u>="), sym("r"), vec![sym("shl"), sym("hidden"), 1]],
                        vec![
                            sym("progn"),
                            vec![sym("set!"), sym("r"), vec![sym("shr"), sym("r"), 1]],
                            vec![sym("set!"), sym("e"), vec![sym("+"), sym("e"), 1]]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![sym(">"), sym("e"), sym("bias")],
                        vec![
                            sym("ret"),
                            vec![
                                sym("or"),
                                sym("sign"),
                                vec![sym("shl"), vec![sym("+"), vec![sym("*"), sym("bias"), 2], 1], sym("frac")]
                            ]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![
                            sym("or"),
                            sym("sign"),
                            vec![
                                sym("if"),
                                vec![sym("u<"), sym("r"), sym("hidden")],
                                sym("r"),
                                vec![
                                    sym("or"),
                                    vec![sym("shl"), vec![sym("+"), sym("e"), sym("bias")], sym("frac")],
                                    vec![sym("and"), sym("r"), vec![sym("-"), sym("hidden"), 1]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Build the binary32/binary64 core, handling special values before changing a product sign.
// local
fn xa_air_rt_w1n_fmx_core_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_fmx_nan",
            vec![
                vec![sym("a"), sym("i64")],
                vec![sym("b"), sym("i64")],
                vec![sym("c"), sym("i64")],
                vec![sym("inf"), sym("i64")],
                vec![sym("quiet"), sym("i64")],
                vec![sym("mode"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), sym("mode"), 2],
                vec![sym("ret"), vec![sym("or"), sym("inf"), sym("quiet")]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sign"), sym("i64"), vec![sym("+"), sym("inf"), vec![sym("shl"), sym("quiet"), 1]]],
                    vec![sym("abs"), sym("i64"), vec![sym("-"), sym("sign"), 1]],
                    vec![sym("aa"), sym("i64"), vec![sym("and"), sym("a"), sym("abs")]],
                    vec![sym("bb"), sym("i64"), vec![sym("and"), sym("b"), sym("abs")]],
                    vec![sym("cc"), sym("i64"), vec![sym("and"), sym("c"), sym("abs")]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("mode"), 0],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("aa"), sym("inf")],
                            vec![sym("ret"), vec![sym("or"), sym("a"), sym("quiet")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("bb"), sym("inf")],
                            vec![sym("ret"), vec![sym("or"), sym("b"), sym("quiet")]]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("u>"), sym("cc"), sym("inf")],
                            vec![sym("ret"), vec![sym("or"), sym("c"), sym("quiet")]]
                        ],
                        vec![sym("ret"), vec![sym("or"), sym("sign"), vec![sym("or"), sym("inf"), sym("quiet")]]]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u>"), sym("cc"), sym("inf")],
                        vec![sym("=="), vec![sym("and"), sym("c"), sym("quiet")], 0]
                    ],
                    vec![sym("ret"), vec![sym("or"), sym("c"), sym("quiet")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u>"), sym("aa"), sym("inf")],
                        vec![sym("=="), vec![sym("and"), sym("a"), sym("quiet")], 0]
                    ],
                    vec![sym("ret"), vec![sym("or"), sym("a"), sym("quiet")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("and"),
                        vec![sym("u>"), sym("bb"), sym("inf")],
                        vec![sym("=="), vec![sym("and"), sym("b"), sym("quiet")], 0]
                    ],
                    vec![sym("ret"), vec![sym("or"), sym("b"), sym("quiet")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("and"), vec![sym("=="), sym("aa"), sym("inf")], vec![sym("=="), sym("bb"), 0]],
                        vec![sym("and"), vec![sym("=="), sym("aa"), 0], vec![sym("=="), sym("bb"), sym("inf")]]
                    ],
                    vec![sym("ret"), vec![sym("or"), sym("inf"), sym("quiet")]]
                ],
                vec![sym("if"), vec![sym("u>"), sym("cc"), sym("inf")], vec![sym("ret"), sym("c")]],
                vec![sym("if"), vec![sym("u>"), sym("aa"), sym("inf")], vec![sym("ret"), sym("a")]],
                vec![sym("if"), vec![sym("u>"), sym("bb"), sym("inf")], vec![sym("ret"), sym("b")]],
                vec![sym("ret"), vec![sym("or"), sym("inf"), sym("quiet")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fmx_soft_core",
            vec![
                vec![sym("a"), sym("i64")],
                vec![sym("b"), sym("i64")],
                vec![sym("c"), sym("i64")],
                vec![sym("frac"), sym("i64")],
                vec![sym("neg"), sym("i64")],
                vec![sym("mode"), sym("i64")]
            ],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bias"), sym("i64"), vec![sym("if"), vec![sym("=="), sym("frac"), 52], 1023, 127]],
                    vec![sym("expmask"), sym("i64"), vec![sym("+"), vec![sym("*"), sym("bias"), 2], 1]],
                    vec![sym("one"), sym("i64"), vec![sym("shl"), 1, sym("frac")]],
                    vec![sym("fm"), sym("i64"), vec![sym("-"), sym("one"), 1]],
                    vec![sym("inf"), sym("i64"), vec![sym("shl"), sym("expmask"), sym("frac")]],
                    vec![sym("signbit"), sym("i64"), vec![sym("+"), sym("inf"), sym("one")]],
                    vec![sym("aa"), sym("i64"), vec![sym("and"), sym("a"), vec![sym("-"), sym("signbit"), 1]]],
                    vec![sym("bb"), sym("i64"), vec![sym("and"), sym("b"), vec![sym("-"), sym("signbit"), 1]]],
                    vec![sym("cc"), sym("i64"), vec![sym("and"), sym("c"), vec![sym("-"), sym("signbit"), 1]]],
                    vec![
                        sym("ps"),
                        sym("i64"),
                        vec![
                            sym("xor"),
                            vec![sym("and"), vec![sym("xor"), sym("a"), sym("b")], sym("signbit")],
                            vec![sym("if"), vec![sym("=="), sym("neg"), 0], 0, sym("signbit")]
                        ]
                    ],
                    vec![sym("cs"), sym("i64"), vec![sym("and"), sym("c"), sym("signbit")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("u>"), sym("aa"), sym("inf")],
                        vec![sym("u>"), sym("bb"), sym("inf")],
                        vec![sym("u>"), sym("cc"), sym("inf")]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_fmx_nan",
                        vec![
                            sym("if"),
                            vec![sym("and"), vec![sym("=="), sym("mode"), 1], vec![sym("!="), sym("neg"), 0]],
                            vec![sym("xor"), sym("a"), sym("signbit")],
                            sym("a")
                        ],
                        sym("b"),
                        sym("c"),
                        sym("inf"),
                        vec![sym("shr"), sym("one"), 1],
                        sym("mode")
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("aa"), sym("inf")], vec![sym("=="), sym("bb"), sym("inf")]],
                    vec![
                        sym("progn"),
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("aa"), 0],
                                vec![sym("=="), sym("bb"), 0],
                                vec![sym("and"), vec![sym("=="), sym("cc"), sym("inf")], vec![sym("!="), sym("ps"), sym("cs")]]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_fmx_nan",
                                sym("a"),
                                sym("b"),
                                sym("c"),
                                sym("inf"),
                                vec![sym("shr"), sym("one"), 1],
                                sym("mode")
                            ]
                        ],
                        vec![sym("ret"), vec![sym("or"), sym("ps"), sym("inf")]]
                    ]
                ],
                vec![sym("if"), vec![sym("=="), sym("cc"), sym("inf")], vec![sym("ret"), sym("c")]],
                vec![
                    sym("if"),
                    vec![sym("or"), vec![sym("=="), sym("aa"), 0], vec![sym("=="), sym("bb"), 0]],
                    vec![
                        sym("ret"),
                        vec![sym("if"), vec![sym("=="), sym("cc"), 0], vec![sym("and"), sym("ps"), sym("cs")], sym("c")]
                    ]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ae"), sym("i64"), vec![sym("shr"), sym("aa"), sym("frac")]],
                        vec![sym("be"), sym("i64"), vec![sym("shr"), sym("bb"), sym("frac")]],
                        vec![sym("ce"), sym("i64"), vec![sym("shr"), sym("cc"), sym("frac")]],
                        vec![
                            sym("as"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ae"), 0],
                                sym("aa"),
                                vec![sym("or"), sym("one"), vec![sym("and"), sym("aa"), sym("fm")]]
                            ]
                        ],
                        vec![
                            sym("bs"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("be"), 0],
                                sym("bb"),
                                vec![sym("or"), sym("one"), vec![sym("and"), sym("bb"), sym("fm")]]
                            ]
                        ],
                        vec![
                            sym("cm"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("ce"), 0],
                                sym("cc"),
                                vec![sym("or"), sym("one"), vec![sym("and"), sym("cc"), sym("fm")]]
                            ]
                        ],
                        vec![sym("plo"), sym("i64"), vec![sym("*"), sym("as"), sym("bs")]],
                        vec![
                            sym("phi"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("=="), sym("frac"), 52], vec![sym("umulh"), sym("as"), sym("bs")], 0]
                        ],
                        vec![
                            sym("pbit"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("=="), sym("phi"), 0],
                                vec![sym("-"), 63, vec![sym("clz"), sym("plo")]],
                                vec![sym("-"), 127, vec![sym("clz"), sym("phi")]]
                            ]
                        ],
                        vec![
                            sym("cbit"),
                            sym("i64"),
                            vec![sym("if"), vec![sym("=="), sym("cm"), 0], 0, vec![sym("-"), 63, vec![sym("clz"), sym("cm")]]]
                        ],
                        vec![
                            sym("pe"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![
                                    sym("+"),
                                    vec![sym("if"), vec![sym("=="), sym("ae"), 0], 1, sym("ae")],
                                    vec![sym("if"), vec![sym("=="), sym("be"), 0], 1, sym("be")]
                                ],
                                vec![sym("*"), 2, vec![sym("+"), sym("bias"), sym("frac")]]
                            ]
                        ],
                        vec![
                            sym("qe"),
                            sym("i64"),
                            vec![
                                sym("-"),
                                vec![sym("if"), vec![sym("=="), sym("ce"), 0], 1, sym("ce")],
                                vec![sym("+"), sym("bias"), sym("frac")]
                            ]
                        ],
                        vec![sym("pt"), sym("i64"), vec![sym("+"), sym("pe"), sym("pbit")]],
                        vec![sym("ct"), sym("i64"), vec![sym("+"), sym("qe"), sym("cbit")]],
                        vec![
                            sym("top_exp"),
                            sym("i64"),
                            vec![
                                sym("if"),
                                vec![sym("or"), vec![sym("=="), sym("cm"), 0], vec![sym(">="), sym("pt"), sym("ct")]],
                                sym("pt"),
                                sym("ct")
                            ]
                        ],
                        vec![sym("x"), sym("ptr"), vec![sym("alloca"), 24]],
                        vec![sym("y"), sym("ptr"), vec![sym("alloca"), 24]]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_fmx_align",
                        sym("x"),
                        sym("plo"),
                        sym("phi"),
                        vec![sym("+"), 190, vec![sym("-"), sym("pe"), sym("top_exp")]]
                    ],
                    vec![
                        sym("call-void"),
                        "rt_fmx_align",
                        sym("y"),
                        sym("cm"),
                        0,
                        vec![sym("+"), 190, vec![sym("-"), sym("qe"), sym("top_exp")]]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("xh"), sym("i64"), vec![sym("load"), sym("i64"), sym("x"), 16]],
                            vec![sym("yh"), sym("i64"), vec![sym("load"), sym("i64"), sym("y"), 16]],
                            vec![sym("xm"), sym("i64"), vec![sym("load"), sym("i64"), sym("x"), 8]],
                            vec![sym("ym"), sym("i64"), vec![sym("load"), sym("i64"), sym("y"), 8]],
                            vec![sym("xl"), sym("i64"), vec![sym("load"), sym("i64"), sym("x"), 0]],
                            vec![sym("yl"), sym("i64"), vec![sym("load"), sym("i64"), sym("y"), 0]],
                            vec![sym("other"), sym("i64"), vec![sym("select"), vec![sym("!="), sym("ps"), sym("cs")], 1, 0]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("other"), 0],
                                vec![sym("=="), sym("xh"), sym("yh")],
                                vec![sym("=="), sym("xm"), sym("ym")],
                                vec![sym("=="), sym("xl"), sym("yl")]
                            ],
                            vec![sym("ret"), 0]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("and"),
                                vec![sym("!="), sym("other"), 0],
                                vec![
                                    sym("or"),
                                    vec![sym("u<"), sym("xh"), sym("yh")],
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("xh"), sym("yh")],
                                        vec![
                                            sym("or"),
                                            vec![sym("u<"), sym("xm"), sym("ym")],
                                            vec![sym("and"), vec![sym("=="), sym("xm"), sym("ym")], vec![sym("u<"), sym("xl"), sym("yl")]]
                                        ]
                                    ]
                                ]
                            ],
                            vec![
                                sym("progn"),
                                vec![sym("call-void"), "rt_fmx_combine", sym("y"), sym("x"), 1],
                                vec![
                                    sym("ret"),
                                    vec![sym("call"), "rt_fmx_round", sym("y"), sym("top_exp"), sym("frac"), sym("bias"), sym("cs")]
                                ]
                            ]
                        ],
                        vec![sym("call-void"), "rt_fmx_combine", sym("x"), sym("y"), sym("other")],
                        vec![
                            sym("ret"),
                            vec![sym("call"), "rt_fmx_round", sym("x"), sym("top_exp"), sym("frac"), sym("bias"), sym("ps")]
                        ]
                    ]
                ]
            ]
        ]
    ]
}

/// Build an ABI adapter that only bitcasts FP operands before entering the integer core.
// local
fn xa_air_rt_w1n_fmx_scalar(name: Val, ty: Val, frac: Val, neg: Val, from_bits: Val, to_bits: Val) -> Val {
    let a = vec![to_bits, sym("a")];
    let b = vec![to_bits, sym("b")];
    let c = vec![to_bits, sym("c")];
    let aa = (if al_eq(ty, sym("f32")) { vec![sym("zext"), sym("i64"), a] } else { a });
    let bb = (if al_eq(ty, sym("f32")) { vec![sym("zext"), sym("i64"), b] } else { b });
    let cc = (if al_eq(ty, sym("f32")) { vec![sym("zext"), sym("i64"), c] } else { c });
    vec![
        sym("routine"),
        name,
        vec![vec![sym("a"), ty], vec![sym("b"), ty], vec![sym("c"), ty]],
        sym("->"),
        vec![ty],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("impl"),
            vec![sym("x86-64"), xa_air_rt_w1n_fmx_ret(ty, from_bits, aa, bb, cc, frac, neg, 0)],
            vec![sym("wasm32"), xa_air_rt_w1n_fmx_ret(ty, from_bits, aa, bb, cc, frac, neg, 2)],
            vec![sym("portable"), xa_air_rt_w1n_fmx_ret(ty, from_bits, aa, bb, cc, frac, neg, 1)]
        ]
    ]
}

/// Build the bitcast and call for the target-specific NaN policy of an ABI adapter.
// local
fn xa_air_rt_w1n_fmx_ret(ty: Val, from_bits: Val, a: Val, b: Val, c: Val, frac: Val, neg: Val, mode: Val) -> Val {
    let bits = vec![sym("call"), "rt_fmx_soft_core", a, b, c, frac, neg, mode];
    vec![
        sym("ret"),
        vec![from_bits, (if al_eq(ty, sym("f32")) { vec![sym("trunc"), sym("i32"), bits] } else { bits })]
    ]
}

/// Build vector fallback adapters over three 16-byte input chunks, replacing the first chunk in place and returning
/// `buf`, which the x86-64 caller reloads the result through (it keeps no frame address live across the call).
// local
fn xa_air_rt_w1n_fmx_vector(name: Val, helper: Val, ty: Val, lanes: Val, width: Val) -> Val {
    vec![
        sym("routine"),
        name,
        vec![vec![sym("buf"), sym("i64")]],
        sym("->"),
        vec![sym("i64")],
        vec![sym("attrs"), sym("noguard")],
        vec![
            sym("let"),
            vec![vec![sym("i"), sym("i64"), 0]],
            vec![
                sym("while"),
                vec![sym("<"), sym("i"), lanes],
                vec![
                    sym("let"),
                    vec![vec![sym("off"), sym("i64"), vec![sym("*"), sym("i"), width]]],
                    vec![
                        sym("store"),
                        ty,
                        vec![sym("i64->ptr"), sym("buf")],
                        sym("off"),
                        vec![
                            sym("call"),
                            helper,
                            vec![sym("load"), ty, vec![sym("i64->ptr"), sym("buf")], sym("off")],
                            vec![sym("load"), ty, vec![sym("i64->ptr"), sym("buf")], vec![sym("+"), sym("off"), 16]],
                            vec![sym("load"), ty, vec![sym("i64->ptr"), sym("buf")], vec![sym("+"), sym("off"), 32]]
                        ]
                    ],
                    vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        vec![sym("ret"), sym("buf")]
    ]
}

/// Collect the scalar and vector ABI adapters and the shared integer FMA routines.
// local
fn xa_air_rt_w1n_fmx_routines() -> Val {
    xa_append_fast(
        xa_air_rt_w1n_fmx_acc_routines(),
        xa_append_fast(
            xa_air_rt_w1n_fmx_core_routines(),
            vec![
                xa_air_rt_w1n_fmx_scalar("rt_fma_soft_f64", sym("f64"), 52, 0, sym("bits->f64"), sym("f64->bits")),
                xa_air_rt_w1n_fmx_scalar("rt_fma_soft_f32", sym("f32"), 23, 0, sym("bits->f32"), sym("f32->bits")),
                xa_air_rt_w1n_fmx_scalar("rt_fmsub_soft_f64", sym("f64"), 52, 1, sym("bits->f64"), sym("f64->bits")),
                xa_air_rt_w1n_fmx_scalar("rt_fmsub_soft_f32", sym("f32"), 23, 1, sym("bits->f32"), sym("f32->bits")),
                xa_air_rt_w1n_fmx_vector("rt_fma_soft_v2f64", "rt_fma_soft_f64", sym("f64"), 2, 8),
                xa_air_rt_w1n_fmx_vector("rt_fma_soft_v4f32", "rt_fma_soft_f32", sym("f32"), 4, 4)
            ]
        )
    )
}

/// Build scalar bit conversions and in-place vector adapters without FP arithmetic or heap allocation.
// local
fn xa_air_rt_w1n_f16_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_f16_widen_bits",
            vec![vec![sym("bits"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sign"), sym("i64"), vec![sym("shl"), vec![sym("and"), sym("bits"), 32768], 16]],
                    vec![sym("exp"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("bits"), 10], 31]],
                    vec![sym("frac"), sym("i64"), vec![sym("and"), sym("bits"), 1023]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("exp"), 0],
                    vec![
                        sym("progn"),
                        vec![sym("if"), vec![sym("=="), sym("frac"), 0], vec![sym("ret"), sym("sign")]],
                        vec![
                            sym("let"),
                            vec![vec![sym("shift"), sym("i64"), vec![sym("-"), vec![sym("clz"), sym("frac")], 53]]],
                            vec![
                                sym("ret"),
                                vec![
                                    sym("or"),
                                    sym("sign"),
                                    vec![
                                        sym("or"),
                                        vec![sym("shl"), vec![sym("-"), 113, sym("shift")], 23],
                                        vec![sym("shl"), vec![sym("and"), vec![sym("shl"), sym("frac"), sym("shift")], 1023], 13]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("exp"), 31],
                    vec![
                        sym("ret"),
                        vec![
                            sym("or"),
                            sym("sign"),
                            vec![
                                sym("or"),
                                2139095040,
                                vec![
                                    sym("if"),
                                    vec![sym("=="), sym("frac"), 0],
                                    0,
                                    vec![sym("or"), vec![sym("shl"), sym("frac"), 13], 4194304]
                                ]
                            ]
                        ]
                    ]
                ],
                vec![
                    sym("ret"),
                    vec![
                        sym("or"),
                        sym("sign"),
                        vec![
                            sym("or"),
                            vec![sym("shl"), vec![sym("+"), sym("exp"), 112], 23],
                            vec![sym("shl"), sym("frac"), 13]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_f16_narrow_bits",
            vec![vec![sym("bits"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("sign"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("bits"), 16], 32768]],
                    vec![sym("exp"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("bits"), 23], 255]],
                    vec![sym("frac"), sym("i64"), vec![sym("and"), sym("bits"), 8388607]]
                ],
                vec![
                    sym("if"),
                    vec![sym("and"), vec![sym("=="), sym("exp"), 255], vec![sym("!="), sym("frac"), 0]],
                    vec![sym("ret"), 32256]
                ],
                vec![
                    sym("if"),
                    vec![sym(">="), sym("exp"), 143],
                    vec![sym("ret"), vec![sym("or"), sym("sign"), 31744]]
                ],
                vec![sym("if"), vec![sym("<"), sym("exp"), 102], vec![sym("ret"), sym("sign")]],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("he"), sym("i64"), vec![sym("-"), sym("exp"), 112]],
                        vec![
                            sym("shift"),
                            sym("i64"),
                            vec![sym("if"), vec![sym(">"), sym("he"), 0], 13, vec![sym("-"), 14, sym("he")]]
                        ],
                        vec![sym("sig"), sym("i64"), vec![sym("or"), sym("frac"), 8388608]],
                        vec![sym("q"), sym("i64"), vec![sym("shr"), sym("sig"), sym("shift")]],
                        vec![sym("half"), sym("i64"), vec![sym("shl"), 1, vec![sym("-"), sym("shift"), 1]]],
                        vec![
                            sym("rem"),
                            sym("i64"),
                            vec![sym("and"), sym("sig"), vec![sym("-"), vec![sym("shl"), sym("half"), 1], 1]]
                        ],
                        vec![
                            sym("inc"),
                            sym("i64"),
                            vec![
                                sym("select"),
                                vec![
                                    sym("or"),
                                    vec![sym(">"), sym("rem"), sym("half")],
                                    vec![
                                        sym("and"),
                                        vec![sym("=="), sym("rem"), sym("half")],
                                        vec![sym("!="), vec![sym("and"), sym("q"), 1], 0]
                                    ]
                                ],
                                1,
                                0
                            ]
                        ],
                        vec![
                            sym("base"),
                            sym("i64"),
                            vec![sym("if"), vec![sym(">"), sym("he"), 0], vec![sym("shl"), vec![sym("-"), sym("he"), 1], 10], 0]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("or"), sym("sign"), vec![sym("+"), sym("base"), vec![sym("+"), sym("q"), sym("inc")]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_f16_to_f32",
            vec![vec![sym("bits"), sym("i64")]],
            sym("->"),
            vec![sym("f32")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("ret"),
                vec![
                    sym("bits->f32"),
                    vec![sym("trunc"), sym("i32"), vec![sym("call"), "rt_f16_widen_bits", sym("bits")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_f32_to_f16",
            vec![vec![sym("x"), sym("f32")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("tailcall"),
                "rt_f16_narrow_bits",
                vec![sym("zext"), sym("i64"), vec![sym("f32->bits"), sym("x")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_f16_widen_v",
            vec![vec![sym("buf"), sym("i64")], vec![sym("half"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("n"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("n"), 4],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("i"),
                                sym("i64"),
                                vec![sym("if"), vec![sym("=="), sym("half"), 0], vec![sym("-"), 3, sym("n")], sym("n")]
                            ],
                            vec![
                                sym("src"),
                                sym("i64"),
                                vec![sym("+"), vec![sym("shl"), sym("half"), 3], vec![sym("shl"), sym("i"), 1]]
                            ],
                            vec![
                                sym("h"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i16"), vec![sym("i64->ptr"), sym("buf")], sym("src")]
                                ]
                            ],
                            vec![sym("f"), sym("i64"), vec![sym("call"), "rt_f16_widen_bits", sym("h")]]
                        ],
                        vec![
                            sym("store"),
                            sym("i32"),
                            vec![sym("i64->ptr"), sym("buf")],
                            vec![sym("shl"), sym("i"), 2],
                            vec![sym("trunc"), sym("i32"), sym("f")]
                        ],
                        vec![sym("set!"), sym("n"), vec![sym("+"), sym("n"), 1]]
                    ]
                ]
            ],
            vec![sym("ret"), sym("buf")]
        ],
        vec![
            sym("routine"),
            "rt_f16_narrow_v",
            vec![vec![sym("buf"), sym("i64")]],
            sym("->"),
            vec![sym("i64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("i"), sym("i64"), 0]],
                vec![
                    sym("while"),
                    vec![sym("<"), sym("i"), 8],
                    vec![
                        sym("let*"),
                        vec![
                            vec![
                                sym("f"),
                                sym("i64"),
                                vec![
                                    sym("zext"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i32"), vec![sym("i64->ptr"), sym("buf")], vec![sym("shl"), sym("i"), 2]]
                                ]
                            ],
                            vec![sym("h"), sym("i64"), vec![sym("call"), "rt_f16_narrow_bits", sym("f")]]
                        ],
                        vec![
                            sym("store"),
                            sym("i16"),
                            vec![sym("i64->ptr"), sym("buf")],
                            vec![sym("shl"), sym("i"), 1],
                            vec![sym("trunc"), sym("i16"), sym("h")]
                        ],
                        vec![sym("set!"), sym("i"), vec![sym("+"), sym("i"), 1]]
                    ]
                ]
            ],
            vec![sym("ret"), sym("buf")]
        ]
    ]
}

/// Provide boxed entry points for callers that cannot inline the raw numeric operations.
// local
fn xa_air_rt_w1n_fpx_builtins() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_f64_fma",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("c"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("x"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("a")]],
                    vec![sym("y"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("b")]],
                    vec![sym("z"), sym("f64"), vec![sym("call"), "rt_f64_unbox", sym("c")]]
                ],
                vec![sym("tailcall"), "rt_f64_box", vec![sym("fma"), sym("x"), sym("y"), sym("z")]]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f32_fma",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("c"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("x"), sym("f32"), vec![sym("f64->f32"), vec![sym("call"), "rt_f64_unbox", sym("a")]]],
                    vec![sym("y"), sym("f32"), vec![sym("f64->f32"), vec![sym("call"), "rt_f64_unbox", sym("b")]]],
                    vec![sym("z"), sym("f32"), vec![sym("f64->f32"), vec![sym("call"), "rt_f64_unbox", sym("c")]]]
                ],
                vec![
                    sym("tailcall"),
                    "rt_f64_box",
                    vec![sym("f32->f64"), vec![sym("f32-fma"), sym("x"), sym("y"), sym("z")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f16_bits_to_f32",
            vec![vec![sym("h"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("bits"), sym("i64"), vec![sym("call"), "rt_val_to_i64", sym("h")]]],
                vec![
                    sym("tailcall"),
                    "rt_f64_box",
                    vec![sym("f32->f64"), vec![sym("call"), "rt_f16_to_f32", sym("bits")]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_soft_f64_round",
            vec![vec![sym("x"), sym("f64")], vec![sym("mode"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("bx"), sym("i64"), vec![sym("f64->bits"), sym("x")]],
                    vec![sym("exp"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("bx"), 52], 2047]],
                    vec![sym("frac"), sym("i64"), vec![sym("and"), sym("bx"), 4503599627370495]]
                ],
                vec![
                    sym("if"),
                    vec![sym("=="), sym("exp"), 2047],
                    vec![
                        sym("ret"),
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("frac"), 0],
                            vec![sym("bits->f64"), vec![sym("or"), sym("bx"), 2251799813685248]],
                            sym("x")
                        ]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym(">="), sym("exp"), 1075],
                        vec![sym("and"), vec![sym("=="), sym("exp"), 0], vec![sym("=="), sym("frac"), 0]]
                    ],
                    vec![sym("ret"), sym("x")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("sgn"), sym("i64"), vec![sym("and"), sym("bx"), vec![sym("shl"), 1, 63]]],
                        vec![
                            sym("m"),
                            sym("f64"),
                            vec![sym("bits->f64"), vec![sym("or"), sym("sgn"), vec![sym("shl"), 1075, 52]]]
                        ],
                        vec![sym("r"), sym("f64"), vec![sym("fsub"), vec![sym("fadd"), sym("x"), sym("m")], sym("m")]],
                        vec![
                            sym("down"),
                            sym("b1"),
                            vec![
                                sym("or"),
                                vec![sym("=="), sym("mode"), 0],
                                vec![sym("and"), vec![sym("=="), sym("mode"), 2], vec![sym("=="), sym("sgn"), 0]]
                            ]
                        ],
                        vec![
                            sym("res"),
                            sym("f64"),
                            vec![
                                sym("if"),
                                sym("down"),
                                vec![
                                    sym("if"),
                                    vec![sym("f>"), sym("r"), sym("x")],
                                    vec![sym("fsub"), sym("r"), vec![sym("f"), 1.0]],
                                    sym("r")
                                ],
                                vec![
                                    sym("if"),
                                    vec![sym("f<"), sym("r"), sym("x")],
                                    vec![sym("fadd"), sym("r"), vec![sym("f"), 1.0]],
                                    sym("r")
                                ]
                            ]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("bits->f64"), vec![sym("or"), vec![sym("f64->bits"), sym("res")], sym("sgn")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_soft_f64_floor",
            vec![vec![sym("x"), sym("f64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_soft_f64_round", sym("x"), 0]
        ],
        vec![
            sym("routine"),
            "rt_soft_f64_ceil",
            vec![vec![sym("x"), sym("f64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_soft_f64_round", sym("x"), 1]
        ],
        vec![
            sym("routine"),
            "rt_soft_f64_trunc",
            vec![vec![sym("x"), sym("f64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![sym("tailcall"), "rt_soft_f64_round", sym("x"), 2]
        ],
        vec![
            sym("routine"),
            "rt_b_f32_to_f16_bits",
            vec![vec![sym("x"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let*"),
                vec![
                    vec![sym("f"), sym("f32"), vec![sym("f64->f32"), vec![sym("call"), "rt_f64_unbox", sym("x")]]],
                    vec![sym("h"), sym("i64"), vec![sym("call"), "rt_f32_to_f16", sym("f")]]
                ],
                vec![sym("ret"), vec![sym("fix-word"), vec![sym("shl"), sym("h"), 3]]]
            ]
        ]
    ]
}

/// Returns the f64 half of xa-air-rt-w1n-routines: f64 box/unbox and comparisons, the shared power-of-5 table,
/// the Eisel-Lemire and exact decimal parsers, raw struct field accessors and the IEEE-754 bit casts, in their
/// canonical runtime order.
// local
fn xa_air_rt_w1n_flt_routines() -> Val {
    let __th_1 = xa_append_fast(xa_air_rt_w1n_fmx_routines(), xa_air_rt_w1n_fpx_builtins());
    let __th_2 = xa_append_fast(xa_air_rt_w1n_f16_routines(), __th_1);
    let __th_3 = xa_append_fast(xa_air_rt_w1n_bits_routines(), __th_2);
    let __th_4 = xa_append_fast(xa_air_rt_w1n_flt_part_10(), __th_3);
    let __th_5 = xa_append_fast(xa_air_rt_w1n_flt_part_9(), __th_4);
    let __th_6 = xa_append_fast(xa_air_rt_w1n_flt_part_8(), __th_5);
    let __th_7 = xa_append_fast(xa_air_rt_w1n_flt_part_7(), __th_6);
    let __th_8 = xa_append_fast(xa_air_rt_w1n_flt_part_6(), __th_7);
    let __th_9 = xa_append_fast(xa_air_rt_w1n_flt_part_5(), __th_8);
    let __th_10 = xa_append_fast(xa_air_rt_w1n_flt_part_4(), __th_9);
    let __th_11 = xa_append_fast(xa_air_rt_w1n_flt_part_3(), __th_10);
    let __th_12 = xa_append_fast(xa_air_rt_w1n_flt_part_2(), __th_11);
    xa_append_fast(xa_air_rt_w1n_flt_part_1(), __th_12)
}

/// Raw-f64 reductions of `f64-vec-sum` and `f64-vec-dot` (the boxed rt_b_f64_vec_sum / rt_b_f64_vec_dot box these
/// results), returned in an f64 register. The entries do the exact kind and length checks, then tail-call the chunk
/// kernel for a vector below 16384 lanes outside sandbox mode 2, so they need no frame; a larger or sandboxed vector
/// takes the `_big` routine (sandbox charge, then the same kernel or the fixed 4-chunk AVX2/FMA reduction). H2L calls
/// the entries directly, and both backends treat them as non-collecting call sites (only their raising paths allocate),
/// so a result that feeds unboxed f64 arithmetic is never boxed and the caller needs no GC frame for the call.
pub fn xa_air_rt_w1n_f64v_red_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_f64_vec_sum_u",
            vec![vec![sym("v"), sym("val")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![vec![sym("w"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("w"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 0],
                                248
                            ],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1n_err_not_f64v_f64", sym("w")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("w"), 5]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym(">="), sym("n"), 16384],
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![sym("tailcall"), "rt_w1n_f64_sum_u_big", sym("v"), sym("n")]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_f64_sum_chunk",
                        sym("v"),
                        0,
                        sym("n"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_f64_sum_u_big",
            vec![vec![sym("v"), sym("val")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("n"), 1]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("has_avx"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("n"), 16384],
                    vec![sym("tailcall"), "rt_w1d_f64_sum_chunk", sym("v"), 0, sym("n"), sym("has_avx")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ch"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("n"), 2], -8]],
                        vec![
                            sym("c0"),
                            sym("f64"),
                            vec![sym("call"), "rt_w1d_f64_sum_chunk", sym("v"), 0, sym("ch"), sym("has_avx")]
                        ],
                        vec![
                            sym("c1"),
                            sym("f64"),
                            vec![sym("call"), "rt_w1d_f64_sum_chunk", sym("v"), sym("ch"), sym("ch"), sym("has_avx")]
                        ],
                        vec![
                            sym("c2"),
                            sym("f64"),
                            vec![
                                sym("call"),
                                "rt_w1d_f64_sum_chunk",
                                sym("v"),
                                vec![sym("*"), sym("ch"), 2],
                                sym("ch"),
                                sym("has_avx")
                            ]
                        ],
                        vec![sym("s3"), sym("i64"), vec![sym("*"), sym("ch"), 3]],
                        vec![
                            sym("c3"),
                            sym("f64"),
                            vec![
                                sym("call"),
                                "rt_w1d_f64_sum_chunk",
                                sym("v"),
                                sym("s3"),
                                vec![sym("-"), sym("n"), sym("s3")],
                                sym("has_avx")
                            ]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("fadd"), vec![sym("fadd"), sym("c0"), sym("c1")], vec![sym("fadd"), sym("c2"), sym("c3")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_vec_dot_u",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wa"), sym("i64"), vec![sym("val->i64"), sym("a")]],
                    vec![sym("wb"), sym("i64"), vec![sym("val->i64"), sym("b")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wa"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 0],
                                248
                            ],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1n_err_not_f64v_f64", sym("wa")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wb"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 0],
                                248
                            ],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1n_err_not_f64v_f64", sym("wb")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("na"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wa"), 5]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            sym("na"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wb"), 5]], 8]
                        ],
                        vec![sym("tailcall"), "rt_w1n_prim_oob_f64"]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("or"),
                            vec![sym(">="), sym("na"), 16384],
                            vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2]
                        ],
                        vec![sym("tailcall"), "rt_w1n_f64_dot_u_big", sym("a"), sym("b"), sym("na")]
                    ],
                    vec![
                        sym("tailcall"),
                        "rt_w1d_f64_dot_chunk",
                        sym("a"),
                        sym("b"),
                        0,
                        sym("na"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_f64_dot_u_big",
            vec![vec![sym("a"), sym("val")], vec![sym("b"), sym("val")], vec![sym("na"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("na"), 1]]
            ],
            vec![
                sym("let"),
                vec![
                    vec![
                        sym("has_avx"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                    ]
                ],
                vec![
                    sym("if"),
                    vec![sym("<"), sym("na"), 16384],
                    vec![sym("tailcall"), "rt_w1d_f64_dot_chunk", sym("a"), sym("b"), 0, sym("na"), sym("has_avx")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("ch"), sym("i64"), vec![sym("and"), vec![sym("shr"), sym("na"), 2], -8]],
                        vec![
                            sym("c0"),
                            sym("f64"),
                            vec![sym("call"), "rt_w1d_f64_dot_chunk", sym("a"), sym("b"), 0, sym("ch"), sym("has_avx")]
                        ],
                        vec![
                            sym("c1"),
                            sym("f64"),
                            vec![sym("call"), "rt_w1d_f64_dot_chunk", sym("a"), sym("b"), sym("ch"), sym("ch"), sym("has_avx")]
                        ],
                        vec![
                            sym("c2"),
                            sym("f64"),
                            vec![
                                sym("call"),
                                "rt_w1d_f64_dot_chunk",
                                sym("a"),
                                sym("b"),
                                vec![sym("*"), sym("ch"), 2],
                                sym("ch"),
                                sym("has_avx")
                            ]
                        ],
                        vec![sym("s3"), sym("i64"), vec![sym("*"), sym("ch"), 3]],
                        vec![
                            sym("c3"),
                            sym("f64"),
                            vec![
                                sym("call"),
                                "rt_w1d_f64_dot_chunk",
                                sym("a"),
                                sym("b"),
                                sym("s3"),
                                vec![sym("-"), sym("na"), sym("s3")],
                                sym("has_avx")
                            ]
                        ]
                    ],
                    vec![
                        sym("ret"),
                        vec![sym("fadd"), vec![sym("fadd"), sym("c0"), sym("c1")], vec![sym("fadd"), sym("c2"), sym("c3")]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_err_not_f64v_f64",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_err_not_f64v", sym("w")],
            vec![sym("ret"), vec![sym("f"), 0.0]]
        ],
        vec![
            sym("routine"),
            "rt_w1n_prim_oob_f64",
            None,
            sym("->"),
            vec![sym("f64")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_prim_oob"],
            vec![sym("ret"), vec![sym("f"), 0.0]]
        ],
        vec![
            sym("routine"),
            "rt_w1n_err_not_f64_val",
            vec![vec![sym("w"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard"), sym("noreturn")],
            vec![sym("call-void"), "rt_err_not_f64", sym("w")],
            vec![sym("ret"), vec![None]]
        ]
    ]
}

/// Unboxed-scalar `f64-vec-axpy` and `f64-vec-scale` entries. H2L calls them when the scalar operand is a proven or
/// unboxed f64, so the boxed routines' scalar check could not fail and the caller never boxes it; the boxed routines
/// check their scalar in their own order, then tail-call these. The lane kernels hand back the result vector, so the
/// in-place axpy needs no frame on its in-place path.
pub fn xa_air_rt_w1n_f64v_blas_routines() -> Val {
    vec![
        vec![
            sym("routine"),
            "rt_b_f64_vec_axpy_u",
            vec![vec![sym("sc"), sym("f64")], vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("let"),
                vec![
                    vec![sym("wx"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("wy"), sym("i64"), vec![sym("val->i64"), sym("y")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wx"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wx"), 5]], 0],
                                248
                            ],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wx")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wy"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wy"), 5]], 0],
                                248
                            ],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wy")]
                ],
                vec![
                    sym("let"),
                    vec![
                        vec![
                            sym("nx"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wx"), 5]], 8]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("!="),
                            sym("nx"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wy"), 5]], 8]
                        ],
                        vec![sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("tailcall"), "rt_w1n_f64_vec_axpy_u_slow", sym("sc"), sym("x"), sym("y"), sym("nx")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("nx"), 3]]],
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), sym("nxt"), sym("cur")],
                                vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
                            ],
                            vec![sym("tailcall"), "rt_w1n_f64_vec_axpy_u_slow", sym("sc"), sym("x"), sym("y"), sym("nx")]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("cur")],
                            0,
                            vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 56]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("nx")],
                        vec![
                            sym("let"),
                            vec![
                                vec![
                                    sym("has_avx"),
                                    sym("i64"),
                                    vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                                ]
                            ],
                            vec![
                                sym("tailcall"),
                                "rt_w1d_f64_axpy_lanes",
                                vec![sym("+"), sym("cur"), 16],
                                vec![sym("+"), sym("wx"), 11],
                                vec![sym("+"), sym("wy"), 11],
                                vec![sym("if"), vec![sym("!="), sym("has_avx"), 0], vec![sym("shr"), sym("nx"), 2], 0],
                                vec![sym("if"), vec![sym("!="), sym("has_avx"), 0], vec![sym("and"), sym("nx"), 3], sym("nx")],
                                sym("sc"),
                                vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_f64_vec_axpy_u_slow",
            vec![
                vec![sym("sc"), sym("f64")],
                vec![sym("x"), sym("val")],
                vec![sym("y"), sym("val")],
                vec![sym("nx"), sym("i64")]
            ],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("nx"), 1]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("*"), sym("nx"), 8]]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]],
                    vec![
                        sym("has_avx"),
                        sym("i64"),
                        vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                    ]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 56]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("nx")],
                vec![
                    sym("tailcall"),
                    "rt_w1d_f64_axpy_lanes",
                    vec![sym("+"), sym("p"), 16],
                    vec![sym("+"), vec![sym("val->i64"), sym("x")], 11],
                    vec![sym("+"), vec![sym("val->i64"), sym("y")], 11],
                    vec![sym("if"), vec![sym("!="), sym("has_avx"), 0], vec![sym("shr"), sym("nx"), 2], 0],
                    vec![sym("if"), vec![sym("!="), sym("has_avx"), 0], vec![sym("and"), sym("nx"), 3], sym("nx")],
                    sym("sc"),
                    vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_fbip_f64_vec_axpy_u",
            vec![vec![sym("sc"), sym("f64")], vec![sym("x"), sym("val")], vec![sym("y"), sym("val")]],
            sym("->"),
            vec![sym("val")],
            vec![sym("attrs"), sym("noguard")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("tailcall"), "rt_b_f64_vec_axpy_u", sym("sc"), sym("x"), sym("y")]
            ],
            vec![
                sym("let"),
                vec![
                    vec![sym("wx"), sym("i64"), vec![sym("val->i64"), sym("x")]],
                    vec![sym("wy"), sym("i64"), vec![sym("val->i64"), sym("y")]]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wx"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wx"), 5]], 0],
                                248
                            ],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wx")]
                ],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wy"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wy"), 5]], 0],
                                248
                            ],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wy")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![sym("oy"), sym("i64"), vec![sym("-"), sym("wy"), 5]],
                        vec![sym("ns"), sym("i64"), vec![sym("tc-load"), sym("nursery-start")]],
                        vec![sym("ab"), sym("i64"), vec![sym("tc-load"), sym("arena-base")]],
                        vec![sym("ne"), sym("i64"), vec![sym("tc-load"), sym("nursery-end")]],
                        vec![
                            sym("lo"),
                            sym("i64"),
                            vec![sym("select"), vec![sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]
                        ]
                    ],
                    vec![
                        sym("if"),
                        vec![
                            sym("and"),
                            vec![sym("or"), vec![sym("u<"), sym("oy"), sym("lo")], vec![sym("u>="), sym("oy"), sym("ne")]],
                            vec![
                                sym("or"),
                                vec![sym("!="), sym("ab"), 0],
                                vec![sym("!="), vec![sym("tc-load"), sym("arena-depth")], 0],
                                vec![
                                    sym("and"),
                                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 0],
                                    vec![sym("!="), vec![sym("tc-load"), sym("sandbox")], 3]
                                ],
                                vec![sym("u<"), sym("oy"), vec![sym("tc-load"), sym("old-start")]],
                                vec![sym("u>="), sym("oy"), vec![sym("tc-load"), sym("old-bump")]]
                            ]
                        ],
                        vec![sym("tailcall"), "rt_b_f64_vec_axpy_u", sym("sc"), sym("x"), sym("y")]
                    ],
                    vec![
                        sym("let"),
                        vec![
                            vec![
                                sym("nx"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wx"), 5]], 8]
                            ],
                            vec![
                                sym("has_avx"),
                                sym("i64"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                            ]
                        ],
                        vec![
                            sym("if"),
                            vec![sym("!="), sym("nx"), vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), sym("oy")], 8]],
                            vec![sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        vec![
                            sym("tailcall"),
                            "rt_w1d_f64_axpy_lanes",
                            vec![sym("+"), sym("wy"), 11],
                            vec![sym("+"), sym("wx"), 11],
                            vec![sym("+"), sym("wy"), 11],
                            vec![sym("if"), vec![sym("!="), sym("has_avx"), 0], vec![sym("shr"), sym("nx"), 2], 0],
                            vec![sym("if"), vec![sym("!="), sym("has_avx"), 0], vec![sym("and"), sym("nx"), 3], sym("nx")],
                            sym("sc"),
                            sym("y")
                        ]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_b_f64_vec_scale_u",
            vec![vec![sym("v"), sym("val")], vec![sym("sc"), sym("f64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("let"),
                vec![vec![sym("wv"), sym("i64"), vec![sym("val->i64"), sym("v")]]],
                vec![
                    sym("if"),
                    vec![
                        sym("or"),
                        vec![sym("!="), vec![sym("and"), sym("wv"), 7], 5],
                        vec![
                            sym("!="),
                            vec![
                                sym("and"),
                                vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], 0],
                                248
                            ],
                            56
                        ]
                    ],
                    vec![sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wv")]
                ],
                vec![
                    sym("let*"),
                    vec![
                        vec![
                            sym("n"),
                            sym("i64"),
                            vec![sym("load"), sym("i64"), vec![sym("i64->ptr"), vec![sym("-"), sym("wv"), 5]], 8]
                        ],
                        vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("shl"), sym("n"), 3]]]
                    ],
                    vec![
                        sym("if"),
                        vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                        vec![sym("tailcall"), "rt_w1n_f64_vec_scale_u_slow", sym("v"), sym("sc"), sym("n")]
                    ],
                    vec![
                        sym("let*"),
                        vec![
                            vec![sym("cur"), sym("i64"), vec![sym("hp-get")]],
                            vec![sym("nxt"), sym("i64"), vec![sym("+"), sym("cur"), sym("totb")]]
                        ],
                        vec![
                            sym("if"),
                            vec![
                                sym("or"),
                                vec![sym("u<"), sym("nxt"), sym("cur")],
                                vec![sym("u>"), sym("nxt"), vec![sym("hl-get")]]
                            ],
                            vec![sym("tailcall"), "rt_w1n_f64_vec_scale_u_slow", sym("v"), sym("sc"), sym("n")]
                        ],
                        vec![sym("hp-set"), sym("nxt")],
                        vec![
                            sym("store"),
                            sym("i64"),
                            vec![sym("i64->ptr"), sym("cur")],
                            0,
                            vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 56]
                        ],
                        vec![sym("store"), sym("i64"), vec![sym("i64->ptr"), sym("cur")], 8, sym("n")],
                        vec![
                            sym("call-void"),
                            "rt_w1d_f64_scale_lanes",
                            vec![sym("+"), sym("cur"), 16],
                            vec![sym("+"), sym("wv"), 11],
                            sym("n"),
                            sym("sc")
                        ],
                        vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("cur"), 5]]]
                    ]
                ]
            ]
        ],
        vec![
            sym("routine"),
            "rt_w1n_f64_vec_scale_u_slow",
            vec![vec![sym("v"), sym("val")], vec![sym("sc"), sym("f64")], vec![sym("n"), sym("i64")]],
            sym("->"),
            vec![sym("val")],
            vec![
                sym("if"),
                vec![sym("=="), vec![sym("tc-load"), sym("sandbox")], 2],
                vec![sym("call-void"), "rt_w1d_sb_charge", vec![sym("+"), sym("n"), 1]]
            ],
            vec![
                sym("let*"),
                vec![
                    vec![sym("totb"), sym("i64"), vec![sym("+"), 16, vec![sym("*"), sym("n"), 8]]],
                    vec![sym("p"), sym("i64"), vec![sym("call"), "rt_alloc", sym("totb")]],
                    vec![sym("pp"), sym("ptr"), vec![sym("i64->ptr"), sym("p")]]
                ],
                vec![sym("store"), sym("i64"), sym("pp"), 0, vec![sym("or"), vec![sym("shl"), sym("totb"), 8], 56]],
                vec![sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                vec![
                    sym("call-void"),
                    "rt_w1d_f64_scale_lanes",
                    vec![sym("+"), sym("p"), 16],
                    vec![sym("+"), vec![sym("val->i64"), sym("v")], 11],
                    sym("n"),
                    sym("sc")
                ],
                vec![sym("ret"), vec![sym("i64->val"), vec![sym("or"), sym("p"), 5]]]
            ]
        ]
    ]
}

/// The f64 binary-op routines followed by the raw-f64 f64-vec reductions and unboxed-scalar BLAS-1 entries.
pub fn xa_air_rt_w1n_f64_ops() -> Val {
    append(
        xa_air_rt_w1n_f64_binops(),
        append(xa_air_rt_w1n_f64v_red_routines(), xa_air_rt_w1n_f64v_blas_routines())
    )
}

/// Public export returning Wave 1 Numerics Alien-S v2 routines: arbitrary-precision BigInt ops,
/// fixnum/f64 arithmetic, Ryu shortest-decimal f64->str, and Eisel-Lemire/exact str->f64 parsing.
pub fn xa_air_rt_w1n_routines() -> Val {
    append(
        xa_air_rt_w1n_f64_ops(),
        cons(
            xa_air_rt_w1n_fmt_u64_d8_routine(),
            cons(
                xa_air_rt_w1n_fmt_u64_long_routine(),
                cons(
                    xa_air_rt_w1n_fmt_u64_d16_routine(),
                    cons(
                        xa_air_rt_w1n_fmt_u64_d20_routine(),
                        cons(
                            xa_air_rt_w1n_fmt_d16_slow_routine(),
                            cons(
                                xa_air_rt_w1n_fmt_d20_slow_routine(),
                                cons(
                                    xa_air_rt_w1n_parse_fixnum_fast_routine(),
                                    cons(
                                        xa_air_rt_w1n_scan_dec_exp_routine(),
                                        append(
                                            xa_air_rt_w1n_ryu_format_routines(),
                                            append(
                                                xa_air_rt_w1n_ryu_emit_fast_routines(),
                                                append(
                                                    xa_air_rt_w1n_ryu_emit_long_routines(),
                                                    append(xa_air_rt_w1n_big_routines(), xa_air_rt_w1n_flt_routines())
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

