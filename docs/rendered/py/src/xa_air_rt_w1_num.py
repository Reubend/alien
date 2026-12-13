# [Alien pure view (python) | 56 fns, 0 structs | 0 effectful]
# Alien semantics helpers used below
class _AlSym:  # an Alien symbol: interned by name, so == / is / case compare symbols by name (never equal to a string)
    __slots__ = ("name",)
    def __init__(self, name): self.name = name
    def __repr__(self): return self.name
_al_syms = {}
def sym(s): return _al_syms.setdefault(s, _AlSym(s))
def al_truthy(x): return x is not None and x is not False  # only nil is false (0, "", [] are true)
def al_bool(x): return True if x else None  # Alien predicates return True or None (nil)
def al_eq(a, b):  # eq: identity (integers by value; bool != int, int != float); returns True or None
    if a is b: return True
    if (a is None or a is False) and (b is None or b is False): return True
    return True if (type(a) is int and type(b) is int and a == b) else None
def al_div(a, b):  # integers: floored division; floats: IEEE 754 division; mixing int and float is an error
    if type(a) is int and type(b) is int: return a // b
    if type(a) is float and type(b) is float:
        if b == 0.0:
            if a == 0.0 or a != a: return float("nan")
            return float("-inf") if ((a < 0.0) != (str(b) == "-0.0")) else float("inf")
        return a / b
    raise TypeError("Cannot mix integer and float operands")

# Stage-0 tail-recursive helper extracting fixed-width little-endian bytes from an integer.
def xa_air_rt_w1n_u64_bytes(v, k, acc):
    if (k <= 0):
        return reverse(acc)
    else:
        q = al_div(v, 256)
        return xa_air_rt_w1n_u64_bytes(q, (k - 1), cons((v - (q * 256)), acc))

# Flattens a list of 64-bit unsigned table entries into contiguous little-endian raw bytes.
def xa_air_rt_w1n_u64s_bytes(xs, acc):
    if (xs is None):
        return reverse(acc)
    else:
        bs = xa_air_rt_w1n_u64_bytes(head(xs), 8, None)
        return xa_air_rt_w1n_u64s_bytes(tail(xs), xa_rev_prepend(bs, acc))

# Returns the Ryu compressed 128-bit positive power-of-5 base table (26 u64 words) for f64 formatting.
def xa_air_rt_w1n_ryu_bsp_list():
    return [
        0,
        1152921504606846976,
        0,
        1490116119384765625,
        1032610780636961552,
        1925929944387235853,
        7910200175544436838,
        1244603055572228341,
        16941905809032713930,
        1608611746708759036,
        13024893955298202172,
        2079081953128979843,
        6607496772837067824,
        1343575221513417750,
        17332926989895652603,
        1736530273035216783,
        13037379183483547984,
        2244412773384604712,
        1605989338741628675,
        1450417759929778918,
        9630225068416591280,
        1874621017369538693,
        665883850346957067,
        1211445438634777304,
        14931890668723713708,
        1565756531257009982
    ]

# Returns the Ryu compressed 128-bit inverse power-of-5 base table (30 u64 words) for f64 formatting.
def xa_air_rt_w1n_ryu_binv_list():
    return [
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
        17965325103354776697,
        1278668206209430417,
        8928596168509315048,
        1978643211784836272,
        10075671573058298858,
        1530901034580419511,
        597001226353042382,
        1184477304306571148,
        1527430471115325346,
        1832889850782397517,
        12533209867169019542,
        1418129833677084982,
        5577825024675947042,
        2194449627517475473,
        11006974540203867551,
        1697873161311732311,
        10313493231639821582,
        1313665730009899186,
        12701016819766672773,
        2032799256770390445
    ]

# Returns the Ryu carry/correction words used to reconstruct full-precision positive power-of-5 factors.
def xa_air_rt_w1n_ryu_csp_list():
    return [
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

# Returns the Ryu carry/correction words used to reconstruct full-precision inverse power-of-5 factors.
def xa_air_rt_w1n_ryu_cinv_list():
    return [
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

# Generates exact 64-bit powers of 5 (5^0..5^(n-1)) for Ryu scaling and Eisel-Lemire decimal parsing.
def xa_air_rt_w1n_p5_list_loop(n, cur, acc):
    if (n <= 0):
        return reverse(acc)
    else:
        return xa_air_rt_w1n_p5_list_loop((n - 1), (cur * 5), cons(cur, acc))

# Cache the first 64 exact Ryu factors per direction. e is the leading power of two in 5^q.
# Larger exponents still use the compact tables; both paths return the same 125-bit factor.
def xa_air_rt_w1n_ryu_hot(q, p, e, inv, acc):
    if (q >= 64):
        return reverse(acc)
    else:
        v = (
            (al_div((e * 42535295865117307932921825928971026432), p) + 1)
            if al_truthy(inv)
            else al_div((p * 21267647932558653966460912964485513216), e)
        )
        u = 18446744073709551616
        next = (p * 5)
        e4 = (e * 4)
        return xa_air_rt_w1n_ryu_hot((q + 1), next, ((e4 * 2) if (next >= (e4 * 2)) else e4), inv, cons(al_div(v, u), cons((v % u), acc)))

# Multiplicative-inverse divisibility pairs for 5^p, p = 0..23: (inv(5)^p mod 2^64, floor((2^64 - 1) / 5^p)). A u64 v is
# a multiple of 5^p exactly when (v * inv) mod 2^64 <= the bound, the O(1) form of Ryu's 5^q trailing-zero loops.
def xa_air_rt_w1n_p5div_list(p, inv, p5, acc):
    if (p > 23):
        return reverse(acc)
    else:
        return xa_air_rt_w1n_p5div_list((p + 1), ((inv * 14757395258967641293) % 18446744073709551616), (p5 * 5), cons(al_div(18446744073709551615, p5), cons(inv, acc)))

# Returns IEEE-754 bit patterns for exact f64 powers of 10 (10^0..10^22) for fast float conversion.
def xa_air_rt_w1n_f64_pow10_list():
    return [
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

# Returns the 20 unsigned 64-bit powers of ten (10^0..10^19) emitted into `rt_d_ryu_pow10_u64`: Ryu digit counts,
# fraction splits and the floor(log10) of any u64 interval width index it directly.
def xa_air_rt_w1n_pow10_u64_list():
    return [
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
        10000000000000000000
    ]

# Builds the raw byte table of 100 pre-allocated 24-byte Alien string heap objects ("0".."99")
# so rt_b_number_to_string returns static immutable strings with zero nursery allocation for 0..99.
def xa_air_rt_w1n_i100_strs_rev(n, acc):
    if (n < 0):
        return acc
    else:
        two = al_bool((n >= 10))
        q = (al_div(n, 10) if al_truthy(two) else 0)
        b0 = ((q if al_truthy(two) else n) + 48)
        b1 = (((n - (q * 10)) + 48) if al_truthy(two) else 0)
        slen = (2 if al_truthy(two) else 1)
        __th_1 = acc
        __th_2 = cons(0, __th_1)
        __th_3 = cons(0, __th_2)
        __th_4 = cons(0, __th_3)
        __th_5 = cons(0, __th_4)
        __th_6 = cons(0, __th_5)
        __th_7 = cons(0, __th_6)
        __th_8 = cons(b1, __th_7)
        __th_9 = cons(b0, __th_8)
        __th_10 = cons(0, __th_9)
        __th_11 = cons(0, __th_10)
        __th_12 = cons(0, __th_11)
        __th_13 = cons(0, __th_12)
        __th_14 = cons(0, __th_13)
        __th_15 = cons(0, __th_14)
        __th_16 = cons(0, __th_15)
        __th_17 = cons(slen, __th_16)
        __th_18 = cons(0, __th_17)
        __th_19 = cons(0, __th_18)
        __th_20 = cons(0, __th_19)
        __th_21 = cons(0, __th_20)
        __th_22 = cons(0, __th_21)
        __th_23 = cons(0, __th_22)
        __th_24 = cons(24, __th_23)
        __th_25 = cons(16, __th_24)
        return xa_air_rt_w1n_i100_strs_rev((n - 1), __th_25)

# Public export returning Wave 1 Numerics static (data ...) forms: special-float/error strings,
# cached 0..99 string table, 2-digit decimal pair table, exact f64 powers of 10, and compressed Ryu tables.
def xa_air_rt_w1n_data():
    return [
        [
            sym("data"),
            "rt_d_msg_f64_int",
            "string",
            "f64->int: value is NaN, infinite, or outside the 64-bit integer range\n"
        ],
        [
            sym("data"),
            "rt_d_msg_bits_f64",
            "string",
            "bits->f64 expects an integer from 0 to 18446744073709551615\n"
        ],
        [sym("data"), "rt_d_nan", "string", "nan"],
        [sym("data"), "rt_d_inf", "string", "inf"],
        [sym("data"), "rt_d_neg_inf", "string", "-inf"],
        [sym("data"), "rt_d_pos_zero", "string", "0.0"],
        [sym("data"), "rt_d_neg_zero", "string", "-0.0"],
        [sym("data"), "rt_d_zero_str", "string", "0"],
        [sym("data"), "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"],
        [
            sym("data"),
            "rt_d_digits100",
            "string",
            "00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899"
        ],
        [sym("data"), "rt_d_w1n_i100_strs", "raw", xa_air_rt_w1n_i100_strs_rev(99, None)],
        [
            sym("data"),
            "rt_d_f64_pow10",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_f64_pow10_list(), None)
        ],
        [
            sym("data"),
            "rt_d_w1n_ryu_hot_pos",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, None, None), None)
        ],
        [
            sym("data"),
            "rt_d_w1n_ryu_hot_inv",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_hot(0, 1, 1, True, None), None)
        ],
        [
            sym("data"),
            "rt_d_ryu_pow10_u64",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_pow10_u64_list(), None)
        ],
        [
            sym("data"),
            "rt_d_w1n_p5div",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5div_list(0, 1, 1, None), None)
        ],
        [
            sym("data"),
            "rt_d_ryu_p5",
            "raw",
            xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_p5_list_loop(26, 1, None), None)
        ],
        [sym("data"), "rt_d_ryu_bsp", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_bsp_list(), None)],
        [sym("data"), "rt_d_ryu_binv", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_binv_list(), None)],
        [sym("data"), "rt_d_ryu_csp", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_csp_list(), None)],
        [sym("data"), "rt_d_ryu_cinv", "raw", xa_air_rt_w1n_u64s_bytes(xa_air_rt_w1n_ryu_cinv_list(), None)]
    ]

# Scan a bounded byte span once (with 8-byte SWAR chunks for long fixnums). A non-fixnum result encodes the first digit's offset and the minus flag.
def xa_air_rt_w1n_parse_fixnum_fast_routine():
    return [
        sym("routine"),
        "rt_w1n_parse_fixnum_fast",
        [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("if"), [sym("<="), sym("n"), 0], [sym("ret"), 0]],
        [
            sym("let*"),
            [
                [sym("end"), sym("i64"), [sym("+"), sym("buf"), sym("n")]],
                [sym("p"), sym("i64"), sym("buf")],
                [
                    sym("c"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0]]
                ],
                [sym("mask"), sym("i64"), 0]
            ],
            [
                sym("if"),
                [sym("u<="), sym("c"), 32],
                [
                    sym("while"),
                    [sym("u<"), sym("p"), sym("end")],
                    [
                        sym("set!"),
                        sym("c"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0]]
                    ],
                    [sym("if"), [sym("u>"), sym("c"), 32], [sym("break")]],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("!="), sym("c"), 32],
                            [sym("!="), sym("c"), 10],
                            [sym("!="), sym("c"), 9],
                            [sym("!="), sym("c"), 13]
                        ],
                        [sym("break")]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                ]
            ],
            [sym("if"), [sym("u>="), sym("p"), sym("end")], [sym("ret"), 0]],
            [
                sym("if"),
                [sym("=="), sym("c"), 45],
                [sym("progn"), [sym("set!"), sym("mask"), -1], [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]],
                [sym("if"), [sym("=="), sym("c"), 43], [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]]
            ],
            [
                sym("if"),
                [sym("u>"), [sym("-"), sym("end"), sym("p")], 18],
                [
                    sym("ret"),
                    [
                        sym("or"),
                        [sym("shl"), [sym("-"), sym("p"), sym("buf")], 2],
                        [sym("select"), [sym("=="), sym("mask"), 0], 1, 3]
                    ]
                ]
            ],
            [
                sym("let"),
                [[sym("acc"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("u<="), [sym("+"), sym("p"), 8], sym("end")],
                    [
                        sym("let"),
                        [
                            [
                                sym("v0"),
                                sym("i64"),
                                [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0], 3472328296227680304]
                            ]
                        ],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [
                                    sym("and"),
                                    [sym("or"), sym("v0"), [sym("+"), sym("v0"), 434041037028460038]],
                                    -1085102592571150096
                                ],
                                0
                            ],
                            [sym("break")]
                        ],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("v1"),
                                    sym("i64"),
                                    [sym("and"), [sym("shr"), [sym("*"), sym("v0"), 2561], 8], 71777214294589695]
                                ],
                                [
                                    sym("v2"),
                                    sym("i64"),
                                    [sym("and"), [sym("shr"), [sym("*"), sym("v1"), 6553601], 16], 281470681808895]
                                ],
                                [sym("d8"), sym("i64"), [sym("shr"), [sym("*"), sym("v2"), 42949672960001], 32]]
                            ],
                            [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 100000000], sym("d8")]],
                            [sym("set!"), sym("p"), [sym("+"), sym("p"), 8]]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("u<"), sym("p"), sym("end")],
                    [
                        sym("let"),
                        [
                            [
                                sym("d"),
                                sym("i64"),
                                [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0]], 48]
                            ]
                        ],
                        [sym("if"), [sym("u>"), sym("d"), 9], [sym("break")]],
                        [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10], sym("d")]],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1]]
                    ]
                ],
                [sym("ret"), [sym("shl"), [sym("-"), [sym("xor"), sym("acc"), sym("mask")], sym("mask")], 3]]
            ]
        ]
    ]

