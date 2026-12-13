// [Alien pure view (ts) | 56 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
const al_bool = (x: any): any => (x ? true : null); // Alien predicates return true or null (nil)
const al_eq = (a: any, b: any): any => (a === b ? true : null); // eq: identity (numbers by value; returns true or null)
function al_div(a: any, b: any): any { // integers (BigInt): floored division (rounds toward -infinity); f64: true division; mixing is an error
  if (typeof a === "bigint" && typeof b === "bigint") {
    if (b === 0n) throw new Error("division by zero");
    const q = a / b; return (a % b !== 0n && (a < 0n) !== (b < 0n)) ? q - 1n : q;
  }
  if (typeof a === "number" && typeof b === "number") return a / b;
  throw new TypeError("Cannot mix integer and float operands");
}
function al_mod(a: any, b: any): any { // integer floored modulo: result has the sign of b
  if (typeof a !== "bigint" || typeof b !== "bigint") throw new TypeError("mod expects integer operands");
  if (b === 0n) throw new Error("division by zero");
  const m = a % b;
  return (m !== 0n && (m < 0n) !== (b < 0n)) ? m + b : m;
}

/** Stage-0 tail-recursive helper extracting fixed-width little-endian bytes from an integer. */
export function xaAirRtW1nU64Bytes(v: unknown, k: unknown, acc: unknown): unknown {
  if ((k <= 0n)) {
    return reverse(acc);
  } else {
    const q = al_div(v, 256n);
    return xaAirRtW1nU64Bytes(q, (k - 1n), cons((v - (q * 256n)), acc));
  }
}

/** Flattens a list of 64-bit unsigned table entries into contiguous little-endian raw bytes. */
export function xaAirRtW1nU64sBytes(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    const bs = xaAirRtW1nU64Bytes(head(xs), 8n, null);
    return xaAirRtW1nU64sBytes(tail(xs), xaRevPrepend(bs, acc));
  }
}

/** Returns the Ryu compressed 128-bit positive power-of-5 base table (26 u64 words) for f64 formatting. */
export function xaAirRtW1nRyuBspList(): unknown {
  return [
    0n,
    1152921504606846976n,
    0n,
    1490116119384765625n,
    1032610780636961552n,
    1925929944387235853n,
    7910200175544436838n,
    1244603055572228341n,
    16941905809032713930n,
    1608611746708759036n,
    13024893955298202172n,
    2079081953128979843n,
    6607496772837067824n,
    1343575221513417750n,
    17332926989895652603n,
    1736530273035216783n,
    13037379183483547984n,
    2244412773384604712n,
    1605989338741628675n,
    1450417759929778918n,
    9630225068416591280n,
    1874621017369538693n,
    665883850346957067n,
    1211445438634777304n,
    14931890668723713708n,
    1565756531257009982n
  ];
}

/** Returns the Ryu compressed 128-bit inverse power-of-5 base table (30 u64 words) for f64 formatting. */
export function xaAirRtW1nRyuBinvList(): unknown {
  return [
    1n,
    2305843009213693952n,
    5955668970331000884n,
    1784059615882449851n,
    8982663654677661702n,
    1380349269358112757n,
    7286864317269821294n,
    2135987035920910082n,
    7005857020398200553n,
    1652639921975621497n,
    17965325103354776697n,
    1278668206209430417n,
    8928596168509315048n,
    1978643211784836272n,
    10075671573058298858n,
    1530901034580419511n,
    597001226353042382n,
    1184477304306571148n,
    1527430471115325346n,
    1832889850782397517n,
    12533209867169019542n,
    1418129833677084982n,
    5577825024675947042n,
    2194449627517475473n,
    11006974540203867551n,
    1697873161311732311n,
    10313493231639821582n,
    1313665730009899186n,
    12701016819766672773n,
    2032799256770390445n
  ];
}

/** Returns the Ryu carry/correction words used to reconstruct full-precision positive power-of-5 factors. */
export function xaAirRtW1nRyuCspList(): unknown {
  return [
    0n,
    0n,
    6442779239488946176n,
    6220972010396472661n,
    4635703820235900164n,
    4922510535042617669n,
    4611756388334785872n,
    6149196236022088768n,
    4617668810500292677n,
    5854773340573897045n,
    261n
  ];
}

/** Returns the Ryu carry/correction words used to reconstruct full-precision inverse power-of-5 factors. */
export function xaAirRtW1nRyuCinvList(): unknown {
  return [
    289731507291178324n,
    18018882724040704n,
    4689748411610628096n,
    281767034487892n,
    4899916674825715712n,
    6148821228368249936n,
    4611756388537161044n,
    286972551626753n,
    384307163839943697n,
    4612811919680673024n,
    84148496n
  ];
}

/** Generates exact 64-bit powers of 5 (5^0..5^(n-1)) for Ryu scaling and Eisel-Lemire decimal parsing. */
export function xaAirRtW1nP5ListLoop(n: unknown, cur: unknown, acc: unknown): unknown {
  if ((n <= 0n)) {
    return reverse(acc);
  } else {
    return xaAirRtW1nP5ListLoop((n - 1n), (cur * 5n), cons(cur, acc));
  }
}

/**
 * Cache the first 64 exact Ryu factors per direction. e is the leading power of two in 5^q.
 * Larger exponents still use the compact tables; both paths return the same 125-bit factor.
 */
export function xaAirRtW1nRyuHot(q: unknown, p: unknown, e: unknown, inv: unknown, acc: unknown): unknown {
  if ((q >= 64n)) {
    return reverse(acc);
  } else {
    const v = (
      al_truthy(inv)
        ? (al_div((e * 42535295865117307932921825928971026432n), p) + 1n)
        : al_div((p * 21267647932558653966460912964485513216n), e)
    );
    const u = 18446744073709551616n;
    const next = (p * 5n);
    const e4 = (e * 4n);
    return xaAirRtW1nRyuHot((q + 1n), next, ((next >= (e4 * 2n)) ? (e4 * 2n) : e4), inv, cons(al_div(v, u), cons(al_mod(v, u), acc)));
  }
}

/**
 * Multiplicative-inverse divisibility pairs for 5^p, p = 0..23: (inv(5)^p mod 2^64, floor((2^64 - 1) / 5^p)). A u64 v is
 * a multiple of 5^p exactly when (v * inv) mod 2^64 <= the bound, the O(1) form of Ryu's 5^q trailing-zero loops.
 */
export function xaAirRtW1nP5divList(p: unknown, inv: unknown, p5: unknown, acc: unknown): unknown {
  if ((p > 23n)) {
    return reverse(acc);
  } else {
    return xaAirRtW1nP5divList((p + 1n), al_mod((inv * 14757395258967641293n), 18446744073709551616n), (p5 * 5n), cons(al_div(18446744073709551615n, p5), cons(inv, acc)));
  }
}

/** Returns IEEE-754 bit patterns for exact f64 powers of 10 (10^0..10^22) for fast float conversion. */
export function xaAirRtW1nF64Pow10List(): unknown {
  return [
    4607182418800017408n,
    4621819117588971520n,
    4636737291354636288n,
    4652007308841189376n,
    4666723172467343360n,
    4681608360884174848n,
    4696837146684686336n,
    4711630319722168320n,
    4726483295884279808n,
    4741671816366391296n,
    4756540486875873280n,
    4771362005757984768n,
    4786511204640096256n,
    4801453603149578240n,
    4816244402031689728n,
    4831355200913801216n,
    4846369599423283200n,
    4861130398305394688n,
    4876203697187506176n,
    4891288408196988160n,
    4906019910204099648n,
    4921056587992461136n,
    4936209963552724370n
  ];
}

/**
 * Returns the 20 unsigned 64-bit powers of ten (10^0..10^19) emitted into `rt_d_ryu_pow10_u64`: Ryu digit counts,
 * fraction splits and the floor(log10) of any u64 interval width index it directly.
 */
export function xaAirRtW1nPow10U64List(): unknown {
  return [
    1n,
    10n,
    100n,
    1000n,
    10000n,
    100000n,
    1000000n,
    10000000n,
    100000000n,
    1000000000n,
    10000000000n,
    100000000000n,
    1000000000000n,
    10000000000000n,
    100000000000000n,
    1000000000000000n,
    10000000000000000n,
    100000000000000000n,
    1000000000000000000n,
    10000000000000000000n
  ];
}

/**
 * Builds the raw byte table of 100 pre-allocated 24-byte Alien string heap objects ("0".."99")
 * so rt_b_number_to_string returns static immutable strings with zero nursery allocation for 0..99.
 */
export function xaAirRtW1nI100StrsRev(n: unknown, acc: unknown): unknown {
  if ((n < 0n)) {
    return acc;
  } else {
    const two = al_bool((n >= 10n));
    const q = (al_truthy(two) ? al_div(n, 10n) : 0n);
    const b0 = ((al_truthy(two) ? q : n) + 48n);
    const b1 = (al_truthy(two) ? ((n - (q * 10n)) + 48n) : 0n);
    const slen = (al_truthy(two) ? 2n : 1n);
    const __th_1 = acc;
    const __th_2 = cons(0n, __th_1);
    const __th_3 = cons(0n, __th_2);
    const __th_4 = cons(0n, __th_3);
    const __th_5 = cons(0n, __th_4);
    const __th_6 = cons(0n, __th_5);
    const __th_7 = cons(0n, __th_6);
    const __th_8 = cons(b1, __th_7);
    const __th_9 = cons(b0, __th_8);
    const __th_10 = cons(0n, __th_9);
    const __th_11 = cons(0n, __th_10);
    const __th_12 = cons(0n, __th_11);
    const __th_13 = cons(0n, __th_12);
    const __th_14 = cons(0n, __th_13);
    const __th_15 = cons(0n, __th_14);
    const __th_16 = cons(0n, __th_15);
    const __th_17 = cons(slen, __th_16);
    const __th_18 = cons(0n, __th_17);
    const __th_19 = cons(0n, __th_18);
    const __th_20 = cons(0n, __th_19);
    const __th_21 = cons(0n, __th_20);
    const __th_22 = cons(0n, __th_21);
    const __th_23 = cons(0n, __th_22);
    const __th_24 = cons(24n, __th_23);
    const __th_25 = cons(16n, __th_24);
    return xaAirRtW1nI100StrsRev((n - 1n), __th_25);
  }
}

/**
 * Public export returning Wave 1 Numerics static (data ...) forms: special-float/error strings,
 * cached 0..99 string table, 2-digit decimal pair table, exact f64 powers of 10, and compressed Ryu tables.
 */
export function xaAirRtW1nData(): unknown {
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
    [sym("data"), "rt_d_w1n_i100_strs", "raw", xaAirRtW1nI100StrsRev(99n, null)],
    [sym("data"), "rt_d_f64_pow10", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nF64Pow10List(), null)],
    [
      sym("data"),
      "rt_d_w1n_ryu_hot_pos",
      "raw",
      xaAirRtW1nU64sBytes(xaAirRtW1nRyuHot(0n, 1n, 1n, null, null), null)
    ],
    [
      sym("data"),
      "rt_d_w1n_ryu_hot_inv",
      "raw",
      xaAirRtW1nU64sBytes(xaAirRtW1nRyuHot(0n, 1n, 1n, true, null), null)
    ],
    [sym("data"), "rt_d_ryu_pow10_u64", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nPow10U64List(), null)],
    [
      sym("data"),
      "rt_d_w1n_p5div",
      "raw",
      xaAirRtW1nU64sBytes(xaAirRtW1nP5divList(0n, 1n, 1n, null), null)
    ],
    [sym("data"), "rt_d_ryu_p5", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nP5ListLoop(26n, 1n, null), null)],
    [sym("data"), "rt_d_ryu_bsp", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nRyuBspList(), null)],
    [sym("data"), "rt_d_ryu_binv", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nRyuBinvList(), null)],
    [sym("data"), "rt_d_ryu_csp", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nRyuCspList(), null)],
    [sym("data"), "rt_d_ryu_cinv", "raw", xaAirRtW1nU64sBytes(xaAirRtW1nRyuCinvList(), null)]
  ];
}

/** Scan a bounded byte span once (with 8-byte SWAR chunks for long fixnums). A non-fixnum result encodes the first digit's offset and the minus flag. */
export function xaAirRtW1nParseFixnumFastRoutine(): unknown {
  return [
    sym("routine"),
    "rt_w1n_parse_fixnum_fast",
    [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [sym("if"), [sym("<="), sym("n"), 0n], [sym("ret"), 0n]],
    [
      sym("let*"),
      [
        [sym("end"), sym("i64"), [sym("+"), sym("buf"), sym("n")]],
        [sym("p"), sym("i64"), sym("buf")],
        [
          sym("c"),
          sym("i64"),
          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n]]
        ],
        [sym("mask"), sym("i64"), 0n]
      ],
      [
        sym("if"),
        [sym("u<="), sym("c"), 32n],
        [
          sym("while"),
          [sym("u<"), sym("p"), sym("end")],
          [
            sym("set!"),
            sym("c"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n]]
          ],
          [sym("if"), [sym("u>"), sym("c"), 32n], [sym("break")]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("c"), 32n],
              [sym("!="), sym("c"), 10n],
              [sym("!="), sym("c"), 9n],
              [sym("!="), sym("c"), 13n]
            ],
            [sym("break")]
          ],
          [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]
        ]
      ],
      [sym("if"), [sym("u>="), sym("p"), sym("end")], [sym("ret"), 0n]],
      [
        sym("if"),
        [sym("=="), sym("c"), 45n],
        [sym("progn"), [sym("set!"), sym("mask"), -1n], [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]],
        [sym("if"), [sym("=="), sym("c"), 43n], [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]]
      ],
      [
        sym("if"),
        [sym("u>"), [sym("-"), sym("end"), sym("p")], 18n],
        [
          sym("ret"),
          [
            sym("or"),
            [sym("shl"), [sym("-"), sym("p"), sym("buf")], 2n],
            [sym("select"), [sym("=="), sym("mask"), 0n], 1n, 3n]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("acc"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("u<="), [sym("+"), sym("p"), 8n], sym("end")],
          [
            sym("let"),
            [
              [
                sym("v0"),
                sym("i64"),
                [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n], 3472328296227680304n]
              ]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("and"),
                  [sym("or"), sym("v0"), [sym("+"), sym("v0"), 434041037028460038n]],
                  -1085102592571150096n
                ],
                0n
              ],
              [sym("break")]
            ],
            [
              sym("let*"),
              [
                [
                  sym("v1"),
                  sym("i64"),
                  [sym("and"), [sym("shr"), [sym("*"), sym("v0"), 2561n], 8n], 71777214294589695n]
                ],
                [
                  sym("v2"),
                  sym("i64"),
                  [sym("and"), [sym("shr"), [sym("*"), sym("v1"), 6553601n], 16n], 281470681808895n]
                ],
                [sym("d8"), sym("i64"), [sym("shr"), [sym("*"), sym("v2"), 42949672960001n], 32n]]
              ],
              [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 100000000n], sym("d8")]],
              [sym("set!"), sym("p"), [sym("+"), sym("p"), 8n]]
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
                [
                  sym("-"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("p")], 0n]],
                  48n
                ]
              ]
            ],
            [sym("if"), [sym("u>"), sym("d"), 9n], [sym("break")]],
            [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10n], sym("d")]],
            [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]
          ]
        ],
        [sym("ret"), [sym("shl"), [sym("-"), [sym("xor"), sym("acc"), sym("mask")], sym("mask")], 3n]]
      ]
    ]
  ];
}

/**
 * Typed Alien-S decimal exponent scanner leaf (`(slice u8) pos -> i64`, `noguard`, checked `at` proven in bounds).
 * Shared by `rt_el_scan` and `rt_f64_parse_exact`; parses `e`/`E`, optional sign, and digits clamped once `e_val > 10^14`.
 */