# Typed Alien-S decimal exponent scanner leaf (`(slice u8) pos -> i64`, `noguard`, checked `at` proven in bounds).
# Shared by `rt_el_scan` and `rt_f64_parse_exact`; parses `e`/`E`, optional sign, and digits clamped once `e_val > 10^14`.
def xa_air_rt_w1n_scan_dec_exp_routine():
    return xa_air_rt_s_expand(
        [
            sym("def"),
            sym("rt_w1n_scan_dec_exp"),
            [[sym("s"), [sym("slice"), sym("u8")]], [sym("pos"), sym("i64")]],
            sym("->"),
            sym("i64"),
            [
                sym("let*"),
                [
                    [sym("n"), sym("i64"), [sym("len"), sym("s")]],
                    [sym("i"), sym("i64"), sym("pos")],
                    [sym("e_val"), sym("i64"), 0],
                    [sym("e_neg"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("i"), 0], [sym(">="), sym("i"), sym("n")]],
                    [sym("return"), 0]
                ],
                [
                    sym("let*"),
                    [[sym("ce"), sym("i64"), [sym("at"), sym("s"), sym("i")]]],
                    [
                        sym("if"),
                        [sym("and"), [sym("!="), sym("ce"), 101], [sym("!="), sym("ce"), 69]],
                        [sym("return"), 0]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                    [
                        sym("if"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                            sym("let*"),
                            [[sym("ce1"), sym("i64"), [sym("at"), sym("s"), sym("i")]]],
                            [
                                sym("if"),
                                [sym("="), sym("ce1"), 45],
                                [sym("progn"), [sym("set!"), sym("e_neg"), 1], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]],
                                [sym("if"), [sym("="), sym("ce1"), 43], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]]
                            ]
                        ]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("n")],
                        [
                            sym("let*"),
                            [[sym("d"), sym("i64"), [sym("-"), [sym("at"), sym("s"), sym("i")], 48]]],
                            [
                                sym("if"),
                                [sym("u>"), sym("d"), 9],
                                [
                                    sym("return"),
                                    [sym("if"), [sym("!="), sym("e_neg"), 0], [sym("-"), 0, sym("e_val")], sym("e_val")]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("e_val"), 100000000000000],
                                [sym("set!"), sym("e_val"), [sym("+"), [sym("*"), sym("e_val"), 10], sym("d")]]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [
                        sym("return"),
                        [sym("if"), [sym("!="), sym("e_neg"), 0], [sym("-"), 0, sym("e_val")], sym("e_val")]
                    ]
                ]
            ]
        ]
    )

# Alien-S let* bindings converting r (< 10^8) into its eight ASCII digits as the i64 `out`, first digit in the low byte,
# with no table loads: 4+4 digits into 32-bit lanes, 2+2 into 16-bit lanes, then tens/ones bytes plus '0'. Lane
# products stay below their lane width, so no carry crosses lanes.
def xa_air_rt_w1n_swar8_binds(r, out):
    return [
        [sym("sw_h"), sym("i64"), [sym("shr"), [sym("*"), r, 109951163], 40]],
        [
            sym("sw_v"),
            sym("i64"),
            [sym("or"), sym("sw_h"), [sym("shl"), [sym("-"), r, [sym("*"), sym("sw_h"), 10000]], 32]]
        ],
        [
            sym("sw_t"),
            sym("i64"),
            [sym("and"), [sym("shr"), [sym("*"), sym("sw_v"), 10486], 20], 545460846719]
        ],
        [
            sym("sw_w"),
            sym("i64"),
            [sym("+"), [sym("shl"), sym("sw_v"), 16], [sym("*"), sym("sw_t"), -6553599]]
        ],
        [
            sym("sw_d"),
            sym("i64"),
            [sym("and"), [sym("shr"), [sym("*"), sym("sw_w"), 103], 10], 4222189076152335]
        ],
        [
            out,
            sym("i64"),
            [
                sym("+"),
                [sym("+"), [sym("shl"), sym("sw_w"), 8], [sym("*"), sym("sw_d"), -2559]],
                3472328296227680304
            ]
        ]
    ]

# Alien-S expression for exact decimal digit count (`1..8`) of `x` (`0 <= x < 10^8`) in 3 comparisons.
def xa_air_rt_w1n_dlen8(x):
    return [
        sym("if"),
        [sym("u<"), x, 10000],
        [
            sym("if"),
            [sym("u<"), x, 100],
            [sym("if"), [sym("u<"), x, 10], 1, 2],
            [sym("if"), [sym("u<"), x, 1000], 3, 4]
        ],
        [
            sym("if"),
            [sym("u<"), x, 1000000],
            [sym("if"), [sym("u<"), x, 100000], 5, 6],
            [sym("if"), [sym("u<"), x, 10000000], 7, 8]
        ]
    ]

# Alien-S statement storing exact `d` (`1..8`) decimal digits of `x` (`0 <= x < 10^8`) at `dst[0..d)` via SWAR8.
def xa_air_rt_w1n_put_d8(dst, x, d):
    return [
        sym("if"),
        [sym("=="), d, 1],
        [sym("store"), sym("i8"), dst, 0, [sym("trunc"), sym("i8"), [sym("+"), x, 48]]],
        [
            sym("let*"),
            append(
                xa_air_rt_w1n_swar8_binds(x, sym("sw_o")),
                [[sym("sw_r"), sym("i64"), [sym("shr"), sym("sw_o"), [sym("shl"), [sym("-"), 8, d], 3]]]]
            ),
            [
                sym("if"),
                [sym("=="), d, 8],
                [sym("store"), sym("i64"), dst, 0, sym("sw_r")],
                [
                    sym("if"),
                    [sym("u>="), d, 4],
                    [
                        sym("let"),
                        [[sym("sh4"), sym("i64"), [sym("shl"), [sym("-"), d, 4], 3]]],
                        [sym("store"), sym("i32"), dst, 0, [sym("trunc"), sym("i32"), sym("sw_r")]],
                        [
                            sym("store"),
                            sym("i32"),
                            dst,
                            [sym("-"), d, 4],
                            [sym("trunc"), sym("i32"), [sym("shr"), sym("sw_r"), sym("sh4")]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("sh2"), sym("i64"), [sym("shl"), [sym("-"), d, 2], 3]]],
                        [sym("store"), sym("i16"), dst, 0, [sym("trunc"), sym("i16"), sym("sw_r")]],
                        [
                            sym("store"),
                            sym("i16"),
                            dst,
                            [sym("-"), d, 2],
                            [sym("trunc"), sym("i16"), [sym("shr"), sym("sw_r"), sym("sh2")]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Returns both `rt_ryu_format` (call-free leaf checking ieee_exp in [872, 1292] upfront to kill abs_bits/sign immediately)
# and `rt_ryu` (general subnormal/cold-exponent path) as one static quoted bundle (>= 128 cells, zero init-prefix heap).
def xa_air_rt_w1n_ryu_format_routines():
    return [
        [
            sym("routine"),
            "rt_ryu_format",
            [[sym("abs_bits"), sym("i64")], [sym("sign"), sym("i64")], [sym("buf"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("ieee_exp"), sym("i64"), [sym("shr"), sym("abs_bits"), 52]]],
                [
                    sym("if"),
                    [sym("u>="), [sym("-"), sym("ieee_exp"), 872], 421],
                    [sym("tailcall"), "rt_ryu", sym("abs_bits"), sym("sign"), sym("buf")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ieee_mant"), sym("i64"), [sym("and"), sym("abs_bits"), 4503599627370495]],
                        [sym("m2"), sym("i64"), [sym("or"), sym("ieee_mant"), 4503599627370496]],
                        [sym("e2"), sym("i64"), [sym("-"), sym("ieee_exp"), 1077]],
                        [sym("mm_shift"), sym("i64"), [sym("select"), [sym("!="), sym("ieee_mant"), 0], 1, 0]],
                        [sym("even"), sym("i64"), [sym("xor"), [sym("and"), sym("ieee_mant"), 1], 1]],
                        [sym("mv"), sym("i64"), [sym("shl"), sym("m2"), 2]],
                        [sym("ix"), sym("i64"), 0],
                        [sym("tbl"), sym("i64"), 0],
                        [
                            sym("jf"),
                            sym("i64"),
                            [
                                sym("or"),
                                [sym("shl"), sym("sign"), 8],
                                [sym("or"), [sym("shl"), sym("even"), 9], [sym("shl"), sym("mm_shift"), 13]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">="), sym("e2"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("q"),
                                    sym("i64"),
                                    [
                                        sym("-"),
                                        [sym("shr"), [sym("*"), sym("e2"), 78913], 18],
                                        [sym("select"), [sym(">"), sym("e2"), 3], 1, 0]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("ix"), sym("q")],
                            [sym("set!"), sym("tbl"), [sym("val->i64"), [sym("data"), "rt_d_w1n_ryu_hot_inv"]]],
                            [
                                sym("set!"),
                                sym("jf"),
                                [
                                    sym("or"),
                                    sym("jf"),
                                    [
                                        sym("or"),
                                        [
                                            sym("+"),
                                            [sym("-"), [sym("+"), [sym("shr"), [sym("*"), sym("q"), 1217359], 19], sym("q")], sym("e2")],
                                            61
                                        ],
                                        [sym("shl"), sym("q"), 16]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("q"), 21],
                                [
                                    sym("let*"),
                                    [
                                        [
                                            sym("dp"),
                                            sym("ptr"),
                                            [
                                                sym("ptr+"),
                                                [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w1n_p5div"]]],
                                                [sym("shl"), sym("q"), 4]
                                            ]
                                        ],
                                        [sym("inv"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0]],
                                        [sym("lim"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("u<="), [sym("*"), sym("mv"), -3689348814741910323], 3689348814741910323],
                                        [
                                            sym("if"),
                                            [sym("u<="), [sym("*"), sym("mv"), sym("inv")], sym("lim")],
                                            [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 1024]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("even"), 0],
                                            [
                                                sym("if"),
                                                [
                                                    sym("u<="),
                                                    [sym("*"), [sym("-"), sym("mv"), [sym("+"), 1, sym("mm_shift")]], sym("inv")],
                                                    sym("lim")
                                                ],
                                                [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 2048]]
                                            ],
                                            [
                                                sym("if"),
                                                [sym("u<="), [sym("*"), [sym("+"), sym("mv"), 2], sym("inv")], sym("lim")],
                                                [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 4096]]
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("ae2"), sym("i64"), [sym("-"), 0, sym("e2")]],
                                [
                                    sym("q"),
                                    sym("i64"),
                                    [
                                        sym("-"),
                                        [sym("shr"), [sym("*"), sym("ae2"), 732923], 20],
                                        [sym("select"), [sym(">"), sym("ae2"), 1], 1, 0]
                                    ]
                                ],
                                [sym("ii"), sym("i64"), [sym("-"), sym("ae2"), sym("q")]]
                            ],
                            [sym("set!"), sym("ix"), sym("ii")],
                            [sym("set!"), sym("tbl"), [sym("val->i64"), [sym("data"), "rt_d_w1n_ryu_hot_pos"]]],
                            [
                                sym("set!"),
                                sym("jf"),
                                [
                                    sym("or"),
                                    sym("jf"),
                                    [
                                        sym("or"),
                                        [sym("+"), [sym("-"), sym("q"), [sym("shr"), [sym("*"), sym("ii"), 1217359], 19]], 60],
                                        [sym("shl"), [sym("+"), sym("q"), sym("e2")], 16]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<="), sym("q"), 1],
                                [
                                    sym("set!"),
                                    sym("jf"),
                                    [sym("or"), sym("jf"), [sym("select"), [sym("!="), sym("even"), 0], 3072, 5120]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("q"), 63],
                                    [
                                        sym("if"),
                                        [sym("=="), [sym("and"), sym("mv"), [sym("-"), [sym("shl"), 1, sym("q")], 1]], 0],
                                        [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 1024]]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ep"), sym("ptr"), [sym("ptr+"), [sym("i64->ptr"), sym("tbl")], [sym("shl"), sym("ix"), 4]]],
                            [sym("elo"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0]],
                            [sym("ehi"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8]],
                            [sym("jj"), sym("i64"), [sym("and"), sym("jf"), 63]],
                            [sym("sh"), sym("i64"), [sym("-"), 64, sym("jj")]],
                            [sym("rl"), sym("i64"), [sym("*"), sym("mv"), sym("ehi")]],
                            [sym("rh"), sym("i64"), [sym("umulh"), sym("mv"), sym("ehi")]],
                            [sym("rm"), sym("i64"), [sym("+"), sym("rl"), [sym("umulh"), sym("mv"), sym("elo")]]],
                            [
                                sym("vr"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [sym("shr"), sym("rm"), sym("jj")],
                                    [
                                        sym("shl"),
                                        [sym("+"), sym("rh"), [sym("select"), [sym("u<"), sym("rm"), sym("rl")], 1, 0]],
                                        sym("sh")
                                    ]
                                ]
                            ],
                            [sym("mp"), sym("i64"), [sym("+"), sym("mv"), 2]],
                            [sym("pl"), sym("i64"), [sym("*"), sym("mp"), sym("ehi")]],
                            [sym("ph"), sym("i64"), [sym("umulh"), sym("mp"), sym("ehi")]],
                            [sym("pm"), sym("i64"), [sym("+"), sym("pl"), [sym("umulh"), sym("mp"), sym("elo")]]],
                            [
                                sym("vp"),
                                sym("i64"),
                                [
                                    sym("-"),
                                    [
                                        sym("or"),
                                        [sym("shr"), sym("pm"), sym("jj")],
                                        [
                                            sym("shl"),
                                            [sym("+"), sym("ph"), [sym("select"), [sym("u<"), sym("pm"), sym("pl")], 1, 0]],
                                            sym("sh")
                                        ]
                                    ],
                                    [sym("and"), [sym("shr"), sym("jf"), 12], 1]
                                ]
                            ],
                            [
                                sym("mn"),
                                sym("i64"),
                                [sym("-"), sym("mv"), [sym("+"), 1, [sym("and"), [sym("shr"), sym("jf"), 13], 1]]]
                            ],
                            [sym("nl"), sym("i64"), [sym("*"), sym("mn"), sym("ehi")]],
                            [sym("nh"), sym("i64"), [sym("umulh"), sym("mn"), sym("ehi")]],
                            [sym("nm"), sym("i64"), [sym("+"), sym("nl"), [sym("umulh"), sym("mn"), sym("elo")]]]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1n_ryu_shorten",
                            sym("vr"),
                            sym("vp"),
                            [
                                sym("or"),
                                [sym("shr"), sym("nm"), sym("jj")],
                                [
                                    sym("shl"),
                                    [sym("+"), sym("nh"), [sym("select"), [sym("u<"), sym("nm"), sym("nl")], 1, 0]],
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
        [
            sym("routine"),
            "rt_ryu",
            [[sym("abs_bits"), sym("i64")], [sym("sign"), sym("i64")], [sym("buf"), sym("ptr")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("ieee_exp"), sym("i64"), [sym("shr"), sym("abs_bits"), 52]],
                    [sym("ieee_mant"), sym("i64"), [sym("and"), sym("abs_bits"), 4503599627370495]],
                    [
                        sym("m2"),
                        sym("i64"),
                        [
                            sym("select"),
                            [sym("=="), sym("ieee_exp"), 0],
                            sym("ieee_mant"),
                            [sym("or"), sym("ieee_mant"), 4503599627370496]
                        ]
                    ],
                    [
                        sym("e2"),
                        sym("i64"),
                        [sym("-"), [sym("select"), [sym("=="), sym("ieee_exp"), 0], 1, sym("ieee_exp")], 1077]
                    ],
                    [
                        sym("mm_shift"),
                        sym("i64"),
                        [
                            sym("select"),
                            [sym("or"), [sym("!="), sym("ieee_mant"), 0], [sym("u<="), sym("ieee_exp"), 1]],
                            1,
                            0
                        ]
                    ],
                    [sym("even"), sym("i64"), [sym("xor"), [sym("and"), sym("ieee_mant"), 1], 1]],
                    [sym("mv"), sym("i64"), [sym("shl"), sym("m2"), 2]],
                    [sym("ix"), sym("i64"), 0],
                    [
                        sym("jf"),
                        sym("i64"),
                        [
                            sym("or"),
                            [sym("shl"), sym("sign"), 8],
                            [sym("or"), [sym("shl"), sym("even"), 9], [sym("shl"), sym("mm_shift"), 13]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("e2"), 0],
                    [
                        sym("let"),
                        [
                            [
                                sym("q"),
                                sym("i64"),
                                [
                                    sym("-"),
                                    [sym("shr"), [sym("*"), sym("e2"), 78913], 18],
                                    [sym("select"), [sym(">"), sym("e2"), 3], 1, 0]
                                ]
                            ]
                        ],
                        [sym("set!"), sym("ix"), sym("q")],
                        [
                            sym("set!"),
                            sym("jf"),
                            [
                                sym("or"),
                                sym("jf"),
                                [
                                    sym("or"),
                                    [
                                        sym("+"),
                                        [sym("-"), [sym("+"), [sym("shr"), [sym("*"), sym("q"), 1217359], 19], sym("q")], sym("e2")],
                                        61
                                    ],
                                    [sym("shl"), sym("q"), 16]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<="), sym("q"), 21],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("dp"),
                                        sym("ptr"),
                                        [
                                            sym("ptr+"),
                                            [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w1n_p5div"]]],
                                            [sym("shl"), sym("q"), 4]
                                        ]
                                    ],
                                    [sym("inv"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0]],
                                    [sym("lim"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8]]
                                ],
                                [
                                    sym("if"),
                                    [sym("u<="), [sym("*"), sym("mv"), -3689348814741910323], 3689348814741910323],
                                    [
                                        sym("if"),
                                        [sym("u<="), [sym("*"), sym("mv"), sym("inv")], sym("lim")],
                                        [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 1024]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("even"), 0],
                                        [
                                            sym("if"),
                                            [
                                                sym("u<="),
                                                [sym("*"), [sym("-"), sym("mv"), [sym("+"), 1, sym("mm_shift")]], sym("inv")],
                                                sym("lim")
                                            ],
                                            [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 2048]]
                                        ],
                                        [
                                            sym("if"),
                                            [sym("u<="), [sym("*"), [sym("+"), sym("mv"), 2], sym("inv")], sym("lim")],
                                            [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 4096]]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ae2"), sym("i64"), [sym("-"), 0, sym("e2")]],
                            [
                                sym("q"),
                                sym("i64"),
                                [
                                    sym("-"),
                                    [sym("shr"), [sym("*"), sym("ae2"), 732923], 20],
                                    [sym("select"), [sym(">"), sym("ae2"), 1], 1, 0]
                                ]
                            ],
                            [sym("ii"), sym("i64"), [sym("-"), sym("ae2"), sym("q")]]
                        ],
                        [sym("set!"), sym("ix"), sym("ii")],
                        [
                            sym("set!"),
                            sym("jf"),
                            [
                                sym("or"),
                                sym("jf"),
                                [
                                    sym("or"),
                                    [sym("+"), [sym("-"), sym("q"), [sym("shr"), [sym("*"), sym("ii"), 1217359], 19]], 60],
                                    [sym("shl"), [sym("+"), sym("q"), sym("e2")], 16]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("<="), sym("q"), 1],
                            [
                                sym("set!"),
                                sym("jf"),
                                [sym("or"), sym("jf"), [sym("select"), [sym("!="), sym("even"), 0], 3072, 5120]]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("q"), 63],
                                [
                                    sym("if"),
                                    [sym("=="), [sym("and"), sym("mv"), [sym("-"), [sym("shl"), 1, sym("q")], 1]], 0],
                                    [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 1024]]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let-mv"),
                    [[sym("elo"), sym("i64")], [sym("ehi"), sym("i64")]],
                    [sym("call"), "rt_ryu_ent_mv", sym("ix"), [sym("select"), [sym(">="), sym("e2"), 0], 1, 0]],
                    [
                        sym("let*"),
                        [
                            [sym("jj"), sym("i64"), [sym("and"), sym("jf"), 63]],
                            [sym("sh"), sym("i64"), [sym("-"), 64, sym("jj")]],
                            [sym("rl"), sym("i64"), [sym("*"), sym("mv"), sym("ehi")]],
                            [sym("rh"), sym("i64"), [sym("umulh"), sym("mv"), sym("ehi")]],
                            [sym("rm"), sym("i64"), [sym("+"), sym("rl"), [sym("umulh"), sym("mv"), sym("elo")]]],
                            [
                                sym("vr"),
                                sym("i64"),
                                [
                                    sym("or"),
                                    [sym("shr"), sym("rm"), sym("jj")],
                                    [
                                        sym("shl"),
                                        [sym("+"), sym("rh"), [sym("select"), [sym("u<"), sym("rm"), sym("rl")], 1, 0]],
                                        sym("sh")
                                    ]
                                ]
                            ],
                            [sym("mp"), sym("i64"), [sym("+"), sym("mv"), 2]],
                            [sym("pl"), sym("i64"), [sym("*"), sym("mp"), sym("ehi")]],
                            [sym("ph"), sym("i64"), [sym("umulh"), sym("mp"), sym("ehi")]],
                            [sym("pm"), sym("i64"), [sym("+"), sym("pl"), [sym("umulh"), sym("mp"), sym("elo")]]],
                            [
                                sym("vp"),
                                sym("i64"),
                                [
                                    sym("-"),
                                    [
                                        sym("or"),
                                        [sym("shr"), sym("pm"), sym("jj")],
                                        [
                                            sym("shl"),
                                            [sym("+"), sym("ph"), [sym("select"), [sym("u<"), sym("pm"), sym("pl")], 1, 0]],
                                            sym("sh")
                                        ]
                                    ],
                                    [sym("and"), [sym("shr"), sym("jf"), 12], 1]
                                ]
                            ],
                            [
                                sym("mn"),
                                sym("i64"),
                                [sym("-"), sym("mv"), [sym("+"), 1, [sym("and"), [sym("shr"), sym("jf"), 13], 1]]]
                            ],
                            [sym("nl"), sym("i64"), [sym("*"), sym("mn"), sym("ehi")]],
                            [sym("nh"), sym("i64"), [sym("umulh"), sym("mn"), sym("ehi")]],
                            [sym("nm"), sym("i64"), [sym("+"), sym("nl"), [sym("umulh"), sym("mn"), sym("elo")]]]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1n_ryu_shorten",
                            sym("vr"),
                            sym("vp"),
                            [
                                sym("or"),
                                [sym("shr"), sym("nm"), sym("jj")],
                                [
                                    sym("shl"),
                                    [sym("+"), sym("nh"), [sym("select"), [sym("u<"), sym("nm"), sym("nl")], 1, 0]],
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

# Frameless zero-divq Ryu digit emitters (vr < 10^8 positional + scientific) as one static quoted bundle (>= 128 cells).
# Buffer contract: callers supply at least 7 bytes before `buf` and 28 bytes from `buf` onward (callers give 32) and vr < 10^17.
def xa_air_rt_w1n_ryu_emit_fast_routines():
    return [
        [
            sym("routine"),
            "rt_ryu_emit_digits",
            [
                [sym("vr"), sym("i64")],
                [sym("e10_tot"), sym("i64")],
                [sym("sign"), sym("i64")],
                [sym("buf"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>="), sym("vr"), 100000000],
                [sym("tailcall"), "rt_w1n_ryu_emit_long", sym("vr"), sym("e10_tot"), sym("sign"), sym("buf")]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("olen"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("u<"), sym("vr"), 10000],
                            [
                                sym("if"),
                                [sym("u<"), sym("vr"), 100],
                                [sym("select"), [sym("u<"), sym("vr"), 10], 1, 2],
                                [sym("select"), [sym("u<"), sym("vr"), 1000], 3, 4]
                            ],
                            [
                                sym("if"),
                                [sym("u<"), sym("vr"), 1000000],
                                [sym("select"), [sym("u<"), sym("vr"), 100000], 5, 6],
                                [sym("select"), [sym("u<"), sym("vr"), 10000000], 7, 8]
                            ]
                        ]
                    ],
                    [sym("exp"), sym("i64"), [sym("-"), [sym("+"), sym("e10_tot"), sym("olen")], 1]]
                ],
                [
                    sym("if"),
                    [sym("u>="), [sym("+"), sym("exp"), 4], 19],
                    [
                        sym("tailcall"),
                        "rt_w1n_ryu_emit_sci",
                        sym("vr"),
                        sym("olen"),
                        sym("exp"),
                        sym("sign"),
                        sym("buf")
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("ptr"), [sym("ptr+"), sym("buf"), sym("sign")]],
                        [sym("sw_h"), sym("i64"), [sym("shr"), [sym("*"), sym("vr"), 109951163], 40]],
                        [
                            sym("sw_v"),
                            sym("i64"),
                            [sym("or"), sym("sw_h"), [sym("shl"), [sym("-"), sym("vr"), [sym("*"), sym("sw_h"), 10000]], 32]]
                        ],
                        [
                            sym("sw_t"),
                            sym("i64"),
                            [sym("and"), [sym("shr"), [sym("*"), sym("sw_v"), 10486], 20], 545460846719]
                        ],
                        [
                            sym("sw_w"),
                            sym("i64"),
                            [sym("+"), [sym("shl"), sym("sw_v"), 16], [sym("*"), sym("sw_t"), -6553599]]
                        ],
                        [
                            sym("sw_d"),
                            sym("i64"),
                            [sym("and"), [sym("shr"), [sym("*"), sym("sw_w"), 103], 10], 4222189076152335]
                        ],
                        [
                            sym("sw_o"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("+"), [sym("shl"), sym("sw_w"), 8], [sym("*"), sym("sw_d"), -2559]],
                                3472328296227680304
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u<"), sym("exp"), 15],
                        [
                            sym("let"),
                            [[sym("int_d"), sym("i64"), [sym("+"), sym("exp"), 1]]],
                            [
                                sym("if"),
                                [sym("u<="), sym("olen"), sym("int_d")],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("p"), [sym("-"), sym("olen"), 8], sym("sw_o")],
                                    [sym("store"), sym("i64"), sym("p"), sym("olen"), 3472328296227680304],
                                    [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("olen"), 8], 3472328296227680304],
                                    [sym("store"), sym("i16"), sym("p"), sym("int_d"), [sym("trunc"), sym("i16"), 12334]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("sign"), 0],
                                        [sym("store"), sym("i8"), sym("buf"), 0, [sym("trunc"), sym("i8"), 45]]
                                    ],
                                    [sym("ret"), [sym("+"), [sym("+"), sym("sign"), sym("int_d")], 2]]
                                ],
                                [
                                    sym("let"),
                                    [[sym("d0"), sym("i64"), [sym("shr"), sym("sw_o"), [sym("shl"), [sym("-"), 8, sym("olen")], 3]]]],
                                    [sym("store"), sym("i64"), sym("p"), 0, sym("d0")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("p"),
                                        [sym("+"), sym("int_d"), 1],
                                        [sym("shr"), sym("d0"), [sym("shl"), sym("int_d"), 3]]
                                    ],
                                    [sym("store"), sym("i8"), sym("p"), sym("int_d"), [sym("trunc"), sym("i8"), 46]],
                                    [
                                        sym("if"),
                                        [sym("!="), sym("sign"), 0],
                                        [sym("store"), sym("i8"), sym("buf"), 0, [sym("trunc"), sym("i8"), 45]]
                                    ],
                                    [sym("ret"), [sym("+"), [sym("+"), sym("sign"), sym("olen")], 1]]
                                ]
                            ]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("p"), 0, 3472328296227680304],
                            [
                                sym("store"),
                                sym("i64"),
                                sym("p"),
                                [sym("-"), [sym("-"), [sym("+"), sym("olen"), 1], sym("exp")], 8],
                                sym("sw_o")
                            ],
                            [sym("store"), sym("i16"), sym("p"), 0, [sym("trunc"), sym("i16"), 11824]],
                            [
                                sym("if"),
                                [sym("!="), sym("sign"), 0],
                                [sym("store"), sym("i8"), sym("buf"), 0, [sym("trunc"), sym("i8"), 45]]
                            ],
                            [sym("ret"), [sym("-"), [sym("+"), [sym("+"), sym("sign"), sym("olen")], 1], sym("exp")]]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_ryu_emit_sci",
            [
                [sym("vr"), sym("i64")],
                [sym("olen"), sym("i64")],
                [sym("exp"), sym("i64")],
                [sym("sign"), sym("i64")],
                [sym("buf"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("ptr+"), sym("buf"), sym("sign")]],
                    [sym("kk"), sym("i64"), [sym("select"), [sym("=="), sym("olen"), 1], 2, sym("olen")]],
                    [
                        sym("xx"),
                        sym("i64"),
                        [sym("select"), [sym("=="), sym("olen"), 1], [sym("*"), sym("vr"), 10], sym("vr")]
                    ],
                    [
                        sym("aexp"),
                        sym("i64"),
                        [sym("select"), [sym("<"), sym("exp"), 0], [sym("-"), 0, sym("exp")], sym("exp")]
                    ],
                    [
                        sym("ew"),
                        sym("i64"),
                        [sym("or"), 101, [sym("shl"), [sym("select"), [sym("<"), sym("exp"), 0], 45, 43], 8]]
                    ],
                    [sym("el"), sym("i64"), 3]
                ],
                [
                    sym("if"),
                    [sym("u<"), sym("aexp"), 10],
                    [sym("set!"), sym("ew"), [sym("or"), sym("ew"), [sym("shl"), [sym("+"), sym("aexp"), 48], 16]]],
                    [
                        sym("if"),
                        [sym("u<"), sym("aexp"), 100],
                        [
                            sym("let"),
                            [[True, sym("i64"), [sym("shr"), [sym("*"), sym("aexp"), 103], 10]]],
                            [
                                sym("set!"),
                                sym("ew"),
                                [
                                    sym("or"),
                                    sym("ew"),
                                    [
                                        sym("or"),
                                        [sym("shl"), [sym("+"), True, 48], 16],
                                        [sym("shl"), [sym("+"), [sym("-"), sym("aexp"), [sym("*"), True, 10]], 48], 24]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("el"), 4]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("h"), sym("i64"), [sym("shr"), [sym("*"), sym("aexp"), 5243], 19]],
                                [sym("r"), sym("i64"), [sym("-"), sym("aexp"), [sym("*"), sym("h"), 100]]],
                                [True, sym("i64"), [sym("shr"), [sym("*"), sym("r"), 103], 10]]
                            ],
                            [
                                sym("set!"),
                                sym("ew"),
                                [
                                    sym("or"),
                                    sym("ew"),
                                    [
                                        sym("or"),
                                        [sym("shl"), [sym("+"), sym("h"), 48], 16],
                                        [
                                            sym("or"),
                                            [sym("shl"), [sym("+"), True, 48], 24],
                                            [sym("shl"), [sym("+"), [sym("-"), sym("r"), [sym("*"), True, 10]], 48], 32]
                                        ]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("el"), 5]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("rx"), sym("i64"), sym("xx")],
                        [sym("rk"), sym("i64"), sym("kk")],
                        [sym("re"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), sym("kk"), 1]]]
                    ],
                    [
                        sym("while"),
                        [sym(">"), sym("rk"), 0],
                        [
                            sym("let*"),
                            [
                                [sym("q"), sym("i64"), [sym("shr"), [sym("umulh"), sym("rx"), -6067343680855748867], 26]],
                                [sym("rr"), sym("i64"), [sym("-"), sym("rx"), [sym("*"), sym("q"), 100000000]]],
                                [sym("sw_h"), sym("i64"), [sym("shr"), [sym("*"), sym("rr"), 109951163], 40]],
                                [
                                    sym("sw_v"),
                                    sym("i64"),
                                    [sym("or"), sym("sw_h"), [sym("shl"), [sym("-"), sym("rr"), [sym("*"), sym("sw_h"), 10000]], 32]]
                                ],
                                [
                                    sym("sw_t"),
                                    sym("i64"),
                                    [sym("and"), [sym("shr"), [sym("*"), sym("sw_v"), 10486], 20], 545460846719]
                                ],
                                [
                                    sym("sw_w"),
                                    sym("i64"),
                                    [sym("+"), [sym("shl"), sym("sw_v"), 16], [sym("*"), sym("sw_t"), -6553599]]
                                ],
                                [
                                    sym("sw_d"),
                                    sym("i64"),
                                    [sym("and"), [sym("shr"), [sym("*"), sym("sw_w"), 103], 10], 4222189076152335]
                                ],
                                [
                                    sym("dw"),
                                    sym("i64"),
                                    [
                                        sym("+"),
                                        [sym("+"), [sym("shl"), sym("sw_w"), 8], [sym("*"), sym("sw_d"), -2559]],
                                        3472328296227680304
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i64"), sym("re"), -8, sym("dw")],
                            [sym("set!"), sym("rx"), sym("q")],
                            [sym("set!"), sym("re"), [sym("ptr+"), sym("re"), -8]],
                            [sym("set!"), sym("rk"), [sym("-"), sym("rk"), 8]]
                        ]
                    ]
                ],
                [
                    sym("store"),
                    sym("i16"),
                    sym("p"),
                    0,
                    [
                        sym("trunc"),
                        sym("i16"),
                        [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1]], 11776]
                    ]
                ],
                [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("kk"), 1], sym("ew")],
                [
                    sym("if"),
                    [sym("!="), sym("sign"), 0],
                    [sym("store"), sym("i8"), sym("buf"), 0, [sym("trunc"), sym("i8"), 45]]
                ],
                [sym("ret"), [sym("+"), [sym("+"), [sym("+"), sym("sign"), sym("kk")], 1], sym("el")]]
            ]
        ]
    ]

# Loop-free, zero-divq, zero-readback positional Ryu formatters for 9..16 digit (rt_w1n_ryu_emit_long) and 17-digit
# (rt_w1n_ryu_emit_d17) values as one static quoted bundle (>= 128 cells, eliminating store-to-load forwarding stalls).
def xa_air_rt_w1n_ryu_emit_long_routines():
    return [
        [
            sym("routine"),
            "rt_w1n_ryu_emit_long",
            [
                [sym("vr"), sym("i64")],
                [sym("e10_tot"), sym("i64")],
                [sym("sign"), sym("i64")],
                [sym("buf"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("hi"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), -6067343680855748867], 26]],
                    [sym("lo"), sym("i64"), [sym("-"), sym("vr"), [sym("*"), sym("hi"), 100000000]]]
                ],
                [
                    sym("if"),
                    [sym("u>="), sym("hi"), 100000000],
                    [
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
                [
                    sym("let*"),
                    [
                        [
                            sym("hi_len"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("u<"), sym("hi"), 10000],
                                [
                                    sym("if"),
                                    [sym("u<"), sym("hi"), 100],
                                    [sym("select"), [sym("u<"), sym("hi"), 10], 1, 2],
                                    [sym("select"), [sym("u<"), sym("hi"), 1000], 3, 4]
                                ],
                                [
                                    sym("if"),
                                    [sym("u<"), sym("hi"), 1000000],
                                    [sym("select"), [sym("u<"), sym("hi"), 100000], 5, 6],
                                    [sym("select"), [sym("u<"), sym("hi"), 10000000], 7, 8]
                                ]
                            ]
                        ],
                        [sym("olen"), sym("i64"), [sym("+"), sym("hi_len"), 8]],
                        [sym("exp"), sym("i64"), [sym("-"), [sym("+"), sym("e10_tot"), sym("olen")], 1]]
                    ],
                    [
                        sym("if"),
                        [sym("u>="), [sym("+"), sym("exp"), 4], 19],
                        [
                            sym("tailcall"),
                            "rt_w1n_ryu_emit_sci",
                            sym("vr"),
                            sym("olen"),
                            sym("exp"),
                            sym("sign"),
                            sym("buf")
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("p"), sym("ptr"), [sym("ptr+"), sym("buf"), sym("sign")]],
                            [sym("h1"), sym("i64"), [sym("shr"), [sym("*"), sym("hi"), 109951163], 40]],
                            [
                                sym("hv"),
                                sym("i64"),
                                [sym("or"), sym("h1"), [sym("shl"), [sym("-"), sym("hi"), [sym("*"), sym("h1"), 10000]], 32]]
                            ],
                            [sym("ht"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("hv"), 10486], 20], 545460846719]],
                            [sym("hw"), sym("i64"), [sym("+"), [sym("shl"), sym("hv"), 16], [sym("*"), sym("ht"), -6553599]]],
                            [
                                sym("hd"),
                                sym("i64"),
                                [sym("and"), [sym("shr"), [sym("*"), sym("hw"), 103], 10], 4222189076152335]
                            ],
                            [
                                sym("sw_hi"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("shl"), sym("hw"), 8], [sym("*"), sym("hd"), -2559]],
                                    3472328296227680304
                                ]
                            ],
                            [sym("d_hi"), sym("i64"), [sym("shr"), sym("sw_hi"), [sym("shl"), [sym("-"), 8, sym("hi_len")], 3]]],
                            [sym("l1"), sym("i64"), [sym("shr"), [sym("*"), sym("lo"), 109951163], 40]],
                            [
                                sym("lv"),
                                sym("i64"),
                                [sym("or"), sym("l1"), [sym("shl"), [sym("-"), sym("lo"), [sym("*"), sym("l1"), 10000]], 32]]
                            ],
                            [sym("lt"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("lv"), 10486], 20], 545460846719]],
                            [sym("lw"), sym("i64"), [sym("+"), [sym("shl"), sym("lv"), 16], [sym("*"), sym("lt"), -6553599]]],
                            [
                                sym("ld"),
                                sym("i64"),
                                [sym("and"), [sym("shr"), [sym("*"), sym("lw"), 103], 10], 4222189076152335]
                            ],
                            [
                                sym("sw_lo"),
                                sym("i64"),
                                [
                                    sym("+"),
                                    [sym("+"), [sym("shl"), sym("lw"), 8], [sym("*"), sym("ld"), -2559]],
                                    3472328296227680304
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("u<"), sym("exp"), 15],
                            [
                                sym("let"),
                                [[sym("int_d"), sym("i64"), [sym("+"), sym("exp"), 1]]],
                                [
                                    sym("if"),
                                    [sym("u<="), sym("olen"), sym("int_d")],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), sym("p"), 0, sym("d_hi")],
                                        [sym("store"), sym("i64"), sym("p"), sym("hi_len"), sym("sw_lo")],
                                        [sym("store"), sym("i64"), sym("p"), sym("olen"), 3472328296227680304],
                                        [sym("store"), sym("i16"), sym("p"), sym("int_d"), [sym("trunc"), sym("i16"), 12334]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("sign"), 0],
                                            [sym("store"), sym("i8"), sym("buf"), 0, [sym("trunc"), sym("i8"), 45]]
                                        ],
                                        [sym("ret"), [sym("+"), [sym("+"), sym("sign"), sym("int_d")], 2]]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("store"), sym("i64"), sym("p"), 0, sym("d_hi")],
                                        [
                                            sym("if"),
                                            [sym("u<="), sym("int_d"), sym("hi_len")],
                                            [
                                                sym("progn"),
                                                [
                                                    sym("if"),
                                                    [sym("u<"), sym("int_d"), sym("hi_len")],
                                                    [
                                                        sym("store"),
                                                        sym("i64"),
                                                        sym("p"),
                                                        [sym("+"), sym("int_d"), 1],
                                                        [sym("shr"), sym("d_hi"), [sym("shl"), sym("int_d"), 3]]
                                                    ]
                                                ],
                                                [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("hi_len"), 1], sym("sw_lo")]
                                            ],
                                            [
                                                sym("progn"),
                                                [sym("store"), sym("i64"), sym("p"), sym("hi_len"), sym("sw_lo")],
                                                [
                                                    sym("store"),
                                                    sym("i64"),
                                                    sym("p"),
                                                    [sym("+"), sym("int_d"), 1],
                                                    [sym("shr"), sym("sw_lo"), [sym("shl"), [sym("-"), sym("int_d"), sym("hi_len")], 3]]
                                                ]
                                            ]
                                        ],
                                        [sym("store"), sym("i8"), sym("p"), sym("int_d"), [sym("trunc"), sym("i8"), 46]],
                                        [
                                            sym("if"),
                                            [sym("!="), sym("sign"), 0],
                                            [sym("store"), sym("i8"), sym("buf"), 0, [sym("trunc"), sym("i8"), 45]]
                                        ],
                                        [sym("ret"), [sym("+"), [sym("+"), sym("sign"), sym("olen")], 1]]
                                    ]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("store"), sym("i64"), sym("p"), 0, 3472328296227680304],
                                [sym("store"), sym("i64"), sym("p"), [sym("-"), 1, sym("exp")], sym("d_hi")],
                                [
                                    sym("store"),
                                    sym("i64"),
                                    sym("p"),
                                    [sym("+"), [sym("-"), 1, sym("exp")], sym("hi_len")],
                                    sym("sw_lo")
                                ],
                                [sym("store"), sym("i16"), sym("p"), 0, [sym("trunc"), sym("i16"), 11824]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("sign"), 0],
                                    [sym("store"), sym("i8"), sym("buf"), 0, [sym("trunc"), sym("i8"), 45]]
                                ],
                                [sym("ret"), [sym("-"), [sym("+"), [sym("+"), sym("sign"), sym("olen")], 1], sym("exp")]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_ryu_emit_d17",
            [
                [sym("vr"), sym("i64")],
                [sym("q1"), sym("i64")],
                [sym("r0"), sym("i64")],
                [sym("e10_tot"), sym("i64")],
                [sym("sign"), sym("i64")],
                [sym("buf"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("exp"), sym("i64"), [sym("+"), sym("e10_tot"), 16]]],
                [
                    sym("if"),
                    [sym("u>="), [sym("+"), sym("exp"), 4], 19],
                    [sym("tailcall"), "rt_w1n_ryu_emit_sci", sym("vr"), 17, sym("exp"), sym("sign"), sym("buf")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("ptr"), [sym("ptr+"), sym("buf"), sym("sign")]],
                        [sym("d0"), sym("i64"), [sym("shr"), [sym("umulh"), sym("q1"), -6067343680855748867], 26]],
                        [sym("r1"), sym("i64"), [sym("-"), sym("q1"), [sym("*"), sym("d0"), 100000000]]],
                        [sym("m1"), sym("i64"), [sym("shr"), [sym("*"), sym("r1"), 109951163], 40]],
                        [
                            sym("mv"),
                            sym("i64"),
                            [sym("or"), sym("m1"), [sym("shl"), [sym("-"), sym("r1"), [sym("*"), sym("m1"), 10000]], 32]]
                        ],
                        [sym("mt"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("mv"), 10486], 20], 545460846719]],
                        [sym("mw"), sym("i64"), [sym("+"), [sym("shl"), sym("mv"), 16], [sym("*"), sym("mt"), -6553599]]],
                        [
                            sym("md"),
                            sym("i64"),
                            [sym("and"), [sym("shr"), [sym("*"), sym("mw"), 103], 10], 4222189076152335]
                        ],
                        [
                            sym("sw_mid"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("+"), [sym("shl"), sym("mw"), 8], [sym("*"), sym("md"), -2559]],
                                3472328296227680304
                            ]
                        ],
                        [sym("l1"), sym("i64"), [sym("shr"), [sym("*"), sym("r0"), 109951163], 40]],
                        [
                            sym("lv"),
                            sym("i64"),
                            [sym("or"), sym("l1"), [sym("shl"), [sym("-"), sym("r0"), [sym("*"), sym("l1"), 10000]], 32]]
                        ],
                        [sym("lt"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("lv"), 10486], 20], 545460846719]],
                        [sym("lw"), sym("i64"), [sym("+"), [sym("shl"), sym("lv"), 16], [sym("*"), sym("lt"), -6553599]]],
                        [
                            sym("ld"),
                            sym("i64"),
                            [sym("and"), [sym("shr"), [sym("*"), sym("lw"), 103], 10], 4222189076152335]
                        ],
                        [
                            sym("sw_lo"),
                            sym("i64"),
                            [
                                sym("+"),
                                [sym("+"), [sym("shl"), sym("lw"), 8], [sym("*"), sym("ld"), -2559]],
                                3472328296227680304
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u<"), sym("exp"), 15],
                        [
                            sym("let"),
                            [[sym("int_d"), sym("i64"), [sym("+"), sym("exp"), 1]]],
                            [sym("store"), sym("i8"), sym("p"), 0, [sym("trunc"), sym("i8"), [sym("+"), sym("d0"), 48]]],
                            [sym("store"), sym("i64"), sym("p"), 1, sym("sw_mid")],
                            [
                                sym("if"),
                                [sym("u<="), sym("int_d"), 9],
                                [
                                    sym("let"),
                                    [[sym("mid_k"), sym("i64"), [sym("-"), sym("int_d"), 1]]],
                                    [
                                        sym("if"),
                                        [sym("u<"), sym("mid_k"), 8],
                                        [
                                            sym("store"),
                                            sym("i64"),
                                            sym("p"),
                                            [sym("+"), sym("int_d"), 1],
                                            [sym("shr"), sym("sw_mid"), [sym("shl"), sym("mid_k"), 3]]
                                        ]
                                    ],
                                    [sym("store"), sym("i64"), sym("p"), 10, sym("sw_lo")]
                                ],
                                [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), sym("p"), 9, sym("sw_lo")],
                                    [
                                        sym("store"),
                                        sym("i64"),
                                        sym("p"),
                                        [sym("+"), sym("int_d"), 1],
                                        [sym("shr"), sym("sw_lo"), [sym("shl"), [sym("-"), sym("int_d"), 9], 3]]
                                    ]
                                ]
                            ],
                            [sym("store"), sym("i8"), sym("p"), sym("int_d"), [sym("trunc"), sym("i8"), 46]],
                            [
                                sym("if"),
                                [sym("!="), sym("sign"), 0],
                                [sym("store"), sym("i8"), sym("buf"), 0, [sym("trunc"), sym("i8"), 45]]
                            ],
                            [sym("ret"), [sym("+"), sym("sign"), 18]]
                        ],
                        [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("p"), 0, 3472328296227680304],
                            [
                                sym("store"),
                                sym("i8"),
                                sym("p"),
                                [sym("-"), 1, sym("exp")],
                                [sym("trunc"), sym("i8"), [sym("+"), sym("d0"), 48]]
                            ],
                            [sym("store"), sym("i64"), sym("p"), [sym("-"), 2, sym("exp")], sym("sw_mid")],
                            [sym("store"), sym("i64"), sym("p"), [sym("-"), 10, sym("exp")], sym("sw_lo")],
                            [sym("store"), sym("i16"), sym("p"), 0, [sym("trunc"), sym("i16"), 11824]],
                            [
                                sym("if"),
                                [sym("!="), sym("sign"), 0],
                                [sym("store"), sym("i8"), sym("buf"), 0, [sym("trunc"), sym("i8"), 45]]
                            ],
                            [sym("ret"), [sym("-"), [sym("+"), sym("sign"), 18], sym("exp")]]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Emit one binary f64 operation. The common fixnum/boxed-f64 pair needs no calls
# to the coercer; cold cases still perform the original left-to-right coercions.
def xa_air_rt_w1n_f64_binop(name, slow_name, op, pred):
    apply_op = (
        [sym("ret"), [sym("if"), [op, sym("fa"), sym("fb")], [sym("true")], [None]]]
        if al_truthy(pred)
        else [sym("tailcall"), "rt_f64_box", [op, sym("fa"), sym("fb")]]
    )
    return [
        [
            sym("routine"),
            name,
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
                ],
                [
                    sym("let"),
                    [[sym("fa"), sym("f64"), [sym("f"), 0.0]], [sym("fb"), sym("f64"), [sym("f"), 0.0]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("wa"), 7], 0],
                        [sym("set!"), sym("fa"), [sym("i64->f64"), [sym("sar"), sym("wa"), 3]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("and"), sym("wa"), 7], 5],
                                [
                                    sym("=="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5]], 0], 248],
                                    216
                                ]
                            ],
                            [sym("set!"), sym("fa"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5]], 8]],
                            [sym("tailcall"), slow_name, sym("a"), sym("b")]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("wb"), 7], 0],
                        [sym("set!"), sym("fb"), [sym("i64->f64"), [sym("sar"), sym("wb"), 3]]],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("=="), [sym("and"), sym("wb"), 7], 5],
                                [
                                    sym("=="),
                                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]], 0], 248],
                                    216
                                ]
                            ],
                            [sym("set!"), sym("fb"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]], 8]],
                            [sym("tailcall"), slow_name, sym("a"), sym("b")]
                        ]
                    ],
                    apply_op
                ]
            ]
        ],
        [
            sym("routine"),
            slow_name,
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("fa"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("a")]],
                    [sym("fb"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("b")]]
                ],
                apply_op
            ]
        ]
    ]

# Keep the arithmetic and ordered predicates on the same dispatch path.
def xa_air_rt_w1n_f64_binops():
    return append(
        xa_air_rt_w1n_f64_binop("rt_b_f64_add", "rt_w1n_f64_add_slow", sym("fadd"), None),
        append(
            xa_air_rt_w1n_f64_binop("rt_b_f64_sub", "rt_w1n_f64_sub_slow", sym("fsub"), None),
            append(
                xa_air_rt_w1n_f64_binop("rt_b_f64_mul", "rt_w1n_f64_mul_slow", sym("fmul"), None),
                append(
                    xa_air_rt_w1n_f64_binop("rt_b_f64_div", "rt_w1n_f64_div_slow", sym("fdiv"), None),
                    append(
                        xa_air_rt_w1n_f64_binop("rt_b_f64_lt", "rt_w1n_f64_lt_slow", sym("f<"), True),
                        append(
                            xa_air_rt_w1n_f64_binop("rt_b_f64_gt", "rt_w1n_f64_gt_slow", sym("f>"), True),
                            xa_air_rt_w1n_f64_binop("rt_b_f64_eq", "rt_w1n_f64_eq_slow", sym("f=="), True)
                        )
                    )
                )
            )
        )
    )

# Alien-S statement writing the 8 decimal digits of r (< 10^8) directly to `dst` in one 8-byte SWAR8 store
# (zero table loads, zero 16-bit load-masking, zero umulh, zero spills).
def xa_air_rt_w1n_store_d8_stmt(r, tbl_i, dst, off):
    return [
        sym("let*"),
        xa_air_rt_w1n_swar8_binds(r, sym("d8_w")),
        [sym("store"), sym("i64"), dst, off, sym("d8_w")]
    ]

# Alien-S statement writing the 1..4 decimal digits of x (1 <= x < 10000) directly to `dst` via i8/i16 table stores.
def xa_air_rt_w1n_store_d4_stmt(x, tbl_i, dst):
    return [
        sym("if"),
        [sym("u<"), x, 100],
        [
            sym("if"),
            [sym("u<"), x, 10],
            [sym("store"), sym("i8"), dst, 0, [sym("trunc"), sym("i8"), [sym("+"), x, 48]]],
            [
                sym("store"),
                sym("i16"),
                dst,
                0,
                [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), tbl_i, [sym("shl"), x, 1]]], 0]
            ]
        ],
        [
            sym("let*"),
            [
                [sym("d4_h"), sym("i64"), [sym("shr"), [sym("*"), x, 5243], 19]],
                [sym("d4_l"), sym("i64"), [sym("-"), x, [sym("*"), sym("d4_h"), 100]]]
            ],
            [
                sym("if"),
                [sym("u<"), sym("d4_h"), 10],
                [
                    sym("progn"),
                    [sym("store"), sym("i8"), dst, 0, [sym("trunc"), sym("i8"), [sym("+"), sym("d4_h"), 48]]],
                    [
                        sym("store"),
                        sym("i16"),
                        dst,
                        1,
                        [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), tbl_i, [sym("shl"), sym("d4_l"), 1]]], 0]
                    ]
                ],
                [
                    sym("progn"),
                    [
                        sym("store"),
                        sym("i16"),
                        dst,
                        0,
                        [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), tbl_i, [sym("shl"), sym("d4_h"), 1]]], 0]
                    ],
                    [
                        sym("store"),
                        sym("i16"),
                        dst,
                        2,
                        [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), tbl_i, [sym("shl"), sym("d4_l"), 1]]], 0]
                    ]
                ]
            ]
        ]
    ]

# Frameless 5..8 digit integer formatter (positive and negative) straight into the nursery: uses the two-digit lookup
# table for 5..6 digits (u < 1,000,000, guaranteed slen <= 7) and branchless SWAR8 for 7..8 digits (static quoted >= 128 cells).
def xa_air_rt_w1n_fmt_u64_d8_routine():
    return [
        sym("routine"),
        "rt_w1n_fmt_u64_d8",
        [[sym("u"), sym("i64")], [sym("neg"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("if"),
            [sym("u<"), sym("u"), 1000000],
            [
                sym("let*"),
                [
                    [sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14]],
                    [sym("q"), sym("i64"), [sym("shr"), [sym("*"), sym("u"), 109951163], 40]],
                    [sym("r"), sym("i64"), [sym("-"), sym("u"), [sym("*"), sym("q"), 10000]]],
                    [sym("rhi"), sym("i64"), [sym("shr"), [sym("*"), sym("r"), 5243], 19]],
                    [sym("rlo"), sym("i64"), [sym("-"), sym("r"), [sym("*"), sym("rhi"), 100]]],
                    [
                        sym("lo4"),
                        sym("i64"),
                        [
                            sym("or"),
                            [
                                sym("zext"),
                                sym("i64"),
                                [
                                    sym("load"),
                                    sym("i16"),
                                    [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("rhi"), 1]]],
                                    0
                                ]
                            ],
                            [
                                sym("shl"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i16"),
                                        [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("rlo"), 1]]],
                                        0
                                    ]
                                ],
                                16
                            ]
                        ]
                    ],
                    [sym("out_d"), sym("i64"), 0],
                    [sym("slen"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("u<"), sym("q"), 10],
                    [
                        sym("progn"),
                        [sym("set!"), sym("out_d"), [sym("or"), [sym("+"), sym("q"), 48], [sym("shl"), sym("lo4"), 8]]],
                        [sym("set!"), sym("slen"), 5]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("set!"),
                            sym("out_d"),
                            [
                                sym("or"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("q"), 1]]], 0]
                                ],
                                [sym("shl"), sym("lo4"), 16]
                            ]
                        ],
                        [sym("set!"), sym("slen"), 6]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("neg"), 0],
                    [
                        sym("progn"),
                        [sym("set!"), sym("out_d"), [sym("or"), [sym("shl"), sym("out_d"), 8], 45]],
                        [sym("set!"), sym("slen"), [sym("+"), sym("slen"), 1]]
                    ]
                ],
                [
                    sym("let*"),
                    [[sym("hp"), sym("i64"), [sym("hp-get")]], [sym("end"), sym("i64"), [sym("+"), sym("hp"), 24]]],
                    [
                        sym("if"),
                        [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                        [sym("tailcall"), "rt_w1n_fmt_short_slow", sym("out_d"), sym("slen")]
                    ],
                    [sym("hp-set"), sym("end")],
                    [
                        sym("let"),
                        [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]]],
                        [sym("store"), sym("i64"), sym("p"), 0, 6160],
                        [sym("store"), sym("i64"), sym("p"), 8, sym("slen")],
                        [sym("store"), sym("i64"), sym("p"), 16, sym("out_d")],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2]]]
                    ]
                ]
            ],
            [
                sym("let*"),
                [
                    [sym("sw_h"), sym("i64"), [sym("shr"), [sym("*"), sym("u"), 109951163], 40]],
                    [
                        sym("sw_v"),
                        sym("i64"),
                        [sym("or"), sym("sw_h"), [sym("shl"), [sym("-"), sym("u"), [sym("*"), sym("sw_h"), 10000]], 32]]
                    ],
                    [
                        sym("sw_t"),
                        sym("i64"),
                        [sym("and"), [sym("shr"), [sym("*"), sym("sw_v"), 10486], 20], 545460846719]
                    ],
                    [
                        sym("sw_w"),
                        sym("i64"),
                        [sym("+"), [sym("shl"), sym("sw_v"), 16], [sym("*"), sym("sw_t"), -6553599]]
                    ],
                    [
                        sym("sw_d"),
                        sym("i64"),
                        [sym("and"), [sym("shr"), [sym("*"), sym("sw_w"), 103], 10], 4222189076152335]
                    ],
                    [
                        sym("sw_o"),
                        sym("i64"),
                        [
                            sym("+"),
                            [sym("+"), [sym("shl"), sym("sw_w"), 8], [sym("*"), sym("sw_d"), -2559]],
                            3472328296227680304
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("u<"), sym("u"), 10000000],
                    [
                        sym("let"),
                        [
                            [sym("digits"), sym("i64"), [sym("shr"), sym("sw_o"), 8]],
                            [sym("hp"), sym("i64"), [sym("hp-get")]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("neg"), 0],
                            [
                                sym("let"),
                                [[sym("end"), sym("i64"), [sym("+"), sym("hp"), 24]]],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                                    [sym("tailcall"), "rt_w1n_fmt_short_slow", sym("digits"), 7]
                                ],
                                [sym("hp-set"), sym("end")],
                                [
                                    sym("let"),
                                    [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]]],
                                    [sym("store"), sym("i64"), sym("p"), 0, 6160],
                                    [sym("store"), sym("i64"), sym("p"), 8, 7],
                                    [sym("store"), sym("i64"), sym("p"), 16, sym("digits")],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2]]]
                                ]
                            ],
                            [
                                sym("let"),
                                [
                                    [sym("out_d"), sym("i64"), [sym("or"), [sym("shl"), sym("digits"), 8], 45]],
                                    [sym("end"), sym("i64"), [sym("+"), sym("hp"), 32]]
                                ],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                                    [sym("tailcall"), "rt_w1n_fmt_short_slow", sym("out_d"), 8]
                                ],
                                [sym("hp-set"), sym("end")],
                                [
                                    sym("let"),
                                    [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]]],
                                    [sym("store"), sym("i64"), sym("p"), 0, 8208],
                                    [sym("store"), sym("i64"), sym("p"), 8, 8],
                                    [sym("store"), sym("i64"), sym("p"), 16, sym("out_d")],
                                    [sym("store"), sym("i64"), sym("p"), 24, 0],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let*"),
                        [[sym("hp"), sym("i64"), [sym("hp-get")]], [sym("end"), sym("i64"), [sym("+"), sym("hp"), 32]]],
                        [
                            sym("if"),
                            [sym("=="), sym("neg"), 0],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                                    [sym("tailcall"), "rt_w1n_fmt_short_slow", sym("sw_o"), 8]
                                ],
                                [sym("hp-set"), sym("end")],
                                [
                                    sym("let"),
                                    [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]]],
                                    [sym("store"), sym("i64"), sym("p"), 0, 8208],
                                    [sym("store"), sym("i64"), sym("p"), 8, 8],
                                    [sym("store"), sym("i64"), sym("p"), 16, sym("sw_o")],
                                    [sym("store"), sym("i64"), sym("p"), 24, 0],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2]]]
                                ]
                            ],
                            [
                                sym("progn"),
                                [
                                    sym("if"),
                                    [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                                    [sym("tailcall"), "rt_w1n_fmt_neg8_slow", sym("sw_o")]
                                ],
                                [sym("hp-set"), sym("end")],
                                [
                                    sym("let"),
                                    [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]]],
                                    [sym("store"), sym("i64"), sym("p"), 0, 8208],
                                    [sym("store"), sym("i64"), sym("p"), 8, 9],
                                    [sym("store"), sym("i64"), sym("p"), 24, 0],
                                    [sym("store"), sym("i8"), sym("p"), 16, [sym("trunc"), sym("i8"), 45]],
                                    [sym("store"), sym("i64"), sym("p"), 17, sym("sw_o")],
                                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2]]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Frameless 9..12 digit integer formatter (u in 10^8..10^12-1): tot_len is always 9..13 so totb is always 32 B
# (header 8208). Writes q1 (1..4 digits) and r0 (8 digits) directly into the nursery with zero frame and zero spills;
# values >= 10^12 tail-call rt_w1n_fmt_u64_d16 (13..16 digits) or rt_w1n_fmt_u64_d20 (17..20 digits).
def xa_air_rt_w1n_fmt_u64_long_routine():
    return [
        sym("routine"),
        "rt_w1n_fmt_u64_long",
        [[sym("u"), sym("i64")], [sym("neg"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("q1"), sym("i64"), [sym("shr"), [sym("umulh"), sym("u"), -6067343680855748867], 26]],
                [sym("r0"), sym("i64"), [sym("-"), sym("u"), [sym("*"), sym("q1"), 100000000]]]
            ],
            [
                sym("if"),
                [sym("u>="), sym("q1"), 10000],
                [
                    sym("if"),
                    [sym("u<"), sym("q1"), 100000000],
                    [sym("tailcall"), "rt_w1n_fmt_u64_d16", sym("q1"), sym("r0"), sym("neg")],
                    [sym("tailcall"), "rt_w1n_fmt_u64_d20", sym("q1"), sym("r0"), sym("neg")]
                ]
            ],
            [
                sym("let*"),
                [
                    [
                        sym("hi_len"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("u<"), sym("q1"), 100],
                            [sym("select"), [sym("u<"), sym("q1"), 10], 1, 2],
                            [sym("select"), [sym("u<"), sym("q1"), 1000], 3, 4]
                        ]
                    ],
                    [sym("tot_len"), sym("i64"), [sym("+"), [sym("+"), sym("hi_len"), 8], sym("neg")]],
                    [sym("hp"), sym("i64"), [sym("hp-get")]],
                    [sym("end"), sym("i64"), [sym("+"), sym("hp"), 32]]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                    [sym("tailcall"), "rt_w1n_fmt_d16_slow", sym("q1"), sym("r0"), sym("hi_len"), sym("neg")]
                ],
                [sym("hp-set"), sym("end")],
                [
                    sym("let*"),
                    [
                        [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]],
                        [sym("p0"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), 16, sym("neg")]]],
                        [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p0"), sym("hi_len")]],
                        [sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14]]
                    ],
                    [sym("store"), sym("i64"), sym("p"), 0, 8208],
                    [sym("store"), sym("i64"), sym("p"), 8, sym("tot_len")],
                    [sym("store"), sym("i64"), sym("p"), 24, 0],
                    [
                        sym("if"),
                        [sym("!="), sym("neg"), 0],
                        [sym("store"), sym("i8"), sym("p"), 16, [sym("trunc"), sym("i8"), 45]]
                    ],
                    xa_air_rt_w1n_store_d4_stmt(sym("q1"), sym("tbl_i"), sym("p0")),
                    xa_air_rt_w1n_store_d8_stmt(sym("r0"), sym("tbl_i"), sym("dst"), 0),
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2]]]
                ]
            ]
        ]
    ]

# Frameless 13..16 digit integer formatter (q1 in 10^4..10^8-1, r0 = u mod 10^8): splits q1 via 32-bit imul
# (109951163 >> 40) and writes qa (1..4 digits), qb (4 digits), and r0 (8 digits) straight into the nursery (0 spills).
def xa_air_rt_w1n_fmt_u64_d16_routine():
    return [
        sym("routine"),
        "rt_w1n_fmt_u64_d16",
        [[sym("q1"), sym("i64")], [sym("r0"), sym("i64")], [sym("neg"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("qa"), sym("i64"), [sym("shr"), [sym("*"), sym("q1"), 109951163], 40]],
                [sym("qb"), sym("i64"), [sym("-"), sym("q1"), [sym("*"), sym("qa"), 10000]]],
                [
                    sym("qal"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("u<"), sym("qa"), 100],
                        [sym("select"), [sym("u<"), sym("qa"), 10], 1, 2],
                        [sym("select"), [sym("u<"), sym("qa"), 1000], 3, 4]
                    ]
                ],
                [sym("tot_len"), sym("i64"), [sym("+"), [sym("+"), sym("qal"), 12], sym("neg")]],
                [sym("totb"), sym("i64"), [sym("select"), [sym("u<="), sym("tot_len"), 15], 32, 40]],
                [sym("hp"), sym("i64"), [sym("hp-get")]],
                [sym("end"), sym("i64"), [sym("+"), sym("hp"), sym("totb")]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                [
                    sym("tailcall"),
                    "rt_w1n_fmt_d16_slow",
                    sym("q1"),
                    sym("r0"),
                    [sym("+"), sym("qal"), 4],
                    sym("neg")
                ]
            ],
            [sym("hp-set"), sym("end")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]],
                    [sym("p0"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), 16, sym("neg")]]],
                    [sym("pb"), sym("ptr"), [sym("ptr+"), sym("p0"), sym("qal")]],
                    [sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14]]
                ],
                [sym("store"), sym("i64"), sym("p"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 16]],
                [sym("store"), sym("i64"), sym("p"), 8, sym("tot_len")],
                [sym("store"), sym("i64"), sym("p"), [sym("-"), sym("totb"), 8], 0],
                [
                    sym("if"),
                    [sym("!="), sym("neg"), 0],
                    [sym("store"), sym("i8"), sym("p"), 16, [sym("trunc"), sym("i8"), 45]]
                ],
                xa_air_rt_w1n_store_d4_stmt(sym("qa"), sym("tbl_i"), sym("p0")),
                [
                    sym("let*"),
                    [
                        [sym("qbh"), sym("i64"), [sym("shr"), [sym("*"), sym("qb"), 5243], 19]],
                        [sym("qbl"), sym("i64"), [sym("-"), sym("qb"), [sym("*"), sym("qbh"), 100]]]
                    ],
                    [
                        sym("store"),
                        sym("i16"),
                        sym("pb"),
                        0,
                        [
                            sym("load"),
                            sym("i16"),
                            [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("qbh"), 1]]],
                            0
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i16"),
                        sym("pb"),
                        2,
                        [
                            sym("load"),
                            sym("i16"),
                            [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("qbl"), 1]]],
                            0
                        ]
                    ]
                ],
                xa_air_rt_w1n_store_d8_stmt(sym("r0"), sym("tbl_i"), sym("pb"), 4),
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2]]]
            ]
        ]
    ]

# Frameless 17..20 digit integer formatter (q1 = u / 10^8 >= 10^8, r0 = u mod 10^8): computes tlen from q2 early,
# bumps 40-byte nursery string (header 10256), and writes top, r1, r0 directly via i8/i16 table copies (0 spills).
def xa_air_rt_w1n_fmt_u64_d20_routine():
    return [
        sym("routine"),
        "rt_w1n_fmt_u64_d20",
        [[sym("q1"), sym("i64")], [sym("r0"), sym("i64")], [sym("neg"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let*"),
            [
                [sym("q2"), sym("i64"), [sym("shr"), [sym("umulh"), sym("q1"), -6067343680855748867], 26]],
                [sym("r1"), sym("i64"), [sym("-"), sym("q1"), [sym("*"), sym("q2"), 100000000]]],
                [
                    sym("tlen"),
                    sym("i64"),
                    [
                        sym("if"),
                        [sym("u<"), sym("q2"), 100],
                        [sym("select"), [sym("u<"), sym("q2"), 10], 1, 2],
                        [sym("select"), [sym("u<"), sym("q2"), 1000], 3, 4]
                    ]
                ],
                [sym("tot_len"), sym("i64"), [sym("+"), [sym("+"), sym("tlen"), 16], sym("neg")]],
                [sym("hp"), sym("i64"), [sym("hp-get")]],
                [sym("end"), sym("i64"), [sym("+"), sym("hp"), 40]]
            ],
            [
                sym("if"),
                [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                [sym("tailcall"), "rt_w1n_fmt_d20_slow", sym("q2"), sym("r1"), sym("r0"), sym("tlen"), sym("neg")]
            ],
            [sym("hp-set"), sym("end")],
            [
                sym("let*"),
                [
                    [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]],
                    [sym("p0"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), 16, sym("neg")]]],
                    [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p0"), sym("tlen")]]
                ],
                [sym("store"), sym("i64"), sym("p"), 0, 10256],
                [sym("store"), sym("i64"), sym("p"), 8, sym("tot_len")],
                [sym("store"), sym("i64"), sym("p"), 32, 0],
                [
                    sym("if"),
                    [sym("!="), sym("neg"), 0],
                    [sym("store"), sym("i8"), sym("p"), 16, [sym("trunc"), sym("i8"), 45]]
                ],
                [
                    sym("let"),
                    [[sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14]]],
                    xa_air_rt_w1n_store_d4_stmt(sym("q2"), sym("tbl_i"), sym("p0")),
                    xa_air_rt_w1n_store_d8_stmt(sym("r1"), sym("tbl_i"), sym("dst"), 0),
                    xa_air_rt_w1n_store_d8_stmt(sym("r0"), sym("tbl_i"), sym("dst"), 8)
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2]]]
            ]
        ]
    ]

# Nursery-full fallback for 9..16 digit integers: allocates via rt_str_alloc then writes q1 and r0 via table copies.
def xa_air_rt_w1n_fmt_d16_slow_routine():
    return [
        sym("routine"),
        "rt_w1n_fmt_d16_slow",
        [
            [sym("q1"), sym("i64")],
            [sym("r0"), sym("i64")],
            [sym("hi_len"), sym("i64")],
            [sym("neg"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let*"),
            [
                [sym("tot_len"), sym("i64"), [sym("+"), [sym("+"), sym("hi_len"), 8], sym("neg")]],
                [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot_len")]],
                [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 2]]],
                [sym("p0"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), 16, sym("neg")]]],
                [sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14]]
            ],
            [
                sym("if"),
                [sym("!="), sym("neg"), 0],
                [sym("store"), sym("i8"), sym("p"), 16, [sym("trunc"), sym("i8"), 45]]
            ],
            [
                sym("if"),
                [sym("u<"), sym("q1"), 10000],
                xa_air_rt_w1n_store_d4_stmt(sym("q1"), sym("tbl_i"), sym("p0")),
                [
                    sym("let*"),
                    [
                        [sym("qa"), sym("i64"), [sym("shr"), [sym("*"), sym("q1"), 109951163], 40]],
                        [sym("qb"), sym("i64"), [sym("-"), sym("q1"), [sym("*"), sym("qa"), 10000]]],
                        [sym("qbh"), sym("i64"), [sym("shr"), [sym("*"), sym("qb"), 5243], 19]],
                        [sym("qbl"), sym("i64"), [sym("-"), sym("qb"), [sym("*"), sym("qbh"), 100]]],
                        [sym("pb"), sym("ptr"), [sym("ptr+"), sym("p0"), [sym("-"), sym("hi_len"), 4]]]
                    ],
                    xa_air_rt_w1n_store_d4_stmt(sym("qa"), sym("tbl_i"), sym("p0")),
                    [
                        sym("store"),
                        sym("i16"),
                        sym("pb"),
                        0,
                        [
                            sym("load"),
                            sym("i16"),
                            [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("qbh"), 1]]],
                            0
                        ]
                    ],
                    [
                        sym("store"),
                        sym("i16"),
                        sym("pb"),
                        2,
                        [
                            sym("load"),
                            sym("i16"),
                            [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("qbl"), 1]]],
                            0
                        ]
                    ]
                ]
            ],
            xa_air_rt_w1n_store_d8_stmt(sym("r0"), sym("tbl_i"), [sym("ptr+"), sym("p0"), sym("hi_len")], 0),
            [sym("ret"), sym("s")]
        ]
    ]

# Nursery-full fallback for 17..20 digit integers: allocates via rt_str_alloc then writes q2, r1, r0 via table copies.
def xa_air_rt_w1n_fmt_d20_slow_routine():
    return [
        sym("routine"),
        "rt_w1n_fmt_d20_slow",
        [
            [sym("q2"), sym("i64")],
            [sym("r1"), sym("i64")],
            [sym("r0"), sym("i64")],
            [sym("tlen"), sym("i64")],
            [sym("neg"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
            sym("let*"),
            [
                [sym("tot_len"), sym("i64"), [sym("+"), [sym("+"), sym("tlen"), 16], sym("neg")]],
                [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot_len")]],
                [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 2]]],
                [sym("p0"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), 16, sym("neg")]]],
                [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p0"), sym("tlen")]],
                [sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14]]
            ],
            [
                sym("if"),
                [sym("!="), sym("neg"), 0],
                [sym("store"), sym("i8"), sym("p"), 16, [sym("trunc"), sym("i8"), 45]]
            ],
            xa_air_rt_w1n_store_d4_stmt(sym("q2"), sym("tbl_i"), sym("p0")),
            xa_air_rt_w1n_store_d8_stmt(sym("r1"), sym("tbl_i"), sym("dst"), 0),
            xa_air_rt_w1n_store_d8_stmt(sym("r0"), sym("tbl_i"), sym("dst"), 8),
            [sym("ret"), sym("s")]
        ]
    ]