export function xaAirRtW1nScanDecExpRoutine(): unknown {
  return xaAirRtSExpand(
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
          [sym("e_val"), sym("i64"), 0n],
          [sym("e_neg"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<"), sym("i"), 0n], [sym(">="), sym("i"), sym("n")]],
          [sym("return"), 0n]
        ],
        [
          sym("let*"),
          [[sym("ce"), sym("i64"), [sym("at"), sym("s"), sym("i")]]],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("ce"), 101n], [sym("!="), sym("ce"), 69n]],
            [sym("return"), 0n]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
          [
            sym("if"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [[sym("ce1"), sym("i64"), [sym("at"), sym("s"), sym("i")]]],
              [
                sym("if"),
                [sym("="), sym("ce1"), 45n],
                [sym("progn"), [sym("set!"), sym("e_neg"), 1n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]],
                [sym("if"), [sym("="), sym("ce1"), 43n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]
              ]
            ]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [[sym("d"), sym("i64"), [sym("-"), [sym("at"), sym("s"), sym("i")], 48n]]],
              [
                sym("if"),
                [sym("u>"), sym("d"), 9n],
                [
                  sym("return"),
                  [sym("if"), [sym("!="), sym("e_neg"), 0n], [sym("-"), 0n, sym("e_val")], sym("e_val")]
                ]
              ],
              [
                sym("if"),
                [sym("<="), sym("e_val"), 100000000000000n],
                [sym("set!"), sym("e_val"), [sym("+"), [sym("*"), sym("e_val"), 10n], sym("d")]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [
            sym("return"),
            [sym("if"), [sym("!="), sym("e_neg"), 0n], [sym("-"), 0n, sym("e_val")], sym("e_val")]
          ]
        ]
      ]
    ]
  );
}

/**
 * Alien-S let* bindings converting r (< 10^8) into its eight ASCII digits as the i64 `out`, first digit in the low byte,
 * with no table loads: 4+4 digits into 32-bit lanes, 2+2 into 16-bit lanes, then tens/ones bytes plus '0'. Lane
 * products stay below their lane width, so no carry crosses lanes.
 */
export function xaAirRtW1nSwar8Binds(r: unknown, out: unknown): unknown {
  return [
    [sym("sw_h"), sym("i64"), [sym("shr"), [sym("*"), r, 109951163n], 40n]],
    [
      sym("sw_v"),
      sym("i64"),
      [sym("or"), sym("sw_h"), [sym("shl"), [sym("-"), r, [sym("*"), sym("sw_h"), 10000n]], 32n]]
    ],
    [
      sym("sw_t"),
      sym("i64"),
      [sym("and"), [sym("shr"), [sym("*"), sym("sw_v"), 10486n], 20n], 545460846719n]
    ],
    [
      sym("sw_w"),
      sym("i64"),
      [sym("+"), [sym("shl"), sym("sw_v"), 16n], [sym("*"), sym("sw_t"), -6553599n]]
    ],
    [
      sym("sw_d"),
      sym("i64"),
      [sym("and"), [sym("shr"), [sym("*"), sym("sw_w"), 103n], 10n], 4222189076152335n]
    ],
    [
      out,
      sym("i64"),
      [
        sym("+"),
        [sym("+"), [sym("shl"), sym("sw_w"), 8n], [sym("*"), sym("sw_d"), -2559n]],
        3472328296227680304n
      ]
    ]
  ];
}

/** Alien-S expression for exact decimal digit count (`1..8`) of `x` (`0 <= x < 10^8`) in 3 comparisons. */
export function xaAirRtW1nDlen8(x: unknown): unknown {
  return [
    sym("if"),
    [sym("u<"), x, 10000n],
    [
      sym("if"),
      [sym("u<"), x, 100n],
      [sym("if"), [sym("u<"), x, 10n], 1n, 2n],
      [sym("if"), [sym("u<"), x, 1000n], 3n, 4n]
    ],
    [
      sym("if"),
      [sym("u<"), x, 1000000n],
      [sym("if"), [sym("u<"), x, 100000n], 5n, 6n],
      [sym("if"), [sym("u<"), x, 10000000n], 7n, 8n]
    ]
  ];
}

/** Alien-S statement storing exact `d` (`1..8`) decimal digits of `x` (`0 <= x < 10^8`) at `dst[0..d)` via SWAR8. */
export function xaAirRtW1nPutD8(dst: unknown, x: unknown, d: unknown): unknown {
  return [
    sym("if"),
    [sym("=="), d, 1n],
    [sym("store"), sym("i8"), dst, 0n, [sym("trunc"), sym("i8"), [sym("+"), x, 48n]]],
    [
      sym("let*"),
      append(
        xaAirRtW1nSwar8Binds(x, sym("sw_o")),
        [[sym("sw_r"), sym("i64"), [sym("shr"), sym("sw_o"), [sym("shl"), [sym("-"), 8n, d], 3n]]]]
      ),
      [
        sym("if"),
        [sym("=="), d, 8n],
        [sym("store"), sym("i64"), dst, 0n, sym("sw_r")],
        [
          sym("if"),
          [sym("u>="), d, 4n],
          [
            sym("let"),
            [[sym("sh4"), sym("i64"), [sym("shl"), [sym("-"), d, 4n], 3n]]],
            [sym("store"), sym("i32"), dst, 0n, [sym("trunc"), sym("i32"), sym("sw_r")]],
            [
              sym("store"),
              sym("i32"),
              dst,
              [sym("-"), d, 4n],
              [sym("trunc"), sym("i32"), [sym("shr"), sym("sw_r"), sym("sh4")]]
            ]
          ],
          [
            sym("let"),
            [[sym("sh2"), sym("i64"), [sym("shl"), [sym("-"), d, 2n], 3n]]],
            [sym("store"), sym("i16"), dst, 0n, [sym("trunc"), sym("i16"), sym("sw_r")]],
            [
              sym("store"),
              sym("i16"),
              dst,
              [sym("-"), d, 2n],
              [sym("trunc"), sym("i16"), [sym("shr"), sym("sw_r"), sym("sh2")]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Returns both `rt_ryu_format` (call-free leaf checking ieee_exp in [872, 1292] upfront to kill abs_bits/sign immediately)
 * and `rt_ryu` (general subnormal/cold-exponent path) as one static quoted bundle (>= 128 cells, zero init-prefix heap).
 */
export function xaAirRtW1nRyuFormatRoutines(): unknown {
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
        [[sym("ieee_exp"), sym("i64"), [sym("shr"), sym("abs_bits"), 52n]]],
        [
          sym("if"),
          [sym("u>="), [sym("-"), sym("ieee_exp"), 872n], 421n],
          [sym("tailcall"), "rt_ryu", sym("abs_bits"), sym("sign"), sym("buf")]
        ],
        [
          sym("let*"),
          [
            [sym("ieee_mant"), sym("i64"), [sym("and"), sym("abs_bits"), 4503599627370495n]],
            [sym("m2"), sym("i64"), [sym("or"), sym("ieee_mant"), 4503599627370496n]],
            [sym("e2"), sym("i64"), [sym("-"), sym("ieee_exp"), 1077n]],
            [sym("mm_shift"), sym("i64"), [sym("select"), [sym("!="), sym("ieee_mant"), 0n], 1n, 0n]],
            [sym("even"), sym("i64"), [sym("xor"), [sym("and"), sym("ieee_mant"), 1n], 1n]],
            [sym("mv"), sym("i64"), [sym("shl"), sym("m2"), 2n]],
            [sym("ix"), sym("i64"), 0n],
            [sym("tbl"), sym("i64"), 0n],
            [
              sym("jf"),
              sym("i64"),
              [
                sym("or"),
                [sym("shl"), sym("sign"), 8n],
                [sym("or"), [sym("shl"), sym("even"), 9n], [sym("shl"), sym("mm_shift"), 13n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym(">="), sym("e2"), 0n],
            [
              sym("let"),
              [
                [
                  sym("q"),
                  sym("i64"),
                  [
                    sym("-"),
                    [sym("shr"), [sym("*"), sym("e2"), 78913n], 18n],
                    [sym("select"), [sym(">"), sym("e2"), 3n], 1n, 0n]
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
                      [sym("-"), [sym("+"), [sym("shr"), [sym("*"), sym("q"), 1217359n], 19n], sym("q")], sym("e2")],
                      61n
                    ],
                    [sym("shl"), sym("q"), 16n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<="), sym("q"), 21n],
                [
                  sym("let*"),
                  [
                    [
                      sym("dp"),
                      sym("ptr"),
                      [
                        sym("ptr+"),
                        [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w1n_p5div"]]],
                        [sym("shl"), sym("q"), 4n]
                      ]
                    ],
                    [sym("inv"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0n]],
                    [sym("lim"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8n]]
                  ],
                  [
                    sym("if"),
                    [sym("u<="), [sym("*"), sym("mv"), -3689348814741910323n], 3689348814741910323n],
                    [
                      sym("if"),
                      [sym("u<="), [sym("*"), sym("mv"), sym("inv")], sym("lim")],
                      [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 1024n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("even"), 0n],
                      [
                        sym("if"),
                        [
                          sym("u<="),
                          [sym("*"), [sym("-"), sym("mv"), [sym("+"), 1n, sym("mm_shift")]], sym("inv")],
                          sym("lim")
                        ],
                        [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 2048n]]
                      ],
                      [
                        sym("if"),
                        [sym("u<="), [sym("*"), [sym("+"), sym("mv"), 2n], sym("inv")], sym("lim")],
                        [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 4096n]]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("ae2"), sym("i64"), [sym("-"), 0n, sym("e2")]],
                [
                  sym("q"),
                  sym("i64"),
                  [
                    sym("-"),
                    [sym("shr"), [sym("*"), sym("ae2"), 732923n], 20n],
                    [sym("select"), [sym(">"), sym("ae2"), 1n], 1n, 0n]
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
                    [sym("+"), [sym("-"), sym("q"), [sym("shr"), [sym("*"), sym("ii"), 1217359n], 19n]], 60n],
                    [sym("shl"), [sym("+"), sym("q"), sym("e2")], 16n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<="), sym("q"), 1n],
                [
                  sym("set!"),
                  sym("jf"),
                  [sym("or"), sym("jf"), [sym("select"), [sym("!="), sym("even"), 0n], 3072n, 5120n]]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("q"), 63n],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("mv"), [sym("-"), [sym("shl"), 1n, sym("q")], 1n]], 0n],
                    [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 1024n]]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("ep"), sym("ptr"), [sym("ptr+"), [sym("i64->ptr"), sym("tbl")], [sym("shl"), sym("ix"), 4n]]],
              [sym("elo"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
              [sym("ehi"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]],
              [sym("jj"), sym("i64"), [sym("and"), sym("jf"), 63n]],
              [sym("sh"), sym("i64"), [sym("-"), 64n, sym("jj")]],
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
                    [sym("+"), sym("rh"), [sym("select"), [sym("u<"), sym("rm"), sym("rl")], 1n, 0n]],
                    sym("sh")
                  ]
                ]
              ],
              [sym("mp"), sym("i64"), [sym("+"), sym("mv"), 2n]],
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
                      [sym("+"), sym("ph"), [sym("select"), [sym("u<"), sym("pm"), sym("pl")], 1n, 0n]],
                      sym("sh")
                    ]
                  ],
                  [sym("and"), [sym("shr"), sym("jf"), 12n], 1n]
                ]
              ],
              [
                sym("mn"),
                sym("i64"),
                [sym("-"), sym("mv"), [sym("+"), 1n, [sym("and"), [sym("shr"), sym("jf"), 13n], 1n]]]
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
                  [sym("+"), sym("nh"), [sym("select"), [sym("u<"), sym("nm"), sym("nl")], 1n, 0n]],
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
          [sym("ieee_exp"), sym("i64"), [sym("shr"), sym("abs_bits"), 52n]],
          [sym("ieee_mant"), sym("i64"), [sym("and"), sym("abs_bits"), 4503599627370495n]],
          [
            sym("m2"),
            sym("i64"),
            [
              sym("select"),
              [sym("=="), sym("ieee_exp"), 0n],
              sym("ieee_mant"),
              [sym("or"), sym("ieee_mant"), 4503599627370496n]
            ]
          ],
          [
            sym("e2"),
            sym("i64"),
            [sym("-"), [sym("select"), [sym("=="), sym("ieee_exp"), 0n], 1n, sym("ieee_exp")], 1077n]
          ],
          [
            sym("mm_shift"),
            sym("i64"),
            [
              sym("select"),
              [sym("or"), [sym("!="), sym("ieee_mant"), 0n], [sym("u<="), sym("ieee_exp"), 1n]],
              1n,
              0n
            ]
          ],
          [sym("even"), sym("i64"), [sym("xor"), [sym("and"), sym("ieee_mant"), 1n], 1n]],
          [sym("mv"), sym("i64"), [sym("shl"), sym("m2"), 2n]],
          [sym("ix"), sym("i64"), 0n],
          [
            sym("jf"),
            sym("i64"),
            [
              sym("or"),
              [sym("shl"), sym("sign"), 8n],
              [sym("or"), [sym("shl"), sym("even"), 9n], [sym("shl"), sym("mm_shift"), 13n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym(">="), sym("e2"), 0n],
          [
            sym("let"),
            [
              [
                sym("q"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("shr"), [sym("*"), sym("e2"), 78913n], 18n],
                  [sym("select"), [sym(">"), sym("e2"), 3n], 1n, 0n]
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
                    [sym("-"), [sym("+"), [sym("shr"), [sym("*"), sym("q"), 1217359n], 19n], sym("q")], sym("e2")],
                    61n
                  ],
                  [sym("shl"), sym("q"), 16n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<="), sym("q"), 21n],
              [
                sym("let*"),
                [
                  [
                    sym("dp"),
                    sym("ptr"),
                    [
                      sym("ptr+"),
                      [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w1n_p5div"]]],
                      [sym("shl"), sym("q"), 4n]
                    ]
                  ],
                  [sym("inv"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 0n]],
                  [sym("lim"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8n]]
                ],
                [
                  sym("if"),
                  [sym("u<="), [sym("*"), sym("mv"), -3689348814741910323n], 3689348814741910323n],
                  [
                    sym("if"),
                    [sym("u<="), [sym("*"), sym("mv"), sym("inv")], sym("lim")],
                    [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 1024n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("even"), 0n],
                    [
                      sym("if"),
                      [
                        sym("u<="),
                        [sym("*"), [sym("-"), sym("mv"), [sym("+"), 1n, sym("mm_shift")]], sym("inv")],
                        sym("lim")
                      ],
                      [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 2048n]]
                    ],
                    [
                      sym("if"),
                      [sym("u<="), [sym("*"), [sym("+"), sym("mv"), 2n], sym("inv")], sym("lim")],
                      [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 4096n]]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("ae2"), sym("i64"), [sym("-"), 0n, sym("e2")]],
              [
                sym("q"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("shr"), [sym("*"), sym("ae2"), 732923n], 20n],
                  [sym("select"), [sym(">"), sym("ae2"), 1n], 1n, 0n]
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
                  [sym("+"), [sym("-"), sym("q"), [sym("shr"), [sym("*"), sym("ii"), 1217359n], 19n]], 60n],
                  [sym("shl"), [sym("+"), sym("q"), sym("e2")], 16n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<="), sym("q"), 1n],
              [
                sym("set!"),
                sym("jf"),
                [sym("or"), sym("jf"), [sym("select"), [sym("!="), sym("even"), 0n], 3072n, 5120n]]
              ],
              [
                sym("if"),
                [sym("<"), sym("q"), 63n],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("mv"), [sym("-"), [sym("shl"), 1n, sym("q")], 1n]], 0n],
                  [sym("set!"), sym("jf"), [sym("or"), sym("jf"), 1024n]]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let-mv"),
          [[sym("elo"), sym("i64")], [sym("ehi"), sym("i64")]],
          [sym("call"), "rt_ryu_ent_mv", sym("ix"), [sym("select"), [sym(">="), sym("e2"), 0n], 1n, 0n]],
          [
            sym("let*"),
            [
              [sym("jj"), sym("i64"), [sym("and"), sym("jf"), 63n]],
              [sym("sh"), sym("i64"), [sym("-"), 64n, sym("jj")]],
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
                    [sym("+"), sym("rh"), [sym("select"), [sym("u<"), sym("rm"), sym("rl")], 1n, 0n]],
                    sym("sh")
                  ]
                ]
              ],
              [sym("mp"), sym("i64"), [sym("+"), sym("mv"), 2n]],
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
                      [sym("+"), sym("ph"), [sym("select"), [sym("u<"), sym("pm"), sym("pl")], 1n, 0n]],
                      sym("sh")
                    ]
                  ],
                  [sym("and"), [sym("shr"), sym("jf"), 12n], 1n]
                ]
              ],
              [
                sym("mn"),
                sym("i64"),
                [sym("-"), sym("mv"), [sym("+"), 1n, [sym("and"), [sym("shr"), sym("jf"), 13n], 1n]]]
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
                  [sym("+"), sym("nh"), [sym("select"), [sym("u<"), sym("nm"), sym("nl")], 1n, 0n]],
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
  ];
}

/**
 * Frameless zero-divq Ryu digit emitters (vr < 10^8 positional + scientific) as one static quoted bundle (>= 128 cells).
 * Buffer contract: callers supply at least 7 bytes before `buf` and 28 bytes from `buf` onward (callers give 32) and vr < 10^17.
 */
export function xaAirRtW1nRyuEmitFastRoutines(): unknown {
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
        [sym("u>="), sym("vr"), 100000000n],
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
              [sym("u<"), sym("vr"), 10000n],
              [
                sym("if"),
                [sym("u<"), sym("vr"), 100n],
                [sym("select"), [sym("u<"), sym("vr"), 10n], 1n, 2n],
                [sym("select"), [sym("u<"), sym("vr"), 1000n], 3n, 4n]
              ],
              [
                sym("if"),
                [sym("u<"), sym("vr"), 1000000n],
                [sym("select"), [sym("u<"), sym("vr"), 100000n], 5n, 6n],
                [sym("select"), [sym("u<"), sym("vr"), 10000000n], 7n, 8n]
              ]
            ]
          ],
          [sym("exp"), sym("i64"), [sym("-"), [sym("+"), sym("e10_tot"), sym("olen")], 1n]]
        ],
        [
          sym("if"),
          [sym("u>="), [sym("+"), sym("exp"), 4n], 19n],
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
            [sym("sw_h"), sym("i64"), [sym("shr"), [sym("*"), sym("vr"), 109951163n], 40n]],
            [
              sym("sw_v"),
              sym("i64"),
              [sym("or"), sym("sw_h"), [sym("shl"), [sym("-"), sym("vr"), [sym("*"), sym("sw_h"), 10000n]], 32n]]
            ],
            [
              sym("sw_t"),
              sym("i64"),
              [sym("and"), [sym("shr"), [sym("*"), sym("sw_v"), 10486n], 20n], 545460846719n]
            ],
            [
              sym("sw_w"),
              sym("i64"),
              [sym("+"), [sym("shl"), sym("sw_v"), 16n], [sym("*"), sym("sw_t"), -6553599n]]
            ],
            [
              sym("sw_d"),
              sym("i64"),
              [sym("and"), [sym("shr"), [sym("*"), sym("sw_w"), 103n], 10n], 4222189076152335n]
            ],
            [
              sym("sw_o"),
              sym("i64"),
              [
                sym("+"),
                [sym("+"), [sym("shl"), sym("sw_w"), 8n], [sym("*"), sym("sw_d"), -2559n]],
                3472328296227680304n
              ]
            ]
          ],
          [
            sym("if"),
            [sym("u<"), sym("exp"), 15n],
            [
              sym("let"),
              [[sym("int_d"), sym("i64"), [sym("+"), sym("exp"), 1n]]],
              [
                sym("if"),
                [sym("u<="), sym("olen"), sym("int_d")],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("p"), [sym("-"), sym("olen"), 8n], sym("sw_o")],
                  [sym("store"), sym("i64"), sym("p"), sym("olen"), 3472328296227680304n],
                  [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("olen"), 8n], 3472328296227680304n],
                  [sym("store"), sym("i16"), sym("p"), sym("int_d"), [sym("trunc"), sym("i16"), 12334n]],
                  [
                    sym("if"),
                    [sym("!="), sym("sign"), 0n],
                    [sym("store"), sym("i8"), sym("buf"), 0n, [sym("trunc"), sym("i8"), 45n]]
                  ],
                  [sym("ret"), [sym("+"), [sym("+"), sym("sign"), sym("int_d")], 2n]]
                ],
                [
                  sym("let"),
                  [[sym("d0"), sym("i64"), [sym("shr"), sym("sw_o"), [sym("shl"), [sym("-"), 8n, sym("olen")], 3n]]]],
                  [sym("store"), sym("i64"), sym("p"), 0n, sym("d0")],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    [sym("+"), sym("int_d"), 1n],
                    [sym("shr"), sym("d0"), [sym("shl"), sym("int_d"), 3n]]
                  ],
                  [sym("store"), sym("i8"), sym("p"), sym("int_d"), [sym("trunc"), sym("i8"), 46n]],
                  [
                    sym("if"),
                    [sym("!="), sym("sign"), 0n],
                    [sym("store"), sym("i8"), sym("buf"), 0n, [sym("trunc"), sym("i8"), 45n]]
                  ],
                  [sym("ret"), [sym("+"), [sym("+"), sym("sign"), sym("olen")], 1n]]
                ]
              ]
            ],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("p"), 0n, 3472328296227680304n],
              [
                sym("store"),
                sym("i64"),
                sym("p"),
                [sym("-"), [sym("-"), [sym("+"), sym("olen"), 1n], sym("exp")], 8n],
                sym("sw_o")
              ],
              [sym("store"), sym("i16"), sym("p"), 0n, [sym("trunc"), sym("i16"), 11824n]],
              [
                sym("if"),
                [sym("!="), sym("sign"), 0n],
                [sym("store"), sym("i8"), sym("buf"), 0n, [sym("trunc"), sym("i8"), 45n]]
              ],
              [sym("ret"), [sym("-"), [sym("+"), [sym("+"), sym("sign"), sym("olen")], 1n], sym("exp")]]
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
          [sym("kk"), sym("i64"), [sym("select"), [sym("=="), sym("olen"), 1n], 2n, sym("olen")]],
          [
            sym("xx"),
            sym("i64"),
            [sym("select"), [sym("=="), sym("olen"), 1n], [sym("*"), sym("vr"), 10n], sym("vr")]
          ],
          [
            sym("aexp"),
            sym("i64"),
            [sym("select"), [sym("<"), sym("exp"), 0n], [sym("-"), 0n, sym("exp")], sym("exp")]
          ],
          [
            sym("ew"),
            sym("i64"),
            [sym("or"), 101n, [sym("shl"), [sym("select"), [sym("<"), sym("exp"), 0n], 45n, 43n], 8n]]
          ],
          [sym("el"), sym("i64"), 3n]
        ],
        [
          sym("if"),
          [sym("u<"), sym("aexp"), 10n],
          [sym("set!"), sym("ew"), [sym("or"), sym("ew"), [sym("shl"), [sym("+"), sym("aexp"), 48n], 16n]]],
          [
            sym("if"),
            [sym("u<"), sym("aexp"), 100n],
            [
              sym("let"),
              [[true, sym("i64"), [sym("shr"), [sym("*"), sym("aexp"), 103n], 10n]]],
              [
                sym("set!"),
                sym("ew"),
                [
                  sym("or"),
                  sym("ew"),
                  [
                    sym("or"),
                    [sym("shl"), [sym("+"), true, 48n], 16n],
                    [sym("shl"), [sym("+"), [sym("-"), sym("aexp"), [sym("*"), true, 10n]], 48n], 24n]
                  ]
                ]
              ],
              [sym("set!"), sym("el"), 4n]
            ],
            [
              sym("let*"),
              [
                [sym("h"), sym("i64"), [sym("shr"), [sym("*"), sym("aexp"), 5243n], 19n]],
                [sym("r"), sym("i64"), [sym("-"), sym("aexp"), [sym("*"), sym("h"), 100n]]],
                [true, sym("i64"), [sym("shr"), [sym("*"), sym("r"), 103n], 10n]]
              ],
              [
                sym("set!"),
                sym("ew"),
                [
                  sym("or"),
                  sym("ew"),
                  [
                    sym("or"),
                    [sym("shl"), [sym("+"), sym("h"), 48n], 16n],
                    [
                      sym("or"),
                      [sym("shl"), [sym("+"), true, 48n], 24n],
                      [sym("shl"), [sym("+"), [sym("-"), sym("r"), [sym("*"), true, 10n]], 48n], 32n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("el"), 5n]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("rx"), sym("i64"), sym("xx")],
            [sym("rk"), sym("i64"), sym("kk")],
            [sym("re"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), sym("kk"), 1n]]]
          ],
          [
            sym("while"),
            [sym(">"), sym("rk"), 0n],
            [
              sym("let*"),
              [
                [sym("q"), sym("i64"), [sym("shr"), [sym("umulh"), sym("rx"), -6067343680855748867n], 26n]],
                [sym("rr"), sym("i64"), [sym("-"), sym("rx"), [sym("*"), sym("q"), 100000000n]]],
                [sym("sw_h"), sym("i64"), [sym("shr"), [sym("*"), sym("rr"), 109951163n], 40n]],
                [
                  sym("sw_v"),
                  sym("i64"),
                  [sym("or"), sym("sw_h"), [sym("shl"), [sym("-"), sym("rr"), [sym("*"), sym("sw_h"), 10000n]], 32n]]
                ],
                [
                  sym("sw_t"),
                  sym("i64"),
                  [sym("and"), [sym("shr"), [sym("*"), sym("sw_v"), 10486n], 20n], 545460846719n]
                ],
                [
                  sym("sw_w"),
                  sym("i64"),
                  [sym("+"), [sym("shl"), sym("sw_v"), 16n], [sym("*"), sym("sw_t"), -6553599n]]
                ],
                [
                  sym("sw_d"),
                  sym("i64"),
                  [sym("and"), [sym("shr"), [sym("*"), sym("sw_w"), 103n], 10n], 4222189076152335n]
                ],
                [
                  sym("dw"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("+"), [sym("shl"), sym("sw_w"), 8n], [sym("*"), sym("sw_d"), -2559n]],
                    3472328296227680304n
                  ]
                ]
              ],
              [sym("store"), sym("i64"), sym("re"), -8n, sym("dw")],
              [sym("set!"), sym("rx"), sym("q")],
              [sym("set!"), sym("re"), [sym("ptr+"), sym("re"), -8n]],
              [sym("set!"), sym("rk"), [sym("-"), sym("rk"), 8n]]
            ]
          ]
        ],
        [
          sym("store"),
          sym("i16"),
          sym("p"),
          0n,
          [
            sym("trunc"),
            sym("i16"),
            [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 1n]], 11776n]
          ]
        ],
        [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("kk"), 1n], sym("ew")],
        [
          sym("if"),
          [sym("!="), sym("sign"), 0n],
          [sym("store"), sym("i8"), sym("buf"), 0n, [sym("trunc"), sym("i8"), 45n]]
        ],
        [sym("ret"), [sym("+"), [sym("+"), [sym("+"), sym("sign"), sym("kk")], 1n], sym("el")]]
      ]
    ]
  ];
}

/**
 * Loop-free, zero-divq, zero-readback positional Ryu formatters for 9..16 digit (rt_w1n_ryu_emit_long) and 17-digit
 * (rt_w1n_ryu_emit_d17) values as one static quoted bundle (>= 128 cells, eliminating store-to-load forwarding stalls).
 */
export function xaAirRtW1nRyuEmitLongRoutines(): unknown {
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
          [sym("hi"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), -6067343680855748867n], 26n]],
          [sym("lo"), sym("i64"), [sym("-"), sym("vr"), [sym("*"), sym("hi"), 100000000n]]]
        ],
        [
          sym("if"),
          [sym("u>="), sym("hi"), 100000000n],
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
                [sym("u<"), sym("hi"), 10000n],
                [
                  sym("if"),
                  [sym("u<"), sym("hi"), 100n],
                  [sym("select"), [sym("u<"), sym("hi"), 10n], 1n, 2n],
                  [sym("select"), [sym("u<"), sym("hi"), 1000n], 3n, 4n]
                ],
                [
                  sym("if"),
                  [sym("u<"), sym("hi"), 1000000n],
                  [sym("select"), [sym("u<"), sym("hi"), 100000n], 5n, 6n],
                  [sym("select"), [sym("u<"), sym("hi"), 10000000n], 7n, 8n]
                ]
              ]
            ],
            [sym("olen"), sym("i64"), [sym("+"), sym("hi_len"), 8n]],
            [sym("exp"), sym("i64"), [sym("-"), [sym("+"), sym("e10_tot"), sym("olen")], 1n]]
          ],
          [
            sym("if"),
            [sym("u>="), [sym("+"), sym("exp"), 4n], 19n],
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
              [sym("h1"), sym("i64"), [sym("shr"), [sym("*"), sym("hi"), 109951163n], 40n]],
              [
                sym("hv"),
                sym("i64"),
                [sym("or"), sym("h1"), [sym("shl"), [sym("-"), sym("hi"), [sym("*"), sym("h1"), 10000n]], 32n]]
              ],
              [
                sym("ht"),
                sym("i64"),
                [sym("and"), [sym("shr"), [sym("*"), sym("hv"), 10486n], 20n], 545460846719n]
              ],
              [sym("hw"), sym("i64"), [sym("+"), [sym("shl"), sym("hv"), 16n], [sym("*"), sym("ht"), -6553599n]]],
              [
                sym("hd"),
                sym("i64"),
                [sym("and"), [sym("shr"), [sym("*"), sym("hw"), 103n], 10n], 4222189076152335n]
              ],
              [
                sym("sw_hi"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("shl"), sym("hw"), 8n], [sym("*"), sym("hd"), -2559n]],
                  3472328296227680304n
                ]
              ],
              [
                sym("d_hi"),
                sym("i64"),
                [sym("shr"), sym("sw_hi"), [sym("shl"), [sym("-"), 8n, sym("hi_len")], 3n]]
              ],
              [sym("l1"), sym("i64"), [sym("shr"), [sym("*"), sym("lo"), 109951163n], 40n]],
              [
                sym("lv"),
                sym("i64"),
                [sym("or"), sym("l1"), [sym("shl"), [sym("-"), sym("lo"), [sym("*"), sym("l1"), 10000n]], 32n]]
              ],
              [
                sym("lt"),
                sym("i64"),
                [sym("and"), [sym("shr"), [sym("*"), sym("lv"), 10486n], 20n], 545460846719n]
              ],
              [sym("lw"), sym("i64"), [sym("+"), [sym("shl"), sym("lv"), 16n], [sym("*"), sym("lt"), -6553599n]]],
              [
                sym("ld"),
                sym("i64"),
                [sym("and"), [sym("shr"), [sym("*"), sym("lw"), 103n], 10n], 4222189076152335n]
              ],
              [
                sym("sw_lo"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("shl"), sym("lw"), 8n], [sym("*"), sym("ld"), -2559n]],
                  3472328296227680304n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("u<"), sym("exp"), 15n],
              [
                sym("let"),
                [[sym("int_d"), sym("i64"), [sym("+"), sym("exp"), 1n]]],
                [
                  sym("if"),
                  [sym("u<="), sym("olen"), sym("int_d")],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), sym("p"), 0n, sym("d_hi")],
                    [sym("store"), sym("i64"), sym("p"), sym("hi_len"), sym("sw_lo")],
                    [sym("store"), sym("i64"), sym("p"), sym("olen"), 3472328296227680304n],
                    [sym("store"), sym("i16"), sym("p"), sym("int_d"), [sym("trunc"), sym("i16"), 12334n]],
                    [
                      sym("if"),
                      [sym("!="), sym("sign"), 0n],
                      [sym("store"), sym("i8"), sym("buf"), 0n, [sym("trunc"), sym("i8"), 45n]]
                    ],
                    [sym("ret"), [sym("+"), [sym("+"), sym("sign"), sym("int_d")], 2n]]
                  ],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), sym("p"), 0n, sym("d_hi")],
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
                            [sym("+"), sym("int_d"), 1n],
                            [sym("shr"), sym("d_hi"), [sym("shl"), sym("int_d"), 3n]]
                          ]
                        ],
                        [sym("store"), sym("i64"), sym("p"), [sym("+"), sym("hi_len"), 1n], sym("sw_lo")]
                      ],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("p"), sym("hi_len"), sym("sw_lo")],
                        [
                          sym("store"),
                          sym("i64"),
                          sym("p"),
                          [sym("+"), sym("int_d"), 1n],
                          [sym("shr"), sym("sw_lo"), [sym("shl"), [sym("-"), sym("int_d"), sym("hi_len")], 3n]]
                        ]
                      ]
                    ],
                    [sym("store"), sym("i8"), sym("p"), sym("int_d"), [sym("trunc"), sym("i8"), 46n]],
                    [
                      sym("if"),
                      [sym("!="), sym("sign"), 0n],
                      [sym("store"), sym("i8"), sym("buf"), 0n, [sym("trunc"), sym("i8"), 45n]]
                    ],
                    [sym("ret"), [sym("+"), [sym("+"), sym("sign"), sym("olen")], 1n]]
                  ]
                ]
              ],
              [
                sym("progn"),
                [sym("store"), sym("i64"), sym("p"), 0n, 3472328296227680304n],
                [sym("store"), sym("i64"), sym("p"), [sym("-"), 1n, sym("exp")], sym("d_hi")],
                [
                  sym("store"),
                  sym("i64"),
                  sym("p"),
                  [sym("+"), [sym("-"), 1n, sym("exp")], sym("hi_len")],
                  sym("sw_lo")
                ],
                [sym("store"), sym("i16"), sym("p"), 0n, [sym("trunc"), sym("i16"), 11824n]],
                [
                  sym("if"),
                  [sym("!="), sym("sign"), 0n],
                  [sym("store"), sym("i8"), sym("buf"), 0n, [sym("trunc"), sym("i8"), 45n]]
                ],
                [sym("ret"), [sym("-"), [sym("+"), [sym("+"), sym("sign"), sym("olen")], 1n], sym("exp")]]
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
        [[sym("exp"), sym("i64"), [sym("+"), sym("e10_tot"), 16n]]],
        [
          sym("if"),
          [sym("u>="), [sym("+"), sym("exp"), 4n], 19n],
          [sym("tailcall"), "rt_w1n_ryu_emit_sci", sym("vr"), 17n, sym("exp"), sym("sign"), sym("buf")]
        ],
        [
          sym("let*"),
          [
            [sym("p"), sym("ptr"), [sym("ptr+"), sym("buf"), sym("sign")]],
            [sym("d0"), sym("i64"), [sym("shr"), [sym("umulh"), sym("q1"), -6067343680855748867n], 26n]],
            [sym("r1"), sym("i64"), [sym("-"), sym("q1"), [sym("*"), sym("d0"), 100000000n]]],
            [sym("m1"), sym("i64"), [sym("shr"), [sym("*"), sym("r1"), 109951163n], 40n]],
            [
              sym("mv"),
              sym("i64"),
              [sym("or"), sym("m1"), [sym("shl"), [sym("-"), sym("r1"), [sym("*"), sym("m1"), 10000n]], 32n]]
            ],
            [
              sym("mt"),
              sym("i64"),
              [sym("and"), [sym("shr"), [sym("*"), sym("mv"), 10486n], 20n], 545460846719n]
            ],
            [sym("mw"), sym("i64"), [sym("+"), [sym("shl"), sym("mv"), 16n], [sym("*"), sym("mt"), -6553599n]]],
            [
              sym("md"),
              sym("i64"),
              [sym("and"), [sym("shr"), [sym("*"), sym("mw"), 103n], 10n], 4222189076152335n]
            ],
            [
              sym("sw_mid"),
              sym("i64"),
              [
                sym("+"),
                [sym("+"), [sym("shl"), sym("mw"), 8n], [sym("*"), sym("md"), -2559n]],
                3472328296227680304n
              ]
            ],
            [sym("l1"), sym("i64"), [sym("shr"), [sym("*"), sym("r0"), 109951163n], 40n]],
            [
              sym("lv"),
              sym("i64"),
              [sym("or"), sym("l1"), [sym("shl"), [sym("-"), sym("r0"), [sym("*"), sym("l1"), 10000n]], 32n]]
            ],
            [
              sym("lt"),
              sym("i64"),
              [sym("and"), [sym("shr"), [sym("*"), sym("lv"), 10486n], 20n], 545460846719n]
            ],
            [sym("lw"), sym("i64"), [sym("+"), [sym("shl"), sym("lv"), 16n], [sym("*"), sym("lt"), -6553599n]]],
            [
              sym("ld"),
              sym("i64"),
              [sym("and"), [sym("shr"), [sym("*"), sym("lw"), 103n], 10n], 4222189076152335n]
            ],
            [
              sym("sw_lo"),
              sym("i64"),
              [
                sym("+"),
                [sym("+"), [sym("shl"), sym("lw"), 8n], [sym("*"), sym("ld"), -2559n]],
                3472328296227680304n
              ]
            ]
          ],
          [
            sym("if"),
            [sym("u<"), sym("exp"), 15n],
            [
              sym("let"),
              [[sym("int_d"), sym("i64"), [sym("+"), sym("exp"), 1n]]],
              [sym("store"), sym("i8"), sym("p"), 0n, [sym("trunc"), sym("i8"), [sym("+"), sym("d0"), 48n]]],
              [sym("store"), sym("i64"), sym("p"), 1n, sym("sw_mid")],
              [
                sym("if"),
                [sym("u<="), sym("int_d"), 9n],
                [
                  sym("let"),
                  [[sym("mid_k"), sym("i64"), [sym("-"), sym("int_d"), 1n]]],
                  [
                    sym("if"),
                    [sym("u<"), sym("mid_k"), 8n],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("p"),
                      [sym("+"), sym("int_d"), 1n],
                      [sym("shr"), sym("sw_mid"), [sym("shl"), sym("mid_k"), 3n]]
                    ]
                  ],
                  [sym("store"), sym("i64"), sym("p"), 10n, sym("sw_lo")]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("p"), 9n, sym("sw_lo")],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    [sym("+"), sym("int_d"), 1n],
                    [sym("shr"), sym("sw_lo"), [sym("shl"), [sym("-"), sym("int_d"), 9n], 3n]]
                  ]
                ]
              ],
              [sym("store"), sym("i8"), sym("p"), sym("int_d"), [sym("trunc"), sym("i8"), 46n]],
              [
                sym("if"),
                [sym("!="), sym("sign"), 0n],
                [sym("store"), sym("i8"), sym("buf"), 0n, [sym("trunc"), sym("i8"), 45n]]
              ],
              [sym("ret"), [sym("+"), sym("sign"), 18n]]
            ],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("p"), 0n, 3472328296227680304n],
              [
                sym("store"),
                sym("i8"),
                sym("p"),
                [sym("-"), 1n, sym("exp")],
                [sym("trunc"), sym("i8"), [sym("+"), sym("d0"), 48n]]
              ],
              [sym("store"), sym("i64"), sym("p"), [sym("-"), 2n, sym("exp")], sym("sw_mid")],
              [sym("store"), sym("i64"), sym("p"), [sym("-"), 10n, sym("exp")], sym("sw_lo")],
              [sym("store"), sym("i16"), sym("p"), 0n, [sym("trunc"), sym("i16"), 11824n]],
              [
                sym("if"),
                [sym("!="), sym("sign"), 0n],
                [sym("store"), sym("i8"), sym("buf"), 0n, [sym("trunc"), sym("i8"), 45n]]
              ],
              [sym("ret"), [sym("-"), [sym("+"), sym("sign"), 18n], sym("exp")]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Emit one binary f64 operation. The common fixnum/boxed-f64 pair needs no calls
 * to the coercer; cold cases still perform the original left-to-right coercions.
 */
export function xaAirRtW1nF64Binop(name: unknown, slowName: unknown, op: unknown, pred: unknown): unknown {
  const applyOp = (
    al_truthy(pred)
      ? [sym("ret"), [sym("if"), [op, sym("fa"), sym("fb")], [sym("true")], [null]]]
      : [sym("tailcall"), "rt_f64_box", [op, sym("fa"), sym("fb")]]
  );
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
            [sym("=="), [sym("and"), sym("wa"), 7n], 0n],
            [sym("set!"), sym("fa"), [sym("i64->f64"), [sym("sar"), sym("wa"), 3n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("and"), sym("wa"), 7n], 5n],
                [
                  sym("=="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 0n], 248n],
                  216n
                ]
              ],
              [
                sym("set!"),
                sym("fa"),
                [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 8n]
              ],
              [sym("tailcall"), slowName, sym("a"), sym("b")]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("wb"), 7n], 0n],
            [sym("set!"), sym("fb"), [sym("i64->f64"), [sym("sar"), sym("wb"), 3n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("and"), sym("wb"), 7n], 5n],
                [
                  sym("=="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 0n], 248n],
                  216n
                ]
              ],
              [
                sym("set!"),
                sym("fb"),
                [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 8n]
              ],
              [sym("tailcall"), slowName, sym("a"), sym("b")]
            ]
          ],
          applyOp
        ]
      ]
    ],
    [
      sym("routine"),
      slowName,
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
        applyOp
      ]
    ]
  ];
}