# Wave 1 numeric routines rt_f64_unbox through rt_f64_pow10 (part 1 of 10 of xa-air-rt-w1n-flt-routines).
# local
def xa_air_rt_w1n_flt_part_1():
    return [
        [
            sym("routine"),
            "rt_f64_unbox",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [sym("if"), [sym("=="), sym("tg"), 0], [sym("ret"), [sym("i64->f64"), [sym("sar"), sym("w"), 3]]]],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                            216
                        ],
                        [sym("ret"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]
                    ]
                ],
                [sym("tailcall"), "rt_w1n_f64_unbox_slow", sym("x")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_f64_unbox_slow",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 6],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [sym("bits->f64"), 0]]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), sym("w"), 6]],
                        [sym("sign"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                        [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]],
                        [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("obj"), 24]]]
                    ],
                    [
                        sym("while"),
                        [sym(">"), sym("nl"), 0],
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("nl"), 1], 4]]
                                ],
                                0
                            ],
                            [sym("break")],
                            [sym("set!"), sym("nl"), [sym("-"), sym("nl"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<="), sym("nl"), 0],
                        [
                            sym("let"),
                            [[sym("zbits"), sym("i64"), [sym("if"), [sym("<"), sym("sign"), 0], -9223372036854775808, 0]]],
                            [sym("ret"), [sym("bits->f64"), sym("zbits")]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("top_idx"), sym("i64"), [sym("-"), sym("nl"), 1]],
                            [
                                sym("l0"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), [sym("*"), sym("top_idx"), 4]]]
                            ],
                            [sym("hi64"), sym("i64"), [sym("shl"), sym("l0"), 32]],
                            [sym("lo32"), sym("i64"), 0],
                            [sym("sticky"), sym("i64"), 0]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("top_idx"), 1],
                            [
                                sym("set!"),
                                sym("hi64"),
                                [
                                    sym("or"),
                                    sym("hi64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("top_idx"), 1], 4]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym(">="), sym("top_idx"), 2],
                            [
                                sym("set!"),
                                sym("lo32"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("top_idx"), 2], 4]]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("si"), sym("i64"), [sym("-"), sym("top_idx"), 2]]],
                            [
                                sym("while"),
                                [sym(">"), sym("si"), 0],
                                [sym("set!"), sym("si"), [sym("-"), sym("si"), 1]],
                                [
                                    sym("set!"),
                                    sym("sticky"),
                                    [
                                        sym("or"),
                                        sym("sticky"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), [sym("*"), sym("si"), 4]]]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("lz"), sym("i64"), [sym("clz"), sym("hi64")]],
                                [
                                    sym("norm64"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym(">"), sym("lz"), 0],
                                        [
                                            sym("or"),
                                            [sym("shl"), sym("hi64"), sym("lz")],
                                            [sym("shr"), sym("lo32"), [sym("-"), 32, sym("lz")]]
                                        ],
                                        sym("hi64")
                                    ]
                                ],
                                [
                                    sym("rem_lo32"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym(">"), sym("lz"), 0],
                                        [sym("and"), [sym("shl"), sym("lo32"), sym("lz")], 4294967295],
                                        sym("lo32")
                                    ]
                                ],
                                [sym("exp"), sym("i64"), [sym("-"), [sym("+"), [sym("shl"), sym("top_idx"), 5], 31], sym("lz")]],
                                [sym("mant"), sym("i64"), [sym("shr"), sym("norm64"), 11]],
                                [sym("rem11"), sym("i64"), [sym("and"), sym("norm64"), 2047]],
                                [sym("rnd"), sym("i64"), [sym("shr"), sym("rem11"), 10]],
                                [
                                    sym("stk"),
                                    sym("i64"),
                                    [sym("or"), [sym("and"), sym("rem11"), 1023], [sym("or"), sym("rem_lo32"), sym("sticky")]]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("rnd"), 0],
                                [
                                    sym("if"),
                                    [sym("or"), [sym("!="), sym("stk"), 0], [sym("!="), [sym("and"), sym("mant"), 1], 0]],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("mant"), [sym("+"), sym("mant"), 1]],
                                        [
                                            sym("if"),
                                            [sym("!="), [sym("shr"), sym("mant"), 53], 0],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1]],
                                                [sym("set!"), sym("exp"), [sym("+"), sym("exp"), 1]]
                                            ]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("bexp"), sym("i64"), [sym("+"), sym("exp"), 1023]],
                                    [
                                        sym("fbits"),
                                        sym("i64"),
                                        [
                                            sym("if"),
                                            [sym(">="), sym("bexp"), 2047],
                                            9218868437227405312,
                                            [sym("or"), [sym("shl"), sym("bexp"), 52], [sym("and"), sym("mant"), 4503599627370495]]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("sign"), 0],
                                    [sym("set!"), sym("fbits"), [sym("xor"), sym("fbits"), -9223372036854775808]]
                                ],
                                [sym("ret"), [sym("bits->f64"), sym("fbits")]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64p",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [sym("if"), [sym("!="), [sym("and"), sym("w"), 7], 5], [sym("ret"), [None]]],
                [
                    sym("if"),
                    [
                        sym("=="),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                        216
                    ],
                    [sym("ret"), [sym("true")]],
                    [sym("ret"), [None]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_sqrt",
            [[sym("a"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("fa"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("a")]]],
                [sym("tailcall"), "rt_f64_box", [sym("fsqrt"), sym("fa")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_floor",
            [[sym("a"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("fa"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("a")]]],
                [sym("tailcall"), "rt_f64_box", [sym("ffloor"), sym("fa")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_ceil",
            [[sym("a"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("fa"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("a")]]],
                [sym("tailcall"), "rt_f64_box", [sym("fceil"), sym("fa")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_trunc",
            [[sym("a"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("fa"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("a")]]],
                [sym("tailcall"), "rt_f64_box", [sym("ftrunc"), sym("fa")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_to_int",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("f"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("x")]],
                    [sym("bits"), sym("i64"), [sym("f64->bits"), sym("f")]],
                    [sym("abs_bits"), sym("i64"), [sym("and"), sym("bits"), 9223372036854775807]]
                ],
                [
                    sym("if"),
                    [sym("u>="), sym("abs_bits"), 4890909195324358656],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [sym("=="), sym("bits"), -4332462841530417152],
                            [sym("tailcall"), "rt_i64_to_val", -9223372036854775808]
                        ],
                        [sym("call-void"), "rt_err_f64_int"],
                        [sym("ret"), [None]]
                    ]
                ],
                [sym("tailcall"), "rt_i64_to_val", [sym("f64->i64"), sym("f")]]
            ]
        ],
        [
            sym("routine"),
            "rt_f64_pow10",
            [[sym("e"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u<="), sym("e"), 22],
                [
                    sym("ret"),
                    [
                        sym("loadx"),
                        sym("f64"),
                        [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_f64_pow10"]]],
                        sym("e"),
                        8,
                        0
                    ]
                ]
            ],
            [
                sym("let"),
                [
                    [sym("res"), sym("f64"), [sym("bits->f64"), 4607182418800017408]],
                    [sym("cur"), sym("f64"), [sym("bits->f64"), 4621819117588971520]],
                    [sym("n"), sym("i64"), sym("e")]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("n"), 0],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("n"), 1], 0],
                        [sym("set!"), sym("res"), [sym("fmul"), sym("res"), sym("cur")]]
                    ],
                    [sym("set!"), sym("n"), [sym("shr"), sym("n"), 1]],
                    [
                        sym("if"),
                        [sym(">"), sym("n"), 0],
                        [sym("set!"), sym("cur"), [sym("fmul"), sym("cur"), sym("cur")]]
                    ]
                ],
                [sym("ret"), sym("res")]
            ]
        ]
    ]

# Wave 1 numeric routines rt_b_f64 through rt_w1n_ryu_shorten (part 2 of 10 of xa-air-rt-w1n-flt-routines).
# local
def xa_air_rt_w1n_flt_part_2():
    return [
        [
            sym("routine"),
            "rt_b_f64",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 0],
                    [sym("tailcall"), "rt_f64_box", [sym("i64->f64"), [sym("sar"), sym("w"), 3]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                                216
                            ],
                            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                        ],
                        [sym("ret"), sym("x")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 6],
                    [
                        sym("let"),
                        [[sym("f"), sym("f64"), [sym("call"), "rt_w1d_big_to_f64", sym("x")]]],
                        [sym("tailcall"), "rt_f64_box", sym("f")]
                    ]
                ],
                [sym("if"), [sym("=="), sym("tg"), 2], [sym("tailcall"), "rt_f64_parse_str", sym("x")]],
                [sym("call-void"), "rt_err_not_num"],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_f64_from_i64_u",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [sym("if"), [sym("=="), sym("tg"), 0], [sym("ret"), [sym("i64->f64"), [sym("sar"), sym("w"), 3]]]],
                [sym("if"), [sym("=="), sym("tg"), 6], [sym("tailcall"), "rt_w1d_big_to_f64", sym("x")]],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("if"),
                        [
                            sym("=="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                            216
                        ],
                        [sym("ret"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]
                    ]
                ],
                [sym("call-void"), "rt_err_not_num"],
                [sym("ret"), [sym("bits->f64"), 0]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_i64",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 0],
                    [sym("tailcall"), "rt_f64_box", [sym("i64->f64"), [sym("sar"), sym("w"), 3]]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 6],
                    [
                        sym("let"),
                        [[sym("f"), sym("f64"), [sym("call"), "rt_w1d_big_to_f64", sym("x")]]],
                        [sym("tailcall"), "rt_f64_box", sym("f")]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("!="),
                                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                                216
                            ],
                            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                        ],
                        [sym("ret"), sym("x")]
                    ]
                ],
                [sym("call-void"), "rt_err_not_num"],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_ryu_ent_mv",
            [[sym("q"), sym("i64")], [sym("is_inv"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u<"), sym("q"), 64],
                [
                    sym("let*"),
                    [
                        [
                            sym("base"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("is_inv"), 0],
                                [sym("val->i64"), [sym("data"), "rt_d_w1n_ryu_hot_pos"]],
                                [sym("val->i64"), [sym("data"), "rt_d_w1n_ryu_hot_inv"]]
                            ]
                        ],
                        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("base"), [sym("shl"), sym("q"), 4]]]]
                    ],
                    [sym("ret"), [sym("load"), sym("i64"), sym("p"), 0], [sym("load"), sym("i64"), sym("p"), 8]]
                ]
            ],
            [sym("tailcall"), "rt_w1n_ryu_ent_cold", sym("q"), sym("is_inv")]
        ],
        [
            sym("routine"),
            "rt_w1n_ryu_ent_cold",
            [[sym("q"), sym("i64")], [sym("is_inv"), sym("i64")]],
            sym("->"),
            [sym("i64"), sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("rem"), sym("i64"), 0],
                    [sym("blo"), sym("i64"), 0],
                    [sym("bhi"), sym("i64"), 0],
                    [sym("delta"), sym("i64"), 0],
                    [sym("corr"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("is_inv"), 0],
                    [
                        sym("let*"),
                        [
                            [sym("bsp_a"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_ryu_bsp"]]],
                            [sym("bsp_p"), sym("ptr"), [sym("i64->ptr"), sym("bsp_a")]],
                            [sym("bi"), sym("i64"), [sym("shr"), [sym("*"), sym("q"), 2521], 16]],
                            [sym("bq"), sym("i64"), [sym("*"), sym("bi"), 26]]
                        ],
                        [sym("set!"), sym("rem"), [sym("-"), sym("q"), sym("bq")]],
                        [sym("set!"), sym("blo"), [sym("load"), sym("i64"), sym("bsp_p"), [sym("*"), sym("bi"), 16]]],
                        [
                            sym("set!"),
                            sym("bhi"),
                            [sym("load"), sym("i64"), sym("bsp_p"), [sym("+"), [sym("*"), sym("bi"), 16], 8]]
                        ],
                        [sym("if"), [sym("=="), sym("rem"), 0], [sym("ret"), sym("blo"), sym("bhi")]],
                        [
                            sym("set!"),
                            sym("delta"),
                            [
                                sym("-"),
                                [sym("shr"), [sym("*"), sym("q"), 1217359], 19],
                                [sym("shr"), [sym("*"), sym("bq"), 1217359], 19]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("csp_a"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_ryu_csp"]]],
                                [
                                    sym("cw"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("csp_a")], [sym("*"), [sym("shr"), sym("q"), 5], 8]]
                                ],
                                [sym("sh"), sym("i64"), [sym("shl"), [sym("and"), sym("q"), 31], 1]]
                            ],
                            [sym("set!"), sym("corr"), [sym("and"), [sym("shr"), sym("cw"), sym("sh")], 3]]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("binv_a"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_ryu_binv"]]],
                            [sym("binv_p"), sym("ptr"), [sym("i64->ptr"), sym("binv_a")]],
                            [sym("bi"), sym("i64"), [sym("shr"), [sym("*"), [sym("+"), sym("q"), 25], 2521], 16]],
                            [sym("bq"), sym("i64"), [sym("*"), sym("bi"), 26]]
                        ],
                        [sym("set!"), sym("rem"), [sym("-"), sym("bq"), sym("q")]],
                        [sym("set!"), sym("blo"), [sym("load"), sym("i64"), sym("binv_p"), [sym("*"), sym("bi"), 16]]],
                        [
                            sym("set!"),
                            sym("bhi"),
                            [sym("load"), sym("i64"), sym("binv_p"), [sym("+"), [sym("*"), sym("bi"), 16], 8]]
                        ],
                        [sym("if"), [sym("=="), sym("rem"), 0], [sym("ret"), sym("blo"), sym("bhi")]],
                        [
                            sym("set!"),
                            sym("delta"),
                            [
                                sym("-"),
                                [sym("shr"), [sym("*"), sym("bq"), 1217359], 19],
                                [sym("shr"), [sym("*"), sym("q"), 1217359], 19]
                            ]
                        ],
                        [sym("if"), [sym("=="), sym("blo"), 0], [sym("set!"), sym("bhi"), [sym("-"), sym("bhi"), 1]]],
                        [sym("set!"), sym("blo"), [sym("-"), sym("blo"), 1]],
                        [
                            sym("let*"),
                            [
                                [sym("cinv_a"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_ryu_cinv"]]],
                                [
                                    sym("cw"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("cinv_a")],
                                        [sym("*"), [sym("shr"), sym("q"), 5], 8]
                                    ]
                                ],
                                [sym("sh"), sym("i64"), [sym("shl"), [sym("and"), sym("q"), 31], 1]]
                            ],
                            [sym("set!"), sym("corr"), [sym("+"), [sym("and"), [sym("shr"), sym("cw"), sym("sh")], 3], 1]]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("p5_p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_ryu_p5"]]]],
                        [sym("p5"), sym("i64"), [sym("loadx"), sym("i64"), sym("p5_p"), sym("rem"), 8, 0]],
                        [sym("p0_lo"), sym("i64"), [sym("*"), sym("blo"), sym("p5")]],
                        [sym("p0_hi"), sym("i64"), [sym("umulh"), sym("blo"), sym("p5")]],
                        [sym("p1_lo"), sym("i64"), [sym("*"), sym("bhi"), sym("p5")]],
                        [sym("p1_hi"), sym("i64"), [sym("umulh"), sym("bhi"), sym("p5")]],
                        [sym("mid"), sym("i64"), [sym("+"), sym("p0_hi"), sym("p1_lo")]],
                        [sym("carry"), sym("i64"), [sym("if"), [sym("u<"), sym("mid"), sym("p0_hi")], 1, 0]],
                        [sym("top"), sym("i64"), [sym("+"), sym("p1_hi"), sym("carry")]],
                        [sym("sh_inv"), sym("i64"), [sym("-"), 64, sym("delta")]],
                        [
                            sym("r_lo"),
                            sym("i64"),
                            [sym("or"), [sym("shr"), sym("p0_lo"), sym("delta")], [sym("shl"), sym("mid"), sym("sh_inv")]]
                        ],
                        [
                            sym("r_hi"),
                            sym("i64"),
                            [sym("or"), [sym("shr"), sym("mid"), sym("delta")], [sym("shl"), sym("top"), sym("sh_inv")]]
                        ],
                        [sym("f_lo"), sym("i64"), [sym("+"), sym("r_lo"), sym("corr")]],
                        [
                            sym("f_hi"),
                            sym("i64"),
                            [sym("+"), sym("r_hi"), [sym("if"), [sym("u<"), sym("f_lo"), sym("r_lo")], 1, 0]]
                        ]
                    ],
                    [sym("ret"), sym("f_lo"), sym("f_hi")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_ryu_shorten",
            [
                [sym("vr"), sym("i64")],
                [sym("vp"), sym("i64")],
                [sym("vm"), sym("i64")],
                [sym("jf"), sym("i64")],
                [sym("buf"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("!="), [sym("and"), sym("jf"), 3072], 0],
                [sym("tailcall"), "rt_ryu_shorten_slow", sym("vr"), sym("vp"), sym("vm"), sym("jf"), sym("buf")]
            ],
            [
                sym("let"),
                [
                    [sym("qvp0"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), -3689348814741910323], 3]],
                    [sym("qvm0"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), -3689348814741910323], 3]]
                ],
                [
                    sym("if"),
                    [sym("u<="), sym("qvp0"), sym("qvm0")],
                    [
                        sym("tailcall"),
                        "rt_ryu_emit_digits",
                        [sym("+"), sym("vr"), [sym("select"), [sym("=="), sym("vr"), sym("vm")], 1, 0]],
                        [sym("sar"), sym("jf"), 16],
                        [sym("and"), [sym("shr"), sym("jf"), 8], 1],
                        sym("buf")
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("qvp1"), sym("i64"), [sym("shr"), [sym("umulh"), sym("qvp0"), -3689348814741910323], 3]],
                        [sym("qvm1"), sym("i64"), [sym("shr"), [sym("umulh"), sym("qvm0"), -3689348814741910323], 3]]
                    ],
                    [
                        sym("if"),
                        [sym("u<="), sym("qvp1"), sym("qvm1")],
                        [
                            sym("let*"),
                            [
                                [sym("qvr0"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), -3689348814741910323], 3]],
                                [
                                    sym("ru0"),
                                    sym("i64"),
                                    [sym("select"), [sym("u>="), [sym("-"), sym("vr"), [sym("*"), sym("qvr0"), 10]], 5], 1, 0]
                                ]
                            ],
                            [
                                sym("tailcall"),
                                "rt_ryu_emit_digits",
                                [sym("+"), sym("qvr0"), [sym("select"), [sym("=="), sym("qvr0"), sym("qvm0")], 1, sym("ru0")]],
                                [sym("+"), [sym("sar"), sym("jf"), 16], 1],
                                [sym("and"), [sym("shr"), sym("jf"), 8], 1],
                                sym("buf")
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("qvp2"), sym("i64"), [sym("shr"), [sym("umulh"), sym("qvp1"), -3689348814741910323], 3]],
                            [sym("qvm2"), sym("i64"), [sym("shr"), [sym("umulh"), sym("qvm1"), -3689348814741910323], 3]]
                        ],
                        [
                            sym("if"),
                            [sym("u<="), sym("qvp2"), sym("qvm2")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("qvr1"),
                                        sym("i64"),
                                        [sym("shr"), [sym("umulh"), [sym("shr"), sym("vr"), 2], 2951479051793528259], 2]
                                    ],
                                    [
                                        sym("ru1"),
                                        sym("i64"),
                                        [sym("select"), [sym("u>="), [sym("-"), sym("vr"), [sym("*"), sym("qvr1"), 100]], 50], 1, 0]
                                    ]
                                ],
                                [
                                    sym("tailcall"),
                                    "rt_ryu_emit_digits",
                                    [sym("+"), sym("qvr1"), [sym("select"), [sym("=="), sym("qvr1"), sym("qvm1")], 1, sym("ru1")]],
                                    [sym("+"), [sym("sar"), sym("jf"), 16], 2],
                                    [sym("and"), [sym("shr"), sym("jf"), 8], 1],
                                    sym("buf")
                                ]
                            ]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1n_ryu_shorten_long",
                            sym("vr"),
                            sym("qvp2"),
                            sym("qvm2"),
                            [sym("+"), [sym("and"), sym("jf"), -16], 196608],
                            sym("buf")
                        ]
                    ]
                ]
            ]
        ]
    ]

# Wave 1 numeric routines rt_w1n_ryu_shorten_long through rt_ryu_shorten_slow (part 3 of 10 of xa-air-rt-w1n-flt-routines).
# local
def xa_air_rt_w1n_flt_part_3():
    return [
        [
            sym("routine"),
            "rt_w1n_ryu_shorten_long",
            [
                [sym("vr_in"), sym("i64")],
                [sym("vp_in"), sym("i64")],
                [sym("vm_in"), sym("i64")],
                [sym("jf_in"), sym("i64")],
                [sym("buf"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("vp"), sym("i64"), sym("vp_in")],
                    [sym("vm"), sym("i64"), sym("vm_in")],
                    [sym("jf"), sym("i64"), sym("jf_in")]
                ],
                [
                    sym("let"),
                    [
                        [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), -6067343680855748867], 26]],
                        [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), -6067343680855748867], 26]]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("qvp"), sym("qvm")],
                        [
                            sym("progn"),
                            [sym("set!"), sym("vp"), sym("qvp")],
                            [sym("set!"), sym("vm"), sym("qvm")],
                            [sym("set!"), sym("jf"), [sym("+"), sym("jf"), 524296]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), 3777893186295716171], 11]],
                        [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), 3777893186295716171], 11]]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("qvp"), sym("qvm")],
                        [
                            sym("progn"),
                            [sym("set!"), sym("vp"), sym("qvp")],
                            [sym("set!"), sym("vm"), sym("qvm")],
                            [sym("set!"), sym("jf"), [sym("+"), sym("jf"), 262148]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("qvp"),
                            sym("i64"),
                            [sym("shr"), [sym("umulh"), [sym("shr"), sym("vp"), 2], 2951479051793528259], 2]
                        ],
                        [
                            sym("qvm"),
                            sym("i64"),
                            [sym("shr"), [sym("umulh"), [sym("shr"), sym("vm"), 2], 2951479051793528259], 2]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("qvp"), sym("qvm")],
                        [
                            sym("progn"),
                            [sym("set!"), sym("vp"), sym("qvp")],
                            [sym("set!"), sym("vm"), sym("qvm")],
                            [sym("set!"), sym("jf"), [sym("+"), sym("jf"), 131074]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), -3689348814741910323], 3]],
                        [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), -3689348814741910323], 3]]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("qvp"), sym("qvm")],
                        [
                            sym("progn"),
                            [sym("set!"), sym("vp"), sym("qvp")],
                            [sym("set!"), sym("vm"), sym("qvm")],
                            [sym("set!"), sym("jf"), [sym("+"), sym("jf"), 65537]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [
                            sym("vr"),
                            sym("i64"),
                            [sym("shr"), [sym("umulh"), [sym("shr"), sym("vr_in"), 3], 2361183241434822607], 4]
                        ],
                        [sym("rem"), sym("i64"), [sym("and"), sym("jf"), 15]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("rem"), 8], 0],
                        [sym("set!"), sym("vr"), [sym("shr"), [sym("umulh"), sym("vr"), -6067343680855748867], 26]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("rem"), 4], 0],
                        [sym("set!"), sym("vr"), [sym("shr"), [sym("umulh"), sym("vr"), 3777893186295716171], 11]]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("rem"), 2], 0],
                        [
                            sym("set!"),
                            sym("vr"),
                            [sym("shr"), [sym("umulh"), [sym("shr"), sym("vr"), 2], 2951479051793528259], 2]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("rem"), 1], 0],
                        [sym("set!"), sym("vr"), [sym("shr"), [sym("umulh"), sym("vr"), -3689348814741910323], 3]]
                    ],
                    [
                        sym("let*"),
                        [
                            [
                                sym("p10"),
                                sym("i64"),
                                [
                                    sym("loadx"),
                                    sym("i64"),
                                    [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_ryu_pow10_u64"]]],
                                    [sym("+"), sym("rem"), 3],
                                    8,
                                    0
                                ]
                            ],
                            [
                                sym("ru"),
                                sym("i64"),
                                [
                                    sym("select"),
                                    [
                                        sym("u>="),
                                        [sym("-"), sym("vr_in"), [sym("*"), sym("vr"), sym("p10")]],
                                        [sym("shr"), sym("p10"), 1]
                                    ],
                                    1,
                                    0
                                ]
                            ]
                        ],
                        [
                            sym("tailcall"),
                            "rt_ryu_emit_digits",
                            [sym("+"), sym("vr"), [sym("select"), [sym("=="), sym("vr"), sym("vm")], 1, sym("ru")]],
                            [sym("sar"), sym("jf"), 16],
                            [sym("and"), [sym("shr"), sym("jf"), 8], 1],
                            sym("buf")
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_ryu_shorten_slow",
            [
                [sym("vr_in"), sym("i64")],
                [sym("vp_in"), sym("i64")],
                [sym("vm_in"), sym("i64")],
                [sym("jf"), sym("i64")],
                [sym("buf"), sym("ptr")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("vr"), sym("i64"), sym("vr_in")],
                    [sym("vp"), sym("i64"), sym("vp_in")],
                    [sym("vm"), sym("i64"), sym("vm_in")],
                    [sym("even"), sym("i64"), [sym("and"), [sym("shr"), sym("jf"), 9], 1]],
                    [sym("vr_tz"), sym("i64"), [sym("and"), [sym("shr"), sym("jf"), 10], 1]],
                    [sym("vm_tz"), sym("i64"), [sym("and"), [sym("shr"), sym("jf"), 11], 1]],
                    [sym("removed"), sym("i64"), 0],
                    [sym("last_rem"), sym("i64"), 0],
                    [sym("m10"), sym("i64"), -3689348814741910323]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [
                            [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), -6067343680855748867], 26]],
                            [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), -6067343680855748867], 26]]
                        ],
                        [sym("if"), [sym("u<="), sym("qvp"), sym("qvm")], [sym("break")]],
                        [
                            sym("let*"),
                            [
                                [sym("qvr"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), -6067343680855748867], 26]],
                                [sym("rvr"), sym("i64"), [sym("-"), sym("vr"), [sym("*"), sym("qvr"), 100000000]]],
                                [sym("top"), sym("i64"), [sym("shr"), [sym("*"), sym("rvr"), 112589991], 50]]
                            ],
                            [
                                sym("set!"),
                                sym("vm_tz"),
                                [sym("select"), [sym("=="), sym("vm"), [sym("*"), sym("qvm"), 100000000]], sym("vm_tz"), 0]
                            ],
                            [
                                sym("set!"),
                                sym("vr_tz"),
                                [
                                    sym("select"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("last_rem"), 0],
                                        [sym("=="), sym("rvr"), [sym("*"), sym("top"), 10000000]]
                                    ],
                                    sym("vr_tz"),
                                    0
                                ]
                            ],
                            [sym("set!"), sym("last_rem"), sym("top")],
                            [sym("set!"), sym("vr"), sym("qvr")],
                            [sym("set!"), sym("vp"), sym("qvp")],
                            [sym("set!"), sym("vm"), sym("qvm")],
                            [sym("set!"), sym("removed"), [sym("+"), sym("removed"), 8]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("qvp4"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), 3777893186295716171], 11]],
                        [sym("qvm4"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), 3777893186295716171], 11]]
                    ],
                    [
                        sym("if"),
                        [sym("u>"), sym("qvp4"), sym("qvm4")],
                        [
                            sym("let*"),
                            [
                                [sym("qvr4"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), 3777893186295716171], 11]],
                                [sym("rvr4"), sym("i64"), [sym("-"), sym("vr"), [sym("*"), sym("qvr4"), 10000]]],
                                [sym("top4"), sym("i64"), [sym("shr"), [sym("*"), sym("rvr4"), 67109], 26]]
                            ],
                            [
                                sym("set!"),
                                sym("vm_tz"),
                                [sym("select"), [sym("=="), sym("vm"), [sym("*"), sym("qvm4"), 10000]], sym("vm_tz"), 0]
                            ],
                            [
                                sym("set!"),
                                sym("vr_tz"),
                                [
                                    sym("select"),
                                    [
                                        sym("and"),
                                        [sym("=="), sym("last_rem"), 0],
                                        [sym("=="), sym("rvr4"), [sym("*"), sym("top4"), 1000]]
                                    ],
                                    sym("vr_tz"),
                                    0
                                ]
                            ],
                            [sym("set!"), sym("last_rem"), sym("top4")],
                            [sym("set!"), sym("vr"), sym("qvr4")],
                            [sym("set!"), sym("vp"), sym("qvp4")],
                            [sym("set!"), sym("vm"), sym("qvm4")],
                            [sym("set!"), sym("removed"), [sym("+"), sym("removed"), 4]]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("=="), 1, 1],
                    [
                        sym("let"),
                        [
                            [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), sym("m10")], 3]],
                            [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), sym("m10")], 3]]
                        ],
                        [sym("if"), [sym("u<="), sym("qvp"), sym("qvm")], [sym("break")]],
                        [
                            sym("let*"),
                            [
                                [sym("vm_rem"), sym("i64"), [sym("-"), sym("vm"), [sym("*"), sym("qvm"), 10]]],
                                [sym("qvr"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), sym("m10")], 3]],
                                [sym("vr_rem"), sym("i64"), [sym("-"), sym("vr"), [sym("*"), sym("qvr"), 10]]]
                            ],
                            [sym("set!"), sym("vm_tz"), [sym("select"), [sym("=="), sym("vm_rem"), 0], sym("vm_tz"), 0]],
                            [sym("set!"), sym("vr_tz"), [sym("select"), [sym("=="), sym("last_rem"), 0], sym("vr_tz"), 0]],
                            [sym("set!"), sym("last_rem"), sym("vr_rem")],
                            [sym("set!"), sym("vr"), sym("qvr")],
                            [sym("set!"), sym("vp"), sym("qvp")],
                            [sym("set!"), sym("vm"), sym("qvm")],
                            [sym("set!"), sym("removed"), [sym("+"), sym("removed"), 1]]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("!="), sym("vm_tz"), 0],
                    [
                        sym("while"),
                        [sym("=="), 1, 1],
                        [
                            sym("let*"),
                            [
                                [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), sym("m10")], 3]],
                                [sym("vm_rem"), sym("i64"), [sym("-"), sym("vm"), [sym("*"), sym("qvm"), 10]]]
                            ],
                            [sym("if"), [sym("!="), sym("vm_rem"), 0], [sym("break")]],
                            [sym("set!"), sym("vr_tz"), [sym("select"), [sym("=="), sym("last_rem"), 0], sym("vr_tz"), 0]],
                            [
                                sym("let*"),
                                [
                                    [sym("qvr"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), sym("m10")], 3]],
                                    [sym("vr_rem"), sym("i64"), [sym("-"), sym("vr"), [sym("*"), sym("qvr"), 10]]],
                                    [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), sym("m10")], 3]]
                                ],
                                [sym("set!"), sym("last_rem"), sym("vr_rem")],
                                [sym("set!"), sym("vr"), sym("qvr")],
                                [sym("set!"), sym("vp"), sym("qvp")],
                                [sym("set!"), sym("vm"), sym("qvm")],
                                [sym("set!"), sym("removed"), [sym("+"), sym("removed"), 1]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("!="), sym("vr_tz"), 0],
                        [sym("=="), sym("last_rem"), 5],
                        [sym("=="), [sym("and"), sym("vr"), 1], 0]
                    ],
                    [sym("set!"), sym("last_rem"), 4]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [
                            sym("and"),
                            [sym("=="), sym("vr"), sym("vm")],
                            [sym("or"), [sym("=="), sym("even"), 0], [sym("=="), sym("vm_tz"), 0]]
                        ],
                        [sym("u>="), sym("last_rem"), 5]
                    ],
                    [sym("set!"), sym("vr"), [sym("+"), sym("vr"), 1]]
                ],
                [
                    sym("tailcall"),
                    "rt_ryu_emit_digits",
                    sym("vr"),
                    [sym("+"), [sym("sar"), sym("jf"), 16], sym("removed")],
                    [sym("and"), [sym("shr"), sym("jf"), 8], 1],
                    sym("buf")
                ]
            ]
        ]
    ]