/** Keep the arithmetic and ordered predicates on the same dispatch path. */
export function xaAirRtW1nF64Binops(): unknown {
  return append(
    xaAirRtW1nF64Binop("rt_b_f64_add", "rt_w1n_f64_add_slow", sym("fadd"), null),
    append(
      xaAirRtW1nF64Binop("rt_b_f64_sub", "rt_w1n_f64_sub_slow", sym("fsub"), null),
      append(
        xaAirRtW1nF64Binop("rt_b_f64_mul", "rt_w1n_f64_mul_slow", sym("fmul"), null),
        append(
          xaAirRtW1nF64Binop("rt_b_f64_div", "rt_w1n_f64_div_slow", sym("fdiv"), null),
          append(
            xaAirRtW1nF64Binop("rt_b_f64_lt", "rt_w1n_f64_lt_slow", sym("f<"), true),
            append(
              xaAirRtW1nF64Binop("rt_b_f64_gt", "rt_w1n_f64_gt_slow", sym("f>"), true),
              xaAirRtW1nF64Binop("rt_b_f64_eq", "rt_w1n_f64_eq_slow", sym("f=="), true)
            )
          )
        )
      )
    )
  );
}

/**
 * Alien-S statement writing the 8 decimal digits of r (< 10^8) directly to `dst` in one 8-byte SWAR8 store
 * (zero table loads, zero 16-bit load-masking, zero umulh, zero spills).
 */
export function xaAirRtW1nStoreD8Stmt(r: unknown, tbl_i: unknown, dst: unknown, off: unknown): unknown {
  return [
    sym("let*"),
    xaAirRtW1nSwar8Binds(r, sym("d8_w")),
    [sym("store"), sym("i64"), dst, off, sym("d8_w")]
  ];
}

/** Alien-S statement writing the 1..4 decimal digits of x (1 <= x < 10000) directly to `dst` via i8/i16 table stores. */
export function xaAirRtW1nStoreD4Stmt(x: unknown, tbl_i: unknown, dst: unknown): unknown {
  return [
    sym("if"),
    [sym("u<"), x, 100n],
    [
      sym("if"),
      [sym("u<"), x, 10n],
      [sym("store"), sym("i8"), dst, 0n, [sym("trunc"), sym("i8"), [sym("+"), x, 48n]]],
      [
        sym("store"),
        sym("i16"),
        dst,
        0n,
        [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), tbl_i, [sym("shl"), x, 1n]]], 0n]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("d4_h"), sym("i64"), [sym("shr"), [sym("*"), x, 5243n], 19n]],
        [sym("d4_l"), sym("i64"), [sym("-"), x, [sym("*"), sym("d4_h"), 100n]]]
      ],
      [
        sym("if"),
        [sym("u<"), sym("d4_h"), 10n],
        [
          sym("progn"),
          [sym("store"), sym("i8"), dst, 0n, [sym("trunc"), sym("i8"), [sym("+"), sym("d4_h"), 48n]]],
          [
            sym("store"),
            sym("i16"),
            dst,
            1n,
            [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), tbl_i, [sym("shl"), sym("d4_l"), 1n]]], 0n]
          ]
        ],
        [
          sym("progn"),
          [
            sym("store"),
            sym("i16"),
            dst,
            0n,
            [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), tbl_i, [sym("shl"), sym("d4_h"), 1n]]], 0n]
          ],
          [
            sym("store"),
            sym("i16"),
            dst,
            2n,
            [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), tbl_i, [sym("shl"), sym("d4_l"), 1n]]], 0n]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Frameless 5..8 digit integer formatter (positive and negative) straight into the nursery: uses the two-digit lookup
 * table for 5..6 digits (u < 1,000,000, guaranteed slen <= 7) and branchless SWAR8 for 7..8 digits (static quoted >= 128 cells).
 */
export function xaAirRtW1nFmtU64D8Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1n_fmt_u64_d8",
    [[sym("u"), sym("i64")], [sym("neg"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("u<"), sym("u"), 1000000n],
      [
        sym("let*"),
        [
          [sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14n]],
          [sym("q"), sym("i64"), [sym("shr"), [sym("*"), sym("u"), 109951163n], 40n]],
          [sym("r"), sym("i64"), [sym("-"), sym("u"), [sym("*"), sym("q"), 10000n]]],
          [sym("rhi"), sym("i64"), [sym("shr"), [sym("*"), sym("r"), 5243n], 19n]],
          [sym("rlo"), sym("i64"), [sym("-"), sym("r"), [sym("*"), sym("rhi"), 100n]]],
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
                  [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("rhi"), 1n]]],
                  0n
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
                    [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("rlo"), 1n]]],
                    0n
                  ]
                ],
                16n
              ]
            ]
          ],
          [sym("out_d"), sym("i64"), 0n],
          [sym("slen"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("u<"), sym("q"), 10n],
          [
            sym("progn"),
            [sym("set!"), sym("out_d"), [sym("or"), [sym("+"), sym("q"), 48n], [sym("shl"), sym("lo4"), 8n]]],
            [sym("set!"), sym("slen"), 5n]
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
                  [
                    sym("load"),
                    sym("i16"),
                    [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("q"), 1n]]],
                    0n
                  ]
                ],
                [sym("shl"), sym("lo4"), 16n]
              ]
            ],
            [sym("set!"), sym("slen"), 6n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("neg"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("out_d"), [sym("or"), [sym("shl"), sym("out_d"), 8n], 45n]],
            [sym("set!"), sym("slen"), [sym("+"), sym("slen"), 1n]]
          ]
        ],
        [
          sym("let*"),
          [[sym("hp"), sym("i64"), [sym("hp-get")]], [sym("end"), sym("i64"), [sym("+"), sym("hp"), 24n]]],
          [
            sym("if"),
            [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
            [sym("tailcall"), "rt_w1n_fmt_short_slow", sym("out_d"), sym("slen")]
          ],
          [sym("hp-set"), sym("end")],
          [
            sym("let"),
            [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]]],
            [sym("store"), sym("i64"), sym("p"), 0n, 6160n],
            [sym("store"), sym("i64"), sym("p"), 8n, sym("slen")],
            [sym("store"), sym("i64"), sym("p"), 16n, sym("out_d")],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2n]]]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("sw_h"), sym("i64"), [sym("shr"), [sym("*"), sym("u"), 109951163n], 40n]],
          [
            sym("sw_v"),
            sym("i64"),
            [sym("or"), sym("sw_h"), [sym("shl"), [sym("-"), sym("u"), [sym("*"), sym("sw_h"), 10000n]], 32n]]
          ],
          [
            sym("sw_t"),
            sym("i64"),
            [sym("and"), [sym("shr"), [sym("*"), sym("sw_v"), 10486n], 20n], 545460846719n]
          ],
          [
            sym("sw_w"),
            sym("i64"),
            [sym("+"), [sym("shl"), sym("sw_v"), 16n], [sym("*"), sym("sw_t"), -6553599n]]
          ],
          [
            sym("sw_d"),
            sym("i64"),
            [sym("and"), [sym("shr"), [sym("*"), sym("sw_w"), 103n], 10n], 4222189076152335n]
          ],
          [
            sym("sw_o"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("shl"), sym("sw_w"), 8n], [sym("*"), sym("sw_d"), -2559n]],
              3472328296227680304n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("u<"), sym("u"), 10000000n],
          [
            sym("let"),
            [
              [sym("digits"), sym("i64"), [sym("shr"), sym("sw_o"), 8n]],
              [sym("hp"), sym("i64"), [sym("hp-get")]]
            ],
            [
              sym("if"),
              [sym("=="), sym("neg"), 0n],
              [
                sym("let"),
                [[sym("end"), sym("i64"), [sym("+"), sym("hp"), 24n]]],
                [
                  sym("if"),
                  [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                  [sym("tailcall"), "rt_w1n_fmt_short_slow", sym("digits"), 7n]
                ],
                [sym("hp-set"), sym("end")],
                [
                  sym("let"),
                  [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]]],
                  [sym("store"), sym("i64"), sym("p"), 0n, 6160n],
                  [sym("store"), sym("i64"), sym("p"), 8n, 7n],
                  [sym("store"), sym("i64"), sym("p"), 16n, sym("digits")],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2n]]]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("out_d"), sym("i64"), [sym("or"), [sym("shl"), sym("digits"), 8n], 45n]],
                  [sym("end"), sym("i64"), [sym("+"), sym("hp"), 32n]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                  [sym("tailcall"), "rt_w1n_fmt_short_slow", sym("out_d"), 8n]
                ],
                [sym("hp-set"), sym("end")],
                [
                  sym("let"),
                  [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]]],
                  [sym("store"), sym("i64"), sym("p"), 0n, 8208n],
                  [sym("store"), sym("i64"), sym("p"), 8n, 8n],
                  [sym("store"), sym("i64"), sym("p"), 16n, sym("out_d")],
                  [sym("store"), sym("i64"), sym("p"), 24n, 0n],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2n]]]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [[sym("hp"), sym("i64"), [sym("hp-get")]], [sym("end"), sym("i64"), [sym("+"), sym("hp"), 32n]]],
            [
              sym("if"),
              [sym("=="), sym("neg"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("or"), [sym("u<"), sym("end"), sym("hp")], [sym("u>"), sym("end"), [sym("hl-get")]]],
                  [sym("tailcall"), "rt_w1n_fmt_short_slow", sym("sw_o"), 8n]
                ],
                [sym("hp-set"), sym("end")],
                [
                  sym("let"),
                  [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]]],
                  [sym("store"), sym("i64"), sym("p"), 0n, 8208n],
                  [sym("store"), sym("i64"), sym("p"), 8n, 8n],
                  [sym("store"), sym("i64"), sym("p"), 16n, sym("sw_o")],
                  [sym("store"), sym("i64"), sym("p"), 24n, 0n],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2n]]]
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
                  [sym("store"), sym("i64"), sym("p"), 0n, 8208n],
                  [sym("store"), sym("i64"), sym("p"), 8n, 9n],
                  [sym("store"), sym("i64"), sym("p"), 24n, 0n],
                  [sym("store"), sym("i8"), sym("p"), 16n, [sym("trunc"), sym("i8"), 45n]],
                  [sym("store"), sym("i64"), sym("p"), 17n, sym("sw_o")],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2n]]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Frameless 9..12 digit integer formatter (u in 10^8..10^12-1): tot_len is always 9..13 so totb is always 32 B
 * (header 8208). Writes q1 (1..4 digits) and r0 (8 digits) directly into the nursery with zero frame and zero spills;
 * values >= 10^12 tail-call rt_w1n_fmt_u64_d16 (13..16 digits) or rt_w1n_fmt_u64_d20 (17..20 digits).
 */
export function xaAirRtW1nFmtU64LongRoutine(): unknown {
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
        [sym("q1"), sym("i64"), [sym("shr"), [sym("umulh"), sym("u"), -6067343680855748867n], 26n]],
        [sym("r0"), sym("i64"), [sym("-"), sym("u"), [sym("*"), sym("q1"), 100000000n]]]
      ],
      [
        sym("if"),
        [sym("u>="), sym("q1"), 10000n],
        [
          sym("if"),
          [sym("u<"), sym("q1"), 100000000n],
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
              [sym("u<"), sym("q1"), 100n],
              [sym("select"), [sym("u<"), sym("q1"), 10n], 1n, 2n],
              [sym("select"), [sym("u<"), sym("q1"), 1000n], 3n, 4n]
            ]
          ],
          [sym("tot_len"), sym("i64"), [sym("+"), [sym("+"), sym("hi_len"), 8n], sym("neg")]],
          [sym("hp"), sym("i64"), [sym("hp-get")]],
          [sym("end"), sym("i64"), [sym("+"), sym("hp"), 32n]]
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
            [sym("p0"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), 16n, sym("neg")]]],
            [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p0"), sym("hi_len")]],
            [sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14n]]
          ],
          [sym("store"), sym("i64"), sym("p"), 0n, 8208n],
          [sym("store"), sym("i64"), sym("p"), 8n, sym("tot_len")],
          [sym("store"), sym("i64"), sym("p"), 24n, 0n],
          [
            sym("if"),
            [sym("!="), sym("neg"), 0n],
            [sym("store"), sym("i8"), sym("p"), 16n, [sym("trunc"), sym("i8"), 45n]]
          ],
          xaAirRtW1nStoreD4Stmt(sym("q1"), sym("tbl_i"), sym("p0")),
          xaAirRtW1nStoreD8Stmt(sym("r0"), sym("tbl_i"), sym("dst"), 0n),
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2n]]]
        ]
      ]
    ]
  ];
}

/**
 * Frameless 13..16 digit integer formatter (q1 in 10^4..10^8-1, r0 = u mod 10^8): splits q1 via 32-bit imul
 * (109951163 >> 40) and writes qa (1..4 digits), qb (4 digits), and r0 (8 digits) straight into the nursery (0 spills).
 */
export function xaAirRtW1nFmtU64D16Routine(): unknown {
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
        [sym("qa"), sym("i64"), [sym("shr"), [sym("*"), sym("q1"), 109951163n], 40n]],
        [sym("qb"), sym("i64"), [sym("-"), sym("q1"), [sym("*"), sym("qa"), 10000n]]],
        [
          sym("qal"),
          sym("i64"),
          [
            sym("if"),
            [sym("u<"), sym("qa"), 100n],
            [sym("select"), [sym("u<"), sym("qa"), 10n], 1n, 2n],
            [sym("select"), [sym("u<"), sym("qa"), 1000n], 3n, 4n]
          ]
        ],
        [sym("tot_len"), sym("i64"), [sym("+"), [sym("+"), sym("qal"), 12n], sym("neg")]],
        [sym("totb"), sym("i64"), [sym("select"), [sym("u<="), sym("tot_len"), 15n], 32n, 40n]],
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
          [sym("+"), sym("qal"), 4n],
          sym("neg")
        ]
      ],
      [sym("hp-set"), sym("end")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("hp")]],
          [sym("p0"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), 16n, sym("neg")]]],
          [sym("pb"), sym("ptr"), [sym("ptr+"), sym("p0"), sym("qal")]],
          [sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14n]]
        ],
        [sym("store"), sym("i64"), sym("p"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]],
        [sym("store"), sym("i64"), sym("p"), 8n, sym("tot_len")],
        [sym("store"), sym("i64"), sym("p"), [sym("-"), sym("totb"), 8n], 0n],
        [
          sym("if"),
          [sym("!="), sym("neg"), 0n],
          [sym("store"), sym("i8"), sym("p"), 16n, [sym("trunc"), sym("i8"), 45n]]
        ],
        xaAirRtW1nStoreD4Stmt(sym("qa"), sym("tbl_i"), sym("p0")),
        [
          sym("let*"),
          [
            [sym("qbh"), sym("i64"), [sym("shr"), [sym("*"), sym("qb"), 5243n], 19n]],
            [sym("qbl"), sym("i64"), [sym("-"), sym("qb"), [sym("*"), sym("qbh"), 100n]]]
          ],
          [
            sym("store"),
            sym("i16"),
            sym("pb"),
            0n,
            [
              sym("load"),
              sym("i16"),
              [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("qbh"), 1n]]],
              0n
            ]
          ],
          [
            sym("store"),
            sym("i16"),
            sym("pb"),
            2n,
            [
              sym("load"),
              sym("i16"),
              [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("qbl"), 1n]]],
              0n
            ]
          ]
        ],
        xaAirRtW1nStoreD8Stmt(sym("r0"), sym("tbl_i"), sym("pb"), 4n),
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2n]]]
      ]
    ]
  ];
}

/**
 * Frameless 17..20 digit integer formatter (q1 = u / 10^8 >= 10^8, r0 = u mod 10^8): computes tlen from q2 early,
 * bumps 40-byte nursery string (header 10256), and writes top, r1, r0 directly via i8/i16 table copies (0 spills).
 */
export function xaAirRtW1nFmtU64D20Routine(): unknown {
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
        [sym("q2"), sym("i64"), [sym("shr"), [sym("umulh"), sym("q1"), -6067343680855748867n], 26n]],
        [sym("r1"), sym("i64"), [sym("-"), sym("q1"), [sym("*"), sym("q2"), 100000000n]]],
        [
          sym("tlen"),
          sym("i64"),
          [
            sym("if"),
            [sym("u<"), sym("q2"), 100n],
            [sym("select"), [sym("u<"), sym("q2"), 10n], 1n, 2n],
            [sym("select"), [sym("u<"), sym("q2"), 1000n], 3n, 4n]
          ]
        ],
        [sym("tot_len"), sym("i64"), [sym("+"), [sym("+"), sym("tlen"), 16n], sym("neg")]],
        [sym("hp"), sym("i64"), [sym("hp-get")]],
        [sym("end"), sym("i64"), [sym("+"), sym("hp"), 40n]]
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
          [sym("p0"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), 16n, sym("neg")]]],
          [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p0"), sym("tlen")]]
        ],
        [sym("store"), sym("i64"), sym("p"), 0n, 10256n],
        [sym("store"), sym("i64"), sym("p"), 8n, sym("tot_len")],
        [sym("store"), sym("i64"), sym("p"), 32n, 0n],
        [
          sym("if"),
          [sym("!="), sym("neg"), 0n],
          [sym("store"), sym("i8"), sym("p"), 16n, [sym("trunc"), sym("i8"), 45n]]
        ],
        [
          sym("let"),
          [[sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14n]]],
          xaAirRtW1nStoreD4Stmt(sym("q2"), sym("tbl_i"), sym("p0")),
          xaAirRtW1nStoreD8Stmt(sym("r1"), sym("tbl_i"), sym("dst"), 0n),
          xaAirRtW1nStoreD8Stmt(sym("r0"), sym("tbl_i"), sym("dst"), 8n)
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp"), 2n]]]
      ]
    ]
  ];
}

/** Nursery-full fallback for 9..16 digit integers: allocates via rt_str_alloc then writes q1 and r0 via table copies. */
export function xaAirRtW1nFmtD16SlowRoutine(): unknown {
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
        [sym("tot_len"), sym("i64"), [sym("+"), [sym("+"), sym("hi_len"), 8n], sym("neg")]],
        [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot_len")]],
        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 2n]]],
        [sym("p0"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), 16n, sym("neg")]]],
        [sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14n]]
      ],
      [
        sym("if"),
        [sym("!="), sym("neg"), 0n],
        [sym("store"), sym("i8"), sym("p"), 16n, [sym("trunc"), sym("i8"), 45n]]
      ],
      [
        sym("if"),
        [sym("u<"), sym("q1"), 10000n],
        xaAirRtW1nStoreD4Stmt(sym("q1"), sym("tbl_i"), sym("p0")),
        [
          sym("let*"),
          [
            [sym("qa"), sym("i64"), [sym("shr"), [sym("*"), sym("q1"), 109951163n], 40n]],
            [sym("qb"), sym("i64"), [sym("-"), sym("q1"), [sym("*"), sym("qa"), 10000n]]],
            [sym("qbh"), sym("i64"), [sym("shr"), [sym("*"), sym("qb"), 5243n], 19n]],
            [sym("qbl"), sym("i64"), [sym("-"), sym("qb"), [sym("*"), sym("qbh"), 100n]]],
            [sym("pb"), sym("ptr"), [sym("ptr+"), sym("p0"), [sym("-"), sym("hi_len"), 4n]]]
          ],
          xaAirRtW1nStoreD4Stmt(sym("qa"), sym("tbl_i"), sym("p0")),
          [
            sym("store"),
            sym("i16"),
            sym("pb"),
            0n,
            [
              sym("load"),
              sym("i16"),
              [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("qbh"), 1n]]],
              0n
            ]
          ],
          [
            sym("store"),
            sym("i16"),
            sym("pb"),
            2n,
            [
              sym("load"),
              sym("i16"),
              [sym("i64->ptr"), [sym("+"), sym("tbl_i"), [sym("shl"), sym("qbl"), 1n]]],
              0n
            ]
          ]
        ]
      ],
      xaAirRtW1nStoreD8Stmt(sym("r0"), sym("tbl_i"), [sym("ptr+"), sym("p0"), sym("hi_len")], 0n),
      [sym("ret"), sym("s")]
    ]
  ];
}

/** Nursery-full fallback for 17..20 digit integers: allocates via rt_str_alloc then writes q2, r1, r0 via table copies. */
export function xaAirRtW1nFmtD20SlowRoutine(): unknown {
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
        [sym("tot_len"), sym("i64"), [sym("+"), [sym("+"), sym("tlen"), 16n], sym("neg")]],
        [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot_len")]],
        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 2n]]],
        [sym("p0"), sym("ptr"), [sym("ptr+"), sym("p"), [sym("+"), 16n, sym("neg")]]],
        [sym("dst"), sym("ptr"), [sym("ptr+"), sym("p0"), sym("tlen")]],
        [sym("tbl_i"), sym("i64"), [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_digits100"]], 14n]]
      ],
      [
        sym("if"),
        [sym("!="), sym("neg"), 0n],
        [sym("store"), sym("i8"), sym("p"), 16n, [sym("trunc"), sym("i8"), 45n]]
      ],
      xaAirRtW1nStoreD4Stmt(sym("q2"), sym("tbl_i"), sym("p0")),
      xaAirRtW1nStoreD8Stmt(sym("r1"), sym("tbl_i"), sym("dst"), 0n),
      xaAirRtW1nStoreD8Stmt(sym("r0"), sym("tbl_i"), sym("dst"), 8n),
      [sym("ret"), sym("s")]
    ]
  ];
}

/** Wave 1 numeric routines rt_f64_unbox through rt_f64_pow10 (part 1 of 10 of xa-air-rt-w1n-flt-routines). */
// local
function xaAirRtW1nFltPart1(): unknown {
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
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [sym("if"), [sym("=="), sym("tg"), 0n], [sym("ret"), [sym("i64->f64"), [sym("sar"), sym("w"), 3n]]]],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("if"),
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              216n
            ],
            [sym("ret"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]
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
          [sym("!="), [sym("and"), sym("w"), 7n], 6n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [sym("bits->f64"), 0n]]]
        ],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), sym("w"), 6n]],
            [sym("sign"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
            [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16n]],
            [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("obj"), 24n]]]
          ],
          [
            sym("while"),
            [sym(">"), sym("nl"), 0n],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("nl"), 1n], 4n]]
                ],
                0n
              ],
              [sym("break")],
              [sym("set!"), sym("nl"), [sym("-"), sym("nl"), 1n]]
            ]
          ],
          [
            sym("if"),
            [sym("<="), sym("nl"), 0n],
            [
              sym("let"),
              [[sym("zbits"), sym("i64"), [sym("if"), [sym("<"), sym("sign"), 0n], -9223372036854775808n, 0n]]],
              [sym("ret"), [sym("bits->f64"), sym("zbits")]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("top_idx"), sym("i64"), [sym("-"), sym("nl"), 1n]],
              [
                sym("l0"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), [sym("*"), sym("top_idx"), 4n]]]
              ],
              [sym("hi64"), sym("i64"), [sym("shl"), sym("l0"), 32n]],
              [sym("lo32"), sym("i64"), 0n],
              [sym("sticky"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym(">="), sym("top_idx"), 1n],
              [
                sym("set!"),
                sym("hi64"),
                [
                  sym("or"),
                  sym("hi64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("top_idx"), 1n], 4n]]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("top_idx"), 2n],
              [
                sym("set!"),
                sym("lo32"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("top_idx"), 2n], 4n]]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("si"), sym("i64"), [sym("-"), sym("top_idx"), 2n]]],
              [
                sym("while"),
                [sym(">"), sym("si"), 0n],
                [sym("set!"), sym("si"), [sym("-"), sym("si"), 1n]],
                [
                  sym("set!"),
                  sym("sticky"),
                  [
                    sym("or"),
                    sym("sticky"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), [sym("*"), sym("si"), 4n]]]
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
                    [sym(">"), sym("lz"), 0n],
                    [
                      sym("or"),
                      [sym("shl"), sym("hi64"), sym("lz")],
                      [sym("shr"), sym("lo32"), [sym("-"), 32n, sym("lz")]]
                    ],
                    sym("hi64")
                  ]
                ],
                [
                  sym("rem_lo32"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym(">"), sym("lz"), 0n],
                    [sym("and"), [sym("shl"), sym("lo32"), sym("lz")], 4294967295n],
                    sym("lo32")
                  ]
                ],
                [sym("exp"), sym("i64"), [sym("-"), [sym("+"), [sym("shl"), sym("top_idx"), 5n], 31n], sym("lz")]],
                [sym("mant"), sym("i64"), [sym("shr"), sym("norm64"), 11n]],
                [sym("rem11"), sym("i64"), [sym("and"), sym("norm64"), 2047n]],
                [sym("rnd"), sym("i64"), [sym("shr"), sym("rem11"), 10n]],
                [
                  sym("stk"),
                  sym("i64"),
                  [sym("or"), [sym("and"), sym("rem11"), 1023n], [sym("or"), sym("rem_lo32"), sym("sticky")]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("rnd"), 0n],
                [
                  sym("if"),
                  [sym("or"), [sym("!="), sym("stk"), 0n], [sym("!="), [sym("and"), sym("mant"), 1n], 0n]],
                  [
                    sym("progn"),
                    [sym("set!"), sym("mant"), [sym("+"), sym("mant"), 1n]],
                    [
                      sym("if"),
                      [sym("!="), [sym("shr"), sym("mant"), 53n], 0n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1n]],
                        [sym("set!"), sym("exp"), [sym("+"), sym("exp"), 1n]]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("bexp"), sym("i64"), [sym("+"), sym("exp"), 1023n]],
                  [
                    sym("fbits"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym(">="), sym("bexp"), 2047n],
                      9218868437227405312n,
                      [sym("or"), [sym("shl"), sym("bexp"), 52n], [sym("and"), sym("mant"), 4503599627370495n]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("sign"), 0n],
                  [sym("set!"), sym("fbits"), [sym("xor"), sym("fbits"), -9223372036854775808n]]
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
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 5n], [sym("ret"), [null]]],
        [
          sym("if"),
          [
            sym("=="),
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
            216n
          ],
          [sym("ret"), [sym("true")]],
          [sym("ret"), [null]]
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
          [sym("abs_bits"), sym("i64"), [sym("and"), sym("bits"), 9223372036854775807n]]
        ],
        [
          sym("if"),
          [sym("u>="), sym("abs_bits"), 4890909195324358656n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("=="), sym("bits"), -4332462841530417152n],
              [sym("tailcall"), "rt_i64_to_val", -9223372036854775808n]
            ],
            [sym("call-void"), "rt_err_f64_int"],
            [sym("ret"), [null]]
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
        [sym("u<="), sym("e"), 22n],
        [
          sym("ret"),
          [
            sym("loadx"),
            sym("f64"),
            [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_f64_pow10"]]],
            sym("e"),
            8n,
            0n
          ]
        ]
      ],
      [
        sym("let"),
        [
          [sym("res"), sym("f64"), [sym("bits->f64"), 4607182418800017408n]],
          [sym("cur"), sym("f64"), [sym("bits->f64"), 4621819117588971520n]],
          [sym("n"), sym("i64"), sym("e")]
        ],
        [
          sym("while"),
          [sym(">"), sym("n"), 0n],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("n"), 1n], 0n],
            [sym("set!"), sym("res"), [sym("fmul"), sym("res"), sym("cur")]]
          ],
          [sym("set!"), sym("n"), [sym("shr"), sym("n"), 1n]],
          [
            sym("if"),
            [sym(">"), sym("n"), 0n],
            [sym("set!"), sym("cur"), [sym("fmul"), sym("cur"), sym("cur")]]
          ]
        ],
        [sym("ret"), sym("res")]
      ]
    ]
  ];
}

/** Wave 1 numeric routines rt_b_f64 through rt_w1n_ryu_shorten (part 2 of 10 of xa-air-rt-w1n-flt-routines). */
// local
function xaAirRtW1nFltPart2(): unknown {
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
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 0n],
          [sym("tailcall"), "rt_f64_box", [sym("i64->f64"), [sym("sar"), sym("w"), 3n]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("!="),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
                216n
              ],
              [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
            ],
            [sym("ret"), sym("x")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 6n],
          [
            sym("let"),
            [[sym("f"), sym("f64"), [sym("call"), "rt_w1d_big_to_f64", sym("x")]]],
            [sym("tailcall"), "rt_f64_box", sym("f")]
          ]
        ],
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("tailcall"), "rt_f64_parse_str", sym("x")]],
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), [null]]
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
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [sym("if"), [sym("=="), sym("tg"), 0n], [sym("ret"), [sym("i64->f64"), [sym("sar"), sym("w"), 3n]]]],
        [sym("if"), [sym("=="), sym("tg"), 6n], [sym("tailcall"), "rt_w1d_big_to_f64", sym("x")]],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("if"),
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              216n
            ],
            [sym("ret"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]
          ]
        ],
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), [sym("bits->f64"), 0n]]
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
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 0n],
          [sym("tailcall"), "rt_f64_box", [sym("i64->f64"), [sym("sar"), sym("w"), 3n]]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 6n],
          [
            sym("let"),
            [[sym("f"), sym("f64"), [sym("call"), "rt_w1d_big_to_f64", sym("x")]]],
            [sym("tailcall"), "rt_f64_box", sym("f")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("!="),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
                216n
              ],
              [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
            ],
            [sym("ret"), sym("x")]
          ]
        ],
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), [null]]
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
        [sym("u<"), sym("q"), 64n],
        [
          sym("let*"),
          [
            [
              sym("base"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("is_inv"), 0n],
                [sym("val->i64"), [sym("data"), "rt_d_w1n_ryu_hot_pos"]],
                [sym("val->i64"), [sym("data"), "rt_d_w1n_ryu_hot_inv"]]
              ]
            ],
            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("base"), [sym("shl"), sym("q"), 4n]]]]
          ],
          [sym("ret"), [sym("load"), sym("i64"), sym("p"), 0n], [sym("load"), sym("i64"), sym("p"), 8n]]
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
          [sym("rem"), sym("i64"), 0n],
          [sym("blo"), sym("i64"), 0n],
          [sym("bhi"), sym("i64"), 0n],
          [sym("delta"), sym("i64"), 0n],
          [sym("corr"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("is_inv"), 0n],
          [
            sym("let*"),
            [
              [sym("bsp_a"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_ryu_bsp"]]],
              [sym("bsp_p"), sym("ptr"), [sym("i64->ptr"), sym("bsp_a")]],
              [sym("bi"), sym("i64"), [sym("shr"), [sym("*"), sym("q"), 2521n], 16n]],
              [sym("bq"), sym("i64"), [sym("*"), sym("bi"), 26n]]
            ],
            [sym("set!"), sym("rem"), [sym("-"), sym("q"), sym("bq")]],
            [sym("set!"), sym("blo"), [sym("load"), sym("i64"), sym("bsp_p"), [sym("*"), sym("bi"), 16n]]],
            [
              sym("set!"),
              sym("bhi"),
              [sym("load"), sym("i64"), sym("bsp_p"), [sym("+"), [sym("*"), sym("bi"), 16n], 8n]]
            ],
            [sym("if"), [sym("=="), sym("rem"), 0n], [sym("ret"), sym("blo"), sym("bhi")]],
            [
              sym("set!"),
              sym("delta"),
              [
                sym("-"),
                [sym("shr"), [sym("*"), sym("q"), 1217359n], 19n],
                [sym("shr"), [sym("*"), sym("bq"), 1217359n], 19n]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("csp_a"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_ryu_csp"]]],
                [
                  sym("cw"),
                  sym("i64"),
                  [
                    sym("load"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("csp_a")],
                    [sym("*"), [sym("shr"), sym("q"), 5n], 8n]
                  ]
                ],
                [sym("sh"), sym("i64"), [sym("shl"), [sym("and"), sym("q"), 31n], 1n]]
              ],
              [sym("set!"), sym("corr"), [sym("and"), [sym("shr"), sym("cw"), sym("sh")], 3n]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("binv_a"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_ryu_binv"]]],
              [sym("binv_p"), sym("ptr"), [sym("i64->ptr"), sym("binv_a")]],
              [sym("bi"), sym("i64"), [sym("shr"), [sym("*"), [sym("+"), sym("q"), 25n], 2521n], 16n]],
              [sym("bq"), sym("i64"), [sym("*"), sym("bi"), 26n]]
            ],
            [sym("set!"), sym("rem"), [sym("-"), sym("bq"), sym("q")]],
            [sym("set!"), sym("blo"), [sym("load"), sym("i64"), sym("binv_p"), [sym("*"), sym("bi"), 16n]]],
            [
              sym("set!"),
              sym("bhi"),
              [sym("load"), sym("i64"), sym("binv_p"), [sym("+"), [sym("*"), sym("bi"), 16n], 8n]]
            ],
            [sym("if"), [sym("=="), sym("rem"), 0n], [sym("ret"), sym("blo"), sym("bhi")]],
            [
              sym("set!"),
              sym("delta"),
              [
                sym("-"),
                [sym("shr"), [sym("*"), sym("bq"), 1217359n], 19n],
                [sym("shr"), [sym("*"), sym("q"), 1217359n], 19n]
              ]
            ],
            [sym("if"), [sym("=="), sym("blo"), 0n], [sym("set!"), sym("bhi"), [sym("-"), sym("bhi"), 1n]]],
            [sym("set!"), sym("blo"), [sym("-"), sym("blo"), 1n]],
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
                    [sym("*"), [sym("shr"), sym("q"), 5n], 8n]
                  ]
                ],
                [sym("sh"), sym("i64"), [sym("shl"), [sym("and"), sym("q"), 31n], 1n]]
              ],
              [sym("set!"), sym("corr"), [sym("+"), [sym("and"), [sym("shr"), sym("cw"), sym("sh")], 3n], 1n]]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("p5_p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_ryu_p5"]]]],
            [sym("p5"), sym("i64"), [sym("loadx"), sym("i64"), sym("p5_p"), sym("rem"), 8n, 0n]],
            [sym("p0_lo"), sym("i64"), [sym("*"), sym("blo"), sym("p5")]],
            [sym("p0_hi"), sym("i64"), [sym("umulh"), sym("blo"), sym("p5")]],
            [sym("p1_lo"), sym("i64"), [sym("*"), sym("bhi"), sym("p5")]],
            [sym("p1_hi"), sym("i64"), [sym("umulh"), sym("bhi"), sym("p5")]],
            [sym("mid"), sym("i64"), [sym("+"), sym("p0_hi"), sym("p1_lo")]],
            [sym("carry"), sym("i64"), [sym("if"), [sym("u<"), sym("mid"), sym("p0_hi")], 1n, 0n]],
            [sym("top"), sym("i64"), [sym("+"), sym("p1_hi"), sym("carry")]],
            [sym("sh_inv"), sym("i64"), [sym("-"), 64n, sym("delta")]],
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
              [sym("+"), sym("r_hi"), [sym("if"), [sym("u<"), sym("f_lo"), sym("r_lo")], 1n, 0n]]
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
        [sym("!="), [sym("and"), sym("jf"), 3072n], 0n],
        [sym("tailcall"), "rt_ryu_shorten_slow", sym("vr"), sym("vp"), sym("vm"), sym("jf"), sym("buf")]
      ],
      [
        sym("let"),
        [
          [sym("qvp0"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), -3689348814741910323n], 3n]],
          [sym("qvm0"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), -3689348814741910323n], 3n]]
        ],
        [
          sym("if"),
          [sym("u<="), sym("qvp0"), sym("qvm0")],
          [
            sym("tailcall"),
            "rt_ryu_emit_digits",
            [sym("+"), sym("vr"), [sym("select"), [sym("=="), sym("vr"), sym("vm")], 1n, 0n]],
            [sym("sar"), sym("jf"), 16n],
            [sym("and"), [sym("shr"), sym("jf"), 8n], 1n],
            sym("buf")
          ]
        ],
        [
          sym("let"),
          [
            [sym("qvp1"), sym("i64"), [sym("shr"), [sym("umulh"), sym("qvp0"), -3689348814741910323n], 3n]],
            [sym("qvm1"), sym("i64"), [sym("shr"), [sym("umulh"), sym("qvm0"), -3689348814741910323n], 3n]]
          ],
          [
            sym("if"),
            [sym("u<="), sym("qvp1"), sym("qvm1")],
            [
              sym("let*"),
              [
                [sym("qvr0"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), -3689348814741910323n], 3n]],
                [
                  sym("ru0"),
                  sym("i64"),
                  [sym("select"), [sym("u>="), [sym("-"), sym("vr"), [sym("*"), sym("qvr0"), 10n]], 5n], 1n, 0n]
                ]
              ],
              [
                sym("tailcall"),
                "rt_ryu_emit_digits",
                [sym("+"), sym("qvr0"), [sym("select"), [sym("=="), sym("qvr0"), sym("qvm0")], 1n, sym("ru0")]],
                [sym("+"), [sym("sar"), sym("jf"), 16n], 1n],
                [sym("and"), [sym("shr"), sym("jf"), 8n], 1n],
                sym("buf")
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("qvp2"), sym("i64"), [sym("shr"), [sym("umulh"), sym("qvp1"), -3689348814741910323n], 3n]],
              [sym("qvm2"), sym("i64"), [sym("shr"), [sym("umulh"), sym("qvm1"), -3689348814741910323n], 3n]]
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
                    [sym("shr"), [sym("umulh"), [sym("shr"), sym("vr"), 2n], 2951479051793528259n], 2n]
                  ],
                  [
                    sym("ru1"),
                    sym("i64"),
                    [sym("select"), [sym("u>="), [sym("-"), sym("vr"), [sym("*"), sym("qvr1"), 100n]], 50n], 1n, 0n]
                  ]
                ],
                [
                  sym("tailcall"),
                  "rt_ryu_emit_digits",
                  [sym("+"), sym("qvr1"), [sym("select"), [sym("=="), sym("qvr1"), sym("qvm1")], 1n, sym("ru1")]],
                  [sym("+"), [sym("sar"), sym("jf"), 16n], 2n],
                  [sym("and"), [sym("shr"), sym("jf"), 8n], 1n],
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
              [sym("+"), [sym("and"), sym("jf"), -16n], 196608n],
              sym("buf")
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Wave 1 numeric routines rt_w1n_ryu_shorten_long through rt_ryu_shorten_slow (part 3 of 10 of xa-air-rt-w1n-flt-routines). */
// local
function xaAirRtW1nFltPart3(): unknown {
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
            [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), -6067343680855748867n], 26n]],
            [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), -6067343680855748867n], 26n]]
          ],
          [
            sym("if"),
            [sym("u>"), sym("qvp"), sym("qvm")],
            [
              sym("progn"),
              [sym("set!"), sym("vp"), sym("qvp")],
              [sym("set!"), sym("vm"), sym("qvm")],
              [sym("set!"), sym("jf"), [sym("+"), sym("jf"), 524296n]]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), 3777893186295716171n], 11n]],
            [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), 3777893186295716171n], 11n]]
          ],
          [
            sym("if"),
            [sym("u>"), sym("qvp"), sym("qvm")],
            [
              sym("progn"),
              [sym("set!"), sym("vp"), sym("qvp")],
              [sym("set!"), sym("vm"), sym("qvm")],
              [sym("set!"), sym("jf"), [sym("+"), sym("jf"), 262148n]]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("qvp"),
              sym("i64"),
              [sym("shr"), [sym("umulh"), [sym("shr"), sym("vp"), 2n], 2951479051793528259n], 2n]
            ],
            [
              sym("qvm"),
              sym("i64"),
              [sym("shr"), [sym("umulh"), [sym("shr"), sym("vm"), 2n], 2951479051793528259n], 2n]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), sym("qvp"), sym("qvm")],
            [
              sym("progn"),
              [sym("set!"), sym("vp"), sym("qvp")],
              [sym("set!"), sym("vm"), sym("qvm")],
              [sym("set!"), sym("jf"), [sym("+"), sym("jf"), 131074n]]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), -3689348814741910323n], 3n]],
            [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), -3689348814741910323n], 3n]]
          ],
          [
            sym("if"),
            [sym("u>"), sym("qvp"), sym("qvm")],
            [
              sym("progn"),
              [sym("set!"), sym("vp"), sym("qvp")],
              [sym("set!"), sym("vm"), sym("qvm")],
              [sym("set!"), sym("jf"), [sym("+"), sym("jf"), 65537n]]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("vr"),
              sym("i64"),
              [sym("shr"), [sym("umulh"), [sym("shr"), sym("vr_in"), 3n], 2361183241434822607n], 4n]
            ],
            [sym("rem"), sym("i64"), [sym("and"), sym("jf"), 15n]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("rem"), 8n], 0n],
            [sym("set!"), sym("vr"), [sym("shr"), [sym("umulh"), sym("vr"), -6067343680855748867n], 26n]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("rem"), 4n], 0n],
            [sym("set!"), sym("vr"), [sym("shr"), [sym("umulh"), sym("vr"), 3777893186295716171n], 11n]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("rem"), 2n], 0n],
            [
              sym("set!"),
              sym("vr"),
              [sym("shr"), [sym("umulh"), [sym("shr"), sym("vr"), 2n], 2951479051793528259n], 2n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("rem"), 1n], 0n],
            [sym("set!"), sym("vr"), [sym("shr"), [sym("umulh"), sym("vr"), -3689348814741910323n], 3n]]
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
                  [sym("+"), sym("rem"), 3n],
                  8n,
                  0n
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
                    [sym("shr"), sym("p10"), 1n]
                  ],
                  1n,
                  0n
                ]
              ]
            ],
            [
              sym("tailcall"),
              "rt_ryu_emit_digits",
              [sym("+"), sym("vr"), [sym("select"), [sym("=="), sym("vr"), sym("vm")], 1n, sym("ru")]],
              [sym("sar"), sym("jf"), 16n],
              [sym("and"), [sym("shr"), sym("jf"), 8n], 1n],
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
          [sym("even"), sym("i64"), [sym("and"), [sym("shr"), sym("jf"), 9n], 1n]],
          [sym("vr_tz"), sym("i64"), [sym("and"), [sym("shr"), sym("jf"), 10n], 1n]],
          [sym("vm_tz"), sym("i64"), [sym("and"), [sym("shr"), sym("jf"), 11n], 1n]],
          [sym("removed"), sym("i64"), 0n],
          [sym("last_rem"), sym("i64"), 0n],
          [sym("m10"), sym("i64"), -3689348814741910323n]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), -6067343680855748867n], 26n]],
              [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), -6067343680855748867n], 26n]]
            ],
            [sym("if"), [sym("u<="), sym("qvp"), sym("qvm")], [sym("break")]],
            [
              sym("let*"),
              [
                [sym("qvr"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), -6067343680855748867n], 26n]],
                [sym("rvr"), sym("i64"), [sym("-"), sym("vr"), [sym("*"), sym("qvr"), 100000000n]]],
                [sym("top"), sym("i64"), [sym("shr"), [sym("*"), sym("rvr"), 112589991n], 50n]]
              ],
              [
                sym("set!"),
                sym("vm_tz"),
                [sym("select"), [sym("=="), sym("vm"), [sym("*"), sym("qvm"), 100000000n]], sym("vm_tz"), 0n]
              ],
              [
                sym("set!"),
                sym("vr_tz"),
                [
                  sym("select"),
                  [
                    sym("and"),
                    [sym("=="), sym("last_rem"), 0n],
                    [sym("=="), sym("rvr"), [sym("*"), sym("top"), 10000000n]]
                  ],
                  sym("vr_tz"),
                  0n
                ]
              ],
              [sym("set!"), sym("last_rem"), sym("top")],
              [sym("set!"), sym("vr"), sym("qvr")],
              [sym("set!"), sym("vp"), sym("qvp")],
              [sym("set!"), sym("vm"), sym("qvm")],
              [sym("set!"), sym("removed"), [sym("+"), sym("removed"), 8n]]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("qvp4"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), 3777893186295716171n], 11n]],
            [sym("qvm4"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), 3777893186295716171n], 11n]]
          ],
          [
            sym("if"),
            [sym("u>"), sym("qvp4"), sym("qvm4")],
            [
              sym("let*"),
              [
                [sym("qvr4"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), 3777893186295716171n], 11n]],
                [sym("rvr4"), sym("i64"), [sym("-"), sym("vr"), [sym("*"), sym("qvr4"), 10000n]]],
                [sym("top4"), sym("i64"), [sym("shr"), [sym("*"), sym("rvr4"), 67109n], 26n]]
              ],
              [
                sym("set!"),
                sym("vm_tz"),
                [sym("select"), [sym("=="), sym("vm"), [sym("*"), sym("qvm4"), 10000n]], sym("vm_tz"), 0n]
              ],
              [
                sym("set!"),
                sym("vr_tz"),
                [
                  sym("select"),
                  [
                    sym("and"),
                    [sym("=="), sym("last_rem"), 0n],
                    [sym("=="), sym("rvr4"), [sym("*"), sym("top4"), 1000n]]
                  ],
                  sym("vr_tz"),
                  0n
                ]
              ],
              [sym("set!"), sym("last_rem"), sym("top4")],
              [sym("set!"), sym("vr"), sym("qvr4")],
              [sym("set!"), sym("vp"), sym("qvp4")],
              [sym("set!"), sym("vm"), sym("qvm4")],
              [sym("set!"), sym("removed"), [sym("+"), sym("removed"), 4n]]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), sym("m10")], 3n]],
              [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), sym("m10")], 3n]]
            ],
            [sym("if"), [sym("u<="), sym("qvp"), sym("qvm")], [sym("break")]],
            [
              sym("let*"),
              [
                [sym("vm_rem"), sym("i64"), [sym("-"), sym("vm"), [sym("*"), sym("qvm"), 10n]]],
                [sym("qvr"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), sym("m10")], 3n]],
                [sym("vr_rem"), sym("i64"), [sym("-"), sym("vr"), [sym("*"), sym("qvr"), 10n]]]
              ],
              [sym("set!"), sym("vm_tz"), [sym("select"), [sym("=="), sym("vm_rem"), 0n], sym("vm_tz"), 0n]],
              [sym("set!"), sym("vr_tz"), [sym("select"), [sym("=="), sym("last_rem"), 0n], sym("vr_tz"), 0n]],
              [sym("set!"), sym("last_rem"), sym("vr_rem")],
              [sym("set!"), sym("vr"), sym("qvr")],
              [sym("set!"), sym("vp"), sym("qvp")],
              [sym("set!"), sym("vm"), sym("qvm")],
              [sym("set!"), sym("removed"), [sym("+"), sym("removed"), 1n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("vm_tz"), 0n],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let*"),
              [
                [sym("qvm"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vm"), sym("m10")], 3n]],
                [sym("vm_rem"), sym("i64"), [sym("-"), sym("vm"), [sym("*"), sym("qvm"), 10n]]]
              ],
              [sym("if"), [sym("!="), sym("vm_rem"), 0n], [sym("break")]],
              [sym("set!"), sym("vr_tz"), [sym("select"), [sym("=="), sym("last_rem"), 0n], sym("vr_tz"), 0n]],
              [
                sym("let*"),
                [
                  [sym("qvr"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vr"), sym("m10")], 3n]],
                  [sym("vr_rem"), sym("i64"), [sym("-"), sym("vr"), [sym("*"), sym("qvr"), 10n]]],
                  [sym("qvp"), sym("i64"), [sym("shr"), [sym("umulh"), sym("vp"), sym("m10")], 3n]]
                ],
                [sym("set!"), sym("last_rem"), sym("vr_rem")],
                [sym("set!"), sym("vr"), sym("qvr")],
                [sym("set!"), sym("vp"), sym("qvp")],
                [sym("set!"), sym("vm"), sym("qvm")],
                [sym("set!"), sym("removed"), [sym("+"), sym("removed"), 1n]]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("vr_tz"), 0n],
            [sym("=="), sym("last_rem"), 5n],
            [sym("=="), [sym("and"), sym("vr"), 1n], 0n]
          ],
          [sym("set!"), sym("last_rem"), 4n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [
              sym("and"),
              [sym("=="), sym("vr"), sym("vm")],
              [sym("or"), [sym("=="), sym("even"), 0n], [sym("=="), sym("vm_tz"), 0n]]
            ],
            [sym("u>="), sym("last_rem"), 5n]
          ],
          [sym("set!"), sym("vr"), [sym("+"), sym("vr"), 1n]]
        ],
        [
          sym("tailcall"),
          "rt_ryu_emit_digits",
          sym("vr"),
          [sym("+"), [sym("sar"), sym("jf"), 16n], sym("removed")],
          [sym("and"), [sym("shr"), sym("jf"), 8n], 1n],
          sym("buf")
        ]
      ]
    ]
  ];
}