# Wave 1 numeric routines rt_f64_to_str_raw through rt_el_core (part 4 of 10 of xa-air-rt-w1n-flt-routines).
# local
def xa_air_rt_w1n_flt_part_4():
    return [
        [
            sym("routine"),
            "rt_f64_to_str_raw",
            [[sym("f"), sym("f64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("bits"), sym("i64"), [sym("f64->bits"), sym("f")]],
                    [sym("sign"), sym("i64"), [sym("shr"), sym("bits"), 63]],
                    [sym("abs_bits"), sym("i64"), [sym("and"), sym("bits"), 9223372036854775807]]
                ],
                [
                    sym("if"),
                    [sym("u>="), [sym("-"), sym("abs_bits"), 1], 9218868437227405311],
                    [sym("tailcall"), "rt_w1n_f64_str_special", sym("abs_bits"), sym("sign")]
                ],
                [
                    sym("let*"),
                    [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("chk"), sym("i64"), [sym("+"), sym("cur"), 48]]],
                    [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("chk"), sym("cur")], [sym("u<="), sym("chk"), [sym("hl-get")]]],
                        [
                            sym("let*"),
                            [
                                [
                                    sym("len"),
                                    sym("i64"),
                                    [
                                        sym("call"),
                                        "rt_ryu_format",
                                        sym("abs_bits"),
                                        sym("sign"),
                                        [sym("i64->ptr"), [sym("+"), sym("cur"), 16]]
                                    ]
                                ],
                                [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("len"), 24], -8]],
                                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]
                            ],
                            [sym("hp-set"), [sym("+"), sym("cur"), sym("totb")]],
                            [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 16]],
                            [sym("store"), sym("i64"), sym("pp"), 8, sym("len")],
                            [sym("store"), sym("i64"), sym("pp"), [sym("+"), 16, sym("len")], 0],
                            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2]]]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_w1n_f64_str_slow", sym("abs_bits"), sym("sign")]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_f64_str_special",
            [[sym("abs_bits"), sym("i64")], [sym("sign"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>"), sym("abs_bits"), 9218868437227405312],
                [sym("ret"), [sym("data"), "rt_d_nan"]]
            ],
            [
                sym("if"),
                [sym("=="), sym("abs_bits"), 9218868437227405312],
                [
                    sym("ret"),
                    [sym("if"), [sym("!="), sym("sign"), 0], [sym("data"), "rt_d_neg_inf"], [sym("data"), "rt_d_inf"]]
                ]
            ],
            [
                sym("ret"),
                [
                    sym("if"),
                    [sym("!="), sym("sign"), 0],
                    [sym("data"), "rt_d_neg_zero"],
                    [sym("data"), "rt_d_pos_zero"]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_f64_str_slow",
            [[sym("abs_bits"), sym("i64")], [sym("sign"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("buf"), sym("ptr"), [sym("ptr+"), [sym("alloca"), 48], 8]],
                    [sym("buf_i"), sym("i64"), [sym("ptr->i64"), sym("buf")]],
                    [sym("len"), sym("i64"), [sym("call"), "rt_ryu_format", sym("abs_bits"), sym("sign"), sym("buf")]],
                    [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("len")]],
                    [sym("src"), sym("ptr"), [sym("i64->ptr"), sym("buf_i")]]
                ],
                [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("out")], 14]],
                    sym("src"),
                    sym("len")
                ],
                [sym("ret"), sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_to_str",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 5],
                    [
                        sym("let"),
                        [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]]]],
                        [
                            sym("if"),
                            [sym("=="), [sym("and"), [sym("load"), sym("i64"), sym("p"), 0], 248], 216],
                            [sym("tailcall"), "rt_f64_to_str_raw", [sym("load"), sym("f64"), sym("p"), 8]]
                        ],
                        [sym("tailcall"), "rt_w1n_fmt_bad"]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 0],
                    [sym("tailcall"), "rt_f64_to_str_raw", [sym("i64->f64"), [sym("sar"), sym("w"), 3]]]
                ],
                [sym("if"), [sym("=="), sym("tg"), 6], [sym("tailcall"), "rt_w1n_f64_str_big", sym("x")]],
                [sym("tailcall"), "rt_w1n_fmt_bad"]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_f64_str_big",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("tailcall"), "rt_f64_to_str_raw", [sym("call"), "rt_f64_unbox", sym("x")]]
        ],
        [
            sym("routine"),
            "rt_el_core",
            [[sym("w0"), sym("i64")], [sym("q"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("u>="), [sym("+"), sym("q"), 63], 127],
                [sym("tailcall"), "rt_w1n_el_core_cold", sym("w0"), sym("q")]
            ],
            [
                sym("let*"),
                [
                    [sym("lz"), sym("i64"), [sym("clz"), sym("w0")]],
                    [sym("w"), sym("i64"), [sym("shl"), sym("w0"), sym("lz")]],
                    [sym("exp2_base"), sym("i64"), 0],
                    [sym("elo"), sym("i64"), 0],
                    [sym("ehi"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("q"), 0],
                    [
                        sym("let"),
                        [
                            [sym("k"), sym("i64"), [sym("+"), [sym("shr"), [sym("*"), sym("q"), 1217359], 19], 1]],
                            [
                                sym("ep"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1n_ryu_hot_pos"]], [sym("shl"), sym("q"), 4]]
                                ]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("exp2_base"),
                            [sym("+"), [sym("-"), [sym("+"), sym("k"), sym("q")], sym("lz")], 10]
                        ],
                        [sym("set!"), sym("elo"), [sym("load"), sym("i64"), sym("ep"), 0]],
                        [sym("set!"), sym("ehi"), [sym("load"), sym("i64"), sym("ep"), 8]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ae"), sym("i64"), [sym("-"), 0, sym("q")]],
                            [sym("k"), sym("i64"), [sym("+"), [sym("shr"), [sym("*"), sym("ae"), 1217359], 19], 1]],
                            [
                                sym("ep"),
                                sym("ptr"),
                                [
                                    sym("i64->ptr"),
                                    [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1n_ryu_hot_inv"]], [sym("shl"), sym("ae"), 4]]
                                ]
                            ]
                        ],
                        [
                            sym("set!"),
                            sym("exp2_base"),
                            [sym("-"), [sym("-"), [sym("-"), 11, sym("lz")], sym("ae")], sym("k")]
                        ],
                        [sym("set!"), sym("elo"), [sym("load"), sym("i64"), sym("ep"), 0]],
                        [sym("set!"), sym("ehi"), [sym("load"), sym("i64"), sym("ep"), 8]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("hi_w"), sym("i64"), [sym("or"), [sym("shl"), sym("ehi"), 3], [sym("shr"), sym("elo"), 61]]],
                        [sym("lo_w"), sym("i64"), [sym("shl"), sym("elo"), 3]],
                        [sym("p0_hi"), sym("i64"), [sym("umulh"), sym("w"), sym("lo_w")]],
                        [sym("p1_lo"), sym("i64"), [sym("*"), sym("w"), sym("hi_w")]],
                        [sym("p1_hi"), sym("i64"), [sym("umulh"), sym("w"), sym("hi_w")]],
                        [sym("mid_sum"), sym("i64"), [sym("+"), sym("p1_lo"), sym("p0_hi")]],
                        [sym("carry"), sym("i64"), [sym("select"), [sym("u<"), sym("mid_sum"), sym("p1_lo")], 1, 0]],
                        [sym("upper"), sym("i64"), [sym("+"), sym("p1_hi"), sym("carry")]],
                        [sym("u_low9"), sym("i64"), [sym("and"), sym("upper"), 511]]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("u_low9"), 511], [sym("u>="), sym("mid_sum"), -16]],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("u_low9"), 0], [sym("u<"), sym("mid_sum"), 16]],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("msb"), sym("i64"), [sym("shr"), sym("upper"), 63]],
                            [sym("bexp"), sym("i64"), [sym("+"), [sym("+"), sym("exp2_base"), sym("msb")], 1075]]
                        ],
                        [sym("if"), [sym("<="), sym("bexp"), 0], [sym("ret"), -1]],
                        [
                            sym("let*"),
                            [
                                [sym("mant"), sym("i64"), [sym("shr"), sym("upper"), [sym("+"), 9, sym("msb")]]],
                                [sym("half_bit"), sym("i64"), [sym("and"), sym("mant"), 1]]
                            ],
                            [sym("set!"), sym("mant"), [sym("shr"), [sym("+"), sym("mant"), sym("half_bit")], 1]],
                            [
                                sym("if"),
                                [sym("!="), [sym("shr"), sym("mant"), 53], 0],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1]],
                                    [sym("set!"), sym("bexp"), [sym("+"), sym("bexp"), 1]]
                                ]
                            ],
                            [sym("if"), [sym(">="), sym("bexp"), 2047], [sym("ret"), 9218868437227405312]],
                            [
                                sym("ret"),
                                [sym("or"), [sym("shl"), sym("bexp"), 52], [sym("and"), sym("mant"), 4503599627370495]]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Wave 1 numeric routines rt_el_scan through rt_big_pow (part 5 of 10 of xa-air-rt-w1n-flt-routines).
# local
def xa_air_rt_w1n_flt_part_5():
    return [
        [
            sym("routine"),
            "rt_el_scan",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("os"), 16]]],
                    [sym("i"), sym("i64"), 0],
                    [sym("neg"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("slen")],
                    [
                        sym("let"),
                        [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("c"), 32],
                                [sym("=="), sym("c"), 10],
                                [sym("=="), sym("c"), 9],
                                [sym("=="), sym("c"), 13]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                            [sym("break")]
                        ]
                    ]
                ],
                [sym("if"), [sym(">="), sym("i"), sym("slen")], [sym("ret"), -1]],
                [
                    sym("let"),
                    [[sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
                    [
                        sym("if"),
                        [sym("=="), sym("c0"), 45],
                        [sym("progn"), [sym("set!"), sym("neg"), 1], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]],
                        [sym("if"), [sym("=="), sym("c0"), 43], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("w"), sym("i64"), 0],
                        [sym("nd"), sym("i64"), 0],
                        [sym("exp_adj"), sym("i64"), 0],
                        [sym("trunc_f"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("slen")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("d"),
                                    sym("i64"),
                                    [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                ]
                            ],
                            [sym("if"), [sym("or"), [sym("<"), sym("d"), 0], [sym(">"), sym("d"), 9]], [sym("break")]],
                            [
                                sym("if"),
                                [sym("or"), [sym("!="), sym("nd"), 0], [sym("!="), sym("d"), 0]],
                                [
                                    sym("if"),
                                    [sym("<"), sym("nd"), 19],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 10], sym("d")]],
                                        [sym("set!"), sym("nd"), [sym("+"), sym("nd"), 1]]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("exp_adj"), [sym("+"), sym("exp_adj"), 1]],
                                        [sym("if"), [sym("!="), sym("d"), 0], [sym("set!"), sym("trunc_f"), 1]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("<"), sym("i"), sym("slen")],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 46]
                        ],
                        [
                            sym("progn"),
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("slen")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("d"),
                                            sym("i64"),
                                            [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                        ]
                                    ],
                                    [sym("if"), [sym("or"), [sym("<"), sym("d"), 0], [sym(">"), sym("d"), 9]], [sym("break")]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("!="), sym("nd"), 0], [sym("!="), sym("d"), 0]],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("nd"), 19],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 10], sym("d")]],
                                                [sym("set!"), sym("nd"), [sym("+"), sym("nd"), 1]],
                                                [sym("set!"), sym("exp_adj"), [sym("-"), sym("exp_adj"), 1]]
                                            ],
                                            [sym("if"), [sym("!="), sym("d"), 0], [sym("set!"), sym("trunc_f"), 1]]
                                        ],
                                        [sym("set!"), sym("exp_adj"), [sym("-"), sym("exp_adj"), 1]]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("e_val"),
                                sym("i64"),
                                [sym("call"), "rt_w1n_scan_dec_exp", [sym("+"), sym("os"), 16], sym("slen"), sym("i")]
                            ]
                        ],
                        [
                            sym("let"),
                            [[sym("q"), sym("i64"), [sym("+"), sym("exp_adj"), sym("e_val")]]],
                            [sym("if"), [sym("=="), sym("w"), 0], [sym("ret"), -1]],
                            [
                                sym("if"),
                                [sym(">"), sym("q"), 308],
                                [
                                    sym("ret"),
                                    [
                                        sym("if"),
                                        [sym("!="), sym("neg"), 0],
                                        [sym("xor"), 9218868437227405312, -9223372036854775808],
                                        9218868437227405312
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<"), sym("q"), -342],
                                [sym("ret"), [sym("if"), [sym("!="), sym("neg"), 0], -9223372036854775808, 0]]
                            ],
                            [
                                sym("let"),
                                [[sym("res"), sym("i64"), [sym("call"), "rt_el_core", sym("w"), sym("q")]]],
                                [sym("if"), [sym("=="), sym("res"), -1], [sym("ret"), -1]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("trunc_f"), 0],
                                    [
                                        sym("let"),
                                        [[sym("res2"), sym("i64"), [sym("call"), "rt_el_core", [sym("+"), sym("w"), 1], sym("q")]]],
                                        [sym("if"), [sym("!="), sym("res"), sym("res2")], [sym("ret"), -1]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("!="), sym("neg"), 0],
                                    [sym("set!"), sym("res"), [sym("xor"), sym("res"), -9223372036854775808]]
                                ],
                                [sym("ret"), sym("res")]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_big_bitlen",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 0],
                    [
                        sym("let"),
                        [[sym("v"), sym("i64"), [sym("sar"), sym("w"), 3]]],
                        [sym("if"), [sym("<="), sym("v"), 0], [sym("ret"), 0]],
                        [sym("ret"), [sym("-"), 64, [sym("clz"), sym("v")]]]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("obj"), sym("i64"), [sym("-"), sym("w"), 6]],
                        [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]],
                        [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("obj"), 24]]]
                    ],
                    [
                        sym("while"),
                        [sym(">"), sym("nl"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("top"),
                                    sym("i64"),
                                    [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("nl"), 1], 4]]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("!="), sym("top"), 0],
                                [
                                    sym("ret"),
                                    [sym("+"), [sym("shl"), [sym("-"), sym("nl"), 1], 5], [sym("-"), 64, [sym("clz"), sym("top")]]]
                                ],
                                [sym("set!"), sym("nl"), [sym("-"), sym("nl"), 1]]
                            ]
                        ]
                    ],
                    [sym("ret"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_big_shl",
            [[sym("x"), sym("val")], [sym("shift"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("or"), [sym("<="), sym("shift"), 0], [sym("=="), [sym("val->i64"), sym("x")], 0]],
                [sym("ret"), sym("x")]
            ],
            [
                sym("let*"),
                [
                    [sym("bx"), sym("val"), [sym("call"), "rt_to_big", sym("x")]],
                    [sym("ob0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("bx")], 6]],
                    [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob0")], 16]],
                    [sym("sx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob0")], 8]],
                    [sym("ws"), sym("i64"), [sym("shr"), sym("shift"), 5]],
                    [sym("bs"), sym("i64"), [sym("and"), sym("shift"), 31]],
                    [sym("out_n"), sym("i64"), [sym("+"), sym("nx"), [sym("+"), sym("ws"), 1]]],
                    [sym("out"), sym("val"), [sym("call"), "rt_alloc_big", sym("out_n"), sym("sx")]],
                    [
                        sym("lx"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bx")], 6], 24]]
                    ],
                    [
                        sym("lo"),
                        sym("ptr"),
                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 6], 24]]
                    ],
                    [sym("i"), sym("i64"), 0],
                    [sym("carry"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("bs"), 0],
                    [
                        sym("while"),
                        [sym("u<"), sym("i"), sym("nx")],
                        [
                            sym("store"),
                            sym("i32"),
                            sym("lo"),
                            [sym("*"), [sym("+"), sym("i"), sym("ws")], 4],
                            [sym("load"), sym("i32"), sym("lx"), [sym("*"), sym("i"), 4]]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ],
                    [
                        sym("progn"),
                        [
                            sym("while"),
                            [sym("u<"), sym("i"), sym("nx")],
                            [
                                sym("let*"),
                                [
                                    [
                                        sym("v"),
                                        sym("i64"),
                                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lx"), [sym("*"), sym("i"), 4]]]
                                    ],
                                    [sym("nv"), sym("i64"), [sym("or"), [sym("shl"), sym("v"), sym("bs")], sym("carry")]]
                                ],
                                [
                                    sym("store"),
                                    sym("i32"),
                                    sym("lo"),
                                    [sym("*"), [sym("+"), sym("i"), sym("ws")], 4],
                                    [sym("trunc"), sym("i32"), sym("nv")]
                                ],
                                [sym("set!"), sym("carry"), [sym("shr"), sym("v"), [sym("-"), 32, sym("bs")]]],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i32"),
                            sym("lo"),
                            [sym("*"), [sym("+"), sym("nx"), sym("ws")], 4],
                            [sym("trunc"), sym("i32"), sym("carry")]
                        ]
                    ]
                ],
                [sym("tailcall"), "rt_big_norm", sym("out")]
            ]
        ],
        [
            sym("routine"),
            "rt_big_pow",
            [[sym("base"), sym("i64")], [sym("exp"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [
                    [sym("acc"), sym("val"), [sym("i64->val"), 8]],
                    [sym("b"), sym("val"), [sym("i64->val"), [sym("shl"), sym("base"), 3]]],
                    [sym("n"), sym("i64"), sym("exp")]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("n"), 0],
                    [sym("call-void"), "rt_w1n_sb_charge", 1],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("n"), 1], 0],
                        [sym("set!"), sym("acc"), [sym("call"), "rt_mul2", sym("acc"), sym("b")]]
                    ],
                    [sym("set!"), sym("n"), [sym("shr"), sym("n"), 1]],
                    [
                        sym("if"),
                        [sym(">"), sym("n"), 0],
                        [sym("set!"), sym("b"), [sym("call"), "rt_mul2", sym("b"), sym("b")]]
                    ]
                ],
                [sym("ret"), sym("acc")]
            ]
        ]
    ]

# Wave 1 numeric routines rt_f64_ldexp and rt_w1n_el_core_cold (part 6 of 10 of xa-air-rt-w1n-flt-routines).
# local
def xa_air_rt_w1n_flt_part_6():
    return [
        [
            sym("routine"),
            "rt_w1n_el_core_cold",
            [[sym("w0"), sym("i64")], [sym("q"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("lz"), sym("i64"), [sym("clz"), sym("w0")]],
                    [sym("w"), sym("i64"), [sym("shl"), sym("w0"), sym("lz")]],
                    [sym("exp2_base"), sym("i64"), 0],
                    [sym("elo"), sym("i64"), 0],
                    [sym("ehi"), sym("i64"), 0]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("q"), 0],
                    [
                        sym("let"),
                        [[sym("k"), sym("i64"), [sym("+"), [sym("shr"), [sym("*"), sym("q"), 1217359], 19], 1]]],
                        [
                            sym("set!"),
                            sym("exp2_base"),
                            [sym("+"), [sym("-"), [sym("+"), sym("k"), sym("q")], sym("lz")], 10]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("rlo"), sym("i64")], [sym("rhi"), sym("i64")]],
                            [sym("call"), "rt_w1n_ryu_ent_cold", sym("q"), 0],
                            [sym("set!"), sym("elo"), sym("rlo")],
                            [sym("set!"), sym("ehi"), sym("rhi")]
                        ]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("ae"), sym("i64"), [sym("-"), 0, sym("q")]],
                            [sym("k"), sym("i64"), [sym("+"), [sym("shr"), [sym("*"), sym("ae"), 1217359], 19], 1]]
                        ],
                        [
                            sym("set!"),
                            sym("exp2_base"),
                            [sym("-"), [sym("-"), [sym("-"), 11, sym("lz")], sym("ae")], sym("k")]
                        ],
                        [
                            sym("let-mv"),
                            [[sym("rlo"), sym("i64")], [sym("rhi"), sym("i64")]],
                            [sym("call"), "rt_w1n_ryu_ent_cold", sym("ae"), 1],
                            [sym("set!"), sym("elo"), sym("rlo")],
                            [sym("set!"), sym("ehi"), sym("rhi")]
                        ]
                    ]
                ],
                [
                    sym("let*"),
                    [
                        [sym("hi_w"), sym("i64"), [sym("or"), [sym("shl"), sym("ehi"), 3], [sym("shr"), sym("elo"), 61]]],
                        [sym("lo_w"), sym("i64"), [sym("shl"), sym("elo"), 3]],
                        [sym("p0_hi"), sym("i64"), [sym("umulh"), sym("w"), sym("lo_w")]],
                        [sym("p1_lo"), sym("i64"), [sym("*"), sym("w"), sym("hi_w")]],
                        [sym("p1_hi"), sym("i64"), [sym("umulh"), sym("w"), sym("hi_w")]],
                        [sym("mid_sum"), sym("i64"), [sym("+"), sym("p1_lo"), sym("p0_hi")]],
                        [sym("carry"), sym("i64"), [sym("select"), [sym("u<"), sym("mid_sum"), sym("p1_lo")], 1, 0]],
                        [sym("upper"), sym("i64"), [sym("+"), sym("p1_hi"), sym("carry")]],
                        [sym("u_low9"), sym("i64"), [sym("and"), sym("upper"), 511]]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("u_low9"), 511], [sym("u>="), sym("mid_sum"), -16]],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("u_low9"), 0], [sym("u<"), sym("mid_sum"), 16]],
                        [sym("ret"), -1]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("msb"), sym("i64"), [sym("shr"), sym("upper"), 63]],
                            [sym("bexp"), sym("i64"), [sym("+"), [sym("+"), sym("exp2_base"), sym("msb")], 1075]]
                        ],
                        [sym("if"), [sym("<="), sym("bexp"), 0], [sym("ret"), -1]],
                        [
                            sym("let*"),
                            [
                                [sym("mant"), sym("i64"), [sym("shr"), sym("upper"), [sym("+"), 9, sym("msb")]]],
                                [sym("half_bit"), sym("i64"), [sym("and"), sym("mant"), 1]]
                            ],
                            [sym("set!"), sym("mant"), [sym("shr"), [sym("+"), sym("mant"), sym("half_bit")], 1]],
                            [
                                sym("if"),
                                [sym("!="), [sym("shr"), sym("mant"), 53], 0],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1]],
                                    [sym("set!"), sym("bexp"), [sym("+"), sym("bexp"), 1]]
                                ]
                            ],
                            [sym("if"), [sym(">="), sym("bexp"), 2047], [sym("ret"), 9218868437227405312]],
                            [
                                sym("ret"),
                                [sym("or"), [sym("shl"), sym("bexp"), 52], [sym("and"), sym("mant"), 4503599627370495]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_f64_ldexp",
            [[sym("x_in"), sym("f64")], [sym("k_in"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("x"), sym("f64"), sym("x_in")],
                    [sym("k"), sym("i64"), sym("k_in")],
                    [sym("two64"), sym("f64"), [sym("bits->f64"), 4895412794951729152]],
                    [sym("two"), sym("f64"), [sym("bits->f64"), 4611686018427387904]]
                ],
                [
                    sym("while"),
                    [sym(">="), sym("k"), 64],
                    [sym("set!"), sym("x"), [sym("fdiv"), sym("x"), sym("two64")]],
                    [sym("set!"), sym("k"), [sym("-"), sym("k"), 64]]
                ],
                [
                    sym("while"),
                    [sym(">="), sym("k"), 1],
                    [sym("set!"), sym("x"), [sym("fdiv"), sym("x"), sym("two")]],
                    [sym("set!"), sym("k"), [sym("-"), sym("k"), 1]]
                ],
                [
                    sym("while"),
                    [sym("<="), sym("k"), -64],
                    [sym("set!"), sym("x"), [sym("fmul"), sym("x"), sym("two64")]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 64]]
                ],
                [
                    sym("while"),
                    [sym("<="), sym("k"), -1],
                    [sym("set!"), sym("x"), [sym("fmul"), sym("x"), sym("two")]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                ],
                [sym("ret"), sym("x")]
            ]
        ]
    ]

# Wave 1 numeric routines rt_f64_parse_exact (part 7 of 10 of xa-air-rt-w1n-flt-routines).
# local
def xa_air_rt_w1n_flt_part_7():
    return [
        [
            sym("routine"),
            "rt_f64_parse_exact",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [
                sym("let*"),
                [
                    [sym("os0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2]],
                    [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os0")], 8]],
                    [sym("sp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("os0"), 16]]],
                    [sym("i"), sym("i64"), 0],
                    [sym("neg"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("slen")],
                    [
                        sym("let"),
                        [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp0"), sym("i")]]]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("c"), 32],
                                [sym("=="), sym("c"), 10],
                                [sym("=="), sym("c"), 9],
                                [sym("=="), sym("c"), 13]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                            [sym("break")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("i"), sym("slen")],
                    [
                        sym("let"),
                        [[sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp0"), sym("i")]]]],
                        [
                            sym("if"),
                            [sym("=="), sym("c0"), 45],
                            [sym("progn"), [sym("set!"), sym("neg"), 1], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]],
                            [sym("if"), [sym("=="), sym("c0"), 43], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("sig"), sym("i64"), 0],
                        [sym("frac_len"), sym("i64"), 0],
                        [sym("saw_nz"), sym("i64"), 0],
                        [sym("saw_digit"), sym("i64"), 0],
                        [sym("sticky_800"), sym("i64"), 0],
                        [sym("j"), sym("i64"), sym("i")]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("j"), sym("slen")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("d"),
                                    sym("i64"),
                                    [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp0"), sym("j")]], 48]
                                ]
                            ],
                            [sym("if"), [sym("or"), [sym("<"), sym("d"), 0], [sym(">"), sym("d"), 9]], [sym("break")]],
                            [sym("set!"), sym("saw_digit"), 1],
                            [
                                sym("if"),
                                [sym("or"), [sym("!="), sym("saw_nz"), 0], [sym("!="), sym("d"), 0]],
                                [
                                    sym("progn"),
                                    [sym("set!"), sym("saw_nz"), 1],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("sig"), 800],
                                        [sym("if"), [sym("!="), sym("d"), 0], [sym("set!"), sym("sticky_800"), 1]]
                                    ],
                                    [sym("set!"), sym("sig"), [sym("+"), sym("sig"), 1]]
                                ]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("<"), sym("j"), sym("slen")],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp0"), sym("j")]], 46]
                        ],
                        [
                            sym("progn"),
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]],
                            [
                                sym("while"),
                                [sym("<"), sym("j"), sym("slen")],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("d"),
                                            sym("i64"),
                                            [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp0"), sym("j")]], 48]
                                        ]
                                    ],
                                    [sym("if"), [sym("or"), [sym("<"), sym("d"), 0], [sym(">"), sym("d"), 9]], [sym("break")]],
                                    [sym("set!"), sym("saw_digit"), 1],
                                    [sym("set!"), sym("frac_len"), [sym("+"), sym("frac_len"), 1]],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("!="), sym("saw_nz"), 0], [sym("!="), sym("d"), 0]],
                                        [
                                            sym("progn"),
                                            [sym("set!"), sym("saw_nz"), 1],
                                            [
                                                sym("if"),
                                                [sym(">="), sym("sig"), 800],
                                                [sym("if"), [sym("!="), sym("d"), 0], [sym("set!"), sym("sticky_800"), 1]]
                                            ],
                                            [sym("set!"), sym("sig"), [sym("+"), sym("sig"), 1]]
                                        ]
                                    ],
                                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("let"),
                        [
                            [
                                sym("e_val"),
                                sym("i64"),
                                [sym("call"), "rt_w1n_scan_dec_exp", [sym("+"), sym("os0"), 16], sym("slen"), sym("j")]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("saw_nz"), 0],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("z_neg"),
                                        sym("i64"),
                                        [sym("if"), [sym("and"), [sym("!="), sym("neg"), 0], [sym("!="), sym("saw_digit"), 0]], 1, 0]
                                    ]
                                ],
                                [
                                    sym("tailcall"),
                                    "rt_f64_box",
                                    [sym("bits->f64"), [sym("if"), [sym("!="), sym("z_neg"), 0], -9223372036854775808, 0]]
                                ]
                            ]
                        ],
                        [
                            sym("let*"),
                            [
                                [sym("keep_sig"), sym("i64"), [sym("if"), [sym(">"), sym("sig"), 800], 801, sym("sig")]],
                                [sym("e"), sym("i64"), [sym("-"), sym("e_val"), sym("frac_len")]],
                                [
                                    sym("e_adj"),
                                    sym("i64"),
                                    [
                                        sym("if"),
                                        [sym(">"), sym("sig"), 800],
                                        [sym("+"), sym("e"), [sym("-"), sym("sig"), 801]],
                                        sym("e")
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym(">="), [sym("+"), [sym("-"), sym("keep_sig"), 1], sym("e_adj")], 309],
                                [
                                    sym("tailcall"),
                                    "rt_f64_box",
                                    [
                                        sym("bits->f64"),
                                        [
                                            sym("if"),
                                            [sym("!="), sym("neg"), 0],
                                            [sym("xor"), 9218868437227405312, -9223372036854775808],
                                            9218868437227405312
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("keep_sig"), sym("e_adj")], -326],
                                [
                                    sym("tailcall"),
                                    "rt_f64_box",
                                    [sym("bits->f64"), [sym("if"), [sym("!="), sym("neg"), 0], -9223372036854775808, 0]]
                                ]
                            ],
                            [
                                sym("let*"),
                                [
                                    [sym("digbuf"), sym("val"), [sym("call"), "rt_str_alloc", sym("keep_sig")]],
                                    [
                                        sym("sp"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2], 16]]
                                    ],
                                    [
                                        sym("dp"),
                                        sym("ptr"),
                                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("digbuf")], 2], 16]]
                                    ],
                                    [sym("k"), sym("i64"), sym("i")],
                                    [sym("wp"), sym("i64"), 0],
                                    [sym("nz2"), sym("i64"), 0],
                                    [sym("max_fill"), sym("i64"), [sym("if"), [sym(">"), sym("sig"), 800], 800, sym("sig")]]
                                ],
                                [
                                    sym("while"),
                                    [sym("and"), [sym("<"), sym("k"), sym("slen")], [sym("<"), sym("wp"), sym("max_fill")]],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("d"),
                                                sym("i64"),
                                                [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("k")]], 48]
                                            ]
                                        ],
                                        [sym("if"), [sym("or"), [sym("<"), sym("d"), 0], [sym(">"), sym("d"), 9]], [sym("break")]],
                                        [
                                            sym("if"),
                                            [sym("or"), [sym("!="), sym("nz2"), 0], [sym("!="), sym("d"), 0]],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("nz2"), 1],
                                                [sym("store"), sym("i8"), sym("dp"), sym("wp"), [sym("trunc"), sym("i8"), [sym("+"), sym("d"), 48]]],
                                                [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1]]
                                            ]
                                        ],
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym("<"), sym("k"), sym("slen")],
                                        [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("k")]], 46],
                                        [sym("<"), sym("wp"), sym("max_fill")]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]],
                                        [
                                            sym("while"),
                                            [sym("and"), [sym("<"), sym("k"), sym("slen")], [sym("<"), sym("wp"), sym("max_fill")]],
                                            [
                                                sym("let"),
                                                [
                                                    [
                                                        sym("d"),
                                                        sym("i64"),
                                                        [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("k")]], 48]
                                                    ]
                                                ],
                                                [sym("if"), [sym("or"), [sym("<"), sym("d"), 0], [sym(">"), sym("d"), 9]], [sym("break")]],
                                                [
                                                    sym("if"),
                                                    [sym("or"), [sym("!="), sym("nz2"), 0], [sym("!="), sym("d"), 0]],
                                                    [
                                                        sym("progn"),
                                                        [sym("set!"), sym("nz2"), 1],
                                                        [sym("store"), sym("i8"), sym("dp"), sym("wp"), [sym("trunc"), sym("i8"), [sym("+"), sym("d"), 48]]],
                                                        [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1]]
                                                    ]
                                                ],
                                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1]]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym(">"), sym("sig"), 800],
                                    [
                                        sym("store"),
                                        sym("i8"),
                                        sym("dp"),
                                        800,
                                        [sym("trunc"), sym("i8"), [sym("if"), [sym("!="), sym("sticky_800"), 0], 49, 48]]
                                    ]
                                ],
                                [
                                    sym("let*"),
                                    [
                                        [sym("dval"), sym("val"), [sym("call"), "rt_b_string_to_number", sym("digbuf")]],
                                        [sym("num"), sym("val"), sym("dval")],
                                        [sym("den"), sym("val"), [sym("i64->val"), 8]]
                                    ],
                                    [
                                        sym("if"),
                                        [sym(">="), sym("e_adj"), 0],
                                        [
                                            sym("let"),
                                            [[sym("p10"), sym("val"), [sym("call"), "rt_big_pow", 10, sym("e_adj")]]],
                                            [sym("set!"), sym("num"), [sym("call"), "rt_mul2", sym("dval"), sym("p10")]]
                                        ],
                                        [sym("set!"), sym("den"), [sym("call"), "rt_big_pow", 10, [sym("-"), 0, sym("e_adj")]]]
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [sym("bl_n"), sym("i64"), [sym("call"), "rt_big_bitlen", sym("num")]],
                                            [sym("bl_d"), sym("i64"), [sym("call"), "rt_big_bitlen", sym("den")]],
                                            [sym("k0"), sym("i64"), [sym("-"), 52, [sym("-"), sym("bl_n"), sym("bl_d")]]],
                                            [sym("nn"), sym("val"), sym("num")],
                                            [sym("dd"), sym("val"), sym("den")]
                                        ],
                                        [
                                            sym("if"),
                                            [sym(">="), sym("k0"), 0],
                                            [sym("set!"), sym("nn"), [sym("call"), "rt_big_shl", sym("num"), sym("k0")]],
                                            [sym("set!"), sym("dd"), [sym("call"), "rt_big_shl", sym("den"), [sym("-"), 0, sym("k0")]]]
                                        ],
                                        [
                                            sym("let*"),
                                            [
                                                [sym("q0"), sym("val"), [sym("call"), "rt_div2", sym("nn"), sym("dd")]],
                                                [
                                                    sym("k1"),
                                                    sym("i64"),
                                                    [
                                                        sym("if"),
                                                        [
                                                            sym("<"),
                                                            [sym("call"), "rt_cmp", sym("q0"), [sym("i64->val"), [sym("shl"), 4503599627370496, 3]]],
                                                            0
                                                        ],
                                                        [sym("+"), sym("k0"), 1],
                                                        sym("k0")
                                                    ]
                                                ],
                                                [sym("kf"), sym("i64"), [sym("if"), [sym(">"), sym("k1"), 1074], 1074, sym("k1")]],
                                                [sym("nn2"), sym("val"), sym("num")],
                                                [sym("dd2"), sym("val"), sym("den")]
                                            ],
                                            [
                                                sym("if"),
                                                [sym(">="), sym("kf"), 0],
                                                [sym("set!"), sym("nn2"), [sym("call"), "rt_big_shl", sym("num"), sym("kf")]],
                                                [sym("set!"), sym("dd2"), [sym("call"), "rt_big_shl", sym("den"), [sym("-"), 0, sym("kf")]]]
                                            ],
                                            [
                                                sym("let*"),
                                                [
                                                    [sym("q"), sym("val"), [sym("call"), "rt_div2", sym("nn2"), sym("dd2")]],
                                                    [sym("rem"), sym("val"), [sym("call"), "rt_mod2", sym("nn2"), sym("dd2")]],
                                                    [sym("r2"), sym("val"), [sym("call"), "rt_mul2", sym("rem"), [sym("i64->val"), 16]]],
                                                    [sym("c"), sym("i64"), [sym("call"), "rt_cmp", sym("r2"), sym("dd2")]]
                                                ],
                                                [
                                                    sym("if"),
                                                    [
                                                        sym("or"),
                                                        [sym(">"), sym("c"), 0],
                                                        [
                                                            sym("and"),
                                                            [sym("=="), sym("c"), 0],
                                                            [sym("!="), [sym("and"), [sym("call"), "rt_val_to_i64", sym("q")], 1], 0]
                                                        ]
                                                    ],
                                                    [sym("set!"), sym("q"), [sym("call"), "rt_add2", sym("q"), [sym("i64->val"), 8]]]
                                                ],
                                                [
                                                    sym("let*"),
                                                    [
                                                        [sym("qi"), sym("i64"), [sym("call"), "rt_val_to_i64", sym("q")]],
                                                        [sym("bl_q"), sym("i64"), [sym("-"), 64, [sym("clz"), sym("qi")]]],
                                                        [
                                                            sym("res"),
                                                            sym("f64"),
                                                            [
                                                                sym("if"),
                                                                [sym(">"), [sym("-"), sym("bl_q"), sym("kf")], 1024],
                                                                [sym("bits->f64"), 9218868437227405312],
                                                                [sym("call"), "rt_f64_ldexp", [sym("i64->f64"), sym("qi")], sym("kf")]
                                                            ]
                                                        ],
                                                        [sym("rbits"), sym("i64"), [sym("f64->bits"), sym("res")]]
                                                    ],
                                                    [
                                                        sym("if"),
                                                        [sym("!="), sym("neg"), 0],
                                                        [sym("set!"), sym("rbits"), [sym("xor"), sym("rbits"), -9223372036854775808]]
                                                    ],
                                                    [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), sym("rbits")]]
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

# Returns the optional e/E exponent step of rt_f64_parse_fast_raw, spliced into it: at most four exponent digits, else tailcall general.
# local
def xa_air_rt_w1n_parse_fast_exp_step():
    return [
        sym("if"),
        [sym("<"), sym("i"), sym("slen")],
        [
            sym("if"),
            [
                sym("=="),
                [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 32],
                101
            ],
            [
                sym("let"),
                [[sym("e_neg"), sym("i64"), 0], [sym("e_val"), sym("i64"), 0], [sym("e_dig"), sym("i64"), 0]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                [
                    sym("if"),
                    [sym("<"), sym("i"), sym("slen")],
                    [
                        sym("let"),
                        [[sym("ce1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]]]],
                        [
                            sym("if"),
                            [sym("=="), sym("ce1"), 45],
                            [sym("progn"), [sym("set!"), sym("e_neg"), 1], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]],
                            [sym("if"), [sym("=="), sym("ce1"), 43], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]]
                        ]
                    ]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("slen")],
                    [
                        sym("let"),
                        [
                            [
                                sym("d"),
                                sym("i64"),
                                [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48]
                            ]
                        ],
                        [sym("if"), [sym("u>="), sym("d"), 10], [sym("break")]],
                        [
                            sym("if"),
                            [sym(">="), sym("e_dig"), 4],
                            [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]
                        ],
                        [sym("set!"), sym("e_val"), [sym("+"), [sym("*"), sym("e_val"), 10], sym("d")]],
                        [sym("set!"), sym("e_dig"), [sym("+"), sym("e_dig"), 1]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("e_dig"), 0],
                    [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")],
                    [
                        sym("set!"),
                        sym("exp"),
                        [
                            sym("+"),
                            sym("exp"),
                            [sym("select"), [sym("!="), sym("e_neg"), 0], [sym("-"), 0, sym("e_val")], sym("e_val")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Wave 1 numeric routines rt_f64_parse_fast_raw (part 8 of 10 of xa-air-rt-w1n-flt-routines).
# local
def xa_air_rt_w1n_flt_part_8():
    return [[sym("routine"), "rt_f64_parse_fast_raw", [[sym("s"), sym("val")], [sym("slen"), sym("i64")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("or"), [sym("<="), sym("slen"), 0], [sym(">"), sym("slen"), 32]], [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]], [sym("let*"), [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 14]]], [sym("first"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0]]], [sym("is_d0"), sym("i64"), [sym("select"), [sym("u<"), [sym("-"), sym("first"), 48], 10], 1, 0]]], [sym("if"), [sym("or"), [sym("!="), sym("is_d0"), 0], [sym("=="), sym("first"), 45], [sym("=="), sym("first"), 43]], [sym("let"), [[sym("i"), sym("i64"), [sym("select"), [sym("!="), sym("is_d0"), 0], 0, 1]], [sym("w"), sym("i64"), 0], [sym("sig"), sym("i64"), 0], [sym("saw_digit"), sym("i64"), 0], [sym("exp"), sym("i64"), 0], [sym("in_frac"), sym("i64"), 0]], [sym("if"), [sym("<"), sym("i"), sym("slen")], [sym("progn"), [sym("let"), [[sym("d0"), sym("i64"), [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48]]], [sym("if"), [sym("and"), [sym("u<"), sym("d0"), 10], [sym("<"), [sym("+"), sym("i"), 1], sym("slen")], [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), [sym("+"), sym("i"), 1]]], 46]], [sym("progn"), [sym("set!"), sym("saw_digit"), 1], [sym("set!"), sym("w"), sym("d0")], [sym("set!"), sym("sig"), [sym("select"), [sym("!="), sym("d0"), 0], 1, 0]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 2]], [sym("set!"), sym("in_frac"), 1]], [sym("progn"), [sym("while"), [sym("and"), [sym("<"), sym("i"), sym("slen")], [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48]], [sym("set!"), sym("saw_digit"), 1], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]], [sym("while"), [sym("and"), [sym("<="), [sym("+"), sym("i"), 8], sym("slen")], [sym("<="), sym("sig"), 11]], [sym("let"), [[sym("v0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("p"), sym("i")], 3472328296227680304]]], [sym("if"), [sym("!="), [sym("and"), [sym("or"), sym("v0"), [sym("+"), sym("v0"), 434041037028460038]], -1085102592571150096], 0], [sym("break")]], [sym("let*"), [[sym("v1"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("v0"), 2561], 8], 71777214294589695]], [sym("v2"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("v1"), 6553601], 16], 281470681808895]], [sym("d8"), sym("i64"), [sym("shr"), [sym("*"), sym("v2"), 42949672960001], 32]]], [sym("set!"), sym("saw_digit"), 1], [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 100000000], sym("d8")]], [sym("set!"), sym("sig"), [sym("+"), sym("sig"), 8]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]]]], [sym("while"), [sym("<"), sym("i"), sym("slen")], [sym("let"), [[sym("d"), sym("i64"), [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48]]], [sym("if"), [sym("u>="), sym("d"), 10], [sym("break")]], [sym("set!"), sym("saw_digit"), 1], [sym("if"), [sym(">="), sym("sig"), 19], [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]], [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 10], sym("d")]], [sym("set!"), sym("sig"), [sym("+"), sym("sig"), 1]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]]], [sym("if"), [sym("and"), [sym("<"), sym("i"), sym("slen")], [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 46]], [sym("progn"), [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]], [sym("set!"), sym("in_frac"), 1]]]]]], [sym("if"), [sym("!="), sym("in_frac"), 0], [sym("let"), [[sym("frac_start"), sym("i64"), sym("i")]], [sym("if"), [sym("=="), sym("sig"), 0], [sym("while"), [sym("and"), [sym("<"), sym("i"), sym("slen")], [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48]], [sym("set!"), sym("saw_digit"), 1], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]]], [sym("let"), [[sym("sig_rem"), sym("i64"), [sym("-"), 19, sym("sig")]]], [sym("while"), [sym("and"), [sym("<="), [sym("+"), sym("i"), 8], sym("slen")], [sym(">="), sym("sig_rem"), 8]], [sym("let"), [[sym("v0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("p"), sym("i")], 3472328296227680304]]], [sym("if"), [sym("!="), [sym("and"), [sym("or"), sym("v0"), [sym("+"), sym("v0"), 434041037028460038]], -1085102592571150096], 0], [sym("break")]], [sym("let*"), [[sym("v1"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("v0"), 2561], 8], 71777214294589695]], [sym("v2"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("v1"), 6553601], 16], 281470681808895]], [sym("d8"), sym("i64"), [sym("shr"), [sym("*"), sym("v2"), 42949672960001], 32]]], [sym("set!"), sym("saw_digit"), 1], [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 100000000], sym("d8")]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]], [sym("set!"), sym("sig_rem"), [sym("-"), sym("sig_rem"), 8]]]]], [sym("if"), [sym("and"), [sym("<="), [sym("+"), sym("i"), 4], sym("slen")], [sym(">="), sym("sig_rem"), 4]], [sym("let*"), [[sym("ch4"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), sym("i")]]], [sym("mask4"), sym("i64"), 4042322160], [sym("ascii4"), sym("i64"), 808464432]], [sym("if"), [sym("=="), [sym("or"), [sym("xor"), [sym("and"), sym("ch4"), sym("mask4")], sym("ascii4")], [sym("xor"), [sym("and"), [sym("+"), sym("ch4"), 101058054], sym("mask4")], sym("ascii4")]], 0], [sym("let*"), [[sym("v0"), sym("i64"), [sym("and"), sym("ch4"), 252645135]], [sym("v1"), sym("i64"), [sym("+"), [sym("*"), [sym("and"), sym("v0"), 16711935], 10], [sym("and"), [sym("shr"), sym("v0"), 8], 16711935]]], [sym("d4"), sym("i64"), [sym("+"), [sym("*"), [sym("and"), sym("v1"), 65535], 100], [sym("shr"), sym("v1"), 16]]]], [sym("set!"), sym("saw_digit"), 1], [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 10000], sym("d4")]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 4]], [sym("set!"), sym("sig_rem"), [sym("-"), sym("sig_rem"), 4]]]]]], [sym("while"), [sym("<"), sym("i"), sym("slen")], [sym("let"), [[sym("d"), sym("i64"), [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48]]], [sym("if"), [sym("u>="), sym("d"), 10], [sym("break")]], [sym("set!"), sym("saw_digit"), 1], [sym("if"), [sym("<="), sym("sig_rem"), 0], [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]], [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 10], sym("d")]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]], [sym("set!"), sym("sig_rem"), [sym("-"), sym("sig_rem"), 1]]]], [sym("set!"), sym("exp"), [sym("-"), sym("frac_start"), sym("i")]]]]], xa_air_rt_w1n_parse_fast_exp_step(), [sym("if"), [sym("and"), [sym("=="), sym("i"), sym("slen")], [sym("!="), sym("saw_digit"), 0]], [sym("let"), [[sym("neg"), sym("i64"), [sym("select"), [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0]], 45], -9223372036854775808, 0]]], [sym("if"), [sym("=="), sym("w"), 0], [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), sym("neg")]]], [sym("if"), [sym("and"), [sym("u<="), sym("w"), 9007199254740992], [sym("u<="), [sym("+"), sym("exp"), 22], 44]], [sym("let"), [[sym("f"), sym("f64"), [sym("i64->f64"), sym("w")]]], [sym("if"), [sym(">"), sym("exp"), 0], [sym("set!"), sym("f"), [sym("fmul"), sym("f"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_f64_pow10"]]], sym("exp"), 8, 0]]], [sym("if"), [sym("<"), sym("exp"), 0], [sym("set!"), sym("f"), [sym("fdiv"), sym("f"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_f64_pow10"]]], [sym("-"), 0, sym("exp")], 8, 0]]]]], [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), [sym("or"), [sym("f64->bits"), sym("f")], sym("neg")]]]]], [sym("if"), [sym("and"), [sym(">="), sym("exp"), -342], [sym("<="), sym("exp"), 308]], [sym("tailcall"), "rt_w1n_f64_parse_el", sym("s"), sym("w"), sym("exp"), sym("neg")]]]]]]]]], [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]]]

# Wave 1 numeric routines rt_w1n_f64_parse_general (part 9 of 10 of xa-air-rt-w1n-flt-routines).
# local
def xa_air_rt_w1n_flt_part_9():
    return [
        [
            sym("routine"),
            "rt_w1n_f64_parse_general",
            [[sym("s"), sym("val")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 14]]],
                    [sym("i"), sym("i64"), 0],
                    [sym("neg"), sym("i64"), 0],
                    [sym("saw_digit"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), sym("slen")],
                    [
                        sym("let"),
                        [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
                        [sym("if"), [sym(">"), sym("c"), 32], [sym("break")]],
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("c"), 32],
                                [sym("=="), sym("c"), 10],
                                [sym("=="), sym("c"), 9],
                                [sym("=="), sym("c"), 13]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                            [sym("break")]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">="), sym("i"), sym("slen")],
                    [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), 0]]
                ],
                [
                    sym("let"),
                    [[sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
                    [
                        sym("if"),
                        [sym("=="), sym("c0"), 45],
                        [sym("progn"), [sym("set!"), sym("neg"), 1], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]],
                        [sym("if"), [sym("=="), sym("c0"), 43], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]]
                    ]
                ],
                [
                    sym("if"),
                    [sym(">="), [sym("-"), sym("slen"), sym("i")], 3],
                    [
                        sym("let"),
                        [[sym("c0n"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
                        [
                            sym("if"),
                            [sym("and"), [sym("u>="), [sym("-"), sym("c0n"), 48], 10], [sym("!="), sym("c0n"), 46]],
                            [
                                sym("let"),
                                [
                                    [sym("c1"), sym("i64"), [sym("or"), sym("c0n"), 32]],
                                    [
                                        sym("c2"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("i"), 1]]],
                                            32
                                        ]
                                    ],
                                    [
                                        sym("c3"),
                                        sym("i64"),
                                        [
                                            sym("or"),
                                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("i"), 2]]],
                                            32
                                        ]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("c1"), 110], [sym("=="), sym("c2"), 97], [sym("=="), sym("c3"), 110]],
                                    [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), 9221120237041090560]]
                                ],
                                [
                                    sym("if"),
                                    [sym("and"), [sym("=="), sym("c1"), 105], [sym("=="), sym("c2"), 110], [sym("=="), sym("c3"), 102]],
                                    [
                                        sym("tailcall"),
                                        "rt_f64_box",
                                        [
                                            sym("bits->f64"),
                                            [
                                                sym("if"),
                                                [sym("!="), sym("neg"), 0],
                                                [sym("xor"), 9218868437227405312, -9223372036854775808],
                                                9218868437227405312
                                            ]
                                        ]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("let"),
                    [
                        [sym("mant"), sym("i64"), 0],
                        [sym("sig_cnt"), sym("i64"), 0],
                        [sym("dec_exp"), sym("i64"), 0],
                        [sym("trunc_f"), sym("i64"), 0]
                    ],
                    [
                        sym("while"),
                        [sym("<"), sym("i"), sym("slen")],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym(">"), sym("sig_cnt"), 0],
                                [sym("<="), sym("sig_cnt"), 11],
                                [sym("<="), [sym("+"), sym("i"), 8], sym("slen")]
                            ],
                            [
                                sym("let"),
                                [
                                    [
                                        sym("v0"),
                                        sym("i64"),
                                        [sym("xor"), [sym("load"), sym("i64"), sym("sp"), sym("i")], 3472328296227680304]
                                    ]
                                ],
                                [
                                    sym("if"),
                                    [
                                        sym("=="),
                                        [
                                            sym("and"),
                                            [sym("or"), sym("v0"), [sym("+"), sym("v0"), 434041037028460038]],
                                            -1085102592571150096
                                        ],
                                        0
                                    ],
                                    [
                                        sym("let*"),
                                        [
                                            [
                                                sym("v1"),
                                                sym("i64"),
                                                [sym("and"), [sym("shr"), [sym("*"), sym("v0"), 2561], 8], 71777214294589695]
                                            ],
                                            [
                                                sym("v2"),
                                                sym("i64"),
                                                [sym("and"), [sym("shr"), [sym("*"), sym("v1"), 6553601], 16], 281470681808895]
                                            ],
                                            [sym("d8"), sym("i64"), [sym("shr"), [sym("*"), sym("v2"), 42949672960001], 32]]
                                        ],
                                        [sym("set!"), sym("mant"), [sym("+"), [sym("*"), sym("mant"), 100000000], sym("d8")]],
                                        [sym("set!"), sym("sig_cnt"), [sym("+"), sym("sig_cnt"), 8]],
                                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]],
                                        [sym("continue")]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("d"),
                                    sym("i64"),
                                    [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                ]
                            ],
                            [sym("if"), [sym("u>="), sym("d"), 10], [sym("break")]],
                            [sym("set!"), sym("saw_digit"), 1],
                            [
                                sym("if"),
                                [sym("or"), [sym("!="), sym("sig_cnt"), 0], [sym("!="), sym("d"), 0]],
                                [
                                    sym("if"),
                                    [sym("<"), sym("sig_cnt"), 19],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("mant"), [sym("+"), [sym("*"), sym("mant"), 10], sym("d")]],
                                        [sym("set!"), sym("sig_cnt"), [sym("+"), sym("sig_cnt"), 1]]
                                    ],
                                    [
                                        sym("progn"),
                                        [sym("set!"), sym("dec_exp"), [sym("+"), sym("dec_exp"), 1]],
                                        [sym("if"), [sym("!="), sym("d"), 0], [sym("set!"), sym("trunc_f"), 1]]
                                    ]
                                ]
                            ],
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("<"), sym("i"), sym("slen")],
                            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 46]
                        ],
                        [
                            sym("progn"),
                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                            [
                                sym("while"),
                                [sym("<"), sym("i"), sym("slen")],
                                [
                                    sym("if"),
                                    [
                                        sym("and"),
                                        [sym(">"), sym("sig_cnt"), 0],
                                        [sym("<="), sym("sig_cnt"), 11],
                                        [sym("<="), [sym("+"), sym("i"), 8], sym("slen")]
                                    ],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("v0"),
                                                sym("i64"),
                                                [sym("xor"), [sym("load"), sym("i64"), sym("sp"), sym("i")], 3472328296227680304]
                                            ]
                                        ],
                                        [
                                            sym("if"),
                                            [
                                                sym("=="),
                                                [
                                                    sym("and"),
                                                    [sym("or"), sym("v0"), [sym("+"), sym("v0"), 434041037028460038]],
                                                    -1085102592571150096
                                                ],
                                                0
                                            ],
                                            [
                                                sym("let*"),
                                                [
                                                    [
                                                        sym("v1"),
                                                        sym("i64"),
                                                        [sym("and"), [sym("shr"), [sym("*"), sym("v0"), 2561], 8], 71777214294589695]
                                                    ],
                                                    [
                                                        sym("v2"),
                                                        sym("i64"),
                                                        [sym("and"), [sym("shr"), [sym("*"), sym("v1"), 6553601], 16], 281470681808895]
                                                    ],
                                                    [sym("d8"), sym("i64"), [sym("shr"), [sym("*"), sym("v2"), 42949672960001], 32]]
                                                ],
                                                [sym("set!"), sym("saw_digit"), 1],
                                                [sym("set!"), sym("mant"), [sym("+"), [sym("*"), sym("mant"), 100000000], sym("d8")]],
                                                [sym("set!"), sym("sig_cnt"), [sym("+"), sym("sig_cnt"), 8]],
                                                [sym("set!"), sym("dec_exp"), [sym("-"), sym("dec_exp"), 8]],
                                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]],
                                                [sym("continue")]
                                            ]
                                        ]
                                    ]
                                ],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("d"),
                                            sym("i64"),
                                            [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                        ]
                                    ],
                                    [sym("if"), [sym("u>="), sym("d"), 10], [sym("break")]],
                                    [sym("set!"), sym("saw_digit"), 1],
                                    [
                                        sym("if"),
                                        [sym("or"), [sym("!="), sym("sig_cnt"), 0], [sym("!="), sym("d"), 0]],
                                        [
                                            sym("if"),
                                            [sym("<"), sym("sig_cnt"), 19],
                                            [
                                                sym("progn"),
                                                [sym("set!"), sym("mant"), [sym("+"), [sym("*"), sym("mant"), 10], sym("d")]],
                                                [sym("set!"), sym("sig_cnt"), [sym("+"), sym("sig_cnt"), 1]],
                                                [sym("set!"), sym("dec_exp"), [sym("-"), sym("dec_exp"), 1]]
                                            ],
                                            [sym("if"), [sym("!="), sym("d"), 0], [sym("set!"), sym("trunc_f"), 1]]
                                        ],
                                        [sym("set!"), sym("dec_exp"), [sym("-"), sym("dec_exp"), 1]]
                                    ],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("i"), sym("slen")],
                        [
                            sym("let"),
                            [[sym("ce"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("ce"), 101], [sym("=="), sym("ce"), 69]],
                                [
                                    sym("let"),
                                    [[sym("e_neg"), sym("i64"), 0], [sym("e_val"), sym("i64"), 0]],
                                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]],
                                    [
                                        sym("if"),
                                        [sym("<"), sym("i"), sym("slen")],
                                        [
                                            sym("let"),
                                            [[sym("ce1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
                                            [
                                                sym("if"),
                                                [sym("=="), sym("ce1"), 45],
                                                [sym("progn"), [sym("set!"), sym("e_neg"), 1], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]],
                                                [sym("if"), [sym("=="), sym("ce1"), 43], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]]
                                            ]
                                        ]
                                    ],
                                    [
                                        sym("while"),
                                        [sym("<"), sym("i"), sym("slen")],
                                        [
                                            sym("let"),
                                            [
                                                [
                                                    sym("d"),
                                                    sym("i64"),
                                                    [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 48]
                                                ]
                                            ],
                                            [sym("if"), [sym("u>="), sym("d"), 10], [sym("break")]],
                                            [
                                                sym("if"),
                                                [sym("<="), sym("e_val"), 100000000000000],
                                                [sym("set!"), sym("e_val"), [sym("+"), [sym("*"), sym("e_val"), 10], sym("d")]]
                                            ],
                                            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                                        ]
                                    ],
                                    [sym("if"), [sym("!="), sym("e_neg"), 0], [sym("set!"), sym("e_val"), [sym("-"), 0, sym("e_val")]]],
                                    [sym("set!"), sym("dec_exp"), [sym("+"), sym("dec_exp"), sym("e_val")]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("=="), sym("mant"), 0],
                        [
                            sym("let"),
                            [
                                [
                                    sym("z_neg"),
                                    sym("i64"),
                                    [sym("if"), [sym("and"), [sym("!="), sym("neg"), 0], [sym("!="), sym("saw_digit"), 0]], 1, 0]
                                ]
                            ],
                            [
                                sym("tailcall"),
                                "rt_f64_box",
                                [sym("bits->f64"), [sym("if"), [sym("!="), sym("z_neg"), 0], -9223372036854775808, 0]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("<="), sym("sig_cnt"), 15],
                            [sym("<="), sym("dec_exp"), 22],
                            [sym(">="), sym("dec_exp"), -22]
                        ],
                        [
                            sym("let"),
                            [[sym("f"), sym("f64"), [sym("i64->f64"), sym("mant")]]],
                            [
                                sym("if"),
                                [sym(">"), sym("dec_exp"), 0],
                                [
                                    sym("let"),
                                    [
                                        [
                                            sym("p"),
                                            sym("f64"),
                                            [
                                                sym("loadx"),
                                                sym("f64"),
                                                [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_f64_pow10"]]],
                                                sym("dec_exp"),
                                                8,
                                                0
                                            ]
                                        ]
                                    ],
                                    [sym("set!"), sym("f"), [sym("fmul"), sym("f"), sym("p")]]
                                ],
                                [
                                    sym("if"),
                                    [sym("<"), sym("dec_exp"), 0],
                                    [
                                        sym("let"),
                                        [
                                            [
                                                sym("p"),
                                                sym("f64"),
                                                [
                                                    sym("loadx"),
                                                    sym("f64"),
                                                    [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_f64_pow10"]]],
                                                    [sym("-"), 0, sym("dec_exp")],
                                                    8,
                                                    0
                                                ]
                                            ]
                                        ],
                                        [sym("set!"), sym("f"), [sym("fdiv"), sym("f"), sym("p")]]
                                    ]
                                ]
                            ],
                            [
                                sym("let"),
                                [[sym("fb"), sym("i64"), [sym("f64->bits"), sym("f")]]],
                                [
                                    sym("if"),
                                    [sym("!="), sym("neg"), 0],
                                    [sym("set!"), sym("fb"), [sym("xor"), sym("fb"), -9223372036854775808]]
                                ],
                                [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), sym("fb")]]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("dec_exp"), 308],
                        [
                            sym("tailcall"),
                            "rt_f64_box",
                            [
                                sym("bits->f64"),
                                [
                                    sym("if"),
                                    [sym("!="), sym("neg"), 0],
                                    [sym("xor"), 9218868437227405312, -9223372036854775808],
                                    9218868437227405312
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("<"), sym("dec_exp"), -342],
                        [
                            sym("tailcall"),
                            "rt_f64_box",
                            [sym("bits->f64"), [sym("if"), [sym("!="), sym("neg"), 0], -9223372036854775808, 0]]
                        ]
                    ],
                    [
                        sym("let"),
                        [[sym("res"), sym("i64"), [sym("call"), "rt_el_core", sym("mant"), sym("dec_exp")]]],
                        [sym("if"), [sym("=="), sym("res"), -1], [sym("tailcall"), "rt_f64_parse_exact", sym("s")]],
                        [
                            sym("if"),
                            [sym("!="), sym("trunc_f"), 0],
                            [
                                sym("let"),
                                [[sym("res2"), sym("i64"), [sym("call"), "rt_el_core", [sym("+"), sym("mant"), 1], sym("dec_exp")]]],
                                [sym("if"), [sym("!="), sym("res"), sym("res2")], [sym("tailcall"), "rt_f64_parse_exact", sym("s")]]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("neg"), 0],
                            [sym("set!"), sym("res"), [sym("xor"), sym("res"), -9223372036854775808]]
                        ],
                        [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), sym("res")]]
                    ]
                ]
            ]
        ]
    ]