/** Wave 1 numeric routines rt_f64_to_str_raw through rt_el_core (part 4 of 10 of xa-air-rt-w1n-flt-routines). */
// local
function xaAirRtW1nFltPart4(): unknown {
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
          [sym("sign"), sym("i64"), [sym("shr"), sym("bits"), 63n]],
          [sym("abs_bits"), sym("i64"), [sym("and"), sym("bits"), 9223372036854775807n]]
        ],
        [
          sym("if"),
          [sym("u>="), [sym("-"), sym("abs_bits"), 1n], 9218868437227405311n],
          [sym("tailcall"), "rt_w1n_f64_str_special", sym("abs_bits"), sym("sign")]
        ],
        [
          sym("let*"),
          [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("chk"), sym("i64"), [sym("+"), sym("cur"), 48n]]],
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
                    [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]
                  ]
                ],
                [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("len"), 24n], -8n]],
                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]
              ],
              [sym("hp-set"), [sym("+"), sym("cur"), sym("totb")]],
              [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("len")],
              [sym("store"), sym("i64"), sym("pp"), [sym("+"), 16n, sym("len")], 0n],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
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
        [sym("u>"), sym("abs_bits"), 9218868437227405312n],
        [sym("ret"), [sym("data"), "rt_d_nan"]]
      ],
      [
        sym("if"),
        [sym("=="), sym("abs_bits"), 9218868437227405312n],
        [
          sym("ret"),
          [sym("if"), [sym("!="), sym("sign"), 0n], [sym("data"), "rt_d_neg_inf"], [sym("data"), "rt_d_inf"]]
        ]
      ],
      [
        sym("ret"),
        [
          sym("if"),
          [sym("!="), sym("sign"), 0n],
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
          [sym("buf"), sym("ptr"), [sym("ptr+"), [sym("alloca"), 48n], 8n]],
          [sym("buf_i"), sym("i64"), [sym("ptr->i64"), sym("buf")]],
          [sym("len"), sym("i64"), [sym("call"), "rt_ryu_format", sym("abs_bits"), sym("sign"), sym("buf")]],
          [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("len")]],
          [sym("src"), sym("ptr"), [sym("i64->ptr"), sym("buf_i")]]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("out")], 14n]],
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
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("let"),
            [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
            [
              sym("if"),
              [sym("=="), [sym("and"), [sym("load"), sym("i64"), sym("p"), 0n], 248n], 216n],
              [sym("tailcall"), "rt_f64_to_str_raw", [sym("load"), sym("f64"), sym("p"), 8n]]
            ],
            [sym("tailcall"), "rt_w1n_fmt_bad"]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 0n],
          [sym("tailcall"), "rt_f64_to_str_raw", [sym("i64->f64"), [sym("sar"), sym("w"), 3n]]]
        ],
        [sym("if"), [sym("=="), sym("tg"), 6n], [sym("tailcall"), "rt_w1n_f64_str_big", sym("x")]],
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
        [sym("u>="), [sym("+"), sym("q"), 63n], 127n],
        [sym("tailcall"), "rt_w1n_el_core_cold", sym("w0"), sym("q")]
      ],
      [
        sym("let*"),
        [
          [sym("lz"), sym("i64"), [sym("clz"), sym("w0")]],
          [sym("w"), sym("i64"), [sym("shl"), sym("w0"), sym("lz")]],
          [sym("exp2_base"), sym("i64"), 0n],
          [sym("elo"), sym("i64"), 0n],
          [sym("ehi"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym(">="), sym("q"), 0n],
          [
            sym("let"),
            [
              [sym("k"), sym("i64"), [sym("+"), [sym("shr"), [sym("*"), sym("q"), 1217359n], 19n], 1n]],
              [
                sym("ep"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1n_ryu_hot_pos"]], [sym("shl"), sym("q"), 4n]]
                ]
              ]
            ],
            [
              sym("set!"),
              sym("exp2_base"),
              [sym("+"), [sym("-"), [sym("+"), sym("k"), sym("q")], sym("lz")], 10n]
            ],
            [sym("set!"), sym("elo"), [sym("load"), sym("i64"), sym("ep"), 0n]],
            [sym("set!"), sym("ehi"), [sym("load"), sym("i64"), sym("ep"), 8n]]
          ],
          [
            sym("let*"),
            [
              [sym("ae"), sym("i64"), [sym("-"), 0n, sym("q")]],
              [sym("k"), sym("i64"), [sym("+"), [sym("shr"), [sym("*"), sym("ae"), 1217359n], 19n], 1n]],
              [
                sym("ep"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_w1n_ryu_hot_inv"]], [sym("shl"), sym("ae"), 4n]]
                ]
              ]
            ],
            [
              sym("set!"),
              sym("exp2_base"),
              [sym("-"), [sym("-"), [sym("-"), 11n, sym("lz")], sym("ae")], sym("k")]
            ],
            [sym("set!"), sym("elo"), [sym("load"), sym("i64"), sym("ep"), 0n]],
            [sym("set!"), sym("ehi"), [sym("load"), sym("i64"), sym("ep"), 8n]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("hi_w"), sym("i64"), [sym("or"), [sym("shl"), sym("ehi"), 3n], [sym("shr"), sym("elo"), 61n]]],
            [sym("lo_w"), sym("i64"), [sym("shl"), sym("elo"), 3n]],
            [sym("p0_hi"), sym("i64"), [sym("umulh"), sym("w"), sym("lo_w")]],
            [sym("p1_lo"), sym("i64"), [sym("*"), sym("w"), sym("hi_w")]],
            [sym("p1_hi"), sym("i64"), [sym("umulh"), sym("w"), sym("hi_w")]],
            [sym("mid_sum"), sym("i64"), [sym("+"), sym("p1_lo"), sym("p0_hi")]],
            [sym("carry"), sym("i64"), [sym("select"), [sym("u<"), sym("mid_sum"), sym("p1_lo")], 1n, 0n]],
            [sym("upper"), sym("i64"), [sym("+"), sym("p1_hi"), sym("carry")]],
            [sym("u_low9"), sym("i64"), [sym("and"), sym("upper"), 511n]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("u_low9"), 511n], [sym("u>="), sym("mid_sum"), -16n]],
            [sym("ret"), -1n]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("u_low9"), 0n], [sym("u<"), sym("mid_sum"), 16n]],
            [sym("ret"), -1n]
          ],
          [
            sym("let*"),
            [
              [sym("msb"), sym("i64"), [sym("shr"), sym("upper"), 63n]],
              [sym("bexp"), sym("i64"), [sym("+"), [sym("+"), sym("exp2_base"), sym("msb")], 1075n]]
            ],
            [sym("if"), [sym("<="), sym("bexp"), 0n], [sym("ret"), -1n]],
            [
              sym("let*"),
              [
                [sym("mant"), sym("i64"), [sym("shr"), sym("upper"), [sym("+"), 9n, sym("msb")]]],
                [sym("half_bit"), sym("i64"), [sym("and"), sym("mant"), 1n]]
              ],
              [sym("set!"), sym("mant"), [sym("shr"), [sym("+"), sym("mant"), sym("half_bit")], 1n]],
              [
                sym("if"),
                [sym("!="), [sym("shr"), sym("mant"), 53n], 0n],
                [
                  sym("progn"),
                  [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1n]],
                  [sym("set!"), sym("bexp"), [sym("+"), sym("bexp"), 1n]]
                ]
              ],
              [sym("if"), [sym(">="), sym("bexp"), 2047n], [sym("ret"), 9218868437227405312n]],
              [
                sym("ret"),
                [sym("or"), [sym("shl"), sym("bexp"), 52n], [sym("and"), sym("mant"), 4503599627370495n]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Wave 1 numeric routines rt_el_scan through rt_big_pow (part 5 of 10 of xa-air-rt-w1n-flt-routines). */
// local
function xaAirRtW1nFltPart5(): unknown {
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
          [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]]],
          [sym("i"), sym("i64"), 0n],
          [sym("neg"), sym("i64"), 0n]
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
                [sym("=="), sym("c"), 32n],
                [sym("=="), sym("c"), 10n],
                [sym("=="), sym("c"), 9n],
                [sym("=="), sym("c"), 13n]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
              [sym("break")]
            ]
          ]
        ],
        [sym("if"), [sym(">="), sym("i"), sym("slen")], [sym("ret"), -1n]],
        [
          sym("let"),
          [[sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
          [
            sym("if"),
            [sym("=="), sym("c0"), 45n],
            [sym("progn"), [sym("set!"), sym("neg"), 1n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]],
            [sym("if"), [sym("=="), sym("c0"), 43n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]
          ]
        ],
        [
          sym("let"),
          [
            [sym("w"), sym("i64"), 0n],
            [sym("nd"), sym("i64"), 0n],
            [sym("exp_adj"), sym("i64"), 0n],
            [sym("trunc_f"), sym("i64"), 0n]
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
                  [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 48n]
                ]
              ],
              [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
              [
                sym("if"),
                [sym("or"), [sym("!="), sym("nd"), 0n], [sym("!="), sym("d"), 0n]],
                [
                  sym("if"),
                  [sym("<"), sym("nd"), 19n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 10n], sym("d")]],
                    [sym("set!"), sym("nd"), [sym("+"), sym("nd"), 1n]]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("exp_adj"), [sym("+"), sym("exp_adj"), 1n]],
                    [sym("if"), [sym("!="), sym("d"), 0n], [sym("set!"), sym("trunc_f"), 1n]]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("<"), sym("i"), sym("slen")],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 46n]
            ],
            [
              sym("progn"),
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("slen")],
                [
                  sym("let"),
                  [
                    [
                      sym("d"),
                      sym("i64"),
                      [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 48n]
                    ]
                  ],
                  [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
                  [
                    sym("if"),
                    [sym("or"), [sym("!="), sym("nd"), 0n], [sym("!="), sym("d"), 0n]],
                    [
                      sym("if"),
                      [sym("<"), sym("nd"), 19n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 10n], sym("d")]],
                        [sym("set!"), sym("nd"), [sym("+"), sym("nd"), 1n]],
                        [sym("set!"), sym("exp_adj"), [sym("-"), sym("exp_adj"), 1n]]
                      ],
                      [sym("if"), [sym("!="), sym("d"), 0n], [sym("set!"), sym("trunc_f"), 1n]]
                    ],
                    [sym("set!"), sym("exp_adj"), [sym("-"), sym("exp_adj"), 1n]]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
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
                [sym("call"), "rt_w1n_scan_dec_exp", [sym("+"), sym("os"), 16n], sym("slen"), sym("i")]
              ]
            ],
            [
              sym("let"),
              [[sym("q"), sym("i64"), [sym("+"), sym("exp_adj"), sym("e_val")]]],
              [sym("if"), [sym("=="), sym("w"), 0n], [sym("ret"), -1n]],
              [
                sym("if"),
                [sym(">"), sym("q"), 308n],
                [
                  sym("ret"),
                  [
                    sym("if"),
                    [sym("!="), sym("neg"), 0n],
                    [sym("xor"), 9218868437227405312n, -9223372036854775808n],
                    9218868437227405312n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("q"), -342n],
                [sym("ret"), [sym("if"), [sym("!="), sym("neg"), 0n], -9223372036854775808n, 0n]]
              ],
              [
                sym("let"),
                [[sym("res"), sym("i64"), [sym("call"), "rt_el_core", sym("w"), sym("q")]]],
                [sym("if"), [sym("=="), sym("res"), -1n], [sym("ret"), -1n]],
                [
                  sym("if"),
                  [sym("!="), sym("trunc_f"), 0n],
                  [
                    sym("let"),
                    [[sym("res2"), sym("i64"), [sym("call"), "rt_el_core", [sym("+"), sym("w"), 1n], sym("q")]]],
                    [sym("if"), [sym("!="), sym("res"), sym("res2")], [sym("ret"), -1n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("neg"), 0n],
                  [sym("set!"), sym("res"), [sym("xor"), sym("res"), -9223372036854775808n]]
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
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 0n],
          [
            sym("let"),
            [[sym("v"), sym("i64"), [sym("sar"), sym("w"), 3n]]],
            [sym("if"), [sym("<="), sym("v"), 0n], [sym("ret"), 0n]],
            [sym("ret"), [sym("-"), 64n, [sym("clz"), sym("v")]]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), sym("w"), 6n]],
            [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16n]],
            [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("obj"), 24n]]]
          ],
          [
            sym("while"),
            [sym(">"), sym("nl"), 0n],
            [
              sym("let"),
              [
                [
                  sym("top"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("nl"), 1n], 4n]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("top"), 0n],
                [
                  sym("ret"),
                  [sym("+"), [sym("shl"), [sym("-"), sym("nl"), 1n], 5n], [sym("-"), 64n, [sym("clz"), sym("top")]]]
                ],
                [sym("set!"), sym("nl"), [sym("-"), sym("nl"), 1n]]
              ]
            ]
          ],
          [sym("ret"), 0n]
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
        [sym("or"), [sym("<="), sym("shift"), 0n], [sym("=="), [sym("val->i64"), sym("x")], 0n]],
        [sym("ret"), sym("x")]
      ],
      [
        sym("let*"),
        [
          [sym("bx"), sym("val"), [sym("call"), "rt_to_big", sym("x")]],
          [sym("ob0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("bx")], 6n]],
          [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob0")], 16n]],
          [sym("sx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob0")], 8n]],
          [sym("ws"), sym("i64"), [sym("shr"), sym("shift"), 5n]],
          [sym("bs"), sym("i64"), [sym("and"), sym("shift"), 31n]],
          [sym("out_n"), sym("i64"), [sym("+"), sym("nx"), [sym("+"), sym("ws"), 1n]]],
          [sym("out"), sym("val"), [sym("call"), "rt_alloc_big", sym("out_n"), sym("sx")]],
          [
            sym("lx"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bx")], 6n], 24n]]
          ],
          [
            sym("lo"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 6n], 24n]]
          ],
          [sym("i"), sym("i64"), 0n],
          [sym("carry"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("bs"), 0n],
          [
            sym("while"),
            [sym("u<"), sym("i"), sym("nx")],
            [
              sym("store"),
              sym("i32"),
              sym("lo"),
              [sym("*"), [sym("+"), sym("i"), sym("ws")], 4n],
              [sym("load"), sym("i32"), sym("lx"), [sym("*"), sym("i"), 4n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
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
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lx"), [sym("*"), sym("i"), 4n]]]
                  ],
                  [sym("nv"), sym("i64"), [sym("or"), [sym("shl"), sym("v"), sym("bs")], sym("carry")]]
                ],
                [
                  sym("store"),
                  sym("i32"),
                  sym("lo"),
                  [sym("*"), [sym("+"), sym("i"), sym("ws")], 4n],
                  [sym("trunc"), sym("i32"), sym("nv")]
                ],
                [sym("set!"), sym("carry"), [sym("shr"), sym("v"), [sym("-"), 32n, sym("bs")]]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ],
            [
              sym("store"),
              sym("i32"),
              sym("lo"),
              [sym("*"), [sym("+"), sym("nx"), sym("ws")], 4n],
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
          [sym("acc"), sym("val"), [sym("i64->val"), 8n]],
          [sym("b"), sym("val"), [sym("i64->val"), [sym("shl"), sym("base"), 3n]]],
          [sym("n"), sym("i64"), sym("exp")]
        ],
        [
          sym("while"),
          [sym(">"), sym("n"), 0n],
          [sym("call-void"), "rt_w1n_sb_charge", 1n],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("n"), 1n], 0n],
            [sym("set!"), sym("acc"), [sym("call"), "rt_mul2", sym("acc"), sym("b")]]
          ],
          [sym("set!"), sym("n"), [sym("shr"), sym("n"), 1n]],
          [
            sym("if"),
            [sym(">"), sym("n"), 0n],
            [sym("set!"), sym("b"), [sym("call"), "rt_mul2", sym("b"), sym("b")]]
          ]
        ],
        [sym("ret"), sym("acc")]
      ]
    ]
  ];
}

/** Wave 1 numeric routines rt_f64_ldexp and rt_w1n_el_core_cold (part 6 of 10 of xa-air-rt-w1n-flt-routines). */
// local
function xaAirRtW1nFltPart6(): unknown {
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
          [sym("exp2_base"), sym("i64"), 0n],
          [sym("elo"), sym("i64"), 0n],
          [sym("ehi"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym(">="), sym("q"), 0n],
          [
            sym("let"),
            [[sym("k"), sym("i64"), [sym("+"), [sym("shr"), [sym("*"), sym("q"), 1217359n], 19n], 1n]]],
            [
              sym("set!"),
              sym("exp2_base"),
              [sym("+"), [sym("-"), [sym("+"), sym("k"), sym("q")], sym("lz")], 10n]
            ],
            [
              sym("let-mv"),
              [[sym("rlo"), sym("i64")], [sym("rhi"), sym("i64")]],
              [sym("call"), "rt_w1n_ryu_ent_cold", sym("q"), 0n],
              [sym("set!"), sym("elo"), sym("rlo")],
              [sym("set!"), sym("ehi"), sym("rhi")]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("ae"), sym("i64"), [sym("-"), 0n, sym("q")]],
              [sym("k"), sym("i64"), [sym("+"), [sym("shr"), [sym("*"), sym("ae"), 1217359n], 19n], 1n]]
            ],
            [
              sym("set!"),
              sym("exp2_base"),
              [sym("-"), [sym("-"), [sym("-"), 11n, sym("lz")], sym("ae")], sym("k")]
            ],
            [
              sym("let-mv"),
              [[sym("rlo"), sym("i64")], [sym("rhi"), sym("i64")]],
              [sym("call"), "rt_w1n_ryu_ent_cold", sym("ae"), 1n],
              [sym("set!"), sym("elo"), sym("rlo")],
              [sym("set!"), sym("ehi"), sym("rhi")]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("hi_w"), sym("i64"), [sym("or"), [sym("shl"), sym("ehi"), 3n], [sym("shr"), sym("elo"), 61n]]],
            [sym("lo_w"), sym("i64"), [sym("shl"), sym("elo"), 3n]],
            [sym("p0_hi"), sym("i64"), [sym("umulh"), sym("w"), sym("lo_w")]],
            [sym("p1_lo"), sym("i64"), [sym("*"), sym("w"), sym("hi_w")]],
            [sym("p1_hi"), sym("i64"), [sym("umulh"), sym("w"), sym("hi_w")]],
            [sym("mid_sum"), sym("i64"), [sym("+"), sym("p1_lo"), sym("p0_hi")]],
            [sym("carry"), sym("i64"), [sym("select"), [sym("u<"), sym("mid_sum"), sym("p1_lo")], 1n, 0n]],
            [sym("upper"), sym("i64"), [sym("+"), sym("p1_hi"), sym("carry")]],
            [sym("u_low9"), sym("i64"), [sym("and"), sym("upper"), 511n]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("u_low9"), 511n], [sym("u>="), sym("mid_sum"), -16n]],
            [sym("ret"), -1n]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("u_low9"), 0n], [sym("u<"), sym("mid_sum"), 16n]],
            [sym("ret"), -1n]
          ],
          [
            sym("let*"),
            [
              [sym("msb"), sym("i64"), [sym("shr"), sym("upper"), 63n]],
              [sym("bexp"), sym("i64"), [sym("+"), [sym("+"), sym("exp2_base"), sym("msb")], 1075n]]
            ],
            [sym("if"), [sym("<="), sym("bexp"), 0n], [sym("ret"), -1n]],
            [
              sym("let*"),
              [
                [sym("mant"), sym("i64"), [sym("shr"), sym("upper"), [sym("+"), 9n, sym("msb")]]],
                [sym("half_bit"), sym("i64"), [sym("and"), sym("mant"), 1n]]
              ],
              [sym("set!"), sym("mant"), [sym("shr"), [sym("+"), sym("mant"), sym("half_bit")], 1n]],
              [
                sym("if"),
                [sym("!="), [sym("shr"), sym("mant"), 53n], 0n],
                [
                  sym("progn"),
                  [sym("set!"), sym("mant"), [sym("shr"), sym("mant"), 1n]],
                  [sym("set!"), sym("bexp"), [sym("+"), sym("bexp"), 1n]]
                ]
              ],
              [sym("if"), [sym(">="), sym("bexp"), 2047n], [sym("ret"), 9218868437227405312n]],
              [
                sym("ret"),
                [sym("or"), [sym("shl"), sym("bexp"), 52n], [sym("and"), sym("mant"), 4503599627370495n]]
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
          [sym("two64"), sym("f64"), [sym("bits->f64"), 4895412794951729152n]],
          [sym("two"), sym("f64"), [sym("bits->f64"), 4611686018427387904n]]
        ],
        [
          sym("while"),
          [sym(">="), sym("k"), 64n],
          [sym("set!"), sym("x"), [sym("fdiv"), sym("x"), sym("two64")]],
          [sym("set!"), sym("k"), [sym("-"), sym("k"), 64n]]
        ],
        [
          sym("while"),
          [sym(">="), sym("k"), 1n],
          [sym("set!"), sym("x"), [sym("fdiv"), sym("x"), sym("two")]],
          [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
        ],
        [
          sym("while"),
          [sym("<="), sym("k"), -64n],
          [sym("set!"), sym("x"), [sym("fmul"), sym("x"), sym("two64")]],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 64n]]
        ],
        [
          sym("while"),
          [sym("<="), sym("k"), -1n],
          [sym("set!"), sym("x"), [sym("fmul"), sym("x"), sym("two")]],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ],
        [sym("ret"), sym("x")]
      ]
    ]
  ];
}