# Wave 1 numeric routines rt_w1n_f64_parse_sb through rt_vref_i64s (part 10 of 10 of xa-air-rt-w1n-flt-routines).
# local
def xa_air_rt_w1n_flt_part_10():
    return [
        [
            sym("routine"),
            "rt_w1n_f64_parse_el",
            [[sym("s"), sym("val")], [sym("w"), sym("i64")], [sym("exp"), sym("i64")], [sym("neg"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("res"), sym("i64"), [sym("call"), "rt_el_core", sym("w"), sym("exp")]]],
                [sym("if"), [sym("=="), sym("res"), -1], [sym("tailcall"), "rt_f64_parse_exact", sym("s")]],
                [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), [sym("or"), sym("res"), sym("neg")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_f64_parse_sb",
            [[sym("s"), sym("val")], [sym("slen"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [sym("call-void"), "rt_w1n_sb_charge", [sym("+"), [sym("shr"), sym("slen"), 4], 1]],
            [sym("tailcall"), "rt_f64_parse_fast_raw", sym("s"), sym("slen")]
        ],
        [
            sym("routine"),
            "rt_f64_parse_str",
            [[sym("s"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [
                        sym("slen"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 6]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                    [sym("tailcall"), "rt_w1n_f64_parse_sb", sym("s"), sym("slen")]
                ],
                [sym("tailcall"), "rt_f64_parse_fast_raw", sym("s"), sym("slen")]
            ]
        ],
        [
            sym("routine"),
            "rt_vref_f64s",
            [[sym("s"), sym("val")], [sym("idx"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wi"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 5],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 0]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("hdr"), 248], 120],
                        [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                            [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8], 3]]
                        ],
                        [sym("if"), [sym("<"), sym("i"), 0], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("i"), 0], [sym(">="), sym("i"), sym("n")]],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("i"), 0],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 8]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("f"),
                                    sym("f64"),
                                    [
                                        sym("load"),
                                        sym("f64"),
                                        [sym("i64->ptr"), [sym("-"), sym("ws"), 5]],
                                        [sym("+"), 8, [sym("*"), sym("i"), 8]]
                                    ]
                                ]
                            ],
                            [sym("tailcall"), "rt_f64_box", sym("f")]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_vref_i64s",
            [[sym("s"), sym("val")], [sym("idx"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wi"), 7], 0],
                    [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ws"), 7], 5],
                    [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 0]]],
                    [
                        sym("if"),
                        [sym("!="), [sym("and"), sym("hdr"), 248], 152],
                        [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [None]]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3]],
                            [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8], 8], 3]]
                        ],
                        [sym("if"), [sym("<"), sym("i"), 0], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                        [
                            sym("if"),
                            [sym("or"), [sym("<"), sym("i"), 0], [sym(">="), sym("i"), sym("n")]],
                            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [None]]]
                        ],
                        [
                            sym("if"),
                            [sym("=="), sym("i"), 0],
                            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5]], 8]]
                        ],
                        [
                            sym("let"),
                            [
                                [
                                    sym("v"),
                                    sym("i64"),
                                    [
                                        sym("load"),
                                        sym("i64"),
                                        [sym("i64->ptr"), [sym("-"), sym("ws"), 5]],
                                        [sym("+"), 8, [sym("*"), sym("i"), 8]]
                                    ]
                                ]
                            ],
                            [sym("tailcall"), "rt_i64_to_val", sym("v")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Wave 1 IEEE-754 bit casts, both pure: `f64->bits` returns the unsigned 64-bit pattern of an f64 exactly (a fixnum
# below 2^60, else a two-limb BigInt) and `bits->f64` takes any exact integer in [0, 2^64 - 1] back to the f64 with that
# pattern, so every pattern (signed zeros, subnormals, infinities, NaN payloads) round-trips bit for bit.
# local
def xa_air_rt_w1n_bits_routines():
    return [
        [
            sym("routine"),
            "rt_b_f64_to_bits",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
                [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("w"), 7], 5],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f64", sym("w")], [sym("ret"), [None]]]
                ],
                [
                    sym("if"),
                    [
                        sym("!="),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                        216
                    ],
                    [sym("progn"), [sym("call-void"), "rt_err_not_f64", sym("w")], [sym("ret"), [None]]]
                ],
                [
                    sym("let"),
                    [[sym("u"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]],
                    [
                        sym("if"),
                        [sym("=="), [sym("shr"), sym("u"), 60], 0],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("u"), 3]]]
                    ],
                    [sym("tailcall"), "rt_w1d_alloc_big2", 1, sym("u")]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_bits_to_f64",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("tg"), 0],
                    [
                        sym("progn"),
                        [sym("if"), [sym("<"), sym("w"), 0], [sym("tailcall"), "rt_w1n_err_bits_f64"]],
                        [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), [sym("sar"), sym("w"), 3]]]
                    ]
                ],
                [sym("if"), [sym("=="), sym("tg"), 6], [sym("tailcall"), "rt_w1n_bits_f64_big", sym("x")]],
                [sym("call-void"), "rt_err_not_num"],
                [sym("ret"), [None]]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_bits_f64_big",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("x")], 6]],
                    [sym("sign"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8]],
                    [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16]],
                    [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("obj"), 24]]]
                ],
                [
                    sym("while"),
                    [sym(">"), sym("nl"), 0],
                    [
                        sym("if"),
                        [
                            sym("!="),
                            [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("nl"), 1], 4]]
                            ],
                            0
                        ],
                        [sym("break")],
                        [sym("set!"), sym("nl"), [sym("-"), sym("nl"), 1]]
                    ]
                ],
                [sym("if"), [sym(">"), sym("nl"), 2], [sym("tailcall"), "rt_w1n_err_bits_f64"]],
                [
                    sym("if"),
                    [sym("<"), sym("sign"), 0],
                    [sym("if"), [sym(">"), sym("nl"), 0], [sym("tailcall"), "rt_w1n_err_bits_f64"]]
                ],
                [
                    sym("let*"),
                    [
                        [
                            sym("lo"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym(">="), sym("nl"), 1],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), 0]],
                                0
                            ]
                        ],
                        [
                            sym("hi"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym(">="), sym("nl"), 2],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), 4]],
                                0
                            ]
                        ]
                    ],
                    [
                        sym("tailcall"),
                        "rt_f64_box",
                        [sym("bits->f64"), [sym("or"), sym("lo"), [sym("shl"), sym("hi"), 32]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_err_bits_f64",
            None,
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_msg_bits_f64"]],
            [sym("ret"), [None]]
        ]
    ]

# Build the integer accumulator helpers for a single round-to-nearest-even FMA.
# local
def xa_air_rt_w1n_fmx_acc_routines():
    return [
        [
            sym("routine"),
            "rt_fmx_src_word",
            [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")], [sym("i"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [
                    sym("if"),
                    [sym("=="), sym("i"), 0],
                    sym("lo"),
                    [sym("if"), [sym("=="), sym("i"), 1], sym("hi"), 0]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_fmx_align",
            [
                [sym("dst"), sym("ptr")],
                [sym("lo"), sym("i64")],
                [sym("hi"), sym("i64")],
                [sym("shift"), sym("i64")]
            ],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("words"), sym("i64"), [sym("sar"), sym("shift"), 6]],
                    [sym("bits"), sym("i64"), [sym("and"), sym("shift"), 63]],
                    [sym("i"), sym("i64"), 0]
                ],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 3],
                    [
                        sym("let*"),
                        [
                            [sym("k"), sym("i64"), [sym("-"), sym("i"), sym("words")]],
                            [
                                sym("here"),
                                sym("i64"),
                                [sym("shl"), [sym("call"), "rt_fmx_src_word", sym("lo"), sym("hi"), sym("k")], sym("bits")]
                            ],
                            [
                                sym("prev"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("bits"), 0],
                                    0,
                                    [
                                        sym("shr"),
                                        [sym("call"), "rt_fmx_src_word", sym("lo"), sym("hi"), [sym("-"), sym("k"), 1]],
                                        [sym("-"), 64, sym("bits")]
                                    ]
                                ]
                            ]
                        ],
                        [
                            sym("store"),
                            sym("i64"),
                            sym("dst"),
                            [sym("shl"), sym("i"), 3],
                            [sym("or"), sym("here"), sym("prev")]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ]
            ],
            [
                sym("if"),
                [sym("<"), sym("shift"), 0],
                [
                    sym("let*"),
                    [
                        [sym("d"), sym("i64"), [sym("-"), 0, sym("shift")]],
                        [
                            sym("lost"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym(">="), sym("d"), 128],
                                [sym("or"), sym("lo"), sym("hi")],
                                [
                                    sym("if"),
                                    [sym(">"), sym("d"), 64],
                                    [sym("or"), sym("lo"), [sym("shl"), sym("hi"), [sym("-"), 128, sym("d")]]],
                                    [sym("if"), [sym("=="), sym("d"), 64], sym("lo"), [sym("shl"), sym("lo"), [sym("-"), 64, sym("d")]]]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("!="), sym("lost"), 0],
                        [sym("store"), sym("i64"), sym("dst"), 0, [sym("or"), [sym("load"), sym("i64"), sym("dst"), 0], 1]]
                    ]
                ]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_fmx_combine",
            [[sym("x"), sym("ptr")], [sym("y"), sym("ptr")], [sym("sub"), sym("i64")]],
            sym("->"),
            None,
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0], [sym("carry"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 24],
                    [
                        sym("let*"),
                        [
                            [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("x"), sym("i")]],
                            [sym("b"), sym("i64"), [sym("load"), sym("i64"), sym("y"), sym("i")]],
                            [
                                sym("mid"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("sub"), 0],
                                    [sym("+"), sym("a"), sym("b")],
                                    [sym("-"), sym("a"), sym("b")]
                                ]
                            ],
                            [
                                sym("out"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("sub"), 0],
                                    [sym("+"), sym("mid"), sym("carry")],
                                    [sym("-"), sym("mid"), sym("carry")]
                                ]
                            ],
                            [
                                sym("wrap"),
                                sym("i64"),
                                [
                                    sym("if"),
                                    [sym("=="), sym("sub"), 0],
                                    [
                                        sym("select"),
                                        [sym("or"), [sym("u<"), sym("mid"), sym("a")], [sym("u<"), sym("out"), sym("mid")]],
                                        1,
                                        0
                                    ],
                                    [
                                        sym("select"),
                                        [sym("or"), [sym("u<"), sym("a"), sym("b")], [sym("u<"), sym("mid"), sym("carry")]],
                                        1,
                                        0
                                    ]
                                ]
                            ]
                        ],
                        [sym("store"), sym("i64"), sym("x"), sym("i"), sym("out")],
                        [sym("set!"), sym("carry"), sym("wrap")],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8]]
                    ]
                ]
            ],
            [sym("ret")]
        ],
        [
            sym("routine"),
            "rt_fmx_round",
            [
                [sym("x"), sym("ptr")],
                [sym("top_exp"), sym("i64")],
                [sym("frac"), sym("i64")],
                [sym("bias"), sym("i64")],
                [sym("sign"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("lo"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 0]],
                    [sym("mid"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 8]],
                    [sym("hi"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 16]],
                    [
                        sym("lead"),
                        sym("i64"),
                        [
                            sym("if"),
                            [sym("!="), sym("hi"), 0],
                            [sym("-"), 191, [sym("clz"), sym("hi")]],
                            [
                                sym("if"),
                                [sym("!="), sym("mid"), 0],
                                [sym("-"), 127, [sym("clz"), sym("mid")]],
                                [sym("-"), 63, [sym("clz"), sym("lo")]]
                            ]
                        ]
                    ],
                    [sym("exp"), sym("i64"), [sym("+"), sym("top_exp"), [sym("-"), sym("lead"), 190]]],
                    [sym("emin"), sym("i64"), [sym("-"), 1, sym("bias")]],
                    [sym("e"), sym("i64"), [sym("if"), [sym("<"), sym("exp"), sym("emin")], sym("emin"), sym("exp")]],
                    [
                        sym("shift"),
                        sym("i64"),
                        [sym("-"), [sym("+"), 190, [sym("-"), sym("e"), sym("top_exp")]], sym("frac")]
                    ],
                    [sym("hidden"), sym("i64"), [sym("shl"), 1, sym("frac")]]
                ],
                [
                    sym("if"),
                    [sym(">"), sym("exp"), sym("bias")],
                    [
                        sym("ret"),
                        [sym("or"), sym("sign"), [sym("shl"), [sym("+"), [sym("*"), sym("bias"), 2], 1], sym("frac")]]
                    ]
                ],
                [sym("if"), [sym(">"), sym("shift"), 192], [sym("ret"), sym("sign")]],
                [
                    sym("let*"),
                    [
                        [sym("gidx"), sym("i64"), [sym("-"), sym("shift"), 1]],
                        [sym("word"), sym("i64"), [sym("sar"), sym("gidx"), 6]],
                        [sym("k"), sym("i64"), [sym("and"), sym("gidx"), 63]],
                        [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("x"), [sym("shl"), sym("word"), 3]]],
                        [
                            sym("above"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("<"), sym("word"), 2],
                                [sym("load"), sym("i64"), sym("x"), [sym("shl"), [sym("+"), sym("word"), 1], 3]],
                                0
                            ]
                        ],
                        [
                            sym("q"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("k"), 63],
                                sym("above"),
                                [
                                    sym("or"),
                                    [sym("shr"), sym("cur"), [sym("+"), sym("k"), 1]],
                                    [sym("shl"), sym("above"), [sym("-"), 63, sym("k")]]
                                ]
                            ]
                        ],
                        [sym("guard"), sym("i64"), [sym("and"), [sym("shr"), sym("cur"), sym("k")], 1]],
                        [
                            sym("sticky"),
                            sym("i64"),
                            [
                                sym("or"),
                                [sym("and"), sym("cur"), [sym("-"), [sym("shl"), 1, sym("k")], 1]],
                                [
                                    sym("if"),
                                    [sym("=="), sym("word"), 2],
                                    [sym("or"), sym("lo"), sym("mid")],
                                    [sym("if"), [sym("=="), sym("word"), 1], sym("lo"), 0]
                                ]
                            ]
                        ],
                        [
                            sym("r"),
                            sym("i64"),
                            [
                                sym("+"),
                                sym("q"),
                                [
                                    sym("and"),
                                    sym("guard"),
                                    [
                                        sym("select"),
                                        [sym("or"), [sym("!="), sym("sticky"), 0], [sym("!="), [sym("and"), sym("q"), 1], 0]],
                                        1,
                                        0
                                    ]
                                ]
                            ]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym("u>="), sym("r"), [sym("shl"), sym("hidden"), 1]],
                        [
                            sym("progn"),
                            [sym("set!"), sym("r"), [sym("shr"), sym("r"), 1]],
                            [sym("set!"), sym("e"), [sym("+"), sym("e"), 1]]
                        ]
                    ],
                    [
                        sym("if"),
                        [sym(">"), sym("e"), sym("bias")],
                        [
                            sym("ret"),
                            [sym("or"), sym("sign"), [sym("shl"), [sym("+"), [sym("*"), sym("bias"), 2], 1], sym("frac")]]
                        ]
                    ],
                    [
                        sym("ret"),
                        [
                            sym("or"),
                            sym("sign"),
                            [
                                sym("if"),
                                [sym("u<"), sym("r"), sym("hidden")],
                                sym("r"),
                                [
                                    sym("or"),
                                    [sym("shl"), [sym("+"), sym("e"), sym("bias")], sym("frac")],
                                    [sym("and"), sym("r"), [sym("-"), sym("hidden"), 1]]
                                ]
                            ]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Build the binary32/binary64 core, handling special values before changing a product sign.
# local
def xa_air_rt_w1n_fmx_core_routines():
    return [
        [
            sym("routine"),
            "rt_fmx_nan",
            [
                [sym("a"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("c"), sym("i64")],
                [sym("inf"), sym("i64")],
                [sym("quiet"), sym("i64")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("if"), [sym("=="), sym("mode"), 2], [sym("ret"), [sym("or"), sym("inf"), sym("quiet")]]],
            [
                sym("let*"),
                [
                    [sym("sign"), sym("i64"), [sym("+"), sym("inf"), [sym("shl"), sym("quiet"), 1]]],
                    [sym("abs"), sym("i64"), [sym("-"), sym("sign"), 1]],
                    [sym("aa"), sym("i64"), [sym("and"), sym("a"), sym("abs")]],
                    [sym("bb"), sym("i64"), [sym("and"), sym("b"), sym("abs")]],
                    [sym("cc"), sym("i64"), [sym("and"), sym("c"), sym("abs")]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("mode"), 0],
                    [
                        sym("progn"),
                        [sym("if"), [sym("u>"), sym("aa"), sym("inf")], [sym("ret"), [sym("or"), sym("a"), sym("quiet")]]],
                        [sym("if"), [sym("u>"), sym("bb"), sym("inf")], [sym("ret"), [sym("or"), sym("b"), sym("quiet")]]],
                        [sym("if"), [sym("u>"), sym("cc"), sym("inf")], [sym("ret"), [sym("or"), sym("c"), sym("quiet")]]],
                        [sym("ret"), [sym("or"), sym("sign"), [sym("or"), sym("inf"), sym("quiet")]]]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("u>"), sym("cc"), sym("inf")],
                        [sym("=="), [sym("and"), sym("c"), sym("quiet")], 0]
                    ],
                    [sym("ret"), [sym("or"), sym("c"), sym("quiet")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("u>"), sym("aa"), sym("inf")],
                        [sym("=="), [sym("and"), sym("a"), sym("quiet")], 0]
                    ],
                    [sym("ret"), [sym("or"), sym("a"), sym("quiet")]]
                ],
                [
                    sym("if"),
                    [
                        sym("and"),
                        [sym("u>"), sym("bb"), sym("inf")],
                        [sym("=="), [sym("and"), sym("b"), sym("quiet")], 0]
                    ],
                    [sym("ret"), [sym("or"), sym("b"), sym("quiet")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("and"), [sym("=="), sym("aa"), sym("inf")], [sym("=="), sym("bb"), 0]],
                        [sym("and"), [sym("=="), sym("aa"), 0], [sym("=="), sym("bb"), sym("inf")]]
                    ],
                    [sym("ret"), [sym("or"), sym("inf"), sym("quiet")]]
                ],
                [sym("if"), [sym("u>"), sym("cc"), sym("inf")], [sym("ret"), sym("c")]],
                [sym("if"), [sym("u>"), sym("aa"), sym("inf")], [sym("ret"), sym("a")]],
                [sym("if"), [sym("u>"), sym("bb"), sym("inf")], [sym("ret"), sym("b")]],
                [sym("ret"), [sym("or"), sym("inf"), sym("quiet")]]
            ]
        ],
        [
            sym("routine"),
            "rt_fmx_soft_core",
            [
                [sym("a"), sym("i64")],
                [sym("b"), sym("i64")],
                [sym("c"), sym("i64")],
                [sym("frac"), sym("i64")],
                [sym("neg"), sym("i64")],
                [sym("mode"), sym("i64")]
            ],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("bias"), sym("i64"), [sym("if"), [sym("=="), sym("frac"), 52], 1023, 127]],
                    [sym("expmask"), sym("i64"), [sym("+"), [sym("*"), sym("bias"), 2], 1]],
                    [sym("one"), sym("i64"), [sym("shl"), 1, sym("frac")]],
                    [sym("fm"), sym("i64"), [sym("-"), sym("one"), 1]],
                    [sym("inf"), sym("i64"), [sym("shl"), sym("expmask"), sym("frac")]],
                    [sym("signbit"), sym("i64"), [sym("+"), sym("inf"), sym("one")]],
                    [sym("aa"), sym("i64"), [sym("and"), sym("a"), [sym("-"), sym("signbit"), 1]]],
                    [sym("bb"), sym("i64"), [sym("and"), sym("b"), [sym("-"), sym("signbit"), 1]]],
                    [sym("cc"), sym("i64"), [sym("and"), sym("c"), [sym("-"), sym("signbit"), 1]]],
                    [
                        sym("ps"),
                        sym("i64"),
                        [
                            sym("xor"),
                            [sym("and"), [sym("xor"), sym("a"), sym("b")], sym("signbit")],
                            [sym("if"), [sym("=="), sym("neg"), 0], 0, sym("signbit")]
                        ]
                    ],
                    [sym("cs"), sym("i64"), [sym("and"), sym("c"), sym("signbit")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("u>"), sym("aa"), sym("inf")],
                        [sym("u>"), sym("bb"), sym("inf")],
                        [sym("u>"), sym("cc"), sym("inf")]
                    ],
                    [
                        sym("tailcall"),
                        "rt_fmx_nan",
                        [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("mode"), 1], [sym("!="), sym("neg"), 0]],
                            [sym("xor"), sym("a"), sym("signbit")],
                            sym("a")
                        ],
                        sym("b"),
                        sym("c"),
                        sym("inf"),
                        [sym("shr"), sym("one"), 1],
                        sym("mode")
                    ]
                ],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("aa"), sym("inf")], [sym("=="), sym("bb"), sym("inf")]],
                    [
                        sym("progn"),
                        [
                            sym("if"),
                            [
                                sym("or"),
                                [sym("=="), sym("aa"), 0],
                                [sym("=="), sym("bb"), 0],
                                [sym("and"), [sym("=="), sym("cc"), sym("inf")], [sym("!="), sym("ps"), sym("cs")]]
                            ],
                            [
                                sym("tailcall"),
                                "rt_fmx_nan",
                                sym("a"),
                                sym("b"),
                                sym("c"),
                                sym("inf"),
                                [sym("shr"), sym("one"), 1],
                                sym("mode")
                            ]
                        ],
                        [sym("ret"), [sym("or"), sym("ps"), sym("inf")]]
                    ]
                ],
                [sym("if"), [sym("=="), sym("cc"), sym("inf")], [sym("ret"), sym("c")]],
                [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("aa"), 0], [sym("=="), sym("bb"), 0]],
                    [sym("ret"), [sym("if"), [sym("=="), sym("cc"), 0], [sym("and"), sym("ps"), sym("cs")], sym("c")]]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ae"), sym("i64"), [sym("shr"), sym("aa"), sym("frac")]],
                        [sym("be"), sym("i64"), [sym("shr"), sym("bb"), sym("frac")]],
                        [sym("ce"), sym("i64"), [sym("shr"), sym("cc"), sym("frac")]],
                        [
                            sym("as"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("ae"), 0],
                                sym("aa"),
                                [sym("or"), sym("one"), [sym("and"), sym("aa"), sym("fm")]]
                            ]
                        ],
                        [
                            sym("bs"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("be"), 0],
                                sym("bb"),
                                [sym("or"), sym("one"), [sym("and"), sym("bb"), sym("fm")]]
                            ]
                        ],
                        [
                            sym("cm"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("ce"), 0],
                                sym("cc"),
                                [sym("or"), sym("one"), [sym("and"), sym("cc"), sym("fm")]]
                            ]
                        ],
                        [sym("plo"), sym("i64"), [sym("*"), sym("as"), sym("bs")]],
                        [
                            sym("phi"),
                            sym("i64"),
                            [sym("if"), [sym("=="), sym("frac"), 52], [sym("umulh"), sym("as"), sym("bs")], 0]
                        ],
                        [
                            sym("pbit"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("=="), sym("phi"), 0],
                                [sym("-"), 63, [sym("clz"), sym("plo")]],
                                [sym("-"), 127, [sym("clz"), sym("phi")]]
                            ]
                        ],
                        [
                            sym("cbit"),
                            sym("i64"),
                            [sym("if"), [sym("=="), sym("cm"), 0], 0, [sym("-"), 63, [sym("clz"), sym("cm")]]]
                        ],
                        [
                            sym("pe"),
                            sym("i64"),
                            [
                                sym("-"),
                                [
                                    sym("+"),
                                    [sym("if"), [sym("=="), sym("ae"), 0], 1, sym("ae")],
                                    [sym("if"), [sym("=="), sym("be"), 0], 1, sym("be")]
                                ],
                                [sym("*"), 2, [sym("+"), sym("bias"), sym("frac")]]
                            ]
                        ],
                        [
                            sym("qe"),
                            sym("i64"),
                            [
                                sym("-"),
                                [sym("if"), [sym("=="), sym("ce"), 0], 1, sym("ce")],
                                [sym("+"), sym("bias"), sym("frac")]
                            ]
                        ],
                        [sym("pt"), sym("i64"), [sym("+"), sym("pe"), sym("pbit")]],
                        [sym("ct"), sym("i64"), [sym("+"), sym("qe"), sym("cbit")]],
                        [
                            sym("top_exp"),
                            sym("i64"),
                            [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("cm"), 0], [sym(">="), sym("pt"), sym("ct")]],
                                sym("pt"),
                                sym("ct")
                            ]
                        ],
                        [sym("x"), sym("ptr"), [sym("alloca"), 24]],
                        [sym("y"), sym("ptr"), [sym("alloca"), 24]]
                    ],
                    [
                        sym("call-void"),
                        "rt_fmx_align",
                        sym("x"),
                        sym("plo"),
                        sym("phi"),
                        [sym("+"), 190, [sym("-"), sym("pe"), sym("top_exp")]]
                    ],
                    [
                        sym("call-void"),
                        "rt_fmx_align",
                        sym("y"),
                        sym("cm"),
                        0,
                        [sym("+"), 190, [sym("-"), sym("qe"), sym("top_exp")]]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("xh"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 16]],
                            [sym("yh"), sym("i64"), [sym("load"), sym("i64"), sym("y"), 16]],
                            [sym("xm"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 8]],
                            [sym("ym"), sym("i64"), [sym("load"), sym("i64"), sym("y"), 8]],
                            [sym("xl"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 0]],
                            [sym("yl"), sym("i64"), [sym("load"), sym("i64"), sym("y"), 0]],
                            [sym("other"), sym("i64"), [sym("select"), [sym("!="), sym("ps"), sym("cs")], 1, 0]]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("other"), 0],
                                [sym("=="), sym("xh"), sym("yh")],
                                [sym("=="), sym("xm"), sym("ym")],
                                [sym("=="), sym("xl"), sym("yl")]
                            ],
                            [sym("ret"), 0]
                        ],
                        [
                            sym("if"),
                            [
                                sym("and"),
                                [sym("!="), sym("other"), 0],
                                [
                                    sym("or"),
                                    [sym("u<"), sym("xh"), sym("yh")],
                                    [
                                        sym("and"),
                                        [sym("=="), sym("xh"), sym("yh")],
                                        [
                                            sym("or"),
                                            [sym("u<"), sym("xm"), sym("ym")],
                                            [sym("and"), [sym("=="), sym("xm"), sym("ym")], [sym("u<"), sym("xl"), sym("yl")]]
                                        ]
                                    ]
                                ]
                            ],
                            [
                                sym("progn"),
                                [sym("call-void"), "rt_fmx_combine", sym("y"), sym("x"), 1],
                                [
                                    sym("ret"),
                                    [sym("call"), "rt_fmx_round", sym("y"), sym("top_exp"), sym("frac"), sym("bias"), sym("cs")]
                                ]
                            ]
                        ],
                        [sym("call-void"), "rt_fmx_combine", sym("x"), sym("y"), sym("other")],
                        [
                            sym("ret"),
                            [sym("call"), "rt_fmx_round", sym("x"), sym("top_exp"), sym("frac"), sym("bias"), sym("ps")]
                        ]
                    ]
                ]
            ]
        ]
    ]

# Build an ABI adapter that only bitcasts FP operands before entering the integer core.
# local
def xa_air_rt_w1n_fmx_scalar(name, ty, frac, neg, from_bits, to_bits):
    a = [to_bits, sym("a")]
    b = [to_bits, sym("b")]
    c = [to_bits, sym("c")]
    aa = ([sym("zext"), sym("i64"), a] if al_eq(ty, sym("f32")) else a)
    bb = ([sym("zext"), sym("i64"), b] if al_eq(ty, sym("f32")) else b)
    cc = ([sym("zext"), sym("i64"), c] if al_eq(ty, sym("f32")) else c)
    return [
        sym("routine"),
        name,
        [[sym("a"), ty], [sym("b"), ty], [sym("c"), ty]],
        sym("->"),
        [ty],
        [sym("attrs"), sym("noguard")],
        [
            sym("impl"),
            [sym("x86-64"), xa_air_rt_w1n_fmx_ret(ty, from_bits, aa, bb, cc, frac, neg, 0)],
            [sym("wasm32"), xa_air_rt_w1n_fmx_ret(ty, from_bits, aa, bb, cc, frac, neg, 2)],
            [sym("portable"), xa_air_rt_w1n_fmx_ret(ty, from_bits, aa, bb, cc, frac, neg, 1)]
        ]
    ]

# Build the bitcast and call for the target-specific NaN policy of an ABI adapter.
# local
def xa_air_rt_w1n_fmx_ret(ty, from_bits, a, b, c, frac, neg, mode):
    bits = [sym("call"), "rt_fmx_soft_core", a, b, c, frac, neg, mode]
    return [sym("ret"), [from_bits, ([sym("trunc"), sym("i32"), bits] if al_eq(ty, sym("f32")) else bits)]]