/** Wave 1 numeric routines rt_f64_parse_exact (part 7 of 10 of xa-air-rt-w1n-flt-routines). */
// local
function xaAirRtW1nFltPart7(): unknown {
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
          [sym("os0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os0")], 8n]],
          [sym("sp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("os0"), 16n]]],
          [sym("i"), sym("i64"), 0n],
          [sym("neg"), sym("i64"), 0n]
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
                [sym("=="), sym("c"), 32n],
                [sym("=="), sym("c"), 10n],
                [sym("=="), sym("c"), 9n],
                [sym("=="), sym("c"), 13n]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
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
              [sym("=="), sym("c0"), 45n],
              [sym("progn"), [sym("set!"), sym("neg"), 1n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]],
              [sym("if"), [sym("=="), sym("c0"), 43n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("sig"), sym("i64"), 0n],
            [sym("frac_len"), sym("i64"), 0n],
            [sym("saw_nz"), sym("i64"), 0n],
            [sym("saw_digit"), sym("i64"), 0n],
            [sym("sticky_800"), sym("i64"), 0n],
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
                  [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp0"), sym("j")]], 48n]
                ]
              ],
              [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
              [sym("set!"), sym("saw_digit"), 1n],
              [
                sym("if"),
                [sym("or"), [sym("!="), sym("saw_nz"), 0n], [sym("!="), sym("d"), 0n]],
                [
                  sym("progn"),
                  [sym("set!"), sym("saw_nz"), 1n],
                  [
                    sym("if"),
                    [sym(">="), sym("sig"), 800n],
                    [sym("if"), [sym("!="), sym("d"), 0n], [sym("set!"), sym("sticky_800"), 1n]]
                  ],
                  [sym("set!"), sym("sig"), [sym("+"), sym("sig"), 1n]]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("<"), sym("j"), sym("slen")],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp0"), sym("j")]], 46n]
            ],
            [
              sym("progn"),
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]],
              [
                sym("while"),
                [sym("<"), sym("j"), sym("slen")],
                [
                  sym("let"),
                  [
                    [
                      sym("d"),
                      sym("i64"),
                      [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp0"), sym("j")]], 48n]
                    ]
                  ],
                  [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
                  [sym("set!"), sym("saw_digit"), 1n],
                  [sym("set!"), sym("frac_len"), [sym("+"), sym("frac_len"), 1n]],
                  [
                    sym("if"),
                    [sym("or"), [sym("!="), sym("saw_nz"), 0n], [sym("!="), sym("d"), 0n]],
                    [
                      sym("progn"),
                      [sym("set!"), sym("saw_nz"), 1n],
                      [
                        sym("if"),
                        [sym(">="), sym("sig"), 800n],
                        [sym("if"), [sym("!="), sym("d"), 0n], [sym("set!"), sym("sticky_800"), 1n]]
                      ],
                      [sym("set!"), sym("sig"), [sym("+"), sym("sig"), 1n]]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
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
                [sym("call"), "rt_w1n_scan_dec_exp", [sym("+"), sym("os0"), 16n], sym("slen"), sym("j")]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("saw_nz"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("z_neg"),
                    sym("i64"),
                    [sym("if"), [sym("and"), [sym("!="), sym("neg"), 0n], [sym("!="), sym("saw_digit"), 0n]], 1n, 0n]
                  ]
                ],
                [
                  sym("tailcall"),
                  "rt_f64_box",
                  [sym("bits->f64"), [sym("if"), [sym("!="), sym("z_neg"), 0n], -9223372036854775808n, 0n]]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("keep_sig"), sym("i64"), [sym("if"), [sym(">"), sym("sig"), 800n], 801n, sym("sig")]],
                [sym("e"), sym("i64"), [sym("-"), sym("e_val"), sym("frac_len")]],
                [
                  sym("e_adj"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym(">"), sym("sig"), 800n],
                    [sym("+"), sym("e"), [sym("-"), sym("sig"), 801n]],
                    sym("e")
                  ]
                ]
              ],
              [
                sym("if"),
                [sym(">="), [sym("+"), [sym("-"), sym("keep_sig"), 1n], sym("e_adj")], 309n],
                [
                  sym("tailcall"),
                  "rt_f64_box",
                  [
                    sym("bits->f64"),
                    [
                      sym("if"),
                      [sym("!="), sym("neg"), 0n],
                      [sym("xor"), 9218868437227405312n, -9223372036854775808n],
                      9218868437227405312n
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("<="), [sym("+"), sym("keep_sig"), sym("e_adj")], -326n],
                [
                  sym("tailcall"),
                  "rt_f64_box",
                  [sym("bits->f64"), [sym("if"), [sym("!="), sym("neg"), 0n], -9223372036854775808n, 0n]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("digbuf"), sym("val"), [sym("call"), "rt_str_alloc", sym("keep_sig")]],
                  [
                    sym("sp"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n]]
                  ],
                  [
                    sym("dp"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("digbuf")], 2n], 16n]]
                  ],
                  [sym("k"), sym("i64"), sym("i")],
                  [sym("wp"), sym("i64"), 0n],
                  [sym("nz2"), sym("i64"), 0n],
                  [sym("max_fill"), sym("i64"), [sym("if"), [sym(">"), sym("sig"), 800n], 800n, sym("sig")]]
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
                        [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("k")]], 48n]
                      ]
                    ],
                    [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
                    [
                      sym("if"),
                      [sym("or"), [sym("!="), sym("nz2"), 0n], [sym("!="), sym("d"), 0n]],
                      [
                        sym("progn"),
                        [sym("set!"), sym("nz2"), 1n],
                        [
                          sym("store"),
                          sym("i8"),
                          sym("dp"),
                          sym("wp"),
                          [sym("trunc"), sym("i8"), [sym("+"), sym("d"), 48n]]
                        ],
                        [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1n]]
                      ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("<"), sym("k"), sym("slen")],
                    [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("k")]], 46n],
                    [sym("<"), sym("wp"), sym("max_fill")]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]],
                    [
                      sym("while"),
                      [sym("and"), [sym("<"), sym("k"), sym("slen")], [sym("<"), sym("wp"), sym("max_fill")]],
                      [
                        sym("let"),
                        [
                          [
                            sym("d"),
                            sym("i64"),
                            [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("k")]], 48n]
                          ]
                        ],
                        [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
                        [
                          sym("if"),
                          [sym("or"), [sym("!="), sym("nz2"), 0n], [sym("!="), sym("d"), 0n]],
                          [
                            sym("progn"),
                            [sym("set!"), sym("nz2"), 1n],
                            [
                              sym("store"),
                              sym("i8"),
                              sym("dp"),
                              sym("wp"),
                              [sym("trunc"), sym("i8"), [sym("+"), sym("d"), 48n]]
                            ],
                            [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1n]]
                          ]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("sig"), 800n],
                  [
                    sym("store"),
                    sym("i8"),
                    sym("dp"),
                    800n,
                    [sym("trunc"), sym("i8"), [sym("if"), [sym("!="), sym("sticky_800"), 0n], 49n, 48n]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("dval"), sym("val"), [sym("call"), "rt_b_string_to_number", sym("digbuf")]],
                    [sym("num"), sym("val"), sym("dval")],
                    [sym("den"), sym("val"), [sym("i64->val"), 8n]]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("e_adj"), 0n],
                    [
                      sym("let"),
                      [[sym("p10"), sym("val"), [sym("call"), "rt_big_pow", 10n, sym("e_adj")]]],
                      [sym("set!"), sym("num"), [sym("call"), "rt_mul2", sym("dval"), sym("p10")]]
                    ],
                    [sym("set!"), sym("den"), [sym("call"), "rt_big_pow", 10n, [sym("-"), 0n, sym("e_adj")]]]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("bl_n"), sym("i64"), [sym("call"), "rt_big_bitlen", sym("num")]],
                      [sym("bl_d"), sym("i64"), [sym("call"), "rt_big_bitlen", sym("den")]],
                      [sym("k0"), sym("i64"), [sym("-"), 52n, [sym("-"), sym("bl_n"), sym("bl_d")]]],
                      [sym("nn"), sym("val"), sym("num")],
                      [sym("dd"), sym("val"), sym("den")]
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("k0"), 0n],
                      [sym("set!"), sym("nn"), [sym("call"), "rt_big_shl", sym("num"), sym("k0")]],
                      [sym("set!"), sym("dd"), [sym("call"), "rt_big_shl", sym("den"), [sym("-"), 0n, sym("k0")]]]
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
                              [sym("call"), "rt_cmp", sym("q0"), [sym("i64->val"), [sym("shl"), 4503599627370496n, 3n]]],
                              0n
                            ],
                            [sym("+"), sym("k0"), 1n],
                            sym("k0")
                          ]
                        ],
                        [sym("kf"), sym("i64"), [sym("if"), [sym(">"), sym("k1"), 1074n], 1074n, sym("k1")]],
                        [sym("nn2"), sym("val"), sym("num")],
                        [sym("dd2"), sym("val"), sym("den")]
                      ],
                      [
                        sym("if"),
                        [sym(">="), sym("kf"), 0n],
                        [sym("set!"), sym("nn2"), [sym("call"), "rt_big_shl", sym("num"), sym("kf")]],
                        [sym("set!"), sym("dd2"), [sym("call"), "rt_big_shl", sym("den"), [sym("-"), 0n, sym("kf")]]]
                      ],
                      [
                        sym("let*"),
                        [
                          [sym("q"), sym("val"), [sym("call"), "rt_div2", sym("nn2"), sym("dd2")]],
                          [sym("rem"), sym("val"), [sym("call"), "rt_mod2", sym("nn2"), sym("dd2")]],
                          [sym("r2"), sym("val"), [sym("call"), "rt_mul2", sym("rem"), [sym("i64->val"), 16n]]],
                          [sym("c"), sym("i64"), [sym("call"), "rt_cmp", sym("r2"), sym("dd2")]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym(">"), sym("c"), 0n],
                            [
                              sym("and"),
                              [sym("=="), sym("c"), 0n],
                              [sym("!="), [sym("and"), [sym("call"), "rt_val_to_i64", sym("q")], 1n], 0n]
                            ]
                          ],
                          [sym("set!"), sym("q"), [sym("call"), "rt_add2", sym("q"), [sym("i64->val"), 8n]]]
                        ],
                        [
                          sym("let*"),
                          [
                            [sym("qi"), sym("i64"), [sym("call"), "rt_val_to_i64", sym("q")]],
                            [sym("bl_q"), sym("i64"), [sym("-"), 64n, [sym("clz"), sym("qi")]]],
                            [
                              sym("res"),
                              sym("f64"),
                              [
                                sym("if"),
                                [sym(">"), [sym("-"), sym("bl_q"), sym("kf")], 1024n],
                                [sym("bits->f64"), 9218868437227405312n],
                                [sym("call"), "rt_f64_ldexp", [sym("i64->f64"), sym("qi")], sym("kf")]
                              ]
                            ],
                            [sym("rbits"), sym("i64"), [sym("f64->bits"), sym("res")]]
                          ],
                          [
                            sym("if"),
                            [sym("!="), sym("neg"), 0n],
                            [sym("set!"), sym("rbits"), [sym("xor"), sym("rbits"), -9223372036854775808n]]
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
  ];
}

/** Returns the optional e/E exponent step of rt_f64_parse_fast_raw, spliced into it: at most four exponent digits, else tailcall general. */
// local
function xaAirRtW1nParseFastExpStep(): unknown {
  return [
    sym("if"),
    [sym("<"), sym("i"), sym("slen")],
    [
      sym("if"),
      [
        sym("=="),
        [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 32n],
        101n
      ],
      [
        sym("let"),
        [[sym("e_neg"), sym("i64"), 0n], [sym("e_val"), sym("i64"), 0n], [sym("e_dig"), sym("i64"), 0n]],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
        [
          sym("if"),
          [sym("<"), sym("i"), sym("slen")],
          [
            sym("let"),
            [[sym("ce1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]]]],
            [
              sym("if"),
              [sym("=="), sym("ce1"), 45n],
              [sym("progn"), [sym("set!"), sym("e_neg"), 1n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]],
              [sym("if"), [sym("=="), sym("ce1"), 43n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]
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
                [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48n]
              ]
            ],
            [sym("if"), [sym("u>="), sym("d"), 10n], [sym("break")]],
            [
              sym("if"),
              [sym(">="), sym("e_dig"), 4n],
              [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]
            ],
            [sym("set!"), sym("e_val"), [sym("+"), [sym("*"), sym("e_val"), 10n], sym("d")]],
            [sym("set!"), sym("e_dig"), [sym("+"), sym("e_dig"), 1n]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("e_dig"), 0n],
          [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")],
          [
            sym("set!"),
            sym("exp"),
            [
              sym("+"),
              sym("exp"),
              [sym("select"), [sym("!="), sym("e_neg"), 0n], [sym("-"), 0n, sym("e_val")], sym("e_val")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Wave 1 numeric routines rt_f64_parse_fast_raw (part 8 of 10 of xa-air-rt-w1n-flt-routines). */
// local
function xaAirRtW1nFltPart8(): unknown {
  return [[sym("routine"), "rt_f64_parse_fast_raw", [[sym("s"), sym("val")], [sym("slen"), sym("i64")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("or"), [sym("<="), sym("slen"), 0n], [sym(">"), sym("slen"), 32n]], [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]], [sym("let*"), [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 14n]]], [sym("first"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0n]]], [sym("is_d0"), sym("i64"), [sym("select"), [sym("u<"), [sym("-"), sym("first"), 48n], 10n], 1n, 0n]]], [sym("if"), [sym("or"), [sym("!="), sym("is_d0"), 0n], [sym("=="), sym("first"), 45n], [sym("=="), sym("first"), 43n]], [sym("let"), [[sym("i"), sym("i64"), [sym("select"), [sym("!="), sym("is_d0"), 0n], 0n, 1n]], [sym("w"), sym("i64"), 0n], [sym("sig"), sym("i64"), 0n], [sym("saw_digit"), sym("i64"), 0n], [sym("exp"), sym("i64"), 0n], [sym("in_frac"), sym("i64"), 0n]], [sym("if"), [sym("<"), sym("i"), sym("slen")], [sym("progn"), [sym("let"), [[sym("d0"), sym("i64"), [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48n]]], [sym("if"), [sym("and"), [sym("u<"), sym("d0"), 10n], [sym("<"), [sym("+"), sym("i"), 1n], sym("slen")], [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), [sym("+"), sym("i"), 1n]]], 46n]], [sym("progn"), [sym("set!"), sym("saw_digit"), 1n], [sym("set!"), sym("w"), sym("d0")], [sym("set!"), sym("sig"), [sym("select"), [sym("!="), sym("d0"), 0n], 1n, 0n]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 2n]], [sym("set!"), sym("in_frac"), 1n]], [sym("progn"), [sym("while"), [sym("and"), [sym("<"), sym("i"), sym("slen")], [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48n]], [sym("set!"), sym("saw_digit"), 1n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]], [sym("while"), [sym("and"), [sym("<="), [sym("+"), sym("i"), 8n], sym("slen")], [sym("<="), sym("sig"), 11n]], [sym("let"), [[sym("v0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("p"), sym("i")], 3472328296227680304n]]], [sym("if"), [sym("!="), [sym("and"), [sym("or"), sym("v0"), [sym("+"), sym("v0"), 434041037028460038n]], -1085102592571150096n], 0n], [sym("break")]], [sym("let*"), [[sym("v1"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("v0"), 2561n], 8n], 71777214294589695n]], [sym("v2"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("v1"), 6553601n], 16n], 281470681808895n]], [sym("d8"), sym("i64"), [sym("shr"), [sym("*"), sym("v2"), 42949672960001n], 32n]]], [sym("set!"), sym("saw_digit"), 1n], [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 100000000n], sym("d8")]], [sym("set!"), sym("sig"), [sym("+"), sym("sig"), 8n]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]]]], [sym("while"), [sym("<"), sym("i"), sym("slen")], [sym("let"), [[sym("d"), sym("i64"), [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48n]]], [sym("if"), [sym("u>="), sym("d"), 10n], [sym("break")]], [sym("set!"), sym("saw_digit"), 1n], [sym("if"), [sym(">="), sym("sig"), 19n], [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]], [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 10n], sym("d")]], [sym("set!"), sym("sig"), [sym("+"), sym("sig"), 1n]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]], [sym("if"), [sym("and"), [sym("<"), sym("i"), sym("slen")], [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 46n]], [sym("progn"), [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]], [sym("set!"), sym("in_frac"), 1n]]]]]], [sym("if"), [sym("!="), sym("in_frac"), 0n], [sym("let"), [[sym("frac_start"), sym("i64"), sym("i")]], [sym("if"), [sym("=="), sym("sig"), 0n], [sym("while"), [sym("and"), [sym("<"), sym("i"), sym("slen")], [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48n]], [sym("set!"), sym("saw_digit"), 1n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]], [sym("let"), [[sym("sig_rem"), sym("i64"), [sym("-"), 19n, sym("sig")]]], [sym("while"), [sym("and"), [sym("<="), [sym("+"), sym("i"), 8n], sym("slen")], [sym(">="), sym("sig_rem"), 8n]], [sym("let"), [[sym("v0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("p"), sym("i")], 3472328296227680304n]]], [sym("if"), [sym("!="), [sym("and"), [sym("or"), sym("v0"), [sym("+"), sym("v0"), 434041037028460038n]], -1085102592571150096n], 0n], [sym("break")]], [sym("let*"), [[sym("v1"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("v0"), 2561n], 8n], 71777214294589695n]], [sym("v2"), sym("i64"), [sym("and"), [sym("shr"), [sym("*"), sym("v1"), 6553601n], 16n], 281470681808895n]], [sym("d8"), sym("i64"), [sym("shr"), [sym("*"), sym("v2"), 42949672960001n], 32n]]], [sym("set!"), sym("saw_digit"), 1n], [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 100000000n], sym("d8")]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]], [sym("set!"), sym("sig_rem"), [sym("-"), sym("sig_rem"), 8n]]]]], [sym("if"), [sym("and"), [sym("<="), [sym("+"), sym("i"), 4n], sym("slen")], [sym(">="), sym("sig_rem"), 4n]], [sym("let*"), [[sym("ch4"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), sym("i")]]], [sym("mask4"), sym("i64"), 4042322160n], [sym("ascii4"), sym("i64"), 808464432n]], [sym("if"), [sym("=="), [sym("or"), [sym("xor"), [sym("and"), sym("ch4"), sym("mask4")], sym("ascii4")], [sym("xor"), [sym("and"), [sym("+"), sym("ch4"), 101058054n], sym("mask4")], sym("ascii4")]], 0n], [sym("let*"), [[sym("v0"), sym("i64"), [sym("and"), sym("ch4"), 252645135n]], [sym("v1"), sym("i64"), [sym("+"), [sym("*"), [sym("and"), sym("v0"), 16711935n], 10n], [sym("and"), [sym("shr"), sym("v0"), 8n], 16711935n]]], [sym("d4"), sym("i64"), [sym("+"), [sym("*"), [sym("and"), sym("v1"), 65535n], 100n], [sym("shr"), sym("v1"), 16n]]]], [sym("set!"), sym("saw_digit"), 1n], [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 10000n], sym("d4")]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 4n]], [sym("set!"), sym("sig_rem"), [sym("-"), sym("sig_rem"), 4n]]]]]], [sym("while"), [sym("<"), sym("i"), sym("slen")], [sym("let"), [[sym("d"), sym("i64"), [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]], 48n]]], [sym("if"), [sym("u>="), sym("d"), 10n], [sym("break")]], [sym("set!"), sym("saw_digit"), 1n], [sym("if"), [sym("<="), sym("sig_rem"), 0n], [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]], [sym("set!"), sym("w"), [sym("+"), [sym("*"), sym("w"), 10n], sym("d")]], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]], [sym("set!"), sym("sig_rem"), [sym("-"), sym("sig_rem"), 1n]]]], [sym("set!"), sym("exp"), [sym("-"), sym("frac_start"), sym("i")]]]]], xaAirRtW1nParseFastExpStep(), [sym("if"), [sym("and"), [sym("=="), sym("i"), sym("slen")], [sym("!="), sym("saw_digit"), 0n]], [sym("let"), [[sym("neg"), sym("i64"), [sym("select"), [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), 0n]], 45n], -9223372036854775808n, 0n]]], [sym("if"), [sym("=="), sym("w"), 0n], [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), sym("neg")]]], [sym("if"), [sym("and"), [sym("u<="), sym("w"), 9007199254740992n], [sym("u<="), [sym("+"), sym("exp"), 22n], 44n]], [sym("let"), [[sym("f"), sym("f64"), [sym("i64->f64"), sym("w")]]], [sym("if"), [sym(">"), sym("exp"), 0n], [sym("set!"), sym("f"), [sym("fmul"), sym("f"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_f64_pow10"]]], sym("exp"), 8n, 0n]]], [sym("if"), [sym("<"), sym("exp"), 0n], [sym("set!"), sym("f"), [sym("fdiv"), sym("f"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_f64_pow10"]]], [sym("-"), 0n, sym("exp")], 8n, 0n]]]]], [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), [sym("or"), [sym("f64->bits"), sym("f")], sym("neg")]]]]], [sym("if"), [sym("and"), [sym(">="), sym("exp"), -342n], [sym("<="), sym("exp"), 308n]], [sym("tailcall"), "rt_w1n_f64_parse_el", sym("s"), sym("w"), sym("exp"), sym("neg")]]]]]]]]], [sym("tailcall"), "rt_w1n_f64_parse_general", sym("s"), sym("slen")]]];
}

/** Wave 1 numeric routines rt_w1n_f64_parse_general (part 9 of 10 of xa-air-rt-w1n-flt-routines). */
// local
function xaAirRtW1nFltPart9(): unknown {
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
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 14n]]],
          [sym("i"), sym("i64"), 0n],
          [sym("neg"), sym("i64"), 0n],
          [sym("saw_digit"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("slen")],
          [
            sym("let"),
            [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
            [sym("if"), [sym(">"), sym("c"), 32n], [sym("break")]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("c"), 32n],
                [sym("=="), sym("c"), 10n],
                [sym("=="), sym("c"), 9n],
                [sym("=="), sym("c"), 13n]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
              [sym("break")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym(">="), sym("i"), sym("slen")],
          [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), 0n]]
        ],
        [
          sym("let"),
          [[sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
          [
            sym("if"),
            [sym("=="), sym("c0"), 45n],
            [sym("progn"), [sym("set!"), sym("neg"), 1n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]],
            [sym("if"), [sym("=="), sym("c0"), 43n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]
          ]
        ],
        [
          sym("if"),
          [sym(">="), [sym("-"), sym("slen"), sym("i")], 3n],
          [
            sym("let"),
            [[sym("c0n"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
            [
              sym("if"),
              [sym("and"), [sym("u>="), [sym("-"), sym("c0n"), 48n], 10n], [sym("!="), sym("c0n"), 46n]],
              [
                sym("let"),
                [
                  [sym("c1"), sym("i64"), [sym("or"), sym("c0n"), 32n]],
                  [
                    sym("c2"),
                    sym("i64"),
                    [
                      sym("or"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("i"), 1n]]],
                      32n
                    ]
                  ],
                  [
                    sym("c3"),
                    sym("i64"),
                    [
                      sym("or"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), [sym("+"), sym("i"), 2n]]],
                      32n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("c1"), 110n],
                    [sym("=="), sym("c2"), 97n],
                    [sym("=="), sym("c3"), 110n]
                  ],
                  [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), 9221120237041090560n]]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("c1"), 105n],
                    [sym("=="), sym("c2"), 110n],
                    [sym("=="), sym("c3"), 102n]
                  ],
                  [
                    sym("tailcall"),
                    "rt_f64_box",
                    [
                      sym("bits->f64"),
                      [
                        sym("if"),
                        [sym("!="), sym("neg"), 0n],
                        [sym("xor"), 9218868437227405312n, -9223372036854775808n],
                        9218868437227405312n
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
            [sym("mant"), sym("i64"), 0n],
            [sym("sig_cnt"), sym("i64"), 0n],
            [sym("dec_exp"), sym("i64"), 0n],
            [sym("trunc_f"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("slen")],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">"), sym("sig_cnt"), 0n],
                [sym("<="), sym("sig_cnt"), 11n],
                [sym("<="), [sym("+"), sym("i"), 8n], sym("slen")]
              ],
              [
                sym("let"),
                [
                  [
                    sym("v0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), sym("sp"), sym("i")], 3472328296227680304n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [
                      sym("and"),
                      [sym("or"), sym("v0"), [sym("+"), sym("v0"), 434041037028460038n]],
                      -1085102592571150096n
                    ],
                    0n
                  ],
                  [
                    sym("let*"),
                    [
                      [
                        sym("v1"),
                        sym("i64"),
                        [sym("and"), [sym("shr"), [sym("*"), sym("v0"), 2561n], 8n], 71777214294589695n]
                      ],
                      [
                        sym("v2"),
                        sym("i64"),
                        [sym("and"), [sym("shr"), [sym("*"), sym("v1"), 6553601n], 16n], 281470681808895n]
                      ],
                      [sym("d8"), sym("i64"), [sym("shr"), [sym("*"), sym("v2"), 42949672960001n], 32n]]
                    ],
                    [sym("set!"), sym("mant"), [sym("+"), [sym("*"), sym("mant"), 100000000n], sym("d8")]],
                    [sym("set!"), sym("sig_cnt"), [sym("+"), sym("sig_cnt"), 8n]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]],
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
                  [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 48n]
                ]
              ],
              [sym("if"), [sym("u>="), sym("d"), 10n], [sym("break")]],
              [sym("set!"), sym("saw_digit"), 1n],
              [
                sym("if"),
                [sym("or"), [sym("!="), sym("sig_cnt"), 0n], [sym("!="), sym("d"), 0n]],
                [
                  sym("if"),
                  [sym("<"), sym("sig_cnt"), 19n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("mant"), [sym("+"), [sym("*"), sym("mant"), 10n], sym("d")]],
                    [sym("set!"), sym("sig_cnt"), [sym("+"), sym("sig_cnt"), 1n]]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("dec_exp"), [sym("+"), sym("dec_exp"), 1n]],
                    [sym("if"), [sym("!="), sym("d"), 0n], [sym("set!"), sym("trunc_f"), 1n]]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("<"), sym("i"), sym("slen")],
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 46n]
            ],
            [
              sym("progn"),
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("slen")],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym(">"), sym("sig_cnt"), 0n],
                    [sym("<="), sym("sig_cnt"), 11n],
                    [sym("<="), [sym("+"), sym("i"), 8n], sym("slen")]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("v0"),
                        sym("i64"),
                        [sym("xor"), [sym("load"), sym("i64"), sym("sp"), sym("i")], 3472328296227680304n]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("=="),
                        [
                          sym("and"),
                          [sym("or"), sym("v0"), [sym("+"), sym("v0"), 434041037028460038n]],
                          -1085102592571150096n
                        ],
                        0n
                      ],
                      [
                        sym("let*"),
                        [
                          [
                            sym("v1"),
                            sym("i64"),
                            [sym("and"), [sym("shr"), [sym("*"), sym("v0"), 2561n], 8n], 71777214294589695n]
                          ],
                          [
                            sym("v2"),
                            sym("i64"),
                            [sym("and"), [sym("shr"), [sym("*"), sym("v1"), 6553601n], 16n], 281470681808895n]
                          ],
                          [sym("d8"), sym("i64"), [sym("shr"), [sym("*"), sym("v2"), 42949672960001n], 32n]]
                        ],
                        [sym("set!"), sym("saw_digit"), 1n],
                        [sym("set!"), sym("mant"), [sym("+"), [sym("*"), sym("mant"), 100000000n], sym("d8")]],
                        [sym("set!"), sym("sig_cnt"), [sym("+"), sym("sig_cnt"), 8n]],
                        [sym("set!"), sym("dec_exp"), [sym("-"), sym("dec_exp"), 8n]],
                        [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]],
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
                      [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 48n]
                    ]
                  ],
                  [sym("if"), [sym("u>="), sym("d"), 10n], [sym("break")]],
                  [sym("set!"), sym("saw_digit"), 1n],
                  [
                    sym("if"),
                    [sym("or"), [sym("!="), sym("sig_cnt"), 0n], [sym("!="), sym("d"), 0n]],
                    [
                      sym("if"),
                      [sym("<"), sym("sig_cnt"), 19n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("mant"), [sym("+"), [sym("*"), sym("mant"), 10n], sym("d")]],
                        [sym("set!"), sym("sig_cnt"), [sym("+"), sym("sig_cnt"), 1n]],
                        [sym("set!"), sym("dec_exp"), [sym("-"), sym("dec_exp"), 1n]]
                      ],
                      [sym("if"), [sym("!="), sym("d"), 0n], [sym("set!"), sym("trunc_f"), 1n]]
                    ],
                    [sym("set!"), sym("dec_exp"), [sym("-"), sym("dec_exp"), 1n]]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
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
                [sym("or"), [sym("=="), sym("ce"), 101n], [sym("=="), sym("ce"), 69n]],
                [
                  sym("let"),
                  [[sym("e_neg"), sym("i64"), 0n], [sym("e_val"), sym("i64"), 0n]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                  [
                    sym("if"),
                    [sym("<"), sym("i"), sym("slen")],
                    [
                      sym("let"),
                      [[sym("ce1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]]]],
                      [
                        sym("if"),
                        [sym("=="), sym("ce1"), 45n],
                        [sym("progn"), [sym("set!"), sym("e_neg"), 1n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]],
                        [sym("if"), [sym("=="), sym("ce1"), 43n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]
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
                          [sym("-"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("i")]], 48n]
                        ]
                      ],
                      [sym("if"), [sym("u>="), sym("d"), 10n], [sym("break")]],
                      [
                        sym("if"),
                        [sym("<="), sym("e_val"), 100000000000000n],
                        [sym("set!"), sym("e_val"), [sym("+"), [sym("*"), sym("e_val"), 10n], sym("d")]]
                      ],
                      [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("e_neg"), 0n],
                    [sym("set!"), sym("e_val"), [sym("-"), 0n, sym("e_val")]]
                  ],
                  [sym("set!"), sym("dec_exp"), [sym("+"), sym("dec_exp"), sym("e_val")]]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("mant"), 0n],
            [
              sym("let"),
              [
                [
                  sym("z_neg"),
                  sym("i64"),
                  [sym("if"), [sym("and"), [sym("!="), sym("neg"), 0n], [sym("!="), sym("saw_digit"), 0n]], 1n, 0n]
                ]
              ],
              [
                sym("tailcall"),
                "rt_f64_box",
                [sym("bits->f64"), [sym("if"), [sym("!="), sym("z_neg"), 0n], -9223372036854775808n, 0n]]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("<="), sym("sig_cnt"), 15n],
              [sym("<="), sym("dec_exp"), 22n],
              [sym(">="), sym("dec_exp"), -22n]
            ],
            [
              sym("let"),
              [[sym("f"), sym("f64"), [sym("i64->f64"), sym("mant")]]],
              [
                sym("if"),
                [sym(">"), sym("dec_exp"), 0n],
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
                        8n,
                        0n
                      ]
                    ]
                  ],
                  [sym("set!"), sym("f"), [sym("fmul"), sym("f"), sym("p")]]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("dec_exp"), 0n],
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
                          [sym("-"), 0n, sym("dec_exp")],
                          8n,
                          0n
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
                  [sym("!="), sym("neg"), 0n],
                  [sym("set!"), sym("fb"), [sym("xor"), sym("fb"), -9223372036854775808n]]
                ],
                [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), sym("fb")]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("dec_exp"), 308n],
            [
              sym("tailcall"),
              "rt_f64_box",
              [
                sym("bits->f64"),
                [
                  sym("if"),
                  [sym("!="), sym("neg"), 0n],
                  [sym("xor"), 9218868437227405312n, -9223372036854775808n],
                  9218868437227405312n
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("dec_exp"), -342n],
            [
              sym("tailcall"),
              "rt_f64_box",
              [sym("bits->f64"), [sym("if"), [sym("!="), sym("neg"), 0n], -9223372036854775808n, 0n]]
            ]
          ],
          [
            sym("let"),
            [[sym("res"), sym("i64"), [sym("call"), "rt_el_core", sym("mant"), sym("dec_exp")]]],
            [sym("if"), [sym("=="), sym("res"), -1n], [sym("tailcall"), "rt_f64_parse_exact", sym("s")]],
            [
              sym("if"),
              [sym("!="), sym("trunc_f"), 0n],
              [
                sym("let"),
                [[sym("res2"), sym("i64"), [sym("call"), "rt_el_core", [sym("+"), sym("mant"), 1n], sym("dec_exp")]]],
                [sym("if"), [sym("!="), sym("res"), sym("res2")], [sym("tailcall"), "rt_f64_parse_exact", sym("s")]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("neg"), 0n],
              [sym("set!"), sym("res"), [sym("xor"), sym("res"), -9223372036854775808n]]
            ],
            [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), sym("res")]]
          ]
        ]
      ]
    ]
  ];
}

/** Wave 1 numeric routines rt_w1n_f64_parse_sb through rt_vref_i64s (part 10 of 10 of xa-air-rt-w1n-flt-routines). */
// local
function xaAirRtW1nFltPart10(): unknown {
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
        [sym("if"), [sym("=="), sym("res"), -1n], [sym("tailcall"), "rt_f64_parse_exact", sym("s")]],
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
      [sym("call-void"), "rt_w1n_sb_charge", [sym("+"), [sym("shr"), sym("slen"), 4n], 1n]],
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
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 6n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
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
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [
              sym("hdr"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("hdr"), 248n], 120n],
            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
              [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n], 3n]]
            ],
            [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("i"), 0n], [sym(">="), sym("i"), sym("n")]],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("if"),
              [sym("=="), sym("i"), 0n],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 8n]]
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
                    [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]],
                    [sym("+"), 8n, [sym("*"), sym("i"), 8n]]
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
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [
              sym("hdr"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("hdr"), 248n], 152n],
            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
              [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n], 3n]]
            ],
            [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("i"), 0n], [sym(">="), sym("i"), sym("n")]],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("if"),
              [sym("=="), sym("i"), 0n],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 8n]]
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
                    [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]],
                    [sym("+"), 8n, [sym("*"), sym("i"), 8n]]
                  ]
                ]
              ],
              [sym("tailcall"), "rt_i64_to_val", sym("v")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Wave 1 IEEE-754 bit casts, both pure: `f64->bits` returns the unsigned 64-bit pattern of an f64 exactly (a fixnum
 * below 2^60, else a two-limb BigInt) and `bits->f64` takes any exact integer in [0, 2^64 - 1] back to the f64 with that
 * pattern, so every pattern (signed zeros, subnormals, infinities, NaN payloads) round-trips bit for bit.
 */
// local
function xaAirRtW1nBitsRoutines(): unknown {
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
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_not_f64", sym("w")], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
            216n
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f64", sym("w")], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("u"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]],
          [
            sym("if"),
            [sym("=="), [sym("shr"), sym("u"), 60n], 0n],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("u"), 3n]]]
          ],
          [sym("tailcall"), "rt_w1d_alloc_big2", 1n, sym("u")]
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
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 0n],
          [
            sym("progn"),
            [sym("if"), [sym("<"), sym("w"), 0n], [sym("tailcall"), "rt_w1n_err_bits_f64"]],
            [sym("tailcall"), "rt_f64_box", [sym("bits->f64"), [sym("sar"), sym("w"), 3n]]]
          ]
        ],
        [sym("if"), [sym("=="), sym("tg"), 6n], [sym("tailcall"), "rt_w1n_bits_f64_big", sym("x")]],
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), [null]]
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
          [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("x")], 6n]],
          [sym("sign"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
          [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16n]],
          [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("obj"), 24n]]]
        ],
        [
          sym("while"),
          [sym(">"), sym("nl"), 0n],
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("zext"),
                sym("i64"),
                [sym("load"), sym("i32"), sym("lp"), [sym("*"), [sym("-"), sym("nl"), 1n], 4n]]
              ],
              0n
            ],
            [sym("break")],
            [sym("set!"), sym("nl"), [sym("-"), sym("nl"), 1n]]
          ]
        ],
        [sym("if"), [sym(">"), sym("nl"), 2n], [sym("tailcall"), "rt_w1n_err_bits_f64"]],
        [
          sym("if"),
          [sym("<"), sym("sign"), 0n],
          [sym("if"), [sym(">"), sym("nl"), 0n], [sym("tailcall"), "rt_w1n_err_bits_f64"]]
        ],
        [
          sym("let*"),
          [
            [
              sym("lo"),
              sym("i64"),
              [
                sym("if"),
                [sym(">="), sym("nl"), 1n],
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), 0n]],
                0n
              ]
            ],
            [
              sym("hi"),
              sym("i64"),
              [
                sym("if"),
                [sym(">="), sym("nl"), 2n],
                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("lp"), 4n]],
                0n
              ]
            ]
          ],
          [
            sym("tailcall"),
            "rt_f64_box",
            [sym("bits->f64"), [sym("or"), sym("lo"), [sym("shl"), sym("hi"), 32n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1n_err_bits_f64",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_msg_bits_f64"]],
      [sym("ret"), [null]]
    ]
  ];
}

/** Build the integer accumulator helpers for a single round-to-nearest-even FMA. */
// local
function xaAirRtW1nFmxAccRoutines(): unknown {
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
          [sym("=="), sym("i"), 0n],
          sym("lo"),
          [sym("if"), [sym("=="), sym("i"), 1n], sym("hi"), 0n]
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
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("words"), sym("i64"), [sym("sar"), sym("shift"), 6n]],
          [sym("bits"), sym("i64"), [sym("and"), sym("shift"), 63n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 3n],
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
                  [sym("=="), sym("bits"), 0n],
                  0n,
                  [
                    sym("shr"),
                    [sym("call"), "rt_fmx_src_word", sym("lo"), sym("hi"), [sym("-"), sym("k"), 1n]],
                    [sym("-"), 64n, sym("bits")]
                  ]
                ]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("dst"),
              [sym("shl"), sym("i"), 3n],
              [sym("or"), sym("here"), sym("prev")]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("<"), sym("shift"), 0n],
        [
          sym("let*"),
          [
            [sym("d"), sym("i64"), [sym("-"), 0n, sym("shift")]],
            [
              sym("lost"),
              sym("i64"),
              [
                sym("if"),
                [sym(">="), sym("d"), 128n],
                [sym("or"), sym("lo"), sym("hi")],
                [
                  sym("if"),
                  [sym(">"), sym("d"), 64n],
                  [sym("or"), sym("lo"), [sym("shl"), sym("hi"), [sym("-"), 128n, sym("d")]]],
                  [
                    sym("if"),
                    [sym("=="), sym("d"), 64n],
                    sym("lo"),
                    [sym("shl"), sym("lo"), [sym("-"), 64n, sym("d")]]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("lost"), 0n],
            [
              sym("store"),
              sym("i64"),
              sym("dst"),
              0n,
              [sym("or"), [sym("load"), sym("i64"), sym("dst"), 0n], 1n]
            ]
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
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n], [sym("carry"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), 24n],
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
                  [sym("=="), sym("sub"), 0n],
                  [sym("+"), sym("a"), sym("b")],
                  [sym("-"), sym("a"), sym("b")]
                ]
              ],
              [
                sym("out"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 0n],
                  [sym("+"), sym("mid"), sym("carry")],
                  [sym("-"), sym("mid"), sym("carry")]
                ]
              ],
              [
                sym("wrap"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 0n],
                  [
                    sym("select"),
                    [sym("or"), [sym("u<"), sym("mid"), sym("a")], [sym("u<"), sym("out"), sym("mid")]],
                    1n,
                    0n
                  ],
                  [
                    sym("select"),
                    [sym("or"), [sym("u<"), sym("a"), sym("b")], [sym("u<"), sym("mid"), sym("carry")]],
                    1n,
                    0n
                  ]
                ]
              ]
            ],
            [sym("store"), sym("i64"), sym("x"), sym("i"), sym("out")],
            [sym("set!"), sym("carry"), sym("wrap")],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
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
          [sym("lo"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 0n]],
          [sym("mid"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 8n]],
          [sym("hi"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 16n]],
          [
            sym("lead"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("hi"), 0n],
              [sym("-"), 191n, [sym("clz"), sym("hi")]],
              [
                sym("if"),
                [sym("!="), sym("mid"), 0n],
                [sym("-"), 127n, [sym("clz"), sym("mid")]],
                [sym("-"), 63n, [sym("clz"), sym("lo")]]
              ]
            ]
          ],
          [sym("exp"), sym("i64"), [sym("+"), sym("top_exp"), [sym("-"), sym("lead"), 190n]]],
          [sym("emin"), sym("i64"), [sym("-"), 1n, sym("bias")]],
          [sym("e"), sym("i64"), [sym("if"), [sym("<"), sym("exp"), sym("emin")], sym("emin"), sym("exp")]],
          [
            sym("shift"),
            sym("i64"),
            [sym("-"), [sym("+"), 190n, [sym("-"), sym("e"), sym("top_exp")]], sym("frac")]
          ],
          [sym("hidden"), sym("i64"), [sym("shl"), 1n, sym("frac")]]
        ],
        [
          sym("if"),
          [sym(">"), sym("exp"), sym("bias")],
          [
            sym("ret"),
            [sym("or"), sym("sign"), [sym("shl"), [sym("+"), [sym("*"), sym("bias"), 2n], 1n], sym("frac")]]
          ]
        ],
        [sym("if"), [sym(">"), sym("shift"), 192n], [sym("ret"), sym("sign")]],
        [
          sym("let*"),
          [
            [sym("gidx"), sym("i64"), [sym("-"), sym("shift"), 1n]],
            [sym("word"), sym("i64"), [sym("sar"), sym("gidx"), 6n]],
            [sym("k"), sym("i64"), [sym("and"), sym("gidx"), 63n]],
            [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("x"), [sym("shl"), sym("word"), 3n]]],
            [
              sym("above"),
              sym("i64"),
              [
                sym("if"),
                [sym("<"), sym("word"), 2n],
                [sym("load"), sym("i64"), sym("x"), [sym("shl"), [sym("+"), sym("word"), 1n], 3n]],
                0n
              ]
            ],
            [
              sym("q"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("k"), 63n],
                sym("above"),
                [
                  sym("or"),
                  [sym("shr"), sym("cur"), [sym("+"), sym("k"), 1n]],
                  [sym("shl"), sym("above"), [sym("-"), 63n, sym("k")]]
                ]
              ]
            ],
            [sym("guard"), sym("i64"), [sym("and"), [sym("shr"), sym("cur"), sym("k")], 1n]],
            [
              sym("sticky"),
              sym("i64"),
              [
                sym("or"),
                [sym("and"), sym("cur"), [sym("-"), [sym("shl"), 1n, sym("k")], 1n]],
                [
                  sym("if"),
                  [sym("=="), sym("word"), 2n],
                  [sym("or"), sym("lo"), sym("mid")],
                  [sym("if"), [sym("=="), sym("word"), 1n], sym("lo"), 0n]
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
                    [sym("or"), [sym("!="), sym("sticky"), 0n], [sym("!="), [sym("and"), sym("q"), 1n], 0n]],
                    1n,
                    0n
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("u>="), sym("r"), [sym("shl"), sym("hidden"), 1n]],
            [
              sym("progn"),
              [sym("set!"), sym("r"), [sym("shr"), sym("r"), 1n]],
              [sym("set!"), sym("e"), [sym("+"), sym("e"), 1n]]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("e"), sym("bias")],
            [
              sym("ret"),
              [sym("or"), sym("sign"), [sym("shl"), [sym("+"), [sym("*"), sym("bias"), 2n], 1n], sym("frac")]]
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
                  [sym("and"), sym("r"), [sym("-"), sym("hidden"), 1n]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Build the binary32/binary64 core, handling special values before changing a product sign. */
// local
function xaAirRtW1nFmxCoreRoutines(): unknown {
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
      [sym("if"), [sym("=="), sym("mode"), 2n], [sym("ret"), [sym("or"), sym("inf"), sym("quiet")]]],
      [
        sym("let*"),
        [
          [sym("sign"), sym("i64"), [sym("+"), sym("inf"), [sym("shl"), sym("quiet"), 1n]]],
          [sym("abs"), sym("i64"), [sym("-"), sym("sign"), 1n]],
          [sym("aa"), sym("i64"), [sym("and"), sym("a"), sym("abs")]],
          [sym("bb"), sym("i64"), [sym("and"), sym("b"), sym("abs")]],
          [sym("cc"), sym("i64"), [sym("and"), sym("c"), sym("abs")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("mode"), 0n],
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
            [sym("=="), [sym("and"), sym("c"), sym("quiet")], 0n]
          ],
          [sym("ret"), [sym("or"), sym("c"), sym("quiet")]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("u>"), sym("aa"), sym("inf")],
            [sym("=="), [sym("and"), sym("a"), sym("quiet")], 0n]
          ],
          [sym("ret"), [sym("or"), sym("a"), sym("quiet")]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("u>"), sym("bb"), sym("inf")],
            [sym("=="), [sym("and"), sym("b"), sym("quiet")], 0n]
          ],
          [sym("ret"), [sym("or"), sym("b"), sym("quiet")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("and"), [sym("=="), sym("aa"), sym("inf")], [sym("=="), sym("bb"), 0n]],
            [sym("and"), [sym("=="), sym("aa"), 0n], [sym("=="), sym("bb"), sym("inf")]]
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
          [sym("bias"), sym("i64"), [sym("if"), [sym("=="), sym("frac"), 52n], 1023n, 127n]],
          [sym("expmask"), sym("i64"), [sym("+"), [sym("*"), sym("bias"), 2n], 1n]],
          [sym("one"), sym("i64"), [sym("shl"), 1n, sym("frac")]],
          [sym("fm"), sym("i64"), [sym("-"), sym("one"), 1n]],
          [sym("inf"), sym("i64"), [sym("shl"), sym("expmask"), sym("frac")]],
          [sym("signbit"), sym("i64"), [sym("+"), sym("inf"), sym("one")]],
          [sym("aa"), sym("i64"), [sym("and"), sym("a"), [sym("-"), sym("signbit"), 1n]]],
          [sym("bb"), sym("i64"), [sym("and"), sym("b"), [sym("-"), sym("signbit"), 1n]]],
          [sym("cc"), sym("i64"), [sym("and"), sym("c"), [sym("-"), sym("signbit"), 1n]]],
          [
            sym("ps"),
            sym("i64"),
            [
              sym("xor"),
              [sym("and"), [sym("xor"), sym("a"), sym("b")], sym("signbit")],
              [sym("if"), [sym("=="), sym("neg"), 0n], 0n, sym("signbit")]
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
              [sym("and"), [sym("=="), sym("mode"), 1n], [sym("!="), sym("neg"), 0n]],
              [sym("xor"), sym("a"), sym("signbit")],
              sym("a")
            ],
            sym("b"),
            sym("c"),
            sym("inf"),
            [sym("shr"), sym("one"), 1n],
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
                [sym("=="), sym("aa"), 0n],
                [sym("=="), sym("bb"), 0n],
                [sym("and"), [sym("=="), sym("cc"), sym("inf")], [sym("!="), sym("ps"), sym("cs")]]
              ],
              [
                sym("tailcall"),
                "rt_fmx_nan",
                sym("a"),
                sym("b"),
                sym("c"),
                sym("inf"),
                [sym("shr"), sym("one"), 1n],
                sym("mode")
              ]
            ],
            [sym("ret"), [sym("or"), sym("ps"), sym("inf")]]
          ]
        ],
        [sym("if"), [sym("=="), sym("cc"), sym("inf")], [sym("ret"), sym("c")]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("aa"), 0n], [sym("=="), sym("bb"), 0n]],
          [sym("ret"), [sym("if"), [sym("=="), sym("cc"), 0n], [sym("and"), sym("ps"), sym("cs")], sym("c")]]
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
                [sym("=="), sym("ae"), 0n],
                sym("aa"),
                [sym("or"), sym("one"), [sym("and"), sym("aa"), sym("fm")]]
              ]
            ],
            [
              sym("bs"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("be"), 0n],
                sym("bb"),
                [sym("or"), sym("one"), [sym("and"), sym("bb"), sym("fm")]]
              ]
            ],
            [
              sym("cm"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("ce"), 0n],
                sym("cc"),
                [sym("or"), sym("one"), [sym("and"), sym("cc"), sym("fm")]]
              ]
            ],
            [sym("plo"), sym("i64"), [sym("*"), sym("as"), sym("bs")]],
            [
              sym("phi"),
              sym("i64"),
              [sym("if"), [sym("=="), sym("frac"), 52n], [sym("umulh"), sym("as"), sym("bs")], 0n]
            ],
            [
              sym("pbit"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("phi"), 0n],
                [sym("-"), 63n, [sym("clz"), sym("plo")]],
                [sym("-"), 127n, [sym("clz"), sym("phi")]]
              ]
            ],
            [
              sym("cbit"),
              sym("i64"),
              [sym("if"), [sym("=="), sym("cm"), 0n], 0n, [sym("-"), 63n, [sym("clz"), sym("cm")]]]
            ],
            [
              sym("pe"),
              sym("i64"),
              [
                sym("-"),
                [
                  sym("+"),
                  [sym("if"), [sym("=="), sym("ae"), 0n], 1n, sym("ae")],
                  [sym("if"), [sym("=="), sym("be"), 0n], 1n, sym("be")]
                ],
                [sym("*"), 2n, [sym("+"), sym("bias"), sym("frac")]]
              ]
            ],
            [
              sym("qe"),
              sym("i64"),
              [
                sym("-"),
                [sym("if"), [sym("=="), sym("ce"), 0n], 1n, sym("ce")],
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
                [sym("or"), [sym("=="), sym("cm"), 0n], [sym(">="), sym("pt"), sym("ct")]],
                sym("pt"),
                sym("ct")
              ]
            ],
            [sym("x"), sym("ptr"), [sym("alloca"), 24n]],
            [sym("y"), sym("ptr"), [sym("alloca"), 24n]]
          ],
          [
            sym("call-void"),
            "rt_fmx_align",
            sym("x"),
            sym("plo"),
            sym("phi"),
            [sym("+"), 190n, [sym("-"), sym("pe"), sym("top_exp")]]
          ],
          [
            sym("call-void"),
            "rt_fmx_align",
            sym("y"),
            sym("cm"),
            0n,
            [sym("+"), 190n, [sym("-"), sym("qe"), sym("top_exp")]]
          ],
          [
            sym("let*"),
            [
              [sym("xh"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 16n]],
              [sym("yh"), sym("i64"), [sym("load"), sym("i64"), sym("y"), 16n]],
              [sym("xm"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 8n]],
              [sym("ym"), sym("i64"), [sym("load"), sym("i64"), sym("y"), 8n]],
              [sym("xl"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 0n]],
              [sym("yl"), sym("i64"), [sym("load"), sym("i64"), sym("y"), 0n]],
              [sym("other"), sym("i64"), [sym("select"), [sym("!="), sym("ps"), sym("cs")], 1n, 0n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("other"), 0n],
                [sym("=="), sym("xh"), sym("yh")],
                [sym("=="), sym("xm"), sym("ym")],
                [sym("=="), sym("xl"), sym("yl")]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("other"), 0n],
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
                [sym("call-void"), "rt_fmx_combine", sym("y"), sym("x"), 1n],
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
  ];
}