# Build vector fallback adapters over three 16-byte input chunks, replacing the first chunk in place and returning
# `buf`, which the x86-64 caller reloads the result through (it keeps no frame address live across the call).
# local
def xa_air_rt_w1n_fmx_vector(name, helper, ty, lanes, width):
    return [
        sym("routine"),
        name,
        [[sym("buf"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
            sym("let"),
            [[sym("i"), sym("i64"), 0]],
            [
                sym("while"),
                [sym("<"), sym("i"), lanes],
                [
                    sym("let"),
                    [[sym("off"), sym("i64"), [sym("*"), sym("i"), width]]],
                    [
                        sym("store"),
                        ty,
                        [sym("i64->ptr"), sym("buf")],
                        sym("off"),
                        [
                            sym("call"),
                            helper,
                            [sym("load"), ty, [sym("i64->ptr"), sym("buf")], sym("off")],
                            [sym("load"), ty, [sym("i64->ptr"), sym("buf")], [sym("+"), sym("off"), 16]],
                            [sym("load"), ty, [sym("i64->ptr"), sym("buf")], [sym("+"), sym("off"), 32]]
                        ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                ]
            ]
        ],
        [sym("ret"), sym("buf")]
    ]

# Collect the scalar and vector ABI adapters and the shared integer FMA routines.
# local
def xa_air_rt_w1n_fmx_routines():
    return xa_append_fast(
        xa_air_rt_w1n_fmx_acc_routines(),
        xa_append_fast(
            xa_air_rt_w1n_fmx_core_routines(),
            [
                xa_air_rt_w1n_fmx_scalar("rt_fma_soft_f64", sym("f64"), 52, 0, sym("bits->f64"), sym("f64->bits")),
                xa_air_rt_w1n_fmx_scalar("rt_fma_soft_f32", sym("f32"), 23, 0, sym("bits->f32"), sym("f32->bits")),
                xa_air_rt_w1n_fmx_scalar("rt_fmsub_soft_f64", sym("f64"), 52, 1, sym("bits->f64"), sym("f64->bits")),
                xa_air_rt_w1n_fmx_scalar("rt_fmsub_soft_f32", sym("f32"), 23, 1, sym("bits->f32"), sym("f32->bits")),
                xa_air_rt_w1n_fmx_vector("rt_fma_soft_v2f64", "rt_fma_soft_f64", sym("f64"), 2, 8),
                xa_air_rt_w1n_fmx_vector("rt_fma_soft_v4f32", "rt_fma_soft_f32", sym("f32"), 4, 4)
            ]
        )
    )

# Build scalar bit conversions and in-place vector adapters without FP arithmetic or heap allocation.
# local
def xa_air_rt_w1n_f16_routines():
    return [
        [
            sym("routine"),
            "rt_f16_widen_bits",
            [[sym("bits"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("sign"), sym("i64"), [sym("shl"), [sym("and"), sym("bits"), 32768], 16]],
                    [sym("exp"), sym("i64"), [sym("and"), [sym("shr"), sym("bits"), 10], 31]],
                    [sym("frac"), sym("i64"), [sym("and"), sym("bits"), 1023]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("exp"), 0],
                    [
                        sym("progn"),
                        [sym("if"), [sym("=="), sym("frac"), 0], [sym("ret"), sym("sign")]],
                        [
                            sym("let"),
                            [[sym("shift"), sym("i64"), [sym("-"), [sym("clz"), sym("frac")], 53]]],
                            [
                                sym("ret"),
                                [
                                    sym("or"),
                                    sym("sign"),
                                    [
                                        sym("or"),
                                        [sym("shl"), [sym("-"), 113, sym("shift")], 23],
                                        [sym("shl"), [sym("and"), [sym("shl"), sym("frac"), sym("shift")], 1023], 13]
                                    ]
                                ]
                            ]
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("exp"), 31],
                    [
                        sym("ret"),
                        [
                            sym("or"),
                            sym("sign"),
                            [
                                sym("or"),
                                2139095040,
                                [sym("if"), [sym("=="), sym("frac"), 0], 0, [sym("or"), [sym("shl"), sym("frac"), 13], 4194304]]
                            ]
                        ]
                    ]
                ],
                [
                    sym("ret"),
                    [
                        sym("or"),
                        sym("sign"),
                        [sym("or"), [sym("shl"), [sym("+"), sym("exp"), 112], 23], [sym("shl"), sym("frac"), 13]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_f16_narrow_bits",
            [[sym("bits"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("sign"), sym("i64"), [sym("and"), [sym("shr"), sym("bits"), 16], 32768]],
                    [sym("exp"), sym("i64"), [sym("and"), [sym("shr"), sym("bits"), 23], 255]],
                    [sym("frac"), sym("i64"), [sym("and"), sym("bits"), 8388607]]
                ],
                [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("exp"), 255], [sym("!="), sym("frac"), 0]],
                    [sym("ret"), 32256]
                ],
                [sym("if"), [sym(">="), sym("exp"), 143], [sym("ret"), [sym("or"), sym("sign"), 31744]]],
                [sym("if"), [sym("<"), sym("exp"), 102], [sym("ret"), sym("sign")]],
                [
                    sym("let*"),
                    [
                        [sym("he"), sym("i64"), [sym("-"), sym("exp"), 112]],
                        [sym("shift"), sym("i64"), [sym("if"), [sym(">"), sym("he"), 0], 13, [sym("-"), 14, sym("he")]]],
                        [sym("sig"), sym("i64"), [sym("or"), sym("frac"), 8388608]],
                        [sym("q"), sym("i64"), [sym("shr"), sym("sig"), sym("shift")]],
                        [sym("half"), sym("i64"), [sym("shl"), 1, [sym("-"), sym("shift"), 1]]],
                        [sym("rem"), sym("i64"), [sym("and"), sym("sig"), [sym("-"), [sym("shl"), sym("half"), 1], 1]]],
                        [
                            sym("inc"),
                            sym("i64"),
                            [
                                sym("select"),
                                [
                                    sym("or"),
                                    [sym(">"), sym("rem"), sym("half")],
                                    [sym("and"), [sym("=="), sym("rem"), sym("half")], [sym("!="), [sym("and"), sym("q"), 1], 0]]
                                ],
                                1,
                                0
                            ]
                        ],
                        [
                            sym("base"),
                            sym("i64"),
                            [sym("if"), [sym(">"), sym("he"), 0], [sym("shl"), [sym("-"), sym("he"), 1], 10], 0]
                        ]
                    ],
                    [sym("ret"), [sym("or"), sym("sign"), [sym("+"), sym("base"), [sym("+"), sym("q"), sym("inc")]]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_f16_to_f32",
            [[sym("bits"), sym("i64")]],
            sym("->"),
            [sym("f32")],
            [sym("attrs"), sym("noguard")],
            [
                sym("ret"),
                [sym("bits->f32"), [sym("trunc"), sym("i32"), [sym("call"), "rt_f16_widen_bits", sym("bits")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_f32_to_f16",
            [[sym("x"), sym("f32")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_f16_narrow_bits", [sym("zext"), sym("i64"), [sym("f32->bits"), sym("x")]]]
        ],
        [
            sym("routine"),
            "rt_f16_widen_v",
            [[sym("buf"), sym("i64")], [sym("half"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("n"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("n"), 4],
                    [
                        sym("let*"),
                        [
                            [sym("i"), sym("i64"), [sym("if"), [sym("=="), sym("half"), 0], [sym("-"), 3, sym("n")], sym("n")]],
                            [sym("src"), sym("i64"), [sym("+"), [sym("shl"), sym("half"), 3], [sym("shl"), sym("i"), 1]]],
                            [
                                sym("h"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("buf")], sym("src")]]
                            ],
                            [sym("f"), sym("i64"), [sym("call"), "rt_f16_widen_bits", sym("h")]]
                        ],
                        [
                            sym("store"),
                            sym("i32"),
                            [sym("i64->ptr"), sym("buf")],
                            [sym("shl"), sym("i"), 2],
                            [sym("trunc"), sym("i32"), sym("f")]
                        ],
                        [sym("set!"), sym("n"), [sym("+"), sym("n"), 1]]
                    ]
                ]
            ],
            [sym("ret"), sym("buf")]
        ],
        [
            sym("routine"),
            "rt_f16_narrow_v",
            [[sym("buf"), sym("i64")]],
            sym("->"),
            [sym("i64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("i"), sym("i64"), 0]],
                [
                    sym("while"),
                    [sym("<"), sym("i"), 8],
                    [
                        sym("let*"),
                        [
                            [
                                sym("f"),
                                sym("i64"),
                                [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("buf")], [sym("shl"), sym("i"), 2]]
                                ]
                            ],
                            [sym("h"), sym("i64"), [sym("call"), "rt_f16_narrow_bits", sym("f")]]
                        ],
                        [
                            sym("store"),
                            sym("i16"),
                            [sym("i64->ptr"), sym("buf")],
                            [sym("shl"), sym("i"), 1],
                            [sym("trunc"), sym("i16"), sym("h")]
                        ],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1]]
                    ]
                ]
            ],
            [sym("ret"), sym("buf")]
        ]
    ]

# Provide boxed entry points for callers that cannot inline the raw numeric operations.
# local
def xa_air_rt_w1n_fpx_builtins():
    return [
        [
            sym("routine"),
            "rt_b_f64_fma",
            [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("c"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("x"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("a")]],
                    [sym("y"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("b")]],
                    [sym("z"), sym("f64"), [sym("call"), "rt_f64_unbox", sym("c")]]
                ],
                [sym("tailcall"), "rt_f64_box", [sym("fma"), sym("x"), sym("y"), sym("z")]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f32_fma",
            [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("c"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("x"), sym("f32"), [sym("f64->f32"), [sym("call"), "rt_f64_unbox", sym("a")]]],
                    [sym("y"), sym("f32"), [sym("f64->f32"), [sym("call"), "rt_f64_unbox", sym("b")]]],
                    [sym("z"), sym("f32"), [sym("f64->f32"), [sym("call"), "rt_f64_unbox", sym("c")]]]
                ],
                [sym("tailcall"), "rt_f64_box", [sym("f32->f64"), [sym("f32-fma"), sym("x"), sym("y"), sym("z")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f16_bits_to_f32",
            [[sym("h"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("bits"), sym("i64"), [sym("call"), "rt_val_to_i64", sym("h")]]],
                [sym("tailcall"), "rt_f64_box", [sym("f32->f64"), [sym("call"), "rt_f16_to_f32", sym("bits")]]]
            ]
        ],
        [
            sym("routine"),
            "rt_soft_f64_round",
            [[sym("x"), sym("f64")], [sym("mode"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("bx"), sym("i64"), [sym("f64->bits"), sym("x")]],
                    [sym("exp"), sym("i64"), [sym("and"), [sym("shr"), sym("bx"), 52], 2047]],
                    [sym("frac"), sym("i64"), [sym("and"), sym("bx"), 4503599627370495]]
                ],
                [
                    sym("if"),
                    [sym("=="), sym("exp"), 2047],
                    [
                        sym("ret"),
                        [
                            sym("if"),
                            [sym("!="), sym("frac"), 0],
                            [sym("bits->f64"), [sym("or"), sym("bx"), 2251799813685248]],
                            sym("x")
                        ]
                    ]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym(">="), sym("exp"), 1075],
                        [sym("and"), [sym("=="), sym("exp"), 0], [sym("=="), sym("frac"), 0]]
                    ],
                    [sym("ret"), sym("x")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("sgn"), sym("i64"), [sym("and"), sym("bx"), [sym("shl"), 1, 63]]],
                        [sym("m"), sym("f64"), [sym("bits->f64"), [sym("or"), sym("sgn"), [sym("shl"), 1075, 52]]]],
                        [sym("r"), sym("f64"), [sym("fsub"), [sym("fadd"), sym("x"), sym("m")], sym("m")]],
                        [
                            sym("down"),
                            sym("b1"),
                            [
                                sym("or"),
                                [sym("=="), sym("mode"), 0],
                                [sym("and"), [sym("=="), sym("mode"), 2], [sym("=="), sym("sgn"), 0]]
                            ]
                        ],
                        [
                            sym("res"),
                            sym("f64"),
                            [
                                sym("if"),
                                sym("down"),
                                [sym("if"), [sym("f>"), sym("r"), sym("x")], [sym("fsub"), sym("r"), [sym("f"), 1.0]], sym("r")],
                                [sym("if"), [sym("f<"), sym("r"), sym("x")], [sym("fadd"), sym("r"), [sym("f"), 1.0]], sym("r")]
                            ]
                        ]
                    ],
                    [sym("ret"), [sym("bits->f64"), [sym("or"), [sym("f64->bits"), sym("res")], sym("sgn")]]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_soft_f64_floor",
            [[sym("x"), sym("f64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_soft_f64_round", sym("x"), 0]
        ],
        [
            sym("routine"),
            "rt_soft_f64_ceil",
            [[sym("x"), sym("f64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_soft_f64_round", sym("x"), 1]
        ],
        [
            sym("routine"),
            "rt_soft_f64_trunc",
            [[sym("x"), sym("f64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [sym("tailcall"), "rt_soft_f64_round", sym("x"), 2]
        ],
        [
            sym("routine"),
            "rt_b_f32_to_f16_bits",
            [[sym("x"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let*"),
                [
                    [sym("f"), sym("f32"), [sym("f64->f32"), [sym("call"), "rt_f64_unbox", sym("x")]]],
                    [sym("h"), sym("i64"), [sym("call"), "rt_f32_to_f16", sym("f")]]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("h"), 3]]]
            ]
        ]
    ]

# Returns the f64 half of xa-air-rt-w1n-routines: f64 box/unbox and comparisons, the shared power-of-5 table,
# the Eisel-Lemire and exact decimal parsers, raw struct field accessors and the IEEE-754 bit casts, in their
# canonical runtime order.
# local
def xa_air_rt_w1n_flt_routines():
    __th_1 = xa_append_fast(xa_air_rt_w1n_fmx_routines(), xa_air_rt_w1n_fpx_builtins())
    __th_2 = xa_append_fast(xa_air_rt_w1n_f16_routines(), __th_1)
    __th_3 = xa_append_fast(xa_air_rt_w1n_bits_routines(), __th_2)
    __th_4 = xa_append_fast(xa_air_rt_w1n_flt_part_10(), __th_3)
    __th_5 = xa_append_fast(xa_air_rt_w1n_flt_part_9(), __th_4)
    __th_6 = xa_append_fast(xa_air_rt_w1n_flt_part_8(), __th_5)
    __th_7 = xa_append_fast(xa_air_rt_w1n_flt_part_7(), __th_6)
    __th_8 = xa_append_fast(xa_air_rt_w1n_flt_part_6(), __th_7)
    __th_9 = xa_append_fast(xa_air_rt_w1n_flt_part_5(), __th_8)
    __th_10 = xa_append_fast(xa_air_rt_w1n_flt_part_4(), __th_9)
    __th_11 = xa_append_fast(xa_air_rt_w1n_flt_part_3(), __th_10)
    __th_12 = xa_append_fast(xa_air_rt_w1n_flt_part_2(), __th_11)
    return xa_append_fast(xa_air_rt_w1n_flt_part_1(), __th_12)

# Raw-f64 reductions of `f64-vec-sum` and `f64-vec-dot` (the boxed rt_b_f64_vec_sum / rt_b_f64_vec_dot box these
# results), returned in an f64 register. The entries do the exact kind and length checks, then tail-call the chunk
# kernel for a vector below 16384 lanes outside sandbox mode 2, so they need no frame; a larger or sandboxed vector
# takes the `_big` routine (sandbox charge, then the same kernel or the fixed 4-chunk AVX2/FMA reduction). H2L calls
# the entries directly, and both backends treat them as non-collecting call sites (only their raising paths allocate),
# so a result that feeds unboxed f64 arithmetic is never boxed and the caller needs no GC frame for the call.
def xa_air_rt_w1n_f64v_red_routines():
    return [
        [
            sym("routine"),
            "rt_b_f64_vec_sum_u",
            [[sym("v"), sym("val")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("w"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 0], 248],
                            56
                        ]
                    ],
                    [sym("tailcall"), "rt_w1n_err_not_f64v_f64", sym("w")]
                ],
                [
                    sym("let"),
                    [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5]], 8]]],
                    [
                        sym("if"),
                        [sym("or"), [sym(">="), sym("n"), 16384], [sym("=="), [sym("tc-load"), sym("sandbox")], 2]],
                        [sym("tailcall"), "rt_w1n_f64_sum_u_big", sym("v"), sym("n")]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_f64_sum_chunk",
                        sym("v"),
                        0,
                        sym("n"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_f64_sum_u_big",
            [[sym("v"), sym("val")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("n"), 1]]
            ],
            [
                sym("let"),
                [
                    [
                        sym("has_avx"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("n"), 16384],
                    [sym("tailcall"), "rt_w1d_f64_sum_chunk", sym("v"), 0, sym("n"), sym("has_avx")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ch"), sym("i64"), [sym("and"), [sym("shr"), sym("n"), 2], -8]],
                        [
                            sym("c0"),
                            sym("f64"),
                            [sym("call"), "rt_w1d_f64_sum_chunk", sym("v"), 0, sym("ch"), sym("has_avx")]
                        ],
                        [
                            sym("c1"),
                            sym("f64"),
                            [sym("call"), "rt_w1d_f64_sum_chunk", sym("v"), sym("ch"), sym("ch"), sym("has_avx")]
                        ],
                        [
                            sym("c2"),
                            sym("f64"),
                            [sym("call"), "rt_w1d_f64_sum_chunk", sym("v"), [sym("*"), sym("ch"), 2], sym("ch"), sym("has_avx")]
                        ],
                        [sym("s3"), sym("i64"), [sym("*"), sym("ch"), 3]],
                        [
                            sym("c3"),
                            sym("f64"),
                            [
                                sym("call"),
                                "rt_w1d_f64_sum_chunk",
                                sym("v"),
                                sym("s3"),
                                [sym("-"), sym("n"), sym("s3")],
                                sym("has_avx")
                            ]
                        ]
                    ],
                    [
                        sym("ret"),
                        [sym("fadd"), [sym("fadd"), sym("c0"), sym("c1")], [sym("fadd"), sym("c2"), sym("c3")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_vec_dot_u",
            [[sym("a"), sym("val")], [sym("b"), sym("val")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
                    [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wa"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5]], 0], 248],
                            56
                        ]
                    ],
                    [sym("tailcall"), "rt_w1n_err_not_f64v_f64", sym("wa")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wb"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]], 0], 248],
                            56
                        ]
                    ],
                    [sym("tailcall"), "rt_w1n_err_not_f64v_f64", sym("wb")]
                ],
                [
                    sym("let"),
                    [[sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5]], 8]]],
                    [
                        sym("if"),
                        [sym("!="), sym("na"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5]], 8]],
                        [sym("tailcall"), "rt_w1n_prim_oob_f64"]
                    ],
                    [
                        sym("if"),
                        [sym("or"), [sym(">="), sym("na"), 16384], [sym("=="), [sym("tc-load"), sym("sandbox")], 2]],
                        [sym("tailcall"), "rt_w1n_f64_dot_u_big", sym("a"), sym("b"), sym("na")]
                    ],
                    [
                        sym("tailcall"),
                        "rt_w1d_f64_dot_chunk",
                        sym("a"),
                        sym("b"),
                        0,
                        sym("na"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_f64_dot_u_big",
            [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("na"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("na"), 1]]
            ],
            [
                sym("let"),
                [
                    [
                        sym("has_avx"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                    ]
                ],
                [
                    sym("if"),
                    [sym("<"), sym("na"), 16384],
                    [sym("tailcall"), "rt_w1d_f64_dot_chunk", sym("a"), sym("b"), 0, sym("na"), sym("has_avx")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("ch"), sym("i64"), [sym("and"), [sym("shr"), sym("na"), 2], -8]],
                        [
                            sym("c0"),
                            sym("f64"),
                            [sym("call"), "rt_w1d_f64_dot_chunk", sym("a"), sym("b"), 0, sym("ch"), sym("has_avx")]
                        ],
                        [
                            sym("c1"),
                            sym("f64"),
                            [sym("call"), "rt_w1d_f64_dot_chunk", sym("a"), sym("b"), sym("ch"), sym("ch"), sym("has_avx")]
                        ],
                        [
                            sym("c2"),
                            sym("f64"),
                            [
                                sym("call"),
                                "rt_w1d_f64_dot_chunk",
                                sym("a"),
                                sym("b"),
                                [sym("*"), sym("ch"), 2],
                                sym("ch"),
                                sym("has_avx")
                            ]
                        ],
                        [sym("s3"), sym("i64"), [sym("*"), sym("ch"), 3]],
                        [
                            sym("c3"),
                            sym("f64"),
                            [
                                sym("call"),
                                "rt_w1d_f64_dot_chunk",
                                sym("a"),
                                sym("b"),
                                sym("s3"),
                                [sym("-"), sym("na"), sym("s3")],
                                sym("has_avx")
                            ]
                        ]
                    ],
                    [
                        sym("ret"),
                        [sym("fadd"), [sym("fadd"), sym("c0"), sym("c1")], [sym("fadd"), sym("c2"), sym("c3")]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_err_not_f64v_f64",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_f64v", sym("w")],
            [sym("ret"), [sym("f"), 0.0]]
        ],
        [
            sym("routine"),
            "rt_w1n_prim_oob_f64",
            None,
            sym("->"),
            [sym("f64")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_prim_oob"],
            [sym("ret"), [sym("f"), 0.0]]
        ],
        [
            sym("routine"),
            "rt_w1n_err_not_f64_val",
            [[sym("w"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard"), sym("noreturn")],
            [sym("call-void"), "rt_err_not_f64", sym("w")],
            [sym("ret"), [None]]
        ]
    ]

# Unboxed-scalar `f64-vec-axpy` and `f64-vec-scale` entries. H2L calls them when the scalar operand is a proven or
# unboxed f64, so the boxed routines' scalar check could not fail and the caller never boxes it; the boxed routines
# check their scalar in their own order, then tail-call these. The lane kernels hand back the result vector, so the
# in-place axpy needs no frame on its in-place path.
def xa_air_rt_w1n_f64v_blas_routines():
    return [
        [
            sym("routine"),
            "rt_b_f64_vec_axpy_u",
            [[sym("sc"), sym("f64")], [sym("x"), sym("val")], [sym("y"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("let"),
                [
                    [sym("wx"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("wy"), sym("i64"), [sym("val->i64"), sym("y")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wx"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5]], 0], 248],
                            56
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wx")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wy"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wy"), 5]], 0], 248],
                            56
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wy")]
                ],
                [
                    sym("let"),
                    [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5]], 8]]],
                    [
                        sym("if"),
                        [sym("!="), sym("nx"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wy"), 5]], 8]],
                        [sym("tailcall"), "rt_prim_oob_val"]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("tailcall"), "rt_w1n_f64_vec_axpy_u_slow", sym("sc"), sym("x"), sym("y"), sym("nx")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("nx"), 3]]],
                            [sym("cur"), sym("i64"), [sym("hp-get")]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                            [sym("tailcall"), "rt_w1n_f64_vec_axpy_u_slow", sym("sc"), sym("x"), sym("y"), sym("nx")]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("cur")],
                            0,
                            [sym("or"), [sym("shl"), sym("totb"), 8], 56]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8, sym("nx")],
                        [
                            sym("let"),
                            [
                                [
                                    sym("has_avx"),
                                    sym("i64"),
                                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                                ]
                            ],
                            [
                                sym("tailcall"),
                                "rt_w1d_f64_axpy_lanes",
                                [sym("+"), sym("cur"), 16],
                                [sym("+"), sym("wx"), 11],
                                [sym("+"), sym("wy"), 11],
                                [sym("if"), [sym("!="), sym("has_avx"), 0], [sym("shr"), sym("nx"), 2], 0],
                                [sym("if"), [sym("!="), sym("has_avx"), 0], [sym("and"), sym("nx"), 3], sym("nx")],
                                sym("sc"),
                                [sym("i64->val"), [sym("or"), sym("cur"), 5]]
                            ]
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_f64_vec_axpy_u_slow",
            [[sym("sc"), sym("f64")], [sym("x"), sym("val")], [sym("y"), sym("val")], [sym("nx"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("nx"), 1]]
            ],
            [
                sym("let*"),
                [
                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("*"), sym("nx"), 8]]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                    [
                        sym("has_avx"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                    ]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 56]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("nx")],
                [
                    sym("tailcall"),
                    "rt_w1d_f64_axpy_lanes",
                    [sym("+"), sym("p"), 16],
                    [sym("+"), [sym("val->i64"), sym("x")], 11],
                    [sym("+"), [sym("val->i64"), sym("y")], 11],
                    [sym("if"), [sym("!="), sym("has_avx"), 0], [sym("shr"), sym("nx"), 2], 0],
                    [sym("if"), [sym("!="), sym("has_avx"), 0], [sym("and"), sym("nx"), 3], sym("nx")],
                    sym("sc"),
                    [sym("i64->val"), [sym("or"), sym("p"), 5]]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_fbip_f64_vec_axpy_u",
            [[sym("sc"), sym("f64")], [sym("x"), sym("val")], [sym("y"), sym("val")]],
            sym("->"),
            [sym("val")],
            [sym("attrs"), sym("noguard")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("tailcall"), "rt_b_f64_vec_axpy_u", sym("sc"), sym("x"), sym("y")]
            ],
            [
                sym("let"),
                [
                    [sym("wx"), sym("i64"), [sym("val->i64"), sym("x")]],
                    [sym("wy"), sym("i64"), [sym("val->i64"), sym("y")]]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wx"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5]], 0], 248],
                            56
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wx")]
                ],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wy"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wy"), 5]], 0], 248],
                            56
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wy")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("oy"), sym("i64"), [sym("-"), sym("wy"), 5]],
                        [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                        [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                        [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                        [sym("lo"), sym("i64"), [sym("select"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]]
                    ],
                    [
                        sym("if"),
                        [
                            sym("and"),
                            [sym("or"), [sym("u<"), sym("oy"), sym("lo")], [sym("u>="), sym("oy"), sym("ne")]],
                            [
                                sym("or"),
                                [sym("!="), sym("ab"), 0],
                                [sym("!="), [sym("tc-load"), sym("arena-depth")], 0],
                                [
                                    sym("and"),
                                    [sym("!="), [sym("tc-load"), sym("sandbox")], 0],
                                    [sym("!="), [sym("tc-load"), sym("sandbox")], 3]
                                ],
                                [sym("u<"), sym("oy"), [sym("tc-load"), sym("old-start")]],
                                [sym("u>="), sym("oy"), [sym("tc-load"), sym("old-bump")]]
                            ]
                        ],
                        [sym("tailcall"), "rt_b_f64_vec_axpy_u", sym("sc"), sym("x"), sym("y")]
                    ],
                    [
                        sym("let"),
                        [
                            [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5]], 8]],
                            [
                                sym("has_avx"),
                                sym("i64"),
                                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0]
                            ]
                        ],
                        [
                            sym("if"),
                            [sym("!="), sym("nx"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oy")], 8]],
                            [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                            sym("tailcall"),
                            "rt_w1d_f64_axpy_lanes",
                            [sym("+"), sym("wy"), 11],
                            [sym("+"), sym("wx"), 11],
                            [sym("+"), sym("wy"), 11],
                            [sym("if"), [sym("!="), sym("has_avx"), 0], [sym("shr"), sym("nx"), 2], 0],
                            [sym("if"), [sym("!="), sym("has_avx"), 0], [sym("and"), sym("nx"), 3], sym("nx")],
                            sym("sc"),
                            sym("y")
                        ]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_b_f64_vec_scale_u",
            [[sym("v"), sym("val")], [sym("sc"), sym("f64")]],
            sym("->"),
            [sym("val")],
            [
                sym("let"),
                [[sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]],
                [
                    sym("if"),
                    [
                        sym("or"),
                        [sym("!="), [sym("and"), sym("wv"), 7], 5],
                        [
                            sym("!="),
                            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5]], 0], 248],
                            56
                        ]
                    ],
                    [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wv")]
                ],
                [
                    sym("let*"),
                    [
                        [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5]], 8]],
                        [sym("totb"), sym("i64"), [sym("+"), 16, [sym("shl"), sym("n"), 3]]]
                    ],
                    [
                        sym("if"),
                        [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                        [sym("tailcall"), "rt_w1n_f64_vec_scale_u_slow", sym("v"), sym("sc"), sym("n")]
                    ],
                    [
                        sym("let*"),
                        [
                            [sym("cur"), sym("i64"), [sym("hp-get")]],
                            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                        ],
                        [
                            sym("if"),
                            [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                            [sym("tailcall"), "rt_w1n_f64_vec_scale_u_slow", sym("v"), sym("sc"), sym("n")]
                        ],
                        [sym("hp-set"), sym("nxt")],
                        [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("cur")],
                            0,
                            [sym("or"), [sym("shl"), sym("totb"), 8], 56]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8, sym("n")],
                        [
                            sym("call-void"),
                            "rt_w1d_f64_scale_lanes",
                            [sym("+"), sym("cur"), 16],
                            [sym("+"), sym("wv"), 11],
                            sym("n"),
                            sym("sc")
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5]]]
                    ]
                ]
            ]
        ],
        [
            sym("routine"),
            "rt_w1n_f64_vec_scale_u_slow",
            [[sym("v"), sym("val")], [sym("sc"), sym("f64")], [sym("n"), sym("i64")]],
            sym("->"),
            [sym("val")],
            [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("n"), 1]]
            ],
            [
                sym("let*"),
                [
                    [sym("totb"), sym("i64"), [sym("+"), 16, [sym("*"), sym("n"), 8]]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0, [sym("or"), [sym("shl"), sym("totb"), 8], 56]],
                [sym("store"), sym("i64"), sym("pp"), 8, sym("n")],
                [
                    sym("call-void"),
                    "rt_w1d_f64_scale_lanes",
                    [sym("+"), sym("p"), 16],
                    [sym("+"), [sym("val->i64"), sym("v")], 11],
                    sym("n"),
                    sym("sc")
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5]]]
            ]
        ]
    ]

# The f64 binary-op routines followed by the raw-f64 f64-vec reductions and unboxed-scalar BLAS-1 entries.
def xa_air_rt_w1n_f64_ops():
    return append(
        xa_air_rt_w1n_f64_binops(),
        append(xa_air_rt_w1n_f64v_red_routines(), xa_air_rt_w1n_f64v_blas_routines())
    )

# Public export returning Wave 1 Numerics Alien-S v2 routines: arbitrary-precision BigInt ops,
# fixnum/f64 arithmetic, Ryu shortest-decimal f64->str, and Eisel-Lemire/exact str->f64 parsing.
def xa_air_rt_w1n_routines():
    return append(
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