/** Build an ABI adapter that only bitcasts FP operands before entering the integer core. */
// local
function xaAirRtW1nFmxScalar(name: unknown, ty: unknown, frac: unknown, neg: unknown, fromBits: unknown, toBits: unknown): unknown {
  const a = [toBits, sym("a")];
  const b = [toBits, sym("b")];
  const c = [toBits, sym("c")];
  const aa = (al_eq(ty, sym("f32")) ? [sym("zext"), sym("i64"), a] : a);
  const bb = (al_eq(ty, sym("f32")) ? [sym("zext"), sym("i64"), b] : b);
  const cc = (al_eq(ty, sym("f32")) ? [sym("zext"), sym("i64"), c] : c);
  return [
    sym("routine"),
    name,
    [[sym("a"), ty], [sym("b"), ty], [sym("c"), ty]],
    sym("->"),
    [ty],
    [sym("attrs"), sym("noguard")],
    [
      sym("impl"),
      [sym("x86-64"), xaAirRtW1nFmxRet(ty, fromBits, aa, bb, cc, frac, neg, 0n)],
      [sym("wasm32"), xaAirRtW1nFmxRet(ty, fromBits, aa, bb, cc, frac, neg, 2n)],
      [sym("portable"), xaAirRtW1nFmxRet(ty, fromBits, aa, bb, cc, frac, neg, 1n)]
    ]
  ];
}

/** Build the bitcast and call for the target-specific NaN policy of an ABI adapter. */
// local
function xaAirRtW1nFmxRet(ty: unknown, fromBits: unknown, a: unknown, b: unknown, c: unknown, frac: unknown, neg: unknown, mode: unknown): unknown {
  const bits = [sym("call"), "rt_fmx_soft_core", a, b, c, frac, neg, mode];
  return [sym("ret"), [fromBits, (al_eq(ty, sym("f32")) ? [sym("trunc"), sym("i32"), bits] : bits)]];
}

/**
 * Build vector fallback adapters over three 16-byte input chunks, replacing the first chunk in place and returning
 * `buf`, which the x86-64 caller reloads the result through (it keeps no frame address live across the call).
 */
// local
function xaAirRtW1nFmxVector(name: unknown, helper: unknown, ty: unknown, lanes: unknown, width: unknown): unknown {
  return [
    sym("routine"),
    name,
    [[sym("buf"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("i"), sym("i64"), 0n]],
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
              [sym("load"), ty, [sym("i64->ptr"), sym("buf")], [sym("+"), sym("off"), 16n]],
              [sym("load"), ty, [sym("i64->ptr"), sym("buf")], [sym("+"), sym("off"), 32n]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [sym("ret"), sym("buf")]
  ];
}

/** Collect the scalar and vector ABI adapters and the shared integer FMA routines. */
// local
function xaAirRtW1nFmxRoutines(): unknown {
  return xaAppendFast(
    xaAirRtW1nFmxAccRoutines(),
    xaAppendFast(
      xaAirRtW1nFmxCoreRoutines(),
      [
        xaAirRtW1nFmxScalar("rt_fma_soft_f64", sym("f64"), 52n, 0n, sym("bits->f64"), sym("f64->bits")),
        xaAirRtW1nFmxScalar("rt_fma_soft_f32", sym("f32"), 23n, 0n, sym("bits->f32"), sym("f32->bits")),
        xaAirRtW1nFmxScalar("rt_fmsub_soft_f64", sym("f64"), 52n, 1n, sym("bits->f64"), sym("f64->bits")),
        xaAirRtW1nFmxScalar("rt_fmsub_soft_f32", sym("f32"), 23n, 1n, sym("bits->f32"), sym("f32->bits")),
        xaAirRtW1nFmxVector("rt_fma_soft_v2f64", "rt_fma_soft_f64", sym("f64"), 2n, 8n),
        xaAirRtW1nFmxVector("rt_fma_soft_v4f32", "rt_fma_soft_f32", sym("f32"), 4n, 4n)
      ]
    )
  );
}

/** Build scalar bit conversions and in-place vector adapters without FP arithmetic or heap allocation. */
// local
function xaAirRtW1nF16Routines(): unknown {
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
          [sym("sign"), sym("i64"), [sym("shl"), [sym("and"), sym("bits"), 32768n], 16n]],
          [sym("exp"), sym("i64"), [sym("and"), [sym("shr"), sym("bits"), 10n], 31n]],
          [sym("frac"), sym("i64"), [sym("and"), sym("bits"), 1023n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("exp"), 0n],
          [
            sym("progn"),
            [sym("if"), [sym("=="), sym("frac"), 0n], [sym("ret"), sym("sign")]],
            [
              sym("let"),
              [[sym("shift"), sym("i64"), [sym("-"), [sym("clz"), sym("frac")], 53n]]],
              [
                sym("ret"),
                [
                  sym("or"),
                  sym("sign"),
                  [
                    sym("or"),
                    [sym("shl"), [sym("-"), 113n, sym("shift")], 23n],
                    [sym("shl"), [sym("and"), [sym("shl"), sym("frac"), sym("shift")], 1023n], 13n]
                  ]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("exp"), 31n],
          [
            sym("ret"),
            [
              sym("or"),
              sym("sign"),
              [
                sym("or"),
                2139095040n,
                [sym("if"), [sym("=="), sym("frac"), 0n], 0n, [sym("or"), [sym("shl"), sym("frac"), 13n], 4194304n]]
              ]
            ]
          ]
        ],
        [
          sym("ret"),
          [
            sym("or"),
            sym("sign"),
            [sym("or"), [sym("shl"), [sym("+"), sym("exp"), 112n], 23n], [sym("shl"), sym("frac"), 13n]]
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
          [sym("sign"), sym("i64"), [sym("and"), [sym("shr"), sym("bits"), 16n], 32768n]],
          [sym("exp"), sym("i64"), [sym("and"), [sym("shr"), sym("bits"), 23n], 255n]],
          [sym("frac"), sym("i64"), [sym("and"), sym("bits"), 8388607n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("exp"), 255n], [sym("!="), sym("frac"), 0n]],
          [sym("ret"), 32256n]
        ],
        [sym("if"), [sym(">="), sym("exp"), 143n], [sym("ret"), [sym("or"), sym("sign"), 31744n]]],
        [sym("if"), [sym("<"), sym("exp"), 102n], [sym("ret"), sym("sign")]],
        [
          sym("let*"),
          [
            [sym("he"), sym("i64"), [sym("-"), sym("exp"), 112n]],
            [sym("shift"), sym("i64"), [sym("if"), [sym(">"), sym("he"), 0n], 13n, [sym("-"), 14n, sym("he")]]],
            [sym("sig"), sym("i64"), [sym("or"), sym("frac"), 8388608n]],
            [sym("q"), sym("i64"), [sym("shr"), sym("sig"), sym("shift")]],
            [sym("half"), sym("i64"), [sym("shl"), 1n, [sym("-"), sym("shift"), 1n]]],
            [sym("rem"), sym("i64"), [sym("and"), sym("sig"), [sym("-"), [sym("shl"), sym("half"), 1n], 1n]]],
            [
              sym("inc"),
              sym("i64"),
              [
                sym("select"),
                [
                  sym("or"),
                  [sym(">"), sym("rem"), sym("half")],
                  [sym("and"), [sym("=="), sym("rem"), sym("half")], [sym("!="), [sym("and"), sym("q"), 1n], 0n]]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("base"),
              sym("i64"),
              [sym("if"), [sym(">"), sym("he"), 0n], [sym("shl"), [sym("-"), sym("he"), 1n], 10n], 0n]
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
        [[sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("n"), 4n],
          [
            sym("let*"),
            [
              [
                sym("i"),
                sym("i64"),
                [sym("if"), [sym("=="), sym("half"), 0n], [sym("-"), 3n, sym("n")], sym("n")]
              ],
              [sym("src"), sym("i64"), [sym("+"), [sym("shl"), sym("half"), 3n], [sym("shl"), sym("i"), 1n]]],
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
              [sym("shl"), sym("i"), 2n],
              [sym("trunc"), sym("i32"), sym("f")]
            ],
            [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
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
        [[sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), 8n],
          [
            sym("let*"),
            [
              [
                sym("f"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i32"), [sym("i64->ptr"), sym("buf")], [sym("shl"), sym("i"), 2n]]
                ]
              ],
              [sym("h"), sym("i64"), [sym("call"), "rt_f16_narrow_bits", sym("f")]]
            ],
            [
              sym("store"),
              sym("i16"),
              [sym("i64->ptr"), sym("buf")],
              [sym("shl"), sym("i"), 1n],
              [sym("trunc"), sym("i16"), sym("h")]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ],
      [sym("ret"), sym("buf")]
    ]
  ];
}

/** Provide boxed entry points for callers that cannot inline the raw numeric operations. */
// local
function xaAirRtW1nFpxBuiltins(): unknown {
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
          [sym("exp"), sym("i64"), [sym("and"), [sym("shr"), sym("bx"), 52n], 2047n]],
          [sym("frac"), sym("i64"), [sym("and"), sym("bx"), 4503599627370495n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("exp"), 2047n],
          [
            sym("ret"),
            [
              sym("if"),
              [sym("!="), sym("frac"), 0n],
              [sym("bits->f64"), [sym("or"), sym("bx"), 2251799813685248n]],
              sym("x")
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym(">="), sym("exp"), 1075n],
            [sym("and"), [sym("=="), sym("exp"), 0n], [sym("=="), sym("frac"), 0n]]
          ],
          [sym("ret"), sym("x")]
        ],
        [
          sym("let*"),
          [
            [sym("sgn"), sym("i64"), [sym("and"), sym("bx"), [sym("shl"), 1n, 63n]]],
            [sym("m"), sym("f64"), [sym("bits->f64"), [sym("or"), sym("sgn"), [sym("shl"), 1075n, 52n]]]],
            [sym("r"), sym("f64"), [sym("fsub"), [sym("fadd"), sym("x"), sym("m")], sym("m")]],
            [
              sym("down"),
              sym("b1"),
              [
                sym("or"),
                [sym("=="), sym("mode"), 0n],
                [sym("and"), [sym("=="), sym("mode"), 2n], [sym("=="), sym("sgn"), 0n]]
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
      [sym("tailcall"), "rt_soft_f64_round", sym("x"), 0n]
    ],
    [
      sym("routine"),
      "rt_soft_f64_ceil",
      [[sym("x"), sym("f64")]],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_soft_f64_round", sym("x"), 1n]
    ],
    [
      sym("routine"),
      "rt_soft_f64_trunc",
      [[sym("x"), sym("f64")]],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_soft_f64_round", sym("x"), 2n]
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
        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("h"), 3n]]]
      ]
    ]
  ];
}

/**
 * Returns the f64 half of xa-air-rt-w1n-routines: f64 box/unbox and comparisons, the shared power-of-5 table,
 * the Eisel-Lemire and exact decimal parsers, raw struct field accessors and the IEEE-754 bit casts, in their
 * canonical runtime order.
 */
// local
function xaAirRtW1nFltRoutines(): unknown {
  const __th_1 = xaAppendFast(xaAirRtW1nFmxRoutines(), xaAirRtW1nFpxBuiltins());
  const __th_2 = xaAppendFast(xaAirRtW1nF16Routines(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtW1nBitsRoutines(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtW1nFltPart10(), __th_3);
  const __th_5 = xaAppendFast(xaAirRtW1nFltPart9(), __th_4);
  const __th_6 = xaAppendFast(xaAirRtW1nFltPart8(), __th_5);
  const __th_7 = xaAppendFast(xaAirRtW1nFltPart7(), __th_6);
  const __th_8 = xaAppendFast(xaAirRtW1nFltPart6(), __th_7);
  const __th_9 = xaAppendFast(xaAirRtW1nFltPart5(), __th_8);
  const __th_10 = xaAppendFast(xaAirRtW1nFltPart4(), __th_9);
  const __th_11 = xaAppendFast(xaAirRtW1nFltPart3(), __th_10);
  const __th_12 = xaAppendFast(xaAirRtW1nFltPart2(), __th_11);
  return xaAppendFast(xaAirRtW1nFltPart1(), __th_12);
}

/**
 * Raw-f64 reductions of `f64-vec-sum` and `f64-vec-dot` (the boxed rt_b_f64_vec_sum / rt_b_f64_vec_dot box these
 * results), returned in an f64 register. The entries do the exact kind and length checks, then tail-call the chunk
 * kernel for a vector below 16384 lanes outside sandbox mode 2, so they need no frame; a larger or sandboxed vector
 * takes the `_big` routine (sandbox charge, then the same kernel or the fixed 4-chunk AVX2/FMA reduction). H2L calls
 * the entries directly, and both backends treat them as non-collecting call sites (only their raising paths allocate),
 * so a result that feeds unboxed f64 arithmetic is never boxed and the caller needs no GC frame for the call.
 */
export function xaAirRtW1nF64vRedRoutines(): unknown {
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
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              56n
            ]
          ],
          [sym("tailcall"), "rt_w1n_err_not_f64v_f64", sym("w")]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]],
          [
            sym("if"),
            [sym("or"), [sym(">="), sym("n"), 16384n], [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]],
            [sym("tailcall"), "rt_w1n_f64_sum_u_big", sym("v"), sym("n")]
          ],
          [
            sym("tailcall"),
            "rt_w1d_f64_sum_chunk",
            sym("v"),
            0n,
            sym("n"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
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
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("n"), 1n]]
      ],
      [
        sym("let"),
        [
          [
            sym("has_avx"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("n"), 16384n],
          [sym("tailcall"), "rt_w1d_f64_sum_chunk", sym("v"), 0n, sym("n"), sym("has_avx")]
        ],
        [
          sym("let*"),
          [
            [sym("ch"), sym("i64"), [sym("and"), [sym("shr"), sym("n"), 2n], -8n]],
            [
              sym("c0"),
              sym("f64"),
              [sym("call"), "rt_w1d_f64_sum_chunk", sym("v"), 0n, sym("ch"), sym("has_avx")]
            ],
            [
              sym("c1"),
              sym("f64"),
              [sym("call"), "rt_w1d_f64_sum_chunk", sym("v"), sym("ch"), sym("ch"), sym("has_avx")]
            ],
            [
              sym("c2"),
              sym("f64"),
              [
                sym("call"),
                "rt_w1d_f64_sum_chunk",
                sym("v"),
                [sym("*"), sym("ch"), 2n],
                sym("ch"),
                sym("has_avx")
              ]
            ],
            [sym("s3"), sym("i64"), [sym("*"), sym("ch"), 3n]],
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
            [sym("!="), [sym("and"), sym("wa"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 0n], 248n],
              56n
            ]
          ],
          [sym("tailcall"), "rt_w1n_err_not_f64v_f64", sym("wa")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 0n], 248n],
              56n
            ]
          ],
          [sym("tailcall"), "rt_w1n_err_not_f64v_f64", sym("wb")]
        ],
        [
          sym("let"),
          [[sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 8n]]],
          [
            sym("if"),
            [sym("!="), sym("na"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 8n]],
            [sym("tailcall"), "rt_w1n_prim_oob_f64"]
          ],
          [
            sym("if"),
            [sym("or"), [sym(">="), sym("na"), 16384n], [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]],
            [sym("tailcall"), "rt_w1n_f64_dot_u_big", sym("a"), sym("b"), sym("na")]
          ],
          [
            sym("tailcall"),
            "rt_w1d_f64_dot_chunk",
            sym("a"),
            sym("b"),
            0n,
            sym("na"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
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
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("na"), 1n]]
      ],
      [
        sym("let"),
        [
          [
            sym("has_avx"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("na"), 16384n],
          [sym("tailcall"), "rt_w1d_f64_dot_chunk", sym("a"), sym("b"), 0n, sym("na"), sym("has_avx")]
        ],
        [
          sym("let*"),
          [
            [sym("ch"), sym("i64"), [sym("and"), [sym("shr"), sym("na"), 2n], -8n]],
            [
              sym("c0"),
              sym("f64"),
              [sym("call"), "rt_w1d_f64_dot_chunk", sym("a"), sym("b"), 0n, sym("ch"), sym("has_avx")]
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
                [sym("*"), sym("ch"), 2n],
                sym("ch"),
                sym("has_avx")
              ]
            ],
            [sym("s3"), sym("i64"), [sym("*"), sym("ch"), 3n]],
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
      null,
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
      [sym("ret"), [null]]
    ]
  ];
}

/**
 * Unboxed-scalar `f64-vec-axpy` and `f64-vec-scale` entries. H2L calls them when the scalar operand is a proven or
 * unboxed f64, so the boxed routines' scalar check could not fail and the caller never boxes it; the boxed routines
 * check their scalar in their own order, then tail-call these. The lane kernels hand back the result vector, so the
 * in-place axpy needs no frame on its in-place path.
 */
export function xaAirRtW1nF64vBlasRoutines(): unknown {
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
            [sym("!="), [sym("and"), sym("wx"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5n]], 0n], 248n],
              56n
            ]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wx")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wy"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wy"), 5n]], 0n], 248n],
              56n
            ]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wy")]
        ],
        [
          sym("let"),
          [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5n]], 8n]]],
          [
            sym("if"),
            [sym("!="), sym("nx"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wy"), 5n]], 8n]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("tailcall"), "rt_w1n_f64_vec_axpy_u_slow", sym("sc"), sym("x"), sym("y"), sym("nx")]
          ],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("nx"), 3n]]],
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
              0n,
              [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("nx")],
            [
              sym("let"),
              [
                [
                  sym("has_avx"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
                ]
              ],
              [
                sym("tailcall"),
                "rt_w1d_f64_axpy_lanes",
                [sym("+"), sym("cur"), 16n],
                [sym("+"), sym("wx"), 11n],
                [sym("+"), sym("wy"), 11n],
                [sym("if"), [sym("!="), sym("has_avx"), 0n], [sym("shr"), sym("nx"), 2n], 0n],
                [sym("if"), [sym("!="), sym("has_avx"), 0n], [sym("and"), sym("nx"), 3n], sym("nx")],
                sym("sc"),
                [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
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
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("nx"), 1n]]
      ],
      [
        sym("let*"),
        [
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("nx"), 8n]]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [
            sym("has_avx"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
          ]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("nx")],
        [
          sym("tailcall"),
          "rt_w1d_f64_axpy_lanes",
          [sym("+"), sym("p"), 16n],
          [sym("+"), [sym("val->i64"), sym("x")], 11n],
          [sym("+"), [sym("val->i64"), sym("y")], 11n],
          [sym("if"), [sym("!="), sym("has_avx"), 0n], [sym("shr"), sym("nx"), 2n], 0n],
          [sym("if"), [sym("!="), sym("has_avx"), 0n], [sym("and"), sym("nx"), 3n], sym("nx")],
          sym("sc"),
          [sym("i64->val"), [sym("or"), sym("p"), 5n]]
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
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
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
            [sym("!="), [sym("and"), sym("wx"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5n]], 0n], 248n],
              56n
            ]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wx")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wy"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wy"), 5n]], 0n], 248n],
              56n
            ]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wy")]
        ],
        [
          sym("let*"),
          [
            [sym("oy"), sym("i64"), [sym("-"), sym("wy"), 5n]],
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
                [sym("!="), sym("ab"), 0n],
                [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
                [
                  sym("and"),
                  [sym("!="), [sym("tc-load"), sym("sandbox")], 0n],
                  [sym("!="), [sym("tc-load"), sym("sandbox")], 3n]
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
              [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wx"), 5n]], 8n]],
              [
                sym("has_avx"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("nx"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oy")], 8n]],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("tailcall"),
              "rt_w1d_f64_axpy_lanes",
              [sym("+"), sym("wy"), 11n],
              [sym("+"), sym("wx"), 11n],
              [sym("+"), sym("wy"), 11n],
              [sym("if"), [sym("!="), sym("has_avx"), 0n], [sym("shr"), sym("nx"), 2n], 0n],
              [sym("if"), [sym("!="), sym("has_avx"), 0n], [sym("and"), sym("nx"), 3n], sym("nx")],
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
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 0n], 248n],
              56n
            ]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wv")]
        ],
        [
          sym("let*"),
          [
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 8n]],
            [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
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
              0n,
              [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("n")],
            [
              sym("call-void"),
              "rt_w1d_f64_scale_lanes",
              [sym("+"), sym("cur"), 16n],
              [sym("+"), sym("wv"), 11n],
              sym("n"),
              sym("sc")
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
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
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("n"), 1n]]
      ],
      [
        sym("let*"),
        [
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("n"), 8n]]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
        [
          sym("call-void"),
          "rt_w1d_f64_scale_lanes",
          [sym("+"), sym("p"), 16n],
          [sym("+"), [sym("val->i64"), sym("v")], 11n],
          sym("n"),
          sym("sc")
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ]
  ];
}

/** The f64 binary-op routines followed by the raw-f64 f64-vec reductions and unboxed-scalar BLAS-1 entries. */
export function xaAirRtW1nF64Ops(): unknown {
  return append(xaAirRtW1nF64Binops(), append(xaAirRtW1nF64vRedRoutines(), xaAirRtW1nF64vBlasRoutines()));
}

/**
 * Public export returning Wave 1 Numerics Alien-S v2 routines: arbitrary-precision BigInt ops,
 * fixnum/f64 arithmetic, Ryu shortest-decimal f64->str, and Eisel-Lemire/exact str->f64 parsing.
 */
export function xaAirRtW1nRoutines(): unknown {
  return append(
    xaAirRtW1nF64Ops(),
    cons(
      xaAirRtW1nFmtU64D8Routine(),
      cons(
        xaAirRtW1nFmtU64LongRoutine(),
        cons(
          xaAirRtW1nFmtU64D16Routine(),
          cons(
            xaAirRtW1nFmtU64D20Routine(),
            cons(
              xaAirRtW1nFmtD16SlowRoutine(),
              cons(
                xaAirRtW1nFmtD20SlowRoutine(),
                cons(
                  xaAirRtW1nParseFixnumFastRoutine(),
                  cons(
                    xaAirRtW1nScanDecExpRoutine(),
                    append(
                      xaAirRtW1nRyuFormatRoutines(),
                      append(
                        xaAirRtW1nRyuEmitFastRoutines(),
                        append(xaAirRtW1nRyuEmitLongRoutines(), append(xaAirRtW1nBigRoutines(), xaAirRtW1nFltRoutines()))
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
  );
}

