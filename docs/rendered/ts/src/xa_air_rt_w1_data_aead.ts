// [Alien pure view (ts) | 68 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)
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
const al_wrap = (x: any): any => BigInt.asIntN(61, x); // fixnum ops wrap at 61 bits (BigInt operand required)

/**
 * Data definitions for AEAD, Keccak and SHA-512: lazy CPUID flag words, public AES Rcon, Keccak iota constants,
 * SHA-512 round constants and initial values, and error strings.
 */
export function xaAirRtW1dAeadData(): unknown {
  return xaAppendFast(
    [
      [sym("data"), "rt_d_aead_hw_flags", "raw", [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]],
      [sym("data"), "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"],
      [sym("data"), "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"],
      [sym("data"), "rt_d_aead_bad_blk", "string", "AES-128-ECB: block must be 16 bytes\n"],
      [
        sym("data"),
        "rt_d_aead_too_long",
        "string",
        "AEAD: plaintext exceeds the per-nonce length limit\n"
      ],
      [
        sym("data"),
        "rt_d_aes_rcon",
        "raw",
        [1n, 2n, 4n, 8n, 16n, 32n, 64n, 128n, 27n, 54n, 0n, 0n, 0n, 0n, 0n, 0n]
      ]
    ],
    xaAppendFast(
      xaAirRtW1dKeccakData(),
      xaAppendFast(xaAirRtW1dPqData(), xaAppendFast(xaAirRtW1dSha512Data(), xaAirRtW1dEccData()))
    )
  );
}

/** Keccak data: the 24 FIPS 202 iota round constants as little-endian 64-bit slots and the parameter error string. */
export function xaAirRtW1dKeccakData(): unknown {
  return [
    [sym("data"), "rt_d_keccak_rc", "raw", xaAirRtW1dKkRcBytes(xaAirRtW1dKkRcHalves(), null)],
    [
      sym("data"),
      "rt_d_keccak_bad",
      "string",
      "Keccak: invalid sponge rate, domain byte, output length or state\n"
    ],
    [sym("data"), "rt_d_pqc_hw_flags", "raw", [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]]
  ];
}

/** Portable AES-128/256 key expansion (16 B -> 176 B, 32 B -> 240 B) and single-block encryption with `nr` rounds. */
// local
function xaAirRtW1dAeadAesSw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_aes_gf8_mul",
      [[sym("x"), sym("i64")], [sym("y"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("a"), sym("i64"), sym("x")],
          [sym("b"), sym("i64"), sym("y")],
          [sym("p"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 8n],
          [
            sym("let"),
            [
              [sym("lo"), sym("i64"), [sym("and"), sym("b"), 72340172838076673n]],
              [sym("hi"), sym("i64"), [sym("and"), [sym("shr"), sym("a"), 7n], 72340172838076673n]]
            ],
            [sym("set!"), sym("p"), [sym("xor"), sym("p"), [sym("and"), sym("a"), [sym("*"), sym("lo"), 255n]]]],
            [
              sym("set!"),
              sym("a"),
              [
                sym("xor"),
                [sym("and"), [sym("shl"), sym("a"), 1n], -72340172838076674n],
                [sym("*"), sym("hi"), 27n]
              ]
            ],
            [sym("set!"), sym("b"), [sym("shr"), sym("b"), 1n]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("p")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes_byte_rot",
      [[sym("x"), sym("i64")], [sym("n"), sym("i64")], [sym("mask"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("or"),
          [sym("and"), [sym("shl"), sym("x"), sym("n")], sym("mask")],
          [sym("and"), [sym("shr"), sym("x"), [sym("-"), 8n, sym("n")]], [sym("xor"), sym("mask"), -1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes_sub_bytes",
      [[sym("x"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("a2"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("x"), sym("x")]],
          [sym("a3"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a2"), sym("x")]],
          [sym("a6"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a3"), sym("a3")]],
          [sym("a12"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a6"), sym("a6")]],
          [sym("a15"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a12"), sym("a3")]],
          [sym("a30"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a15"), sym("a15")]],
          [sym("a60"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a30"), sym("a30")]],
          [sym("a120"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a60"), sym("a60")]],
          [sym("a240"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a120"), sym("a120")]],
          [sym("a252"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a240"), sym("a12")]],
          [sym("a"), sym("i64"), [sym("call"), "rt_w1d_aes_gf8_mul", sym("a252"), sym("a2")]],
          [sym("r1"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("a"), 1n, -72340172838076674n]],
          [sym("r2"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("a"), 2n, -217020518514230020n]],
          [sym("r3"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("a"), 3n, -506381209866536712n]],
          [sym("r4"), sym("i64"), [sym("call"), "rt_w1d_aes_byte_rot", sym("a"), 4n, -1085102592571150096n]]
        ],
        [
          sym("ret"),
          [
            sym("xor"),
            [sym("xor"), [sym("xor"), sym("a"), sym("r1")], [sym("xor"), sym("r2"), sym("r3")]],
            [sym("xor"), sym("r4"), 7161677110969590627n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes128_expand_sw",
      [[sym("kp"), sym("i64")], [sym("rk"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("rc"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_aes_rcon"]]]]],
        [sym("memcpy"), sym("rk"), [sym("i64->ptr"), sym("kp")], 16n],
        [
          sym("let"),
          [[sym("r"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("r"), 10n],
            [
              sym("let*"),
              [
                [sym("po"), sym("i64"), [sym("*"), sym("r"), 16n]],
                [sym("no"), sym("i64"), [sym("+"), sym("po"), 16n]],
                [
                  sym("word"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("rk"), [sym("+"), sym("po"), 12n]]]
                ],
                [sym("rot"), sym("i64"), [sym("or"), [sym("shr"), sym("word"), 8n], [sym("shl"), sym("word"), 24n]]],
                [sym("sb"), sym("i64"), [sym("call"), "rt_w1d_aes_sub_bytes", sym("rot")]],
                [
                  sym("first"),
                  sym("i32"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("xor"), sym("sb"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rc"), sym("r")]]]
                  ]
                ]
              ],
              [
                sym("store"),
                sym("i32"),
                sym("rk"),
                sym("no"),
                [
                  sym("trunc"),
                  sym("i32"),
                  [
                    sym("xor"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("rk"), sym("po")]],
                    [sym("zext"), sym("i64"), sym("first")]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("j"), sym("i64"), 4n]],
                [
                  sym("while"),
                  [sym("<"), sym("j"), 16n],
                  [
                    sym("store"),
                    sym("i8"),
                    sym("rk"),
                    [sym("+"), sym("no"), sym("j")],
                    [
                      sym("trunc"),
                      sym("i8"),
                      [
                        sym("xor"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("po"), sym("j")]]],
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("no"), [sym("-"), sym("j"), 4n]]]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ]
              ]
            ],
            [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes256_expand_sw",
      [[sym("kp"), sym("i64")], [sym("rk"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("rc"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_aes_rcon"]]]]],
        [sym("memcpy"), sym("rk"), [sym("i64->ptr"), sym("kp")], 32n],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 8n]],
          [
            sym("while"),
            [sym("<"), sym("i"), 60n],
            [
              sym("let*"),
              [
                [
                  sym("prev"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i32"), sym("rk"), [sym("*"), [sym("-"), sym("i"), 1n], 4n]]
                  ]
                ],
                [sym("m"), sym("i64"), [sym("and"), sym("i"), 7n]],
                [sym("rot"), sym("i64"), [sym("or"), [sym("shr"), sym("prev"), 8n], [sym("shl"), sym("prev"), 24n]]],
                [
                  sym("tw"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("m"), 0n],
                    [
                      sym("xor"),
                      [sym("call"), "rt_w1d_aes_sub_bytes", sym("rot")],
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), sym("rc"), [sym("-"), [sym("shr"), sym("i"), 3n], 1n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("m"), 4n],
                      [sym("call"), "rt_w1d_aes_sub_bytes", sym("prev")],
                      sym("prev")
                    ]
                  ]
                ]
              ],
              [
                sym("store"),
                sym("i32"),
                sym("rk"),
                [sym("*"), sym("i"), 4n],
                [
                  sym("trunc"),
                  sym("i32"),
                  [
                    sym("xor"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i32"), sym("rk"), [sym("*"), [sym("-"), sym("i"), 8n], 4n]]
                    ],
                    sym("tw")
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes_xtime",
      [[sym("x"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hi"), sym("i64"), [sym("and"), [sym("shr"), sym("x"), 7n], 1n]],
          [sym("m"), sym("i64"), [sym("-"), 0n, sym("hi")]]
        ],
        [
          sym("ret"),
          [sym("and"), [sym("xor"), [sym("shl"), sym("x"), 1n], [sym("and"), sym("m"), 27n]], 255n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes_enc_sw",
      [
        [sym("rk"), sym("ptr")],
        [sym("nr"), sym("i64")],
        [sym("inp"), sym("i64")],
        [sym("outp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("ip"), sym("ptr"), [sym("i64->ptr"), sym("inp")]],
          [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("outp")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 16n],
          [
            sym("store"),
            sym("i8"),
            sym("st"),
            sym("i"),
            [
              sym("trunc"),
              sym("i8"),
              [
                sym("xor"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ip"), sym("i")]],
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rk"), sym("i")]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("let"),
          [[sym("r"), sym("i64"), 1n]],
          [
            sym("while"),
            [sym("<="), sym("r"), sym("nr")],
            [
              sym("let"),
              [[sym("ro"), sym("i64"), [sym("*"), sym("r"), 16n]]],
              [
                sym("store"),
                sym("i64"),
                sym("st"),
                0n,
                [sym("call"), "rt_w1d_aes_sub_bytes", [sym("load"), sym("i64"), sym("st"), 0n]]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("st"),
                8n,
                [sym("call"), "rt_w1d_aes_sub_bytes", [sym("load"), sym("i64"), sym("st"), 8n]]
              ],
              [sym("store"), sym("i8"), sym("st"), 16n, [sym("load"), sym("i8"), sym("st"), 0n]],
              [sym("store"), sym("i8"), sym("st"), 17n, [sym("load"), sym("i8"), sym("st"), 5n]],
              [sym("store"), sym("i8"), sym("st"), 18n, [sym("load"), sym("i8"), sym("st"), 10n]],
              [sym("store"), sym("i8"), sym("st"), 19n, [sym("load"), sym("i8"), sym("st"), 15n]],
              [sym("store"), sym("i8"), sym("st"), 20n, [sym("load"), sym("i8"), sym("st"), 4n]],
              [sym("store"), sym("i8"), sym("st"), 21n, [sym("load"), sym("i8"), sym("st"), 9n]],
              [sym("store"), sym("i8"), sym("st"), 22n, [sym("load"), sym("i8"), sym("st"), 14n]],
              [sym("store"), sym("i8"), sym("st"), 23n, [sym("load"), sym("i8"), sym("st"), 3n]],
              [sym("store"), sym("i8"), sym("st"), 24n, [sym("load"), sym("i8"), sym("st"), 8n]],
              [sym("store"), sym("i8"), sym("st"), 25n, [sym("load"), sym("i8"), sym("st"), 13n]],
              [sym("store"), sym("i8"), sym("st"), 26n, [sym("load"), sym("i8"), sym("st"), 2n]],
              [sym("store"), sym("i8"), sym("st"), 27n, [sym("load"), sym("i8"), sym("st"), 7n]],
              [sym("store"), sym("i8"), sym("st"), 28n, [sym("load"), sym("i8"), sym("st"), 12n]],
              [sym("store"), sym("i8"), sym("st"), 29n, [sym("load"), sym("i8"), sym("st"), 1n]],
              [sym("store"), sym("i8"), sym("st"), 30n, [sym("load"), sym("i8"), sym("st"), 6n]],
              [sym("store"), sym("i8"), sym("st"), 31n, [sym("load"), sym("i8"), sym("st"), 11n]],
              [
                sym("if"),
                [sym("<"), sym("r"), sym("nr")],
                [
                  sym("let"),
                  [[sym("c"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [sym("<"), sym("c"), 16n],
                    [
                      sym("let*"),
                      [
                        [
                          sym("a0"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 16n, sym("c")]]]
                        ],
                        [
                          sym("a1"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 17n, sym("c")]]]
                        ],
                        [
                          sym("a2"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 18n, sym("c")]]]
                        ],
                        [
                          sym("a3"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 19n, sym("c")]]]
                        ],
                        [
                          sym("t0"),
                          sym("i64"),
                          [sym("xor"), [sym("xor"), sym("a0"), sym("a1")], [sym("xor"), sym("a2"), sym("a3")]]
                        ],
                        [sym("x0"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("a0"), sym("a1")]]],
                        [sym("x1"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("a1"), sym("a2")]]],
                        [sym("x2"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("a2"), sym("a3")]]],
                        [sym("x3"), sym("i64"), [sym("call"), "rt_w1d_aes_xtime", [sym("xor"), sym("a3"), sym("a0")]]]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        sym("c"),
                        [
                          sym("trunc"),
                          sym("i8"),
                          [
                            sym("xor"),
                            [sym("xor"), sym("a0"), [sym("xor"), sym("t0"), sym("x0")]],
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("ro"), sym("c")]]]
                          ]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        [sym("+"), sym("c"), 1n],
                        [
                          sym("trunc"),
                          sym("i8"),
                          [
                            sym("xor"),
                            [sym("xor"), sym("a1"), [sym("xor"), sym("t0"), sym("x1")]],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("ro"), [sym("+"), sym("c"), 1n]]]
                            ]
                          ]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        [sym("+"), sym("c"), 2n],
                        [
                          sym("trunc"),
                          sym("i8"),
                          [
                            sym("xor"),
                            [sym("xor"), sym("a2"), [sym("xor"), sym("t0"), sym("x2")]],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("ro"), [sym("+"), sym("c"), 2n]]]
                            ]
                          ]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        sym("st"),
                        [sym("+"), sym("c"), 3n],
                        [
                          sym("trunc"),
                          sym("i8"),
                          [
                            sym("xor"),
                            [sym("xor"), sym("a3"), [sym("xor"), sym("t0"), sym("x3")]],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("ro"), [sym("+"), sym("c"), 3n]]]
                            ]
                          ]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("c"), [sym("+"), sym("c"), 4n]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("k"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [sym("<"), sym("k"), 16n],
                    [
                      sym("store"),
                      sym("i8"),
                      sym("op"),
                      sym("k"),
                      [
                        sym("trunc"),
                        sym("i8"),
                        [
                          sym("xor"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("+"), 16n, sym("k")]]],
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("rk"), [sym("+"), sym("ro"), sym("k")]]]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
          ]
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 32n]
      ]
    ]
  ];
}

/** Portable GHASH helpers and buffer wipe (`rt_w1d_ghash_mul_sw`, `rt_w1d_ghash_update_sw`, `rt_w1d_gcm_tag_sw`, `rt_w1d_aead_zero_buf`). */
// local
function xaAirRtW1dAeadGhashSw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ghash_mul_sw",
      [[sym("x"), sym("ptr")], [sym("h"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("xh"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 0n]],
          [sym("xl"), sym("i64"), [sym("load"), sym("i64"), sym("x"), 8n]],
          [sym("vh"), sym("i64"), [sym("load"), sym("i64"), sym("h"), 0n]],
          [sym("vl"), sym("i64"), [sym("load"), sym("i64"), sym("h"), 8n]],
          [sym("zh"), sym("i64"), 0n],
          [sym("zl"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 128n],
          [
            sym("let*"),
            [
              [
                sym("bit"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("<"), sym("i"), 64n],
                  [sym("and"), [sym("shr"), sym("xh"), [sym("-"), 63n, sym("i")]], 1n],
                  [sym("and"), [sym("shr"), sym("xl"), [sym("-"), 127n, sym("i")]], 1n]
                ]
              ],
              [sym("mask"), sym("i64"), [sym("-"), 0n, sym("bit")]]
            ],
            [sym("set!"), sym("zh"), [sym("xor"), sym("zh"), [sym("and"), sym("vh"), sym("mask")]]],
            [sym("set!"), sym("zl"), [sym("xor"), sym("zl"), [sym("and"), sym("vl"), sym("mask")]]],
            [
              sym("let*"),
              [
                [sym("lsb"), sym("i64"), [sym("and"), sym("vl"), 1n]],
                [sym("rm"), sym("i64"), [sym("-"), 0n, sym("lsb")]]
              ],
              [sym("set!"), sym("vl"), [sym("or"), [sym("shr"), sym("vl"), 1n], [sym("shl"), sym("vh"), 63n]]],
              [
                sym("set!"),
                sym("vh"),
                [sym("xor"), [sym("shr"), sym("vh"), 1n], [sym("and"), sym("rm"), -2233785415175766016n]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("store"), sym("i64"), sym("x"), 0n, sym("zh")],
        [sym("store"), sym("i64"), sym("x"), 8n, sym("zl")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ghash_update_sw",
      [[sym("x"), sym("ptr")], [sym("h"), sym("ptr")], [sym("bp"), sym("i64")], [sym("blen"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("pos"), sym("i64"), 0n], [sym("tmp"), sym("ptr"), [sym("alloca"), 16n]]],
        [
          sym("while"),
          [sym("<="), [sym("+"), sym("pos"), 16n], sym("blen")],
          [
            sym("let*"),
            [
              [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), sym("pos")]]],
              [sym("bh"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("p"), 0n]]],
              [sym("bl"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("p"), 8n]]]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("x"),
              0n,
              [sym("xor"), [sym("load"), sym("i64"), sym("x"), 0n], sym("bh")]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("x"),
              8n,
              [sym("xor"), [sym("load"), sym("i64"), sym("x"), 8n], sym("bl")]
            ],
            [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")]
          ],
          [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16n]]
        ],
        [
          sym("if"),
          [sym("<"), sym("pos"), sym("blen")],
          [
            sym("let"),
            [[sym("rem"), sym("i64"), [sym("-"), sym("blen"), sym("pos")]]],
            [sym("store"), sym("i64"), sym("tmp"), 0n, 0n],
            [sym("store"), sym("i64"), sym("tmp"), 8n, 0n],
            [sym("memcpy"), sym("tmp"), [sym("i64->ptr"), [sym("+"), sym("bp"), sym("pos")]], sym("rem")],
            [
              sym("store"),
              sym("i64"),
              sym("x"),
              0n,
              [
                sym("xor"),
                [sym("load"), sym("i64"), sym("x"), 0n],
                [sym("bswap64"), [sym("load"), sym("i64"), sym("tmp"), 0n]]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("x"),
              8n,
              [
                sym("xor"),
                [sym("load"), sym("i64"), sym("x"), 8n],
                [sym("bswap64"), [sym("load"), sym("i64"), sym("tmp"), 8n]]
              ]
            ],
            [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_gcm_tag_sw",
      [
        [sym("x"), sym("ptr")],
        [sym("h"), sym("ptr")],
        [sym("ej0"), sym("ptr")],
        [sym("alen"), sym("i64")],
        [sym("ilen"), sym("i64")],
        [sym("tp"), sym("ptr")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("store"),
        sym("i64"),
        sym("x"),
        0n,
        [sym("xor"), [sym("load"), sym("i64"), sym("x"), 0n], [sym("shl"), sym("alen"), 3n]]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("x"),
        8n,
        [sym("xor"), [sym("load"), sym("i64"), sym("x"), 8n], [sym("shl"), sym("ilen"), 3n]]
      ],
      [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")],
      [
        sym("store"),
        sym("i64"),
        sym("tp"),
        0n,
        [
          sym("xor"),
          [sym("bswap64"), [sym("load"), sym("i64"), sym("x"), 0n]],
          [sym("load"), sym("i64"), sym("ej0"), 0n]
        ]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("tp"),
        8n,
        [
          sym("xor"),
          [sym("bswap64"), [sym("load"), sym("i64"), sym("x"), 8n]],
          [sym("load"), sym("i64"), sym("ej0"), 8n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aead_zero_buf",
      [[sym("p"), sym("ptr")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("base"), sym("i64"), [sym("ptr->i64"), sym("p")]], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("i")]], 0n, 0n],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ]
      ],
      [sym("fence")]
    ]
  ];
}

/** Portable AES-128/256-GCM fallback (`rt_w1d_aes_gcm_sw`), supporting 12-byte and SP 800-38D §7.1 arbitrary-length IVs. */
// local
function xaAirRtW1dAeadGcmSw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_aes_gcm_sw",
      [[sym("ctx"), sym("ptr")], [sym("nr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("kp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 0n]],
          [sym("np"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 8n]],
          [sym("ap"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 16n]],
          [sym("alen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 24n]],
          [sym("inp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 32n]],
          [sym("ilen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 40n]],
          [sym("outp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 48n]],
          [sym("tagp"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 56n]],
          [sym("isdec"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 64n]],
          [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 80n]],
          [sym("rk"), sym("ptr"), [sym("alloca"), 240n]],
          [sym("hraw"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("h"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("x"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("j0"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("ej0"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("ks"), sym("ptr"), [sym("alloca"), 16n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("nr"), 14n],
          [sym("call-void"), "rt_w1d_aes256_expand_sw", sym("kp"), sym("rk")],
          [sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")]
        ],
        [sym("store"), sym("i64"), sym("hraw"), 0n, 0n],
        [sym("store"), sym("i64"), sym("hraw"), 8n, 0n],
        [
          sym("call-void"),
          "rt_w1d_aes_enc_sw",
          sym("rk"),
          sym("nr"),
          [sym("ptr->i64"), sym("hraw")],
          [sym("ptr->i64"), sym("hraw")]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("h"),
          0n,
          [sym("bswap64"), [sym("load"), sym("i64"), sym("hraw"), 0n]]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("h"),
          8n,
          [sym("bswap64"), [sym("load"), sym("i64"), sym("hraw"), 8n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("nlen"), 12n],
          [
            sym("progn"),
            [sym("memcpy"), sym("j0"), [sym("i64->ptr"), sym("np")], 12n],
            [sym("store"), sym("i32"), sym("j0"), 12n, [sym("bswap32"), [sym("trunc"), sym("i32"), 1n]]]
          ],
          [
            sym("progn"),
            [sym("store"), sym("i64"), sym("x"), 0n, 0n],
            [sym("store"), sym("i64"), sym("x"), 8n, 0n],
            [sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("np"), sym("nlen")],
            [
              sym("store"),
              sym("i64"),
              sym("x"),
              8n,
              [sym("xor"), [sym("load"), sym("i64"), sym("x"), 8n], [sym("shl"), sym("nlen"), 3n]]
            ],
            [sym("call-void"), "rt_w1d_ghash_mul_sw", sym("x"), sym("h")],
            [sym("store"), sym("i64"), sym("j0"), 0n, [sym("bswap64"), [sym("load"), sym("i64"), sym("x"), 0n]]],
            [sym("store"), sym("i64"), sym("j0"), 8n, [sym("bswap64"), [sym("load"), sym("i64"), sym("x"), 8n]]]
          ]
        ],
        [
          sym("call-void"),
          "rt_w1d_aes_enc_sw",
          sym("rk"),
          sym("nr"),
          [sym("ptr->i64"), sym("j0")],
          [sym("ptr->i64"), sym("ej0")]
        ],
        [sym("store"), sym("i64"), sym("x"), 0n, 0n],
        [sym("store"), sym("i64"), sym("x"), 8n, 0n],
        [sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("ap"), sym("alen")],
        [
          sym("let"),
          [[sym("ok"), sym("i64"), 1n]],
          [
            sym("if"),
            [sym("!="), sym("isdec"), 0n],
            [
              sym("let"),
              [[sym("tag"), sym("ptr"), [sym("alloca"), 16n]]],
              [sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("inp"), sym("ilen")],
              [
                sym("call-void"),
                "rt_w1d_gcm_tag_sw",
                sym("x"),
                sym("h"),
                sym("ej0"),
                sym("alen"),
                sym("ilen"),
                sym("tag")
              ],
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w1d_aead_tag_eq", [sym("ptr->i64"), sym("tag")], sym("tagp")], 1n],
                [sym("set!"), sym("ok"), 0n]
              ],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("ok"), 1n],
            [
              sym("progn"),
              [
                sym("let"),
                [
                  [
                    sym("ctr"),
                    sym("i64"),
                    [
                      sym("and"),
                      [
                        sym("+"),
                        [sym("zext"), sym("i64"), [sym("bswap32"), [sym("load"), sym("i32"), sym("j0"), 12n]]],
                        1n
                      ],
                      4294967295n
                    ]
                  ],
                  [sym("pos"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("pos"), sym("ilen")],
                  [sym("store"), sym("i32"), sym("j0"), 12n, [sym("bswap32"), [sym("trunc"), sym("i32"), sym("ctr")]]],
                  [sym("set!"), sym("ctr"), [sym("and"), [sym("+"), sym("ctr"), 1n], 4294967295n]],
                  [
                    sym("call-void"),
                    "rt_w1d_aes_enc_sw",
                    sym("rk"),
                    sym("nr"),
                    [sym("ptr->i64"), sym("j0")],
                    [sym("ptr->i64"), sym("ks")]
                  ],
                  [
                    sym("let"),
                    [[sym("rem"), sym("i64"), [sym("-"), sym("ilen"), sym("pos")]]],
                    [
                      sym("if"),
                      [sym(">="), sym("rem"), 16n],
                      [
                        sym("let"),
                        [
                          [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("inp"), sym("pos")]]],
                          [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("outp"), sym("pos")]]]
                        ],
                        [
                          sym("store"),
                          sym("i64"),
                          sym("op"),
                          0n,
                          [sym("xor"), [sym("load"), sym("i64"), sym("ip"), 0n], [sym("load"), sym("i64"), sym("ks"), 0n]]
                        ],
                        [
                          sym("store"),
                          sym("i64"),
                          sym("op"),
                          8n,
                          [sym("xor"), [sym("load"), sym("i64"), sym("ip"), 8n], [sym("load"), sym("i64"), sym("ks"), 8n]]
                        ],
                        [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16n]]
                      ],
                      [
                        sym("let"),
                        [[sym("k"), sym("i64"), 0n]],
                        [
                          sym("while"),
                          [sym("<"), sym("k"), sym("rem")],
                          [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("+"), sym("outp"), [sym("+"), sym("pos"), sym("k")]]],
                            0n,
                            [
                              sym("trunc"),
                              sym("i8"),
                              [
                                sym("xor"),
                                [
                                  sym("zext"),
                                  sym("i64"),
                                  [
                                    sym("load"),
                                    sym("i8"),
                                    [sym("i64->ptr"), [sym("+"), sym("inp"), [sym("+"), sym("pos"), sym("k")]]],
                                    0n
                                  ]
                                ],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ks"), sym("k")]]
                              ]
                            ]
                          ],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                        ],
                        [sym("set!"), sym("pos"), sym("ilen")]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("isdec"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1d_ghash_update_sw", sym("x"), sym("h"), sym("outp"), sym("ilen")],
                  [
                    sym("call-void"),
                    "rt_w1d_gcm_tag_sw",
                    sym("x"),
                    sym("h"),
                    sym("ej0"),
                    sym("alen"),
                    sym("ilen"),
                    [sym("i64->ptr"), sym("tagp")]
                  ]
                ]
              ]
            ]
          ],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 240n],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("hraw"), 16n],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("h"), 16n],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("j0"), 16n],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ej0"), 16n],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 16n],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("x"), 16n],
          [sym("ret"), sym("ok")]
        ]
      ]
    ]
  ];
}

/** Portable RFC 8439 ChaCha20 1-block and XOR stream routines (`rt_w1d_chacha20_block_sw`, `rt_w1d_chacha20_xor_sw`). */
// local
function xaAirRtW1dAeadChachaSw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_chacha20_block_sw",
      [
        [sym("kp"), sym("i64")],
        [sym("np"), sym("i64")],
        [sym("ctr"), sym("i64")],
        [sym("out64"), sym("ptr")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("k"), sym("ptr"), [sym("i64->ptr"), sym("kp")]],
          [sym("n"), sym("ptr"), [sym("i64->ptr"), sym("np")]],
          [sym("s0"), sym("i64"), 1634760805n],
          [sym("s1"), sym("i64"), 857760878n],
          [sym("s2"), sym("i64"), 2036477234n],
          [sym("s3"), sym("i64"), 1797285236n],
          [sym("s4"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 0n]]],
          [sym("s5"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 4n]]],
          [sym("s6"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 8n]]],
          [sym("s7"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 12n]]],
          [sym("s8"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 16n]]],
          [sym("s9"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 20n]]],
          [sym("s10"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 24n]]],
          [sym("s11"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("k"), 28n]]],
          [sym("s12"), sym("i64"), sym("ctr")],
          [sym("s13"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("n"), 0n]]],
          [sym("s14"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("n"), 4n]]],
          [sym("s15"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("n"), 8n]]],
          [sym("x0"), sym("i64"), sym("s0")],
          [sym("x1"), sym("i64"), sym("s1")],
          [sym("x2"), sym("i64"), sym("s2")],
          [sym("x3"), sym("i64"), sym("s3")],
          [sym("x4"), sym("i64"), sym("s4")],
          [sym("x5"), sym("i64"), sym("s5")],
          [sym("x6"), sym("i64"), sym("s6")],
          [sym("x7"), sym("i64"), sym("s7")],
          [sym("x8"), sym("i64"), sym("s8")],
          [sym("x9"), sym("i64"), sym("s9")],
          [sym("x10"), sym("i64"), sym("s10")],
          [sym("x11"), sym("i64"), sym("s11")],
          [sym("x12"), sym("i64"), sym("s12")],
          [sym("x13"), sym("i64"), sym("s13")],
          [sym("x14"), sym("i64"), sym("s14")],
          [sym("x15"), sym("i64"), sym("s15")],
          [sym("r"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("r"), 10n],
          [sym("set!"), sym("x0"), [sym("+"), sym("x0"), sym("x4")]],
          [sym("set!"), sym("x12"), [sym("rotr32"), [sym("xor"), sym("x12"), sym("x0")], 16n]],
          [sym("set!"), sym("x8"), [sym("+"), sym("x8"), sym("x12")]],
          [sym("set!"), sym("x4"), [sym("rotr32"), [sym("xor"), sym("x4"), sym("x8")], 20n]],
          [sym("set!"), sym("x0"), [sym("+"), sym("x0"), sym("x4")]],
          [sym("set!"), sym("x12"), [sym("rotr32"), [sym("xor"), sym("x12"), sym("x0")], 24n]],
          [sym("set!"), sym("x8"), [sym("+"), sym("x8"), sym("x12")]],
          [sym("set!"), sym("x4"), [sym("rotr32"), [sym("xor"), sym("x4"), sym("x8")], 25n]],
          [sym("set!"), sym("x1"), [sym("+"), sym("x1"), sym("x5")]],
          [sym("set!"), sym("x13"), [sym("rotr32"), [sym("xor"), sym("x13"), sym("x1")], 16n]],
          [sym("set!"), sym("x9"), [sym("+"), sym("x9"), sym("x13")]],
          [sym("set!"), sym("x5"), [sym("rotr32"), [sym("xor"), sym("x5"), sym("x9")], 20n]],
          [sym("set!"), sym("x1"), [sym("+"), sym("x1"), sym("x5")]],
          [sym("set!"), sym("x13"), [sym("rotr32"), [sym("xor"), sym("x13"), sym("x1")], 24n]],
          [sym("set!"), sym("x9"), [sym("+"), sym("x9"), sym("x13")]],
          [sym("set!"), sym("x5"), [sym("rotr32"), [sym("xor"), sym("x5"), sym("x9")], 25n]],
          [sym("set!"), sym("x2"), [sym("+"), sym("x2"), sym("x6")]],
          [sym("set!"), sym("x14"), [sym("rotr32"), [sym("xor"), sym("x14"), sym("x2")], 16n]],
          [sym("set!"), sym("x10"), [sym("+"), sym("x10"), sym("x14")]],
          [sym("set!"), sym("x6"), [sym("rotr32"), [sym("xor"), sym("x6"), sym("x10")], 20n]],
          [sym("set!"), sym("x2"), [sym("+"), sym("x2"), sym("x6")]],
          [sym("set!"), sym("x14"), [sym("rotr32"), [sym("xor"), sym("x14"), sym("x2")], 24n]],
          [sym("set!"), sym("x10"), [sym("+"), sym("x10"), sym("x14")]],
          [sym("set!"), sym("x6"), [sym("rotr32"), [sym("xor"), sym("x6"), sym("x10")], 25n]],
          [sym("set!"), sym("x3"), [sym("+"), sym("x3"), sym("x7")]],
          [sym("set!"), sym("x15"), [sym("rotr32"), [sym("xor"), sym("x15"), sym("x3")], 16n]],
          [sym("set!"), sym("x11"), [sym("+"), sym("x11"), sym("x15")]],
          [sym("set!"), sym("x7"), [sym("rotr32"), [sym("xor"), sym("x7"), sym("x11")], 20n]],
          [sym("set!"), sym("x3"), [sym("+"), sym("x3"), sym("x7")]],
          [sym("set!"), sym("x15"), [sym("rotr32"), [sym("xor"), sym("x15"), sym("x3")], 24n]],
          [sym("set!"), sym("x11"), [sym("+"), sym("x11"), sym("x15")]],
          [sym("set!"), sym("x7"), [sym("rotr32"), [sym("xor"), sym("x7"), sym("x11")], 25n]],
          [sym("set!"), sym("x0"), [sym("+"), sym("x0"), sym("x5")]],
          [sym("set!"), sym("x15"), [sym("rotr32"), [sym("xor"), sym("x15"), sym("x0")], 16n]],
          [sym("set!"), sym("x10"), [sym("+"), sym("x10"), sym("x15")]],
          [sym("set!"), sym("x5"), [sym("rotr32"), [sym("xor"), sym("x5"), sym("x10")], 20n]],
          [sym("set!"), sym("x0"), [sym("+"), sym("x0"), sym("x5")]],
          [sym("set!"), sym("x15"), [sym("rotr32"), [sym("xor"), sym("x15"), sym("x0")], 24n]],
          [sym("set!"), sym("x10"), [sym("+"), sym("x10"), sym("x15")]],
          [sym("set!"), sym("x5"), [sym("rotr32"), [sym("xor"), sym("x5"), sym("x10")], 25n]],
          [sym("set!"), sym("x1"), [sym("+"), sym("x1"), sym("x6")]],
          [sym("set!"), sym("x12"), [sym("rotr32"), [sym("xor"), sym("x12"), sym("x1")], 16n]],
          [sym("set!"), sym("x11"), [sym("+"), sym("x11"), sym("x12")]],
          [sym("set!"), sym("x6"), [sym("rotr32"), [sym("xor"), sym("x6"), sym("x11")], 20n]],
          [sym("set!"), sym("x1"), [sym("+"), sym("x1"), sym("x6")]],
          [sym("set!"), sym("x12"), [sym("rotr32"), [sym("xor"), sym("x12"), sym("x1")], 24n]],
          [sym("set!"), sym("x11"), [sym("+"), sym("x11"), sym("x12")]],
          [sym("set!"), sym("x6"), [sym("rotr32"), [sym("xor"), sym("x6"), sym("x11")], 25n]],
          [sym("set!"), sym("x2"), [sym("+"), sym("x2"), sym("x7")]],
          [sym("set!"), sym("x13"), [sym("rotr32"), [sym("xor"), sym("x13"), sym("x2")], 16n]],
          [sym("set!"), sym("x8"), [sym("+"), sym("x8"), sym("x13")]],
          [sym("set!"), sym("x7"), [sym("rotr32"), [sym("xor"), sym("x7"), sym("x8")], 20n]],
          [sym("set!"), sym("x2"), [sym("+"), sym("x2"), sym("x7")]],
          [sym("set!"), sym("x13"), [sym("rotr32"), [sym("xor"), sym("x13"), sym("x2")], 24n]],
          [sym("set!"), sym("x8"), [sym("+"), sym("x8"), sym("x13")]],
          [sym("set!"), sym("x7"), [sym("rotr32"), [sym("xor"), sym("x7"), sym("x8")], 25n]],
          [sym("set!"), sym("x3"), [sym("+"), sym("x3"), sym("x4")]],
          [sym("set!"), sym("x14"), [sym("rotr32"), [sym("xor"), sym("x14"), sym("x3")], 16n]],
          [sym("set!"), sym("x9"), [sym("+"), sym("x9"), sym("x14")]],
          [sym("set!"), sym("x4"), [sym("rotr32"), [sym("xor"), sym("x4"), sym("x9")], 20n]],
          [sym("set!"), sym("x3"), [sym("+"), sym("x3"), sym("x4")]],
          [sym("set!"), sym("x14"), [sym("rotr32"), [sym("xor"), sym("x14"), sym("x3")], 24n]],
          [sym("set!"), sym("x9"), [sym("+"), sym("x9"), sym("x14")]],
          [sym("set!"), sym("x4"), [sym("rotr32"), [sym("xor"), sym("x4"), sym("x9")], 25n]],
          [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          0n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x0"), sym("s0")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          4n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x1"), sym("s1")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          8n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x2"), sym("s2")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          12n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x3"), sym("s3")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          16n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x4"), sym("s4")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          20n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x5"), sym("s5")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          24n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x6"), sym("s6")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          28n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x7"), sym("s7")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          32n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x8"), sym("s8")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          36n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x9"), sym("s9")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          40n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x10"), sym("s10")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          44n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x11"), sym("s11")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          48n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x12"), sym("s12")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          52n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x13"), sym("s13")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          56n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x14"), sym("s14")]]
        ],
        [
          sym("store"),
          sym("i32"),
          sym("out64"),
          60n,
          [sym("trunc"), sym("i32"), [sym("+"), sym("x15"), sym("s15")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_chacha20_xor_sw",
      [
        [sym("kp"), sym("i64")],
        [sym("np"), sym("i64")],
        [sym("ctr"), sym("i64")],
        [sym("inp"), sym("i64")],
        [sym("ilen"), sym("i64")],
        [sym("outp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ks"), sym("ptr"), [sym("alloca"), 64n]], [sym("pos"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("pos"), sym("ilen")],
          [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), sym("ctr"), sym("ks")],
          [sym("set!"), sym("ctr"), [sym("and"), [sym("+"), sym("ctr"), 1n], 4294967295n]],
          [
            sym("let"),
            [[sym("rem"), sym("i64"), [sym("-"), sym("ilen"), sym("pos")]]],
            [
              sym("if"),
              [sym(">="), sym("rem"), 64n],
              [
                sym("let"),
                [[sym("j"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("j"), 64n],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("outp"), [sym("+"), sym("pos"), sym("j")]]],
                    0n,
                    [
                      sym("xor"),
                      [
                        sym("load"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("inp"), [sym("+"), sym("pos"), sym("j")]]],
                        0n
                      ],
                      [sym("load"), sym("i64"), sym("ks"), sym("j")]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
                ],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 64n]]
              ],
              [
                sym("let"),
                [[sym("k"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("rem")],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), [sym("+"), sym("outp"), [sym("+"), sym("pos"), sym("k")]]],
                    0n,
                    [
                      sym("trunc"),
                      sym("i8"),
                      [
                        sym("xor"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [
                            sym("load"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("+"), sym("inp"), [sym("+"), sym("pos"), sym("k")]]],
                            0n
                          ]
                        ],
                        [sym("zext"), sym("i8"), [sym("load"), sym("i8"), sym("ks"), sym("k")]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [sym("set!"), sym("pos"), sym("ilen")]
              ]
            ]
          ],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("ks"), 64n]
        ]
      ]
    ]
  ];
}

/** Fast constant-time 5x26-bit Poly1305 (Donna layout) for RFC 8439 AEAD MAC. */
// local
function xaAirRtW1dAeadPoly1305(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_poly1305_blk",
      [[sym("st"), sym("ptr")], [sym("bp"), sym("i64")], [sym("hibit"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("t0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 0n]]],
          [sym("t1"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 4n]]],
          [sym("t2"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 8n]]],
          [sym("t3"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 12n]]],
          [
            sym("h0"),
            sym("i64"),
            [sym("+"), [sym("load"), sym("i64"), sym("st"), 0n], [sym("and"), sym("t0"), 67108863n]]
          ],
          [
            sym("h1"),
            sym("i64"),
            [
              sym("+"),
              [sym("load"), sym("i64"), sym("st"), 8n],
              [sym("and"), [sym("or"), [sym("shr"), sym("t0"), 26n], [sym("shl"), sym("t1"), 6n]], 67108863n]
            ]
          ],
          [
            sym("h2"),
            sym("i64"),
            [
              sym("+"),
              [sym("load"), sym("i64"), sym("st"), 16n],
              [sym("and"), [sym("or"), [sym("shr"), sym("t1"), 20n], [sym("shl"), sym("t2"), 12n]], 67108863n]
            ]
          ],
          [
            sym("h3"),
            sym("i64"),
            [
              sym("+"),
              [sym("load"), sym("i64"), sym("st"), 24n],
              [sym("and"), [sym("or"), [sym("shr"), sym("t2"), 14n], [sym("shl"), sym("t3"), 18n]], 67108863n]
            ]
          ],
          [
            sym("h4"),
            sym("i64"),
            [
              sym("+"),
              [sym("load"), sym("i64"), sym("st"), 32n],
              [sym("or"), [sym("shr"), sym("t3"), 8n], sym("hibit")]
            ]
          ],
          [sym("r0"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 40n]],
          [sym("r1"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 48n]],
          [sym("r2"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 56n]],
          [sym("r3"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 64n]],
          [sym("r4"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 72n]],
          [sym("s1"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 80n]],
          [sym("s2"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 88n]],
          [sym("s3"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 96n]],
          [sym("s4"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 104n]],
          [
            sym("d0"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("*"), sym("h0"), sym("r0")], [sym("*"), sym("h1"), sym("s4")]],
              [
                sym("+"),
                [sym("+"), [sym("*"), sym("h2"), sym("s3")], [sym("*"), sym("h3"), sym("s2")]],
                [sym("*"), sym("h4"), sym("s1")]
              ]
            ]
          ],
          [
            sym("d1"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("*"), sym("h0"), sym("r1")], [sym("*"), sym("h1"), sym("r0")]],
              [
                sym("+"),
                [sym("+"), [sym("*"), sym("h2"), sym("s4")], [sym("*"), sym("h3"), sym("s3")]],
                [sym("*"), sym("h4"), sym("s2")]
              ]
            ]
          ],
          [
            sym("d2"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("*"), sym("h0"), sym("r2")], [sym("*"), sym("h1"), sym("r1")]],
              [
                sym("+"),
                [sym("+"), [sym("*"), sym("h2"), sym("r0")], [sym("*"), sym("h3"), sym("s4")]],
                [sym("*"), sym("h4"), sym("s3")]
              ]
            ]
          ],
          [
            sym("d3"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("*"), sym("h0"), sym("r3")], [sym("*"), sym("h1"), sym("r2")]],
              [
                sym("+"),
                [sym("+"), [sym("*"), sym("h2"), sym("r1")], [sym("*"), sym("h3"), sym("r0")]],
                [sym("*"), sym("h4"), sym("s4")]
              ]
            ]
          ],
          [
            sym("d4"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), [sym("*"), sym("h0"), sym("r4")], [sym("*"), sym("h1"), sym("r3")]],
              [
                sym("+"),
                [sym("+"), [sym("*"), sym("h2"), sym("r2")], [sym("*"), sym("h3"), sym("r1")]],
                [sym("*"), sym("h4"), sym("r0")]
              ]
            ]
          ],
          [sym("c"), sym("i64"), [sym("shr"), sym("d0"), 26n]]
        ],
        [sym("set!"), sym("h0"), [sym("and"), sym("d0"), 67108863n]],
        [sym("set!"), sym("d1"), [sym("+"), sym("d1"), sym("c")]],
        [sym("set!"), sym("c"), [sym("shr"), sym("d1"), 26n]],
        [sym("set!"), sym("h1"), [sym("and"), sym("d1"), 67108863n]],
        [sym("set!"), sym("d2"), [sym("+"), sym("d2"), sym("c")]],
        [sym("set!"), sym("c"), [sym("shr"), sym("d2"), 26n]],
        [sym("set!"), sym("h2"), [sym("and"), sym("d2"), 67108863n]],
        [sym("set!"), sym("d3"), [sym("+"), sym("d3"), sym("c")]],
        [sym("set!"), sym("c"), [sym("shr"), sym("d3"), 26n]],
        [sym("set!"), sym("h3"), [sym("and"), sym("d3"), 67108863n]],
        [sym("set!"), sym("d4"), [sym("+"), sym("d4"), sym("c")]],
        [sym("set!"), sym("c"), [sym("shr"), sym("d4"), 26n]],
        [sym("set!"), sym("h4"), [sym("and"), sym("d4"), 67108863n]],
        [sym("set!"), sym("h0"), [sym("+"), sym("h0"), [sym("*"), sym("c"), 5n]]],
        [sym("set!"), sym("c"), [sym("shr"), sym("h0"), 26n]],
        [sym("set!"), sym("h0"), [sym("and"), sym("h0"), 67108863n]],
        [sym("set!"), sym("h1"), [sym("+"), sym("h1"), sym("c")]],
        [sym("store"), sym("i64"), sym("st"), 0n, sym("h0")],
        [sym("store"), sym("i64"), sym("st"), 8n, sym("h1")],
        [sym("store"), sym("i64"), sym("st"), 16n, sym("h2")],
        [sym("store"), sym("i64"), sym("st"), 24n, sym("h3")],
        [sym("store"), sym("i64"), sym("st"), 32n, sym("h4")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_poly1305_padded",
      [[sym("st"), sym("ptr")], [sym("bp"), sym("i64")], [sym("blen"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("pos"), sym("i64"), 0n], [sym("tmp"), sym("ptr"), [sym("alloca"), 16n]]],
        [
          sym("while"),
          [sym("<="), [sym("+"), sym("pos"), 16n], sym("blen")],
          [sym("call-void"), "rt_w1d_poly1305_blk", sym("st"), [sym("+"), sym("bp"), sym("pos")], 16777216n],
          [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16n]]
        ],
        [
          sym("if"),
          [sym("<"), sym("pos"), sym("blen")],
          [
            sym("let"),
            [[sym("rem"), sym("i64"), [sym("-"), sym("blen"), sym("pos")]]],
            [sym("store"), sym("i64"), sym("tmp"), 0n, 0n],
            [sym("store"), sym("i64"), sym("tmp"), 8n, 0n],
            [sym("memcpy"), sym("tmp"), [sym("i64->ptr"), [sym("+"), sym("bp"), sym("pos")]], sym("rem")],
            [sym("call-void"), "rt_w1d_poly1305_blk", sym("st"), [sym("ptr->i64"), sym("tmp")], 16777216n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_poly1305_aead",
      [
        [sym("otk"), sym("ptr")],
        [sym("ap"), sym("i64")],
        [sym("alen"), sym("i64")],
        [sym("cp"), sym("i64")],
        [sym("clen"), sym("i64")],
        [sym("tagp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 128n]],
          [sym("lb"), sym("ptr"), [sym("alloca"), 16n]],
          [
            sym("t0"),
            sym("i64"),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 0n]], 268435455n]
          ],
          [
            sym("t1"),
            sym("i64"),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 4n]], 268435452n]
          ],
          [
            sym("t2"),
            sym("i64"),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 8n]], 268435452n]
          ],
          [
            sym("t3"),
            sym("i64"),
            [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 12n]], 268435452n]
          ],
          [sym("r0"), sym("i64"), [sym("and"), sym("t0"), 67108863n]],
          [
            sym("r1"),
            sym("i64"),
            [sym("and"), [sym("or"), [sym("shr"), sym("t0"), 26n], [sym("shl"), sym("t1"), 6n]], 67108863n]
          ],
          [
            sym("r2"),
            sym("i64"),
            [sym("and"), [sym("or"), [sym("shr"), sym("t1"), 20n], [sym("shl"), sym("t2"), 12n]], 67108863n]
          ],
          [
            sym("r3"),
            sym("i64"),
            [sym("and"), [sym("or"), [sym("shr"), sym("t2"), 14n], [sym("shl"), sym("t3"), 18n]], 67108863n]
          ],
          [sym("r4"), sym("i64"), [sym("shr"), sym("t3"), 8n]]
        ],
        [sym("store"), sym("i64"), sym("st"), 0n, 0n],
        [sym("store"), sym("i64"), sym("st"), 8n, 0n],
        [sym("store"), sym("i64"), sym("st"), 16n, 0n],
        [sym("store"), sym("i64"), sym("st"), 24n, 0n],
        [sym("store"), sym("i64"), sym("st"), 32n, 0n],
        [sym("store"), sym("i64"), sym("st"), 40n, sym("r0")],
        [sym("store"), sym("i64"), sym("st"), 48n, sym("r1")],
        [sym("store"), sym("i64"), sym("st"), 56n, sym("r2")],
        [sym("store"), sym("i64"), sym("st"), 64n, sym("r3")],
        [sym("store"), sym("i64"), sym("st"), 72n, sym("r4")],
        [sym("store"), sym("i64"), sym("st"), 80n, [sym("*"), sym("r1"), 5n]],
        [sym("store"), sym("i64"), sym("st"), 88n, [sym("*"), sym("r2"), 5n]],
        [sym("store"), sym("i64"), sym("st"), 96n, [sym("*"), sym("r3"), 5n]],
        [sym("store"), sym("i64"), sym("st"), 104n, [sym("*"), sym("r4"), 5n]],
        [sym("call-void"), "rt_w1d_poly1305_padded", sym("st"), sym("ap"), sym("alen")],
        [sym("call-void"), "rt_w1d_poly1305_padded", sym("st"), sym("cp"), sym("clen")],
        [sym("store"), sym("i64"), sym("lb"), 0n, sym("alen")],
        [sym("store"), sym("i64"), sym("lb"), 8n, sym("clen")],
        [sym("call-void"), "rt_w1d_poly1305_blk", sym("st"), [sym("ptr->i64"), sym("lb")], 16777216n],
        [
          sym("let*"),
          [
            [sym("h0"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
            [sym("h1"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8n]],
            [sym("h2"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16n]],
            [sym("h3"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24n]],
            [sym("h4"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32n]],
            [sym("c"), sym("i64"), [sym("shr"), sym("h1"), 26n]]
          ],
          [sym("set!"), sym("h1"), [sym("and"), sym("h1"), 67108863n]],
          [sym("set!"), sym("h2"), [sym("+"), sym("h2"), sym("c")]],
          [sym("set!"), sym("c"), [sym("shr"), sym("h2"), 26n]],
          [sym("set!"), sym("h2"), [sym("and"), sym("h2"), 67108863n]],
          [sym("set!"), sym("h3"), [sym("+"), sym("h3"), sym("c")]],
          [sym("set!"), sym("c"), [sym("shr"), sym("h3"), 26n]],
          [sym("set!"), sym("h3"), [sym("and"), sym("h3"), 67108863n]],
          [sym("set!"), sym("h4"), [sym("+"), sym("h4"), sym("c")]],
          [sym("set!"), sym("c"), [sym("shr"), sym("h4"), 26n]],
          [sym("set!"), sym("h4"), [sym("and"), sym("h4"), 67108863n]],
          [sym("set!"), sym("h0"), [sym("+"), sym("h0"), [sym("*"), sym("c"), 5n]]],
          [sym("set!"), sym("c"), [sym("shr"), sym("h0"), 26n]],
          [sym("set!"), sym("h0"), [sym("and"), sym("h0"), 67108863n]],
          [sym("set!"), sym("h1"), [sym("+"), sym("h1"), sym("c")]],
          [
            sym("let*"),
            [
              [sym("g0"), sym("i64"), [sym("+"), sym("h0"), 5n]],
              [sym("gc"), sym("i64"), [sym("shr"), sym("g0"), 26n]],
              [sym("g1"), sym("i64"), [sym("+"), sym("h1"), sym("gc")]],
              [sym("gc1"), sym("i64"), [sym("shr"), sym("g1"), 26n]],
              [sym("g2"), sym("i64"), [sym("+"), sym("h2"), sym("gc1")]],
              [sym("gc2"), sym("i64"), [sym("shr"), sym("g2"), 26n]],
              [sym("g3"), sym("i64"), [sym("+"), sym("h3"), sym("gc2")]],
              [sym("gc3"), sym("i64"), [sym("shr"), sym("g3"), 26n]],
              [sym("g4"), sym("i64"), [sym("-"), [sym("+"), sym("h4"), sym("gc3")], 67108864n]],
              [sym("mask"), sym("i64"), [sym("-"), [sym("shr"), sym("g4"), 63n], 1n]],
              [sym("nmask"), sym("i64"), [sym("xor"), sym("mask"), -1n]]
            ],
            [
              sym("set!"),
              sym("h0"),
              [
                sym("or"),
                [sym("and"), sym("h0"), sym("nmask")],
                [sym("and"), sym("g0"), [sym("and"), sym("mask"), 67108863n]]
              ]
            ],
            [
              sym("set!"),
              sym("h1"),
              [
                sym("or"),
                [sym("and"), sym("h1"), sym("nmask")],
                [sym("and"), sym("g1"), [sym("and"), sym("mask"), 67108863n]]
              ]
            ],
            [
              sym("set!"),
              sym("h2"),
              [
                sym("or"),
                [sym("and"), sym("h2"), sym("nmask")],
                [sym("and"), sym("g2"), [sym("and"), sym("mask"), 67108863n]]
              ]
            ],
            [
              sym("set!"),
              sym("h3"),
              [
                sym("or"),
                [sym("and"), sym("h3"), sym("nmask")],
                [sym("and"), sym("g3"), [sym("and"), sym("mask"), 67108863n]]
              ]
            ],
            [
              sym("set!"),
              sym("h4"),
              [sym("or"), [sym("and"), sym("h4"), sym("nmask")], [sym("and"), sym("g4"), sym("mask")]]
            ],
            [
              sym("let*"),
              [
                [
                  sym("f0"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("and"), [sym("or"), sym("h0"), [sym("shl"), sym("h1"), 26n]], 4294967295n],
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 16n]]
                  ]
                ],
                [
                  sym("f1"),
                  sym("i64"),
                  [
                    sym("+"),
                    [
                      sym("+"),
                      [sym("and"), [sym("or"), [sym("shr"), sym("h1"), 6n], [sym("shl"), sym("h2"), 20n]], 4294967295n],
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 20n]]
                    ],
                    [sym("shr"), sym("f0"), 32n]
                  ]
                ],
                [
                  sym("f2"),
                  sym("i64"),
                  [
                    sym("+"),
                    [
                      sym("+"),
                      [sym("and"), [sym("or"), [sym("shr"), sym("h2"), 12n], [sym("shl"), sym("h3"), 14n]], 4294967295n],
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 24n]]
                    ],
                    [sym("shr"), sym("f1"), 32n]
                  ]
                ],
                [
                  sym("f3"),
                  sym("i64"),
                  [
                    sym("+"),
                    [
                      sym("+"),
                      [sym("and"), [sym("or"), [sym("shr"), sym("h3"), 18n], [sym("shl"), sym("h4"), 8n]], 4294967295n],
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("otk"), 28n]]
                    ],
                    [sym("shr"), sym("f2"), 32n]
                  ]
                ],
                [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tagp")]]
              ],
              [sym("store"), sym("i32"), sym("tp"), 0n, [sym("trunc"), sym("i32"), sym("f0")]],
              [sym("store"), sym("i32"), sym("tp"), 4n, [sym("trunc"), sym("i32"), sym("f1")]],
              [sym("store"), sym("i32"), sym("tp"), 8n, [sym("trunc"), sym("i32"), sym("f2")]],
              [sym("store"), sym("i32"), sym("tp"), 12n, [sym("trunc"), sym("i32"), sym("f3")]]
            ]
          ],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 128n],
          [sym("call-void"), "rt_w1d_aead_zero_buf", sym("lb"), 16n]
        ]
      ]
    ]
  ];
}

/** Lazy HW capability fetch, CT tag compare, GCM dispatch, and AES-128 ECB builtin entrypoint. */
// local
function xaAirRtW1dAeadAesDispatch(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_aead_hw_flags",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_aead_hw_flags"]]]],
          [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0n]]
        ],
        [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), sym("f")]],
        [
          sym("let"),
          [[sym("v"), sym("i64"), [sym("call"), "rt_aead_hw_probe", 0n]]],
          [sym("store"), sym("i64"), sym("p"), 0n, sym("v")],
          [sym("ret"), sym("v")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aead_tag_eq",
      [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("a")]],
          [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("b")]],
          [
            sym("d"),
            sym("i64"),
            [
              sym("or"),
              [sym("xor"), [sym("load"), sym("i64"), sym("pa"), 0n], [sym("load"), sym("i64"), sym("pb"), 0n]],
              [sym("xor"), [sym("load"), sym("i64"), sym("pa"), 8n], [sym("load"), sym("i64"), sym("pb"), 8n]]
            ]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("=="), sym("d"), 0n], 1n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes_gcm_dispatch",
      [[sym("ctx"), sym("ptr")], [sym("nr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), sym("ctx"), 72n, [sym("call"), "rt_w1d_aead_hw_flags"]],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("ctx"), 72n], 2n], 0n],
        [
          sym("if"),
          [sym("=="), sym("nr"), 14n],
          [sym("ret"), [sym("call"), "rt_aead_aes256_gcm_hw", [sym("ptr->i64"), sym("ctx")]]],
          [sym("ret"), [sym("call"), "rt_aead_aes128_gcm_hw", [sym("ptr->i64"), sym("ctx")]]]
        ]
      ],
      [sym("ret"), [sym("call"), "rt_w1d_aes_gcm_sw", sym("ctx"), sym("nr")]]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes128_ecb_block",
      [[sym("key"), sym("val")], [sym("blk"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("blk")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wb"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n], 16n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2n]], 8n], 16n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_blk"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", 1n]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 16n]],
            [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n]],
            [sym("bp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("blk")], 2n], 16n]],
            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
            [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("fl"), 2n], 0n],
            [
              sym("let"),
              [[sym("ctx"), sym("ptr"), [sym("alloca"), 40n]]],
              [sym("store"), sym("i64"), sym("ctx"), 0n, sym("kp")],
              [sym("store"), sym("i64"), sym("ctx"), 8n, sym("bp")],
              [sym("store"), sym("i64"), sym("ctx"), 16n, sym("op")],
              [sym("store"), sym("i64"), sym("ctx"), 24n, 0n],
              [sym("store"), sym("i64"), sym("ctx"), 32n, 0n],
              [
                sym("let"),
                [[sym("rc"), sym("i64"), [sym("call"), "rt_aead_aes128_ecb_hw", [sym("ptr->i64"), sym("ctx")]]]],
                [sym("set!"), sym("rc"), sym("rc")]
              ]
            ],
            [
              sym("let"),
              [[sym("rk"), sym("ptr"), [sym("alloca"), 176n]]],
              [sym("call-void"), "rt_w1d_aes128_expand_sw", sym("kp"), sym("rk")],
              [sym("call-void"), "rt_w1d_aes_enc_sw", sym("rk"), 10n, sym("bp"), sym("op")],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("rk"), 176n]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** AES-128/256-GCM seal/open shared helpers and strict-12-byte plus SP 800-38D §7.1 arbitrary-IV entrypoints. */
// local
function xaAirRtW1dAeadAesBuiltins(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_aes_gcm_seal_k",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("pt"), sym("val")],
        [sym("klen"), sym("i64")],
        [sym("anyiv"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
          [sym("wp"), sym("i64"), [sym("val->i64"), sym("pt")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wn"), 7n], 2n],
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("wa"), 7n], 2n],
                [sym("!="), [sym("and"), sym("wp"), 7n], 2n]
              ]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n],
            sym("klen")
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("nlen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("anyiv"), 0n],
            [
              sym("if"),
              [sym("!="), sym("nlen"), 12n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("nlen"), 1n], [sym(">"), sym("nlen"), 268435456n]],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                [sym("ret"), [null]]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("alen"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]
              ],
              [
                sym("plen"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2n]], 8n]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("plen"), 68719476704n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [sym("+"), 1n, [sym("shr"), [sym("+"), sym("nlen"), [sym("+"), sym("alen"), sym("plen")]], 4n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("plen"), 16n]]],
                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                [sym("ctx"), sym("ptr"), [sym("alloca"), 112n]]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ctx"),
                0n,
                [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ctx"),
                8n,
                [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2n], 16n]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("ctx"),
                16n,
                [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2n], 16n]
              ],
              [sym("store"), sym("i64"), sym("ctx"), 24n, sym("alen")],
              [
                sym("store"),
                sym("i64"),
                sym("ctx"),
                32n,
                [sym("+"), [sym("-"), [sym("val->i64"), sym("pt")], 2n], 16n]
              ],
              [sym("store"), sym("i64"), sym("ctx"), 40n, sym("plen")],
              [sym("store"), sym("i64"), sym("ctx"), 48n, sym("op")],
              [sym("store"), sym("i64"), sym("ctx"), 56n, [sym("+"), sym("op"), sym("plen")]],
              [sym("store"), sym("i64"), sym("ctx"), 64n, 0n],
              [sym("store"), sym("i64"), sym("ctx"), 80n, sym("nlen")],
              [sym("store"), sym("i64"), sym("ctx"), 88n, 0n],
              [sym("store"), sym("i64"), sym("ctx"), 96n, 0n],
              [sym("store"), sym("i64"), sym("ctx"), 104n, 0n],
              [
                sym("if"),
                [
                  sym("=="),
                  [
                    sym("call"),
                    "rt_w1d_aes_gcm_dispatch",
                    sym("ctx"),
                    [sym("if"), [sym("=="), sym("klen"), 32n], 14n, 10n]
                  ],
                  1n
                ],
                [sym("ret"), sym("out")],
                [sym("ret"), [null]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_aes_gcm_open_k",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("ct"), sym("val")],
        [sym("klen"), sym("i64")],
        [sym("anyiv"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("ct")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wn"), 7n], 2n],
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("wa"), 7n], 2n],
                [sym("!="), [sym("and"), sym("wc"), 7n], 2n]
              ]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n],
            sym("klen")
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("nlen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("anyiv"), 0n],
            [
              sym("if"),
              [sym("!="), sym("nlen"), 12n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("nlen"), 1n], [sym(">"), sym("nlen"), 268435456n]],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
                [sym("ret"), [null]]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("alen"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]
              ],
              [
                sym("clen0"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2n]], 8n]
              ]
            ],
            [sym("if"), [sym("<"), sym("clen0"), 16n], [sym("ret"), [null]]],
            [sym("if"), [sym(">"), sym("clen0"), 68719476720n], [sym("ret"), [null]]],
            [
              sym("let"),
              [[sym("clen"), sym("i64"), [sym("-"), sym("clen0"), 16n]]],
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [
                  sym("call-void"),
                  "rt_w1d_sb_charge",
                  [sym("+"), 1n, [sym("shr"), [sym("+"), sym("nlen"), [sym("+"), sym("alen"), sym("clen")]], 4n]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("clen")]],
                  [sym("cp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("ct")], 2n], 16n]],
                  [sym("ctx"), sym("ptr"), [sym("alloca"), 112n]]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("ctx"),
                  0n,
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("ctx"),
                  8n,
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2n], 16n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("ctx"),
                  16n,
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2n], 16n]
                ],
                [sym("store"), sym("i64"), sym("ctx"), 24n, sym("alen")],
                [sym("store"), sym("i64"), sym("ctx"), 32n, sym("cp")],
                [sym("store"), sym("i64"), sym("ctx"), 40n, sym("clen")],
                [
                  sym("store"),
                  sym("i64"),
                  sym("ctx"),
                  48n,
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]
                ],
                [sym("store"), sym("i64"), sym("ctx"), 56n, [sym("+"), sym("cp"), sym("clen")]],
                [sym("store"), sym("i64"), sym("ctx"), 64n, 1n],
                [sym("store"), sym("i64"), sym("ctx"), 80n, sym("nlen")],
                [sym("store"), sym("i64"), sym("ctx"), 88n, 0n],
                [sym("store"), sym("i64"), sym("ctx"), 96n, 0n],
                [sym("store"), sym("i64"), sym("ctx"), 104n, 0n],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [
                      sym("call"),
                      "rt_w1d_aes_gcm_dispatch",
                      sym("ctx"),
                      [sym("if"), [sym("=="), sym("klen"), 32n], 14n, 10n]
                    ],
                    1n
                  ],
                  [sym("ret"), sym("out")],
                  [sym("ret"), [null]]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes128_gcm_seal",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("pt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_gcm_seal_k", sym("key"), sym("nonce"), sym("aad"), sym("pt"), 16n, 0n]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes128_gcm_open",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("ct"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_gcm_open_k", sym("key"), sym("nonce"), sym("aad"), sym("ct"), 16n, 0n]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes256_gcm_seal",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("pt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_gcm_seal_k", sym("key"), sym("nonce"), sym("aad"), sym("pt"), 32n, 0n]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes256_gcm_open",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("ct"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_gcm_open_k", sym("key"), sym("nonce"), sym("aad"), sym("ct"), 32n, 0n]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes128_gcm_seal_iv",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("pt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_gcm_seal_k", sym("key"), sym("nonce"), sym("aad"), sym("pt"), 16n, 1n]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes128_gcm_open_iv",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("ct"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_gcm_open_k", sym("key"), sym("nonce"), sym("aad"), sym("ct"), 16n, 1n]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes256_gcm_seal_iv",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("pt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_gcm_seal_k", sym("key"), sym("nonce"), sym("aad"), sym("pt"), 32n, 1n]
    ],
    [
      sym("routine"),
      "rt_b_bytes_aes256_gcm_open_iv",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("ct"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_aes_gcm_open_k", sym("key"), sym("nonce"), sym("aad"), sym("ct"), 32n, 1n]
    ]
  ];
}

/** ChaCha20-Poly1305 hardware-leaf adapter and seal/open builtin entrypoints. */
// local
function xaAirRtW1dAeadCcBuiltins(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_cc_aead_hw",
      [
        [sym("ctx"), sym("ptr")],
        [sym("inp"), sym("i64")],
        [sym("ilen"), sym("i64")],
        [sym("outp"), sym("i64")],
        [sym("isdec"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), sym("ctx"), 32n, sym("inp")],
      [sym("store"), sym("i64"), sym("ctx"), 40n, sym("ilen")],
      [sym("store"), sym("i64"), sym("ctx"), 48n, sym("outp")],
      [
        sym("store"),
        sym("i64"),
        sym("ctx"),
        56n,
        [
          sym("if"),
          [sym("=="), sym("isdec"), 0n],
          [sym("+"), sym("outp"), sym("ilen")],
          [sym("+"), sym("inp"), sym("ilen")]
        ]
      ],
      [sym("store"), sym("i64"), sym("ctx"), 64n, sym("isdec")],
      [sym("store"), sym("i64"), sym("ctx"), 72n, 0n],
      [
        sym("let"),
        [[sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]], [sym("rc"), sym("i64"), -1n]],
        [sym("store"), sym("i64"), sym("ctx"), 80n, sym("fl")],
        [
          sym("if"),
          [sym("and"), [sym("!="), [sym("and"), sym("fl"), 16n], 0n], [sym(">"), sym("ilen"), 512n]],
          [sym("set!"), sym("rc"), [sym("call"), "rt_aead_chacha20_avx512", [sym("ptr->i64"), sym("ctx")]]]
        ],
        [
          sym("if"),
          [sym("<"), sym("rc"), 0n],
          [sym("set!"), sym("rc"), [sym("call"), "rt_aead_chacha20_avx2", [sym("ptr->i64"), sym("ctx")]]]
        ],
        [sym("ret"), sym("rc")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_cc_ctx_init",
      [
        [sym("ctx"), sym("ptr")],
        [sym("kp"), sym("i64")],
        [sym("np"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("alen"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), sym("ctx"), 0n, sym("kp")],
      [sym("store"), sym("i64"), sym("ctx"), 8n, sym("np")],
      [sym("store"), sym("i64"), sym("ctx"), 16n, sym("ap")],
      [sym("store"), sym("i64"), sym("ctx"), 24n, sym("alen")]
    ],
    [
      sym("routine"),
      "rt_b_bytes_chacha20_poly1305_seal",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("pt"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
          [sym("wp"), sym("i64"), [sym("val->i64"), sym("pt")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wn"), 7n], 2n],
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("wa"), 7n], 2n],
                [sym("!="), [sym("and"), sym("wp"), 7n], 2n]
              ]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n], 32n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2n]], 8n], 12n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("alen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]
            ],
            [
              sym("plen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("plen"), 274877906880n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_too_long"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [sym("+"), 1n, [sym("shr"), [sym("+"), sym("alen"), sym("plen")], 5n]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("plen"), 16n]]],
              [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n]],
              [sym("np"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2n], 16n]],
              [sym("ap"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2n], 16n]],
              [sym("pp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("pt")], 2n], 16n]],
              [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
              [sym("otk"), sym("ptr"), [sym("alloca"), 64n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("call"), "rt_w1d_aead_hw_flags"], 68n], 0n],
              [
                sym("let"),
                [[sym("ctx"), sym("ptr"), [sym("alloca"), 88n]]],
                [sym("call-void"), "rt_w1d_cc_ctx_init", sym("ctx"), sym("kp"), sym("np"), sym("ap"), sym("alen")],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("pp"), sym("plen"), sym("op"), 0n],
                    1n
                  ],
                  [sym("ret"), sym("out")],
                  [sym("ret"), [null]]
                ]
              ]
            ],
            [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0n, sym("otk")],
            [
              sym("if"),
              [sym(">"), sym("plen"), 0n],
              [
                sym("call-void"),
                "rt_w1d_chacha20_xor_sw",
                sym("kp"),
                sym("np"),
                1n,
                sym("pp"),
                sym("plen"),
                sym("op")
              ]
            ],
            [
              sym("call-void"),
              "rt_w1d_poly1305_aead",
              sym("otk"),
              sym("ap"),
              sym("alen"),
              sym("op"),
              sym("plen"),
              [sym("+"), sym("op"), sym("plen")]
            ],
            [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64n],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_chacha20_poly1305_open",
      [
        [sym("key"), sym("val")],
        [sym("nonce"), sym("val")],
        [sym("aad"), sym("val")],
        [sym("ct"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("nonce")]],
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("aad")]],
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("ct")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wn"), 7n], 2n],
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("wa"), 7n], 2n],
                [sym("!="), [sym("and"), sym("wc"), 7n], 2n]
              ]
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n], 32n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_key"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wn"), 2n]], 8n], 12n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_aead_bad_nonce"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("alen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]
            ],
            [
              sym("clen0"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2n]], 8n]
            ]
          ],
          [sym("if"), [sym("<"), sym("clen0"), 16n], [sym("ret"), [null]]],
          [sym("if"), [sym(">"), sym("clen0"), 274877906896n], [sym("ret"), [null]]],
          [
            sym("let"),
            [[sym("clen"), sym("i64"), [sym("-"), sym("clen0"), 16n]]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [sym("+"), 1n, [sym("shr"), [sym("+"), sym("alen"), sym("clen")], 5n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("clen")]],
                [sym("kp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("key")], 2n], 16n]],
                [sym("np"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nonce")], 2n], 16n]],
                [sym("ap"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("aad")], 2n], 16n]],
                [sym("cp"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("ct")], 2n], 16n]],
                [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                [sym("otk"), sym("ptr"), [sym("alloca"), 64n]],
                [sym("tag"), sym("ptr"), [sym("alloca"), 16n]]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("call"), "rt_w1d_aead_hw_flags"], 68n], 0n],
                [
                  sym("let"),
                  [[sym("ctx"), sym("ptr"), [sym("alloca"), 88n]]],
                  [sym("call-void"), "rt_w1d_cc_ctx_init", sym("ctx"), sym("kp"), sym("np"), sym("ap"), sym("alen")],
                  [
                    sym("if"),
                    [
                      sym("=="),
                      [sym("call"), "rt_w1d_cc_aead_hw", sym("ctx"), sym("cp"), sym("clen"), sym("op"), 1n],
                      1n
                    ],
                    [sym("ret"), sym("out")],
                    [sym("ret"), [null]]
                  ]
                ]
              ],
              [sym("call-void"), "rt_w1d_chacha20_block_sw", sym("kp"), sym("np"), 0n, sym("otk")],
              [
                sym("call-void"),
                "rt_w1d_poly1305_aead",
                sym("otk"),
                sym("ap"),
                sym("alen"),
                sym("cp"),
                sym("clen"),
                [sym("ptr->i64"), sym("tag")]
              ],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("otk"), 64n],
              [
                sym("if"),
                [
                  sym("!="),
                  [
                    sym("call"),
                    "rt_w1d_aead_tag_eq",
                    [sym("ptr->i64"), sym("tag")],
                    [sym("+"), sym("cp"), sym("clen")]
                  ],
                  1n
                ],
                [sym("progn"), [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16n], [sym("ret"), [null]]]
              ],
              [sym("call-void"), "rt_w1d_aead_zero_buf", sym("tag"), 16n],
              [
                sym("if"),
                [sym(">"), sym("clen"), 0n],
                [
                  sym("call-void"),
                  "rt_w1d_chacha20_xor_sw",
                  sym("kp"),
                  sym("np"),
                  1n,
                  sym("cp"),
                  sym("clen"),
                  sym("op")
                ]
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** FIPS 202 iota round constants RC[0..23] as (low32 high32) halves, so Stage-0 never builds a 64-bit literal. */
export function xaAirRtW1dKkRcHalves(): unknown {
  return [
    [1n, 0n],
    [32898n, 0n],
    [32906n, 2147483648n],
    [2147516416n, 2147483648n],
    [32907n, 0n],
    [2147483649n, 0n],
    [2147516545n, 2147483648n],
    [32777n, 2147483648n],
    [138n, 0n],
    [136n, 0n],
    [2147516425n, 0n],
    [2147483658n, 0n],
    [2147516555n, 0n],
    [139n, 2147483648n],
    [32905n, 2147483648n],
    [32771n, 2147483648n],
    [32770n, 2147483648n],
    [128n, 2147483648n],
    [32778n, 0n],
    [2147483658n, 2147483648n],
    [2147516545n, 2147483648n],
    [32896n, 2147483648n],
    [2147483649n, 0n],
    [2147516424n, 2147483648n]
  ];
}

/** Append the 4 little-endian bytes of the 32-bit word w to the reversed byte list acc. */
export function xaAirRtW1dKkU32Rev(w: unknown, acc: unknown): unknown {
  return cons(
    ((w >> 24n) & 255n),
    cons(((w >> 16n) & 255n), cons(((w >> 8n) & 255n), cons((w & 255n), acc)))
  );
}

/** Flatten (low high) round-constant halves into the little-endian byte list of the `rt_d_keccak_rc` table. */
export function xaAirRtW1dKkRcBytes(hs: unknown, acc: unknown): unknown {
  if ((hs === null)) {
    return reverse(acc);
  } else {
    return xaAirRtW1dKkRcBytes(tail(hs), xaAirRtW1dKkU32Rev(nth(1n, head(hs)), xaAirRtW1dKkU32Rev(head(head(hs)), acc)));
  }
}

/** Keccak rho rotation offsets for lane i = x + 5y. */
export function xaAirRtW1dKkRho(): unknown {
  return [
    0n,
    1n,
    62n,
    28n,
    27n,
    36n,
    44n,
    6n,
    55n,
    20n,
    3n,
    10n,
    43n,
    25n,
    39n,
    41n,
    45n,
    15n,
    21n,
    8n,
    18n,
    2n,
    61n,
    56n,
    14n
  ];
}

/** Local variable symbol `<p><i>` of the generated permutation. */
export function xaAirRtW1dKkV(p: unknown, i: unknown): unknown {
  return stringToSymbol((p + al_str(i)));
}

/** 64-bit left rotation of variable v by n (0..63) in the shl/shr/or idiom the backends fuse into one rotate. */
export function xaAirRtW1dKkRotl(v: unknown, n: unknown): unknown {
  if ((n === 0n)) {
    return v;
  } else {
    return [sym("or"), [sym("shl"), v, n], [sym("shr"), v, (64n - n)]];
  }
}

/** Lane loads `(kaI i64 (load i64 st 8I))` for I in i..24, appended to the reversed list acc. */
export function xaAirRtW1dKkLoads(i: unknown, acc: unknown): unknown {
  if ((i >= 25n)) {
    return reverse(acc);
  } else {
    return xaAirRtW1dKkLoads((i + 1n), cons([xaAirRtW1dKkV("ka", i), sym("i64"), [sym("load"), sym("i64"), sym("st"), (8n * i)]], acc));
  }
}

/** Lane stores `(store i64 st 8I kaI)` for I in i..24. */
export function xaAirRtW1dKkStores(i: unknown, acc: unknown): unknown {
  if ((i >= 25n)) {
    return reverse(acc);
  } else {
    return xaAirRtW1dKkStores((i + 1n), cons([sym("store"), sym("i64"), sym("st"), (8n * i), xaAirRtW1dKkV("ka", i)], acc));
  }
}

/** Theta bindings: column parities kcX, then kdX = kc(X-1) ^ rotl(kc(X+1), 1), for X in x..4. */
export function xaAirRtW1dKkTheta(x: unknown, cs: unknown, ds: unknown): unknown {
  if ((x >= 5n)) {
    return xaAppendFast(reverse(cs), reverse(ds));
  } else {
    const col = [
      sym("xor"),
      xaAirRtW1dKkV("ka", x),
      xaAirRtW1dKkV("ka", (x + 5n)),
      xaAirRtW1dKkV("ka", (x + 10n)),
      xaAirRtW1dKkV("ka", (x + 15n)),
      xaAirRtW1dKkV("ka", (x + 20n))
    ];
    const dx = [
      sym("xor"),
      xaAirRtW1dKkV("kc", al_mod((x + 4n), 5n)),
      xaAirRtW1dKkRotl(xaAirRtW1dKkV("kc", al_mod((x + 1n), 5n)), 1n)
    ];
    return xaAirRtW1dKkTheta((x + 1n), cons([xaAirRtW1dKkV("kc", x), sym("i64"), col], cs), cons([xaAirRtW1dKkV("kd", x), sym("i64"), dx], ds));
  }
}

/** Theta-apply plus rho and pi bindings: keI = kaI ^ kdX, then kbJ = rotl(keI, rho[I]) at J = y + 5((2x + 3y) mod 5). */
export function xaAirRtW1dKkRhopi(i: unknown, rho: unknown, acc: unknown): unknown {
  if ((i >= 25n)) {
    return reverse(acc);
  } else {
    const x = al_mod(i, 5n);
    const y = al_wrap(al_div((i - x), 5n));
    const dst = (y + (5n * al_mod(((2n * x) + (3n * y)), 5n)));
    const e = xaAirRtW1dKkV("ke", i);
    const be = [xaAirRtW1dKkV("kb", dst), sym("i64"), xaAirRtW1dKkRotl(e, head(rho))];
    return xaAirRtW1dKkRhopi((i + 1n), tail(rho), cons(be, cons([e, sym("i64"), [sym("xor"), xaAirRtW1dKkV("ka", i), xaAirRtW1dKkV("kd", x)]], acc)));
  }
}

/** Chi updates `(set! kaI (xor kbI (and (xor kb(I+1) -1) kb(I+2))))` within each row of 5 lanes. */
export function xaAirRtW1dKkChi(i: unknown, acc: unknown): unknown {
  if ((i >= 25n)) {
    return reverse(acc);
  } else {
    const x = al_mod(i, 5n);
    const row = (i - x);
    const b1 = xaAirRtW1dKkV("kb", (row + al_mod((x + 1n), 5n)));
    const b2 = xaAirRtW1dKkV("kb", (row + al_mod((x + 2n), 5n)));
    return xaAirRtW1dKkChi((i + 1n), cons(
      [
        sym("set!"),
        xaAirRtW1dKkV("ka", i),
        [sym("xor"), xaAirRtW1dKkV("kb", i), [sym("and"), [sym("xor"), b1, -1n], b2]]
      ],
      acc
    ));
  }
}

/**
 * Constant-time portable `rt_w1d_keccak_f1600_sw(stp)`: 24 Keccak-f[1600] rounds in place over the 25
 * little-endian lanes at address stp, one generated round per loop iteration with iota read from `rt_d_keccak_rc`.
 */
export function xaAirRtW1dKeccakF1600Routine(): unknown {
  return [
    sym("routine"),
    "rt_w1d_keccak_f1600_sw",
    [[sym("stp"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [[sym("st"), sym("ptr"), [sym("i64->ptr"), sym("stp")]]],
      [
        sym("let"),
        xaAppendFast(
          xaAirRtW1dKkLoads(0n, null),
          [
            [sym("rcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_keccak_rc"]]]],
            [sym("r"), sym("i64"), 0n]
          ]
        ),
        [
          sym("while"),
          [sym("<"), sym("r"), 24n],
          cons(
            sym("let*"),
            cons(
              xaAppendFast(xaAirRtW1dKkTheta(0n, null, null), xaAirRtW1dKkRhopi(0n, xaAirRtW1dKkRho(), null)),
              xaAppendFast(
                xaAirRtW1dKkChi(0n, null),
                [
                  [sym("set!"), sym("ka0"), [sym("xor"), sym("ka0"), [sym("load"), sym("i64"), sym("rcp"), 0n]]],
                  [sym("set!"), sym("rcp"), [sym("ptr+"), sym("rcp"), 8n]],
                  [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
                ]
              )
            )
          )
        ],
        cons(sym("progn"), xaAirRtW1dKkStores(0n, null))
      ]
    ]
  ];
}

/** Keccak sponge helpers: permutation dispatch, absorb with FIPS 202 pad10*1 plus domain byte, and squeeze. */
// local
function xaAirRtW1dKeccakSpongeSw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_keccak_p",
      [[sym("stp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_keccak_p_hw", sym("stp")], 0n],
        [sym("call-void"), "rt_w1d_keccak_f1600_sw", sym("stp")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_keccak_absorb",
      [
        [sym("stp"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("rate"), sym("i64")],
        [sym("ds"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("st"), sym("ptr"), [sym("i64->ptr"), sym("stp")]],
          [sym("i"), sym("i64"), 0n],
          [sym("pos"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 200n],
          [sym("store"), sym("i64"), sym("st"), sym("i"), 0n],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("set!"),
          sym("pos"),
          [sym("call"), "rt_w1d_keccak_absorb_hw", sym("stp"), sym("mp"), sym("n"), sym("rate")]
        ],
        [
          sym("while"),
          [sym("<="), [sym("+"), sym("pos"), sym("rate")], sym("n")],
          [
            sym("let"),
            [[sym("j"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("j"), sym("rate")],
              [
                sym("store"),
                sym("i64"),
                sym("st"),
                sym("j"),
                [
                  sym("xor"),
                  [sym("load"), sym("i64"), sym("st"), sym("j")],
                  [
                    sym("load"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("mp"), [sym("+"), sym("pos"), sym("j")]]],
                    0n
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
            ]
          ],
          [sym("call-void"), "rt_w1d_keccak_p", sym("stp")],
          [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("rate")]]
        ],
        [
          sym("let"),
          [[sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("pos")]], [sym("k"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("rem")],
            [
              sym("store"),
              sym("i8"),
              sym("st"),
              sym("k"),
              [
                sym("trunc"),
                sym("i8"),
                [
                  sym("xor"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), sym("k")]],
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i8"),
                      [sym("i64->ptr"), [sym("+"), sym("mp"), [sym("+"), sym("pos"), sym("k")]]],
                      0n
                    ]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [
            sym("store"),
            sym("i8"),
            sym("st"),
            sym("rem"),
            [
              sym("trunc"),
              sym("i8"),
              [sym("xor"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), sym("rem")]], sym("ds")]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("rem"), [sym("-"), sym("rate"), 1n]],
              [sym("!="), [sym("and"), sym("ds"), 128n], 0n]
            ],
            [sym("call-void"), "rt_w1d_keccak_p", sym("stp")]
          ],
          [
            sym("store"),
            sym("i8"),
            sym("st"),
            [sym("-"), sym("rate"), 1n],
            [
              sym("trunc"),
              sym("i8"),
              [
                sym("xor"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), [sym("-"), sym("rate"), 1n]]],
                128n
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_w1d_keccak_p", sym("stp")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_keccak_squeeze",
      [
        [sym("stp"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("outlen"), sym("i64")],
        [sym("rate"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("pos"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("pos"), sym("outlen")],
          [
            sym("let"),
            [
              [
                sym("k"),
                sym("i64"),
                [
                  sym("if"),
                  [sym(">"), [sym("-"), sym("outlen"), sym("pos")], sym("rate")],
                  sym("rate"),
                  [sym("-"), sym("outlen"), sym("pos")]
                ]
              ]
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("op"), sym("pos")]],
              [sym("i64->ptr"), sym("stp")],
              sym("k")
            ],
            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("k")]],
            [
              sym("if"),
              [sym("<"), sym("pos"), sym("outlen")],
              [sym("call-void"), "rt_w1d_keccak_p", sym("stp")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_keccak_params_ok",
      [[sym("r"), sym("i64")], [sym("d"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("u>"), [sym("-"), sym("r"), 8n], 184n],
          [sym("!="), [sym("and"), sym("r"), 7n], 0n]
        ],
        [sym("ret"), 0n]
      ],
      [sym("if"), [sym("u>"), [sym("-"), sym("d"), 1n], 254n], [sym("ret"), 0n]],
      [sym("ret"), 1n]
    ]
  ];
}

/** Keccak builtin entrypoints: `bytes-keccak-f1600`, `bytes-keccak-absorb` and `bytes-keccak-sponge`. */
// local
function xaAirRtW1dKeccakBuiltins(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_bytes_keccak_f1600",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n], 200n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_keccak_bad"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", 4n]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 200n]],
            [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), sym("op")],
            [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n]],
            200n
          ],
          [sym("call-void"), "rt_w1d_keccak_p", sym("op")],
          [sym("ret"), sym("out")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_keccak_absorb",
      [[sym("msg"), sym("val")], [sym("rate"), sym("val")], [sym("ds"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]],
          [sym("wr"), sym("i64"), [sym("val->i64"), sym("rate")]],
          [sym("wd"), sym("i64"), [sym("val->i64"), sym("ds")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wm"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("or"), [sym("and"), sym("wr"), 7n], [sym("and"), sym("wd"), 7n]], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("r"), sym("i64"), [sym("sar"), sym("wr"), 3n]],
            [sym("d"), sym("i64"), [sym("sar"), sym("wd"), 3n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2n]], 8n]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_w1d_keccak_params_ok", sym("r"), sym("d")], 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_keccak_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [sym("*"), 4n, [sym("+"), [sym("udiv"), sym("n"), sym("r")], 2n]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 200n]],
              [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]]
            ],
            [
              sym("call-void"),
              "rt_w1d_keccak_absorb",
              sym("op"),
              [sym("+"), [sym("-"), [sym("val->i64"), sym("msg")], 2n], 16n],
              sym("n"),
              sym("r"),
              sym("d")
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_keccak_sponge",
      [
        [sym("msg"), sym("val")],
        [sym("rate"), sym("val")],
        [sym("ds"), sym("val")],
        [sym("outlen"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]],
          [sym("wr"), sym("i64"), [sym("val->i64"), sym("rate")]],
          [sym("wd"), sym("i64"), [sym("val->i64"), sym("ds")]],
          [sym("wo"), sym("i64"), [sym("val->i64"), sym("outlen")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wm"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("or"),
              [sym("and"), sym("wr"), 7n],
              [sym("or"), [sym("and"), sym("wd"), 7n], [sym("and"), sym("wo"), 7n]]
            ],
            0n
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("r"), sym("i64"), [sym("sar"), sym("wr"), 3n]],
            [sym("d"), sym("i64"), [sym("sar"), sym("wd"), 3n]],
            [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2n]], 8n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), [sym("call"), "rt_w1d_keccak_params_ok", sym("r"), sym("d")], 0n],
              [sym("u>"), sym("o"), 4294967296n]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_keccak_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [
                sym("*"),
                4n,
                [sym("+"), [sym("+"), [sym("udiv"), sym("n"), sym("r")], 2n], [sym("udiv"), sym("o"), sym("r")]]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("o")]],
              [sym("st"), sym("ptr"), [sym("alloca"), 200n]]
            ],
            [
              sym("call-void"),
              "rt_w1d_keccak_absorb",
              [sym("ptr->i64"), sym("st")],
              [sym("+"), [sym("-"), [sym("val->i64"), sym("msg")], 2n], 16n],
              sym("n"),
              sym("r"),
              sym("d")
            ],
            [
              sym("call-void"),
              "rt_w1d_keccak_squeeze",
              [sym("ptr->i64"), sym("st")],
              [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n],
              sym("o"),
              sym("r")
            ],
            [sym("memset"), sym("st"), [sym("trunc"), sym("i8"), 0n], 200n],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * 4-way Keccak core over four interleaved 200-byte states (lane i of state j at byte 32 i + 8 j): the lazily probed
 * AVX2 leaf `rt_keccak4x_hw` (x86-64, unless ALIEN_NO_HW_PQC=1), else four portable scalar permutations.
 */
// local
function xaAirRtW1dKeccak4Sw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_pqc_hw_flags",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_pqc_hw_flags"]]]],
          [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0n]]
        ],
        [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), sym("f")]],
        [
          sym("let"),
          [[sym("v"), sym("i64"), [sym("call"), "rt_pqc_hw_probe", 0n]]],
          [sym("store"), sym("i64"), sym("p"), 0n, sym("v")],
          [sym("ret"), sym("v")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_keccak_p4",
      [[sym("stp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("tmp"), sym("ptr"), [sym("alloca"), 200n]],
          [sym("st"), sym("ptr"), [sym("i64->ptr"), sym("stp")]],
          [sym("done"), sym("i64"), 0n],
          [sym("j"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("call"), "rt_w1d_pqc_hw_flags"], 2n], 0n],
          [
            sym("set!"),
            sym("done"),
            [sym("call"), "rt_keccak4x_hw", sym("stp"), [sym("val->i64"), [sym("data"), "rt_d_keccak_rc"]]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("done"), 0n],
          [
            sym("progn"),
            [
              sym("while"),
              [sym("<"), sym("j"), 4n],
              [
                sym("let"),
                [[sym("i"), sym("i64"), 0n], [sym("k"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("i"), 25n],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("tmp"),
                    [sym("shl"), sym("i"), 3n],
                    [
                      sym("load"),
                      sym("i64"),
                      sym("st"),
                      [sym("+"), [sym("shl"), sym("i"), 5n], [sym("shl"), sym("j"), 3n]]
                    ]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("call-void"), "rt_w1d_keccak_f1600_sw", [sym("ptr->i64"), sym("tmp")]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), 25n],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("st"),
                    [sym("+"), [sym("shl"), sym("k"), 5n], [sym("shl"), sym("j"), 3n]],
                    [sym("load"), sym("i64"), sym("tmp"), [sym("shl"), sym("k"), 3n]]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [sym("memset"), sym("tmp"), [sym("trunc"), sym("i8"), 0n], 200n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_keccak_absorb4",
      [
        [sym("stp"), sym("i64")],
        [sym("mp"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("rate"), sym("i64")],
        [sym("ds"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("st"), sym("ptr"), [sym("i64->ptr"), sym("stp")]],
          [sym("i"), sym("i64"), 0n],
          [sym("pos"), sym("i64"), 0n],
          [sym("rem"), sym("i64"), 0n],
          [sym("j"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 800n],
          [sym("store"), sym("i64"), sym("st"), sym("i"), 0n],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("while"),
          [sym("<="), [sym("+"), sym("pos"), sym("rate")], sym("n")],
          [
            sym("let"),
            [[sym("jb"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("jb"), 4n],
              [
                sym("let"),
                [
                  [sym("w"), sym("i64"), 0n],
                  [
                    sym("src"),
                    sym("i64"),
                    [sym("+"), sym("mp"), [sym("+"), [sym("*"), sym("jb"), sym("n")], sym("pos")]]
                  ]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("w"), sym("rate")],
                  [
                    sym("let"),
                    [[sym("o"), sym("i64"), [sym("+"), [sym("shl"), sym("w"), 2n], [sym("shl"), sym("jb"), 3n]]]],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("st"),
                      sym("o"),
                      [
                        sym("xor"),
                        [sym("load"), sym("i64"), sym("st"), sym("o")],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("src"), sym("w")]], 0n]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("w"), [sym("+"), sym("w"), 8n]]
                ]
              ],
              [sym("set!"), sym("jb"), [sym("+"), sym("jb"), 1n]]
            ]
          ],
          [sym("call-void"), "rt_w1d_keccak_p4", sym("stp")],
          [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("rate")]]
        ],
        [sym("set!"), sym("rem"), [sym("-"), sym("n"), sym("pos")]],
        [
          sym("while"),
          [sym("<"), sym("j"), 4n],
          [
            sym("let"),
            [
              [sym("k"), sym("i64"), 0n],
              [
                sym("src"),
                sym("i64"),
                [sym("+"), sym("mp"), [sym("+"), [sym("*"), sym("j"), sym("n")], sym("pos")]]
              ],
              [
                sym("o1"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("shl"), [sym("shr"), sym("rem"), 3n], 5n], [sym("shl"), sym("j"), 3n]],
                  [sym("and"), sym("rem"), 7n]
                ]
              ]
            ],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("rem")],
              [
                sym("let"),
                [
                  [
                    sym("o"),
                    sym("i64"),
                    [
                      sym("+"),
                      [sym("+"), [sym("shl"), [sym("shr"), sym("k"), 3n], 5n], [sym("shl"), sym("j"), 3n]],
                      [sym("and"), sym("k"), 7n]
                    ]
                  ]
                ],
                [
                  sym("store"),
                  sym("i8"),
                  sym("st"),
                  sym("o"),
                  [
                    sym("trunc"),
                    sym("i8"),
                    [
                      sym("xor"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), sym("o")]],
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("src"), sym("k")]], 0n]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [
              sym("store"),
              sym("i8"),
              sym("st"),
              sym("o1"),
              [
                sym("trunc"),
                sym("i8"),
                [sym("xor"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), sym("o1")]], sym("ds")]
              ]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("rem"), [sym("-"), sym("rate"), 1n]],
            [sym("!="), [sym("and"), sym("ds"), 128n], 0n]
          ],
          [sym("call-void"), "rt_w1d_keccak_p4", sym("stp")]
        ],
        [sym("set!"), sym("j"), 0n],
        [
          sym("while"),
          [sym("<"), sym("j"), 4n],
          [
            sym("let"),
            [
              [
                sym("o2"),
                sym("i64"),
                [
                  sym("+"),
                  [
                    sym("+"),
                    [sym("shl"), [sym("shr"), [sym("-"), sym("rate"), 1n], 3n], 5n],
                    [sym("shl"), sym("j"), 3n]
                  ],
                  7n
                ]
              ]
            ],
            [
              sym("store"),
              sym("i8"),
              sym("st"),
              sym("o2"),
              [
                sym("trunc"),
                sym("i8"),
                [sym("xor"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("st"), sym("o2")]], 128n]
              ]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [sym("call-void"), "rt_w1d_keccak_p4", sym("stp")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_keccak_squeeze4",
      [
        [sym("stp"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("outlen"), sym("i64")],
        [sym("rate"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("st"), sym("ptr"), [sym("i64->ptr"), sym("stp")]], [sym("pos"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("pos"), sym("outlen")],
          [
            sym("let"),
            [
              [
                sym("k"),
                sym("i64"),
                [
                  sym("if"),
                  [sym(">"), [sym("-"), sym("outlen"), sym("pos")], sym("rate")],
                  sym("rate"),
                  [sym("-"), sym("outlen"), sym("pos")]
                ]
              ],
              [sym("j"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), 4n],
              [
                sym("let"),
                [
                  [
                    sym("dp"),
                    sym("i64"),
                    [sym("+"), sym("op"), [sym("+"), [sym("*"), sym("j"), sym("outlen")], sym("pos")]]
                  ],
                  [sym("b"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("b"), 8n], sym("k")],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("dp"), sym("b")]],
                    0n,
                    [
                      sym("load"),
                      sym("i64"),
                      sym("st"),
                      [sym("+"), [sym("shl"), sym("b"), 2n], [sym("shl"), sym("j"), 3n]]
                    ]
                  ],
                  [sym("set!"), sym("b"), [sym("+"), sym("b"), 8n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("b"), sym("k")],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), [sym("+"), sym("dp"), sym("b")]],
                    0n,
                    [
                      sym("load"),
                      sym("i8"),
                      sym("st"),
                      [
                        sym("+"),
                        [sym("+"), [sym("shl"), [sym("shr"), sym("b"), 3n], 5n], [sym("shl"), sym("j"), 3n]],
                        [sym("and"), sym("b"), 7n]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("k")]],
            [
              sym("if"),
              [sym("<"), sym("pos"), sym("outlen")],
              [sym("call-void"), "rt_w1d_keccak_p4", sym("stp")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_keccak_il4",
      [[sym("il"), sym("i64")], [sym("src"), sym("i64")], [sym("dir"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ip"), sym("ptr"), [sym("i64->ptr"), sym("il")]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]],
          [sym("j"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), 4n],
          [
            sym("let"),
            [[sym("l"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("l"), 25n],
              [
                sym("if"),
                [sym("=="), sym("dir"), 0n],
                [
                  sym("store"),
                  sym("i64"),
                  sym("ip"),
                  [sym("+"), [sym("shl"), sym("l"), 5n], [sym("shl"), sym("j"), 3n]],
                  [
                    sym("load"),
                    sym("i64"),
                    sym("sp"),
                    [sym("+"), [sym("*"), sym("j"), 200n], [sym("shl"), sym("l"), 3n]]
                  ]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("sp"),
                  [sym("+"), [sym("*"), sym("j"), 200n], [sym("shl"), sym("l"), 3n]],
                  [
                    sym("load"),
                    sym("i64"),
                    sym("ip"),
                    [sym("+"), [sym("shl"), sym("l"), 5n], [sym("shl"), sym("j"), 3n]]
                  ]
                ]
              ],
              [sym("set!"), sym("l"), [sym("+"), sym("l"), 1n]]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ]
      ]
    ]
  ];
}

/** 4-way Keccak builtin entrypoints: `bytes-keccak-f1600-4x` and `bytes-keccak-xof4x`. */
// local
function xaAirRtW1dKeccak4Builtins(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_bytes_keccak_f1600_4x",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n], 800n],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_keccak_bad"]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", 16n]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 800n]],
            [sym("st"), sym("ptr"), [sym("alloca"), 800n]]
          ],
          [
            sym("call-void"),
            "rt_w1d_keccak_il4",
            [sym("ptr->i64"), sym("st")],
            [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n],
            0n
          ],
          [sym("call-void"), "rt_w1d_keccak_p4", [sym("ptr->i64"), sym("st")]],
          [
            sym("call-void"),
            "rt_w1d_keccak_il4",
            [sym("ptr->i64"), sym("st")],
            [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n],
            1n
          ],
          [sym("memset"), sym("st"), [sym("trunc"), sym("i8"), 0n], 800n],
          [sym("ret"), sym("out")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_keccak_xof4x",
      [
        [sym("msg"), sym("val")],
        [sym("rate"), sym("val")],
        [sym("ds"), sym("val")],
        [sym("outlen"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]],
          [sym("wr"), sym("i64"), [sym("val->i64"), sym("rate")]],
          [sym("wd"), sym("i64"), [sym("val->i64"), sym("ds")]],
          [sym("wo"), sym("i64"), [sym("val->i64"), sym("outlen")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wm"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("or"),
              [sym("and"), sym("wr"), 7n],
              [sym("or"), [sym("and"), sym("wd"), 7n], [sym("and"), sym("wo"), 7n]]
            ],
            0n
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("r"), sym("i64"), [sym("sar"), sym("wr"), 3n]],
            [sym("d"), sym("i64"), [sym("sar"), sym("wd"), 3n]],
            [sym("o"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [sym("n4"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2n]], 8n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), [sym("call"), "rt_w1d_keccak_params_ok", sym("r"), sym("d")], 0n],
              [sym("or"), [sym("u>"), sym("o"), 1073741824n], [sym("!="), [sym("and"), sym("n4"), 3n], 0n]]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_keccak_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [
                sym("*"),
                16n,
                [
                  sym("+"),
                  [sym("+"), [sym("udiv"), [sym("shr"), sym("n4"), 2n], sym("r")], 2n],
                  [sym("udiv"), sym("o"), sym("r")]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [
                sym("out"),
                sym("val"),
                [sym("call"), "rt_str_alloc", [sym("+"), [sym("shl"), sym("o"), 2n], 800n]]
              ],
              [sym("st"), sym("ptr"), [sym("alloca"), 800n]],
              [sym("op"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]]
            ],
            [
              sym("call-void"),
              "rt_w1d_keccak_absorb4",
              [sym("ptr->i64"), sym("st")],
              [sym("+"), [sym("-"), [sym("val->i64"), sym("msg")], 2n], 16n],
              [sym("shr"), sym("n4"), 2n],
              sym("r"),
              sym("d")
            ],
            [
              sym("call-void"),
              "rt_w1d_keccak_squeeze4",
              [sym("ptr->i64"), sym("st")],
              sym("op"),
              sym("o"),
              sym("r")
            ],
            [
              sym("call-void"),
              "rt_w1d_keccak_il4",
              [sym("ptr->i64"), sym("st")],
              [sym("+"), sym("op"), [sym("shl"), sym("o"), 2n]],
              1n
            ],
            [sym("memset"), sym("st"), [sym("trunc"), sym("i8"), 0n], 800n],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Complete Keccak routine list merged into `xa-air-rt-w1d-aead-routines`. */
export function xaAirRtW1dKeccakRoutines(): unknown {
  return cons(
    xaAirRtW1dKeccakF1600Routine(),
    xaAppendFast(
      xaAirRtW1dKeccakSpongeSw(),
      xaAppendFast(
        xaAirRtW1dKeccakBuiltins(),
        xaAppendFast(xaAirRtW1dKeccak4Sw(), xaAirRtW1dKeccak4Builtins())
      )
    )
  );
}

/** FIPS 204 centered Montgomery twiddles 1753^BitRev8(i) * 2^32 mod q (index 0 unused), as in crypto_mldsa_ntt. */
export function xaAirRtW1dPqMldsaZetas(): unknown {
  return [
    -4186625n,
    25847n,
    -2608894n,
    -518909n,
    237124n,
    -777960n,
    -876248n,
    466468n,
    1826347n,
    2353451n,
    -359251n,
    -2091905n,
    3119733n,
    -2884855n,
    3111497n,
    2680103n,
    2725464n,
    1024112n,
    -1079900n,
    3585928n,
    -549488n,
    -1119584n,
    2619752n,
    -2108549n,
    -2118186n,
    -3859737n,
    -1399561n,
    -3277672n,
    1757237n,
    -19422n,
    4010497n,
    280005n,
    2706023n,
    95776n,
    3077325n,
    3530437n,
    -1661693n,
    -3592148n,
    -2537516n,
    3915439n,
    -3861115n,
    -3043716n,
    3574422n,
    -2867647n,
    3539968n,
    -300467n,
    2348700n,
    -539299n,
    -1699267n,
    -1643818n,
    3505694n,
    -3821735n,
    3507263n,
    -2140649n,
    -1600420n,
    3699596n,
    811944n,
    531354n,
    954230n,
    3881043n,
    3900724n,
    -2556880n,
    2071892n,
    -2797779n,
    -3930395n,
    -1528703n,
    -3677745n,
    -3041255n,
    -1452451n,
    3475950n,
    2176455n,
    -1585221n,
    -1257611n,
    1939314n,
    -4083598n,
    -1000202n,
    -3190144n,
    -3157330n,
    -3632928n,
    126922n,
    3412210n,
    -983419n,
    2147896n,
    2715295n,
    -2967645n,
    -3693493n,
    -411027n,
    -2477047n,
    -671102n,
    -1228525n,
    -22981n,
    -1308169n,
    -381987n,
    1349076n,
    1852771n,
    -1430430n,
    -3343383n,
    264944n,
    508951n,
    3097992n,
    44288n,
    -1100098n,
    904516n,
    3958618n,
    -3724342n,
    -8578n,
    1653064n,
    -3249728n,
    2389356n,
    -210977n,
    759969n,
    -1316856n,
    189548n,
    -3553272n,
    3159746n,
    -1851402n,
    -2409325n,
    -177440n,
    1315589n,
    1341330n,
    1285669n,
    -1584928n,
    -812732n,
    -1439742n,
    -3019102n,
    -3881060n,
    -3628969n,
    3839961n,
    2091667n,
    3407706n,
    2316500n,
    3817976n,
    -3342478n,
    2244091n,
    -2446433n,
    -3562462n,
    266997n,
    2434439n,
    -1235728n,
    3513181n,
    -3520352n,
    -3759364n,
    -1197226n,
    -3193378n,
    900702n,
    1859098n,
    909542n,
    819034n,
    495491n,
    -1613174n,
    -43260n,
    -522500n,
    -655327n,
    -3122442n,
    2031748n,
    3207046n,
    -3556995n,
    -525098n,
    -768622n,
    -3595838n,
    342297n,
    286988n,
    -2437823n,
    4108315n,
    3437287n,
    -3342277n,
    1735879n,
    203044n,
    2842341n,
    2691481n,
    -2590150n,
    1265009n,
    4055324n,
    1247620n,
    2486353n,
    1595974n,
    -3767016n,
    1250494n,
    2635921n,
    -3548272n,
    -2994039n,
    1869119n,
    1903435n,
    -1050970n,
    -1333058n,
    1237275n,
    -3318210n,
    -1430225n,
    -451100n,
    1312455n,
    3306115n,
    -1962642n,
    -1279661n,
    1917081n,
    -2546312n,
    -1374803n,
    1500165n,
    777191n,
    2235880n,
    3406031n,
    -542412n,
    -2831860n,
    -1671176n,
    -1846953n,
    -2584293n,
    -3724270n,
    594136n,
    -3776993n,
    -2013608n,
    2432395n,
    2454455n,
    -164721n,
    1957272n,
    3369112n,
    185531n,
    -1207385n,
    -3183426n,
    162844n,
    1616392n,
    3014001n,
    810149n,
    1652634n,
    -3694233n,
    -1799107n,
    -3038916n,
    3523897n,
    3866901n,
    269760n,
    2213111n,
    -975884n,
    1717735n,
    472078n,
    -426683n,
    1723600n,
    -1803090n,
    1910376n,
    -1667432n,
    -1104333n,
    -260646n,
    -3833893n,
    -2939036n,
    -2235985n,
    -420899n,
    -2286327n,
    183443n,
    -976891n,
    1612842n,
    -3545687n,
    -554416n,
    3919660n,
    -48306n,
    -1362209n,
    3937738n,
    1400424n,
    -846154n,
    1976782n
  ];
}

/** FIPS 203 centered Montgomery twiddles 17^BitRev7(i) * 2^16 mod q, as in crypto_mlkem_ntt. */
export function xaAirRtW1dPqMlkemZetas(): unknown {
  return [
    -1044n,
    -758n,
    -359n,
    -1517n,
    1493n,
    1422n,
    287n,
    202n,
    -171n,
    622n,
    1577n,
    182n,
    962n,
    -1202n,
    -1474n,
    1468n,
    573n,
    -1325n,
    264n,
    383n,
    -829n,
    1458n,
    -1602n,
    -130n,
    -681n,
    1017n,
    732n,
    608n,
    -1542n,
    411n,
    -205n,
    -1571n,
    1223n,
    652n,
    -552n,
    1015n,
    -1293n,
    1491n,
    -282n,
    -1544n,
    516n,
    -8n,
    -320n,
    -666n,
    -1618n,
    -1162n,
    126n,
    1469n,
    -853n,
    -90n,
    -271n,
    830n,
    107n,
    -1421n,
    -247n,
    -951n,
    -398n,
    961n,
    -1508n,
    -725n,
    448n,
    -1065n,
    677n,
    -1275n,
    -1103n,
    430n,
    555n,
    843n,
    -1251n,
    871n,
    1550n,
    105n,
    422n,
    587n,
    177n,
    -235n,
    -291n,
    -460n,
    1574n,
    1653n,
    -246n,
    778n,
    1159n,
    -147n,
    -777n,
    1483n,
    -602n,
    1119n,
    -1590n,
    644n,
    -872n,
    349n,
    418n,
    329n,
    -156n,
    -75n,
    817n,
    1097n,
    603n,
    610n,
    1322n,
    -1285n,
    -1465n,
    384n,
    -1215n,
    -136n,
    1218n,
    -1335n,
    -874n,
    220n,
    -1187n,
    -1659n,
    -1185n,
    -1530n,
    -1278n,
    794n,
    -1510n,
    -854n,
    -870n,
    478n,
    -108n,
    -308n,
    996n,
    991n,
    958n,
    -1460n,
    1522n,
    1628n
  ];
}

/** Little-endian i32 bytes of the signed integers xs, appended to the reversed byte list acc. */
export function xaAirRtW1dPqI32Bytes(xs: unknown, acc: unknown): unknown {
  if ((xs === null)) {
    return reverse(acc);
  } else {
    return xaAirRtW1dPqI32Bytes(tail(xs), xaAirRtW1dKkU32Rev(((head(xs) < 0n) ? (head(xs) + 4294967296n) : head(xs)), acc));
  }
}

/** The four twiddles (z0, z1, z2, z3) of one AVX2 small-step vector, appended reversed to acc. */
export function xaAirRtW1dPqAux4(z0: unknown, z1: unknown, z2: unknown, z3: unknown, acc: unknown): unknown {
  return cons(z3, cons(z2, cons(z1, cons(z0, acc))));
}

/** Signed twiddle s * zs[k] of the table zs. */
export function xaAirRtW1dPqZs(zs: unknown, k: unknown, s: unknown): unknown {
  return (s * nth(k, zs));
}

/**
 * One 32-vector AVX2 small-step twiddle table (reversed onto acc): kind 0 = step 2 forward ([k k k+1 k+1] with
 * k = 64 + 2m), 1 = step 1 forward ([k k+2 k+1 k+3], k = 128 + 4m), 2 = step 1 inverse ([k k-2 k-1 k-3], k = 255 - 4m),
 * 3 = step 2 inverse ([k k k-1 k-1], k = 127 - 2m); s is the sign applied to every twiddle.
 */
export function xaAirRtW1dPqAuxTbl(zs: unknown, kind: unknown, s: unknown, m: unknown, acc: unknown): unknown {
  if ((m >= 32n)) {
    return acc;
  } else {
    return xaAirRtW1dPqAuxTbl(zs, kind, s, (m + 1n), ((kind === 0n) ? (() => {
      const k = (64n + (2n * m));
      return xaAirRtW1dPqAux4(xaAirRtW1dPqZs(zs, k, s), xaAirRtW1dPqZs(zs, k, s), xaAirRtW1dPqZs(zs, (k + 1n), s), xaAirRtW1dPqZs(zs, (k + 1n), s), acc);
    })() : ((kind === 1n) ? (() => {
      const k = (128n + (4n * m));
      return xaAirRtW1dPqAux4(xaAirRtW1dPqZs(zs, k, s), xaAirRtW1dPqZs(zs, (k + 2n), s), xaAirRtW1dPqZs(zs, (k + 1n), s), xaAirRtW1dPqZs(zs, (k + 3n), s), acc);
    })() : ((kind === 2n) ? (() => {
      const k = (255n - (4n * m));
      return xaAirRtW1dPqAux4(xaAirRtW1dPqZs(zs, k, s), xaAirRtW1dPqZs(zs, (k - 2n), s), xaAirRtW1dPqZs(zs, (k - 1n), s), xaAirRtW1dPqZs(zs, (k - 3n), s), acc);
    })() : (() => {
      const k = (127n - (2n * m));
      return xaAirRtW1dPqAux4(xaAirRtW1dPqZs(zs, k, s), xaAirRtW1dPqZs(zs, k, s), xaAirRtW1dPqZs(zs, (k - 1n), s), xaAirRtW1dPqZs(zs, (k - 1n), s), acc);
    })()))));
  }
}

/**
 * The six 512-byte AVX2 small-step twiddle tables of `rt_ntt_avx2`, as i32 values in order: ML-DSA forward step 2
 * and step 1, ML-DSA inverse step 1 and step 2 (negated twiddles), ML-KEM forward step 2 and inverse step 2.
 */
export function xaAirRtW1dPqAuxVals(): unknown {
  const d = xaAirRtW1dPqMldsaZetas();
  const k = xaAirRtW1dPqMlkemZetas();
  const __th_1 = null;
  const __th_2 = xaAirRtW1dPqAuxTbl(d, 0n, 1n, 0n, __th_1);
  const __th_3 = xaAirRtW1dPqAuxTbl(d, 1n, 1n, 0n, __th_2);
  const __th_4 = xaAirRtW1dPqAuxTbl(d, 2n, -1n, 0n, __th_3);
  const __th_5 = xaAirRtW1dPqAuxTbl(d, 3n, -1n, 0n, __th_4);
  const __th_6 = xaAirRtW1dPqAuxTbl(k, 0n, 1n, 0n, __th_5);
  const __th_7 = xaAirRtW1dPqAuxTbl(k, 3n, 1n, 0n, __th_6);
  return reverse(__th_7);
}

/**
 * The AVX2 ML-KEM BaseCaseMultiply twiddles (reversed onto acc): for each 4-coefficient vector v (pairs 2v, 2v + 1)
 * the lanes [z 0 -z 0] with z = zetas[64 + v].
 */
export function xaAirRtW1dPqMulZetas(zs: unknown, v: unknown, acc: unknown): unknown {
  if ((v >= 64n)) {
    return acc;
  } else {
    return xaAirRtW1dPqMulZetas(zs, (v + 1n), xaAirRtW1dPqAux4(nth((64n + v), zs), 0n, (0n - nth((64n + v), zs)), 0n, acc));
  }
}

/** NTT data: both twiddle tables and the AVX2 small-step tables as little-endian i32 slots, and the error string. */
export function xaAirRtW1dPqData(): unknown {
  return [
    [sym("data"), "rt_d_mldsa_zeta", "raw", xaAirRtW1dPqI32Bytes(xaAirRtW1dPqMldsaZetas(), null)],
    [sym("data"), "rt_d_mlkem_zeta", "raw", xaAirRtW1dPqI32Bytes(xaAirRtW1dPqMlkemZetas(), null)],
    [sym("data"), "rt_d_pq_ntt_aux", "raw", xaAirRtW1dPqI32Bytes(xaAirRtW1dPqAuxVals(), null)],
    [
      sym("data"),
      "rt_d_pq_mul_zeta",
      "raw",
      xaAirRtW1dPqI32Bytes(reverse(xaAirRtW1dPqMulZetas(xaAirRtW1dPqMlkemZetas(), 0n, null)), null)
    ],
    [
      sym("data"),
      "rt_d_pq_ntt_bad",
      "string",
      "i64-vec-ntt: invalid mode, offset or polynomial count\n"
    ],
    [sym("data"), "rt_d_pq_mul_bad", "string", "i64-vec-pqmul: invalid spec or polynomial index\n"]
  ];
}

/**
 * Portable constant-time transforms over one 256-coefficient polynomial of raw i64 lanes at vp. Every loop bound,
 * index and twiddle depends only on public layer counters; the arithmetic is the exact sequence of the matching
 * crypto_mldsa_ntt / crypto_mlkem_ntt functions, so the results are bit-identical.
 */
// local
function xaAirRtW1dPqNttSw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_mldsa_ntt",
      [[sym("vp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
          [sym("zt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_mldsa_zeta"]]]],
          [sym("k"), sym("i64"), 1n],
          [sym("step"), sym("i64"), 128n]
        ],
        [
          sym("while"),
          [sym(">"), sym("step"), 0n],
          [
            sym("let"),
            [[sym("start"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("start"), 256n],
              [
                sym("let"),
                [
                  [
                    sym("z"),
                    sym("i64"),
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("zt"), [sym("shl"), sym("k"), 2n]]]
                  ],
                  [sym("j"), sym("i64"), sym("start")]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]],
                [
                  sym("while"),
                  [sym("<"), sym("j"), [sym("+"), sym("start"), sym("step")]],
                  [
                    sym("let*"),
                    [
                      [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3n]]],
                      [
                        sym("x"),
                        sym("i64"),
                        [
                          sym("*"),
                          sym("z"),
                          [sym("load"), sym("i64"), sym("p"), [sym("shl"), [sym("+"), sym("j"), sym("step")], 3n]]
                        ]
                      ],
                      [
                        sym("t0"),
                        sym("i64"),
                        [
                          sym("sext"),
                          sym("i64"),
                          [
                            sym("trunc"),
                            sym("i32"),
                            [sym("*"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("x")]], 58728449n]
                          ]
                        ]
                      ],
                      [sym("b"), sym("i64"), [sym("sar"), [sym("-"), sym("x"), [sym("*"), sym("t0"), 8380417n]], 32n]],
                      [sym("s"), sym("i64"), [sym("+"), sym("a"), sym("b")]],
                      [sym("d"), sym("i64"), [sym("-"), sym("a"), sym("b")]]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("p"),
                      [sym("shl"), sym("j"), 3n],
                      [sym("-"), sym("s"), [sym("*"), [sym("sar"), [sym("+"), sym("s"), 4194304n], 23n], 8380417n]]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("p"),
                      [sym("shl"), [sym("+"), sym("j"), sym("step")], 3n],
                      [sym("-"), sym("d"), [sym("*"), [sym("sar"), [sym("+"), sym("d"), 4194304n], 23n], 8380417n]]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ]
              ],
              [sym("set!"), sym("start"), [sym("+"), sym("start"), [sym("shl"), sym("step"), 1n]]]
            ]
          ],
          [sym("set!"), sym("step"), [sym("shr"), sym("step"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_mldsa_invntt",
      [[sym("vp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
          [sym("zt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_mldsa_zeta"]]]],
          [sym("k0"), sym("i64"), 255n],
          [sym("step"), sym("i64"), 1n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("step"), 256n],
          [
            sym("let"),
            [[sym("start"), sym("i64"), 0n], [sym("k"), sym("i64"), sym("k0")]],
            [
              sym("while"),
              [sym("<"), sym("start"), 256n],
              [
                sym("let"),
                [
                  [
                    sym("z"),
                    sym("i64"),
                    [
                      sym("-"),
                      0n,
                      [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("zt"), [sym("shl"), sym("k"), 2n]]]
                    ]
                  ],
                  [sym("j"), sym("i64"), sym("start")]
                ],
                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]],
                [
                  sym("while"),
                  [sym("<"), sym("j"), [sym("+"), sym("start"), sym("step")]],
                  [
                    sym("let*"),
                    [
                      [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3n]]],
                      [
                        sym("b"),
                        sym("i64"),
                        [sym("load"), sym("i64"), sym("p"), [sym("shl"), [sym("+"), sym("j"), sym("step")], 3n]]
                      ],
                      [sym("s"), sym("i64"), [sym("+"), sym("a"), sym("b")]],
                      [sym("x"), sym("i64"), [sym("*"), sym("z"), [sym("-"), sym("a"), sym("b")]]],
                      [
                        sym("t0"),
                        sym("i64"),
                        [
                          sym("sext"),
                          sym("i64"),
                          [
                            sym("trunc"),
                            sym("i32"),
                            [sym("*"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("x")]], 58728449n]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("p"),
                      [sym("shl"), sym("j"), 3n],
                      [sym("-"), sym("s"), [sym("*"), [sym("sar"), [sym("+"), sym("s"), 4194304n], 23n], 8380417n]]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("p"),
                      [sym("shl"), [sym("+"), sym("j"), sym("step")], 3n],
                      [sym("sar"), [sym("-"), sym("x"), [sym("*"), sym("t0"), 8380417n]], 32n]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ]
              ],
              [sym("set!"), sym("start"), [sym("+"), sym("start"), [sym("shl"), sym("step"), 1n]]]
            ]
          ],
          [sym("set!"), sym("k0"), [sym("shr"), sym("k0"), 1n]],
          [sym("set!"), sym("step"), [sym("shl"), sym("step"), 1n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 256n],
          [
            sym("let*"),
            [
              [
                sym("x"),
                sym("i64"),
                [sym("*"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("i"), 3n]], 41978n]
              ],
              [
                sym("t0"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [sym("*"), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("x")]], 58728449n]
                  ]
                ]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("p"),
              [sym("shl"), sym("i"), 3n],
              [sym("sar"), [sym("-"), sym("x"), [sym("*"), sym("t0"), 8380417n]], 32n]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_mlkem_ntt",
      [[sym("vp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
          [sym("zt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_mlkem_zeta"]]]],
          [sym("k"), sym("i64"), 1n],
          [sym("step"), sym("i64"), 128n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym(">"), sym("step"), 1n],
          [
            sym("let"),
            [[sym("start"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("start"), 256n],
              [
                sym("let"),
                [
                  [
                    sym("z"),
                    sym("i64"),
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("zt"), [sym("shl"), sym("k"), 2n]]]
                  ],
                  [sym("j"), sym("i64"), sym("start")]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]],
                [
                  sym("while"),
                  [sym("<"), sym("j"), [sym("+"), sym("start"), sym("step")]],
                  [
                    sym("let*"),
                    [
                      [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3n]]],
                      [
                        sym("x"),
                        sym("i64"),
                        [
                          sym("*"),
                          sym("z"),
                          [sym("load"), sym("i64"), sym("p"), [sym("shl"), [sym("+"), sym("j"), sym("step")], 3n]]
                        ]
                      ],
                      [
                        sym("tt"),
                        sym("i64"),
                        [
                          sym("sar"),
                          [
                            sym("-"),
                            sym("x"),
                            [
                              sym("*"),
                              [sym("sext"), sym("i64"), [sym("trunc"), sym("i16"), [sym("*"), sym("x"), 62209n]]],
                              3329n
                            ]
                          ],
                          16n
                        ]
                      ]
                    ],
                    [sym("store"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3n], [sym("+"), sym("a"), sym("tt")]],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("p"),
                      [sym("shl"), [sym("+"), sym("j"), sym("step")], 3n],
                      [sym("-"), sym("a"), sym("tt")]
                    ]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ]
              ],
              [sym("set!"), sym("start"), [sym("+"), sym("start"), [sym("shl"), sym("step"), 1n]]]
            ]
          ],
          [sym("set!"), sym("step"), [sym("shr"), sym("step"), 1n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 256n],
          [
            sym("let"),
            [[sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("i"), 3n]]]],
            [
              sym("store"),
              sym("i64"),
              sym("p"),
              [sym("shl"), sym("i"), 3n],
              [
                sym("-"),
                sym("x"),
                [sym("*"), [sym("sar"), [sym("+"), [sym("*"), sym("x"), 20159n], 33554432n], 26n], 3329n]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_mlkem_invntt",
      [[sym("vp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
          [sym("zt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_mlkem_zeta"]]]],
          [sym("k0"), sym("i64"), 127n],
          [sym("step"), sym("i64"), 2n],
          [sym("j"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("step"), 128n],
          [
            sym("let"),
            [
              [sym("start"), sym("i64"), 0n],
              [sym("k"), sym("i64"), sym("k0")],
              [
                sym("red"),
                sym("i64"),
                [sym("if"), [sym("or"), [sym("=="), sym("step"), 8n], [sym("=="), sym("step"), 32n]], 1n, 0n]
              ]
            ],
            [
              sym("while"),
              [sym("<"), sym("start"), 256n],
              [
                sym("let"),
                [
                  [
                    sym("z"),
                    sym("i64"),
                    [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("zt"), [sym("shl"), sym("k"), 2n]]]
                  ],
                  [sym("jj"), sym("i64"), sym("start")]
                ],
                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]],
                [
                  sym("while"),
                  [sym("<"), sym("jj"), [sym("+"), sym("start"), sym("step")]],
                  [
                    sym("let*"),
                    [
                      [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("jj"), 3n]]],
                      [
                        sym("b"),
                        sym("i64"),
                        [sym("load"), sym("i64"), sym("p"), [sym("shl"), [sym("+"), sym("jj"), sym("step")], 3n]]
                      ],
                      [sym("s"), sym("i64"), [sym("+"), sym("a"), sym("b")]],
                      [sym("x"), sym("i64"), [sym("*"), sym("z"), [sym("-"), sym("b"), sym("a")]]]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("p"),
                      [sym("shl"), sym("jj"), 3n],
                      [
                        sym("if"),
                        [sym("=="), sym("red"), 0n],
                        sym("s"),
                        [
                          sym("-"),
                          sym("s"),
                          [sym("*"), [sym("sar"), [sym("+"), [sym("*"), sym("s"), 20159n], 33554432n], 26n], 3329n]
                        ]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("p"),
                      [sym("shl"), [sym("+"), sym("jj"), sym("step")], 3n],
                      [
                        sym("sar"),
                        [
                          sym("-"),
                          sym("x"),
                          [
                            sym("*"),
                            [sym("sext"), sym("i64"), [sym("trunc"), sym("i16"), [sym("*"), sym("x"), 62209n]]],
                            3329n
                          ]
                        ],
                        16n
                      ]
                    ]
                  ],
                  [sym("set!"), sym("jj"), [sym("+"), sym("jj"), 1n]]
                ]
              ],
              [sym("set!"), sym("start"), [sym("+"), sym("start"), [sym("shl"), sym("step"), 1n]]]
            ]
          ],
          [sym("set!"), sym("k0"), [sym("shr"), sym("k0"), 1n]],
          [sym("set!"), sym("step"), [sym("shl"), sym("step"), 1n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), 128n],
          [
            sym("let*"),
            [
              [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3n]]],
              [
                sym("b"),
                sym("i64"),
                [sym("load"), sym("i64"), sym("p"), [sym("shl"), [sym("+"), sym("j"), 128n], 3n]]
              ],
              [sym("x"), sym("i64"), [sym("*"), 1441n, [sym("+"), sym("a"), sym("b")]]],
              [sym("y"), sym("i64"), [sym("*"), 1397n, [sym("-"), sym("b"), sym("a")]]]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("p"),
              [sym("shl"), sym("j"), 3n],
              [
                sym("sar"),
                [
                  sym("-"),
                  sym("x"),
                  [
                    sym("*"),
                    [sym("sext"), sym("i64"), [sym("trunc"), sym("i16"), [sym("*"), sym("x"), 62209n]]],
                    3329n
                  ]
                ],
                16n
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("p"),
              [sym("shl"), [sym("+"), sym("j"), 128n], 3n],
              [
                sym("sar"),
                [
                  sym("-"),
                  sym("y"),
                  [
                    sym("*"),
                    [sym("sext"), sym("i64"), [sym("trunc"), sym("i16"), [sym("*"), sym("y"), 62209n]]],
                    3329n
                  ]
                ],
                16n
              ]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ]
      ]
    ]
  ];
}

/**
 * AVX2 NTT dispatch: the leaf's exact 32-bit lane arithmetic matches the scalar routines bit for bit while every input
 * lane x satisfies -2^b <= x < 2^b (b = 30, 29, 15, 13 for modes 0..3; valid FIPS 203 / 204 operands always do). The
 * leaf checks that range itself (OR-accumulated over all lanes, one branch on the aggregate) and returns 0 untouched
 * otherwise; its outputs are sign-extended in-range lanes, so they need no fixnum normalization.
 */
// local
function xaAirRtW1dPqNttHw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_pq_ntt_run",
      [[sym("vp"), sym("i64")], [sym("mode"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("i"), sym("i64"), 0n],
          [sym("hw"), sym("i64"), [sym("and"), [sym("call"), "rt_w1d_pqc_hw_flags"], 2n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let"),
            [
              [sym("q"), sym("i64"), [sym("+"), sym("vp"), [sym("shl"), sym("i"), 11n]]],
              [sym("done"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("!="), sym("hw"), 0n],
              [sym("set!"), sym("done"), [sym("call"), "rt_w1d_pq_ntt_hw", sym("q"), sym("mode")]]
            ],
            [
              sym("if"),
              [sym("=="), sym("done"), 0n],
              [
                sym("let"),
                [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("q")]], [sym("j"), sym("i64"), 0n]],
                [sym("if"), [sym("=="), sym("mode"), 0n], [sym("call-void"), "rt_w1d_mldsa_ntt", sym("q")]],
                [sym("if"), [sym("=="), sym("mode"), 1n], [sym("call-void"), "rt_w1d_mldsa_invntt", sym("q")]],
                [sym("if"), [sym("=="), sym("mode"), 2n], [sym("call-void"), "rt_w1d_mlkem_ntt", sym("q")]],
                [sym("if"), [sym("=="), sym("mode"), 3n], [sym("call-void"), "rt_w1d_mlkem_invntt", sym("q")]],
                [
                  sym("while"),
                  [sym("<"), sym("j"), 256n],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("p"),
                    [sym("shl"), sym("j"), 3n],
                    [sym("sar"), [sym("shl"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("j"), 3n]], 3n], 3n]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_pq_ntt_hw",
      [[sym("q"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("call"),
          "rt_ntt_avx2",
          sym("q"),
          sym("mode"),
          [
            sym("if"),
            [sym("<"), sym("mode"), 2n],
            [sym("val->i64"), [sym("data"), "rt_d_mldsa_zeta"]],
            [sym("val->i64"), [sym("data"), "rt_d_mlkem_zeta"]]
          ],
          [sym("val->i64"), [sym("data"), "rt_d_pq_ntt_aux"]]
        ]
      ]
    ]
  ];
}

/** `i64-vec-ntt` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form. */
// local
function xaAirRtW1dPqNttBuiltins(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_pq_ntt_chk",
      [[sym("v"), sym("val")], [sym("mode"), sym("val")], [sym("o"), sym("val")], [sym("n"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [
          [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("wm"), sym("i64"), [sym("val->i64"), sym("mode")]],
          [sym("wo"), sym("i64"), [sym("val->i64"), sym("o")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("n")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5n], 248n], 136n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("wv")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("wm"), [sym("or"), sym("wo"), sym("wn")]], 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0n]]
        ],
        [
          sym("let"),
          [
            [sym("m"), sym("i64"), [sym("sar"), sym("wm"), 3n]],
            [sym("off"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [sym("cnt"), sym("i64"), [sym("sar"), sym("wn"), 3n]],
            [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("m"), 3n],
              [
                sym("or"),
                [sym("u>"), sym("off"), sym("len")],
                [sym("u>"), sym("cnt"), [sym("shr"), [sym("-"), sym("len"), sym("off")], 8n]]
              ]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_pq_ntt_bad"]],
              [sym("ret"), 0n]
            ]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_i64v_inplace",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5n], 248n], 136n]
          ],
          [sym("ret"), 0n]
        ],
        [sym("ret"), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("wv"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_ntt",
      [[sym("v"), sym("val")], [sym("mode"), sym("val")], [sym("o"), sym("val")], [sym("n"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_pq_ntt_chk", sym("v"), sym("mode"), sym("o"), sym("n")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("call-void"),
          "rt_w1d_sb_charge",
          [sym("+"), 1n, [sym("shl"), [sym("sar"), [sym("val->i64"), sym("n")], 3n], 5n]]
        ]
      ],
      [
        sym("let*"),
        [
          [
            sym("cnt"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], 3n]
          ],
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("cnt"), 3n]]],
          [sym("pc"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), sym("pc")],
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
          sym("totb")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("pc")],
          0n,
          [
            sym("and"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 0n],
            -5n
          ]
        ],
        [
          sym("call-void"),
          "rt_w1d_pq_ntt_run",
          [
            sym("+"),
            [sym("+"), sym("pc"), 16n],
            [sym("shl"), [sym("sar"), [sym("val->i64"), sym("o")], 3n], 3n]
          ],
          [sym("sar"), [sym("val->i64"), sym("mode")], 3n],
          [sym("sar"), [sym("val->i64"), sym("n")], 3n]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("pc"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_i64_vec_ntt",
      [[sym("v"), sym("val")], [sym("mode"), sym("val")], [sym("o"), sym("val")], [sym("n"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_i64v_inplace", sym("v")], 0n],
        [sym("tailcall"), "rt_b_i64_vec_ntt", sym("v"), sym("mode"), sym("o"), sym("n")]
      ],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_pq_ntt_chk", sym("v"), sym("mode"), sym("o"), sym("n")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("call-void"),
        "rt_w1d_pq_ntt_run",
        [
          sym("+"),
          [sym("+"), [sym("val->i64"), sym("v")], 11n],
          [sym("shl"), [sym("sar"), [sym("val->i64"), sym("o")], 3n], 3n]
        ],
        [sym("sar"), [sym("val->i64"), sym("mode")], 3n],
        [sym("sar"), [sym("val->i64"), sym("n")], 3n]
      ],
      [sym("ret"), sym("v")]
    ]
  ];
}

/**
 * NTT-domain products (`i64-vec-pqmul`): every i64 product and sum is wrapped to 61 bits (sar (shl x 3) 3) before each
 * shift, so the results equal the wrapping fixnum arithmetic of crypto_mldsa_ntt/product-at and the deferred
 * BaseCaseMultiply of crypto_mlkem_ntt/basemul-acc-at bit for bit on every input; loop bounds, offsets and twiddles
 * are public.
 */
// local
function xaAirRtW1dPqmulSw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_pqmul_dsa",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("acc"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 2048n],
          [
            sym("let*"),
            [
              [
                sym("p"),
                sym("i64"),
                [
                  sym("*"),
                  [sym("load"), sym("i64"), sym("a"), sym("i")],
                  [sym("load"), sym("i64"), sym("b"), sym("i")]
                ]
              ],
              [
                sym("s"),
                sym("i64"),
                [sym("-"), [sym("xor"), [sym("and"), sym("p"), 4294967295n], 2147483648n], 2147483648n]
              ],
              [
                sym("t0"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("xor"), [sym("and"), [sym("*"), sym("s"), 58728449n], 4294967295n], 2147483648n],
                  2147483648n
                ]
              ],
              [
                sym("m"),
                sym("i64"),
                [
                  sym("sar"),
                  [sym("sar"), [sym("shl"), [sym("-"), sym("p"), [sym("*"), sym("t0"), 8380417n]], 3n], 3n],
                  32n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("acc"), 0n],
              [sym("store"), sym("i64"), sym("d"), sym("i"), sym("m")],
              [
                sym("let*"),
                [
                  [sym("x"), sym("i64"), [sym("+"), sym("m"), [sym("load"), sym("i64"), sym("d"), sym("i")]]],
                  [
                    sym("q"),
                    sym("i64"),
                    [sym("sar"), [sym("sar"), [sym("shl"), [sym("+"), sym("x"), 4194304n], 3n], 3n], 23n]
                  ]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("d"),
                  sym("i"),
                  [sym("sar"), [sym("shl"), [sym("-"), sym("x"), [sym("*"), sym("q"), 8380417n]], 3n], 3n]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_pqmul_kem",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("k"), sym("i64")],
        [sym("asb"), sym("i64")],
        [sym("zt"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("z"), sym("ptr"), [sym("i64->ptr"), sym("zt")]],
          [sym("p"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("p"), 128n],
          [
            sym("let*"),
            [
              [
                sym("zz"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("load"), sym("i32"), sym("z"), [sym("shl"), [sym("+"), 64n, [sym("shr"), sym("p"), 1n]], 2n]]
                ]
              ],
              [
                sym("zv"),
                sym("i64"),
                [sym("if"), [sym("=="), [sym("and"), sym("p"), 1n], 0n], sym("zz"), [sym("-"), 0n, sym("zz")]]
              ],
              [sym("off"), sym("i64"), [sym("shl"), sym("p"), 4n]],
              [sym("s00"), sym("i64"), 0n],
              [sym("s11"), sym("i64"), 0n],
              [sym("s01"), sym("i64"), 0n],
              [sym("j"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), sym("k")],
              [
                sym("let*"),
                [
                  [
                    sym("aj"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("+"), sym("ap"), [sym("+"), [sym("*"), sym("j"), sym("asb")], sym("off")]]]
                  ],
                  [
                    sym("bj"),
                    sym("ptr"),
                    [sym("i64->ptr"), [sym("+"), sym("bp"), [sym("+"), [sym("shl"), sym("j"), 11n], sym("off")]]]
                  ],
                  [sym("a0"), sym("i64"), [sym("load"), sym("i64"), sym("aj"), 0n]],
                  [sym("a1"), sym("i64"), [sym("load"), sym("i64"), sym("aj"), 8n]],
                  [sym("b0"), sym("i64"), [sym("load"), sym("i64"), sym("bj"), 0n]],
                  [sym("b1"), sym("i64"), [sym("load"), sym("i64"), sym("bj"), 8n]]
                ],
                [sym("set!"), sym("s00"), [sym("+"), sym("s00"), [sym("*"), sym("a0"), sym("b0")]]],
                [sym("set!"), sym("s11"), [sym("+"), sym("s11"), [sym("*"), sym("a1"), sym("b1")]]],
                [
                  sym("set!"),
                  sym("s01"),
                  [
                    sym("+"),
                    sym("s01"),
                    [sym("+"), [sym("*"), sym("a0"), sym("b1")], [sym("*"), sym("a1"), sym("b0")]]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [
              sym("let*"),
              [
                [sym("x1"), sym("i64"), [sym("sar"), [sym("shl"), sym("s01"), 3n], 3n]],
                [
                  sym("t1"),
                  sym("i64"),
                  [sym("-"), [sym("xor"), [sym("and"), [sym("*"), sym("x1"), 62209n], 65535n], 32768n], 32768n]
                ],
                [sym("y"), sym("i64"), [sym("sar"), [sym("shl"), sym("s11"), 3n], 3n]],
                [
                  sym("ty"),
                  sym("i64"),
                  [sym("-"), [sym("xor"), [sym("and"), [sym("*"), sym("y"), 62209n], 65535n], 32768n], 32768n]
                ],
                [
                  sym("my"),
                  sym("i64"),
                  [
                    sym("sar"),
                    [sym("sar"), [sym("shl"), [sym("-"), sym("y"), [sym("*"), sym("ty"), 3329n]], 3n], 3n],
                    16n
                  ]
                ],
                [
                  sym("x0"),
                  sym("i64"),
                  [sym("sar"), [sym("shl"), [sym("+"), sym("s00"), [sym("*"), sym("my"), sym("zv")]], 3n], 3n]
                ],
                [
                  sym("t0"),
                  sym("i64"),
                  [sym("-"), [sym("xor"), [sym("and"), [sym("*"), sym("x0"), 62209n], 65535n], 32768n], 32768n]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("d"),
                sym("off"),
                [
                  sym("sar"),
                  [sym("sar"), [sym("shl"), [sym("-"), sym("x0"), [sym("*"), sym("t0"), 3329n]], 3n], 3n],
                  16n
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("d"),
                [sym("+"), sym("off"), 8n],
                [
                  sym("sar"),
                  [sym("sar"), [sym("shl"), [sym("-"), sym("x1"), [sym("*"), sym("t1"), 3329n]], 3n], 3n],
                  16n
                ]
              ]
            ]
          ],
          [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_pqmul_run",
      [
        [sym("dl"), sym("i64")],
        [sym("al"), sym("i64")],
        [sym("bl"), sym("i64")],
        [sym("spec"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("mode"), sym("i64"), [sym("and"), sym("spec"), 3n]],
          [sym("k"), sym("i64"), [sym("and"), [sym("shr"), sym("spec"), 2n], 7n]],
          [sym("asb"), sym("i64"), [sym("shl"), [sym("and"), [sym("shr"), sym("spec"), 21n], 255n], 11n]],
          [
            sym("dp"),
            sym("i64"),
            [sym("+"), sym("dl"), [sym("shl"), [sym("and"), [sym("shr"), sym("spec"), 5n], 255n], 11n]]
          ],
          [
            sym("ap"),
            sym("i64"),
            [sym("+"), sym("al"), [sym("shl"), [sym("and"), [sym("shr"), sym("spec"), 13n], 255n], 11n]]
          ],
          [
            sym("bp"),
            sym("i64"),
            [sym("+"), sym("bl"), [sym("shl"), [sym("and"), [sym("shr"), sym("spec"), 29n], 255n], 11n]]
          ],
          [sym("done"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("call"), "rt_w1d_pqc_hw_flags"], 2n], 0n],
          [
            sym("set!"),
            sym("done"),
            [
              sym("call"),
              "rt_pqmul_avx2",
              sym("dp"),
              sym("ap"),
              sym("bp"),
              [sym("if"), [sym("<"), sym("mode"), 2n], sym("mode"), [sym("or"), 2n, [sym("shl"), sym("k"), 2n]]],
              sym("asb"),
              [sym("val->i64"), [sym("data"), "rt_d_pq_mul_zeta"]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("done"), 0n],
          [
            sym("if"),
            [sym("<"), sym("mode"), 2n],
            [sym("call-void"), "rt_w1d_pqmul_dsa", sym("dp"), sym("ap"), sym("bp"), sym("mode")],
            [
              sym("call-void"),
              "rt_w1d_pqmul_kem",
              sym("dp"),
              sym("ap"),
              sym("bp"),
              sym("k"),
              sym("asb"),
              [sym("val->i64"), [sym("data"), "rt_d_mlkem_zeta"]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** `i64-vec-pqmul` entrypoints: argument checks, the copying `rt_b_` form and the in-place `rt_fbip_` form. */
// local
function xaAirRtW1dPqmulBuiltins(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_pqmul_chk",
      [[sym("d"), sym("val")], [sym("a"), sym("val")], [sym("b"), sym("val")], [sym("spec"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [
          [sym("wd"), sym("i64"), [sym("val->i64"), sym("d")]],
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("spec")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wd"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wd")], -5n], 248n], 136n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("wd")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5n], 248n], 136n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("wa")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5n], 248n], 136n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("wb")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0n]]
        ],
        [
          sym("let*"),
          [
            [sym("sp"), sym("i64"), [sym("sar"), sym("ws"), 3n]],
            [sym("mode"), sym("i64"), [sym("and"), sym("sp"), 3n]],
            [
              sym("k"),
              sym("i64"),
              [sym("if"), [sym("<"), sym("mode"), 2n], 1n, [sym("and"), [sym("shr"), sym("sp"), 2n], 7n]]
            ],
            [sym("o"), sym("i64"), [sym("shl"), [sym("and"), [sym("shr"), sym("sp"), 5n], 255n], 8n]],
            [sym("ao"), sym("i64"), [sym("shl"), [sym("and"), [sym("shr"), sym("sp"), 13n], 255n], 8n]],
            [sym("as"), sym("i64"), [sym("shl"), [sym("and"), [sym("shr"), sym("sp"), 21n], 255n], 8n]],
            [sym("bo"), sym("i64"), [sym("shl"), [sym("and"), [sym("shr"), sym("sp"), 29n], 255n], 8n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("sp"), 137438953471n],
              [sym("or"), [sym("=="), sym("mode"), 3n], [sym("=="), sym("k"), 0n]]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_pq_mul_bad"]],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), [sym("+"), sym("o"), 256n], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wd")], 3n]],
              [
                sym("or"),
                [
                  sym("u>"),
                  [sym("+"), sym("ao"), [sym("+"), [sym("*"), [sym("-"), sym("k"), 1n], sym("as")], 256n]],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3n]
                ],
                [
                  sym("u>"),
                  [sym("+"), sym("bo"), [sym("shl"), sym("k"), 8n]],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3n]
                ]
              ]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_pq_mul_bad"]],
              [sym("ret"), 0n]
            ]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_pqmul",
      [[sym("d"), sym("val")], [sym("a"), sym("val")], [sym("b"), sym("val")], [sym("spec"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_pqmul_chk", sym("d"), sym("a"), sym("b"), sym("spec")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("call-void"), "rt_w1d_sb_charge", 64n]
      ],
      [
        sym("let*"),
        [
          [
            sym("cnt"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("d")]], 3n]
          ],
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("cnt"), 3n]]],
          [sym("pc"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), sym("pc")],
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("d")], 5n]],
          sym("totb")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("pc")],
          0n,
          [
            sym("and"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("d")], 5n]], 0n],
            -5n
          ]
        ],
        [
          sym("call-void"),
          "rt_w1d_pqmul_run",
          [sym("+"), sym("pc"), 16n],
          [sym("+"), [sym("val->i64"), sym("a")], 11n],
          [sym("+"), [sym("val->i64"), sym("b")], 11n],
          [sym("sar"), [sym("val->i64"), sym("spec")], 3n]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("pc"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_i64_vec_pqmul",
      [[sym("d"), sym("val")], [sym("a"), sym("val")], [sym("b"), sym("val")], [sym("spec"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_i64v_inplace", sym("d")], 0n],
        [sym("tailcall"), "rt_b_i64_vec_pqmul", sym("d"), sym("a"), sym("b"), sym("spec")]
      ],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_pqmul_chk", sym("d"), sym("a"), sym("b"), sym("spec")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("call-void"),
        "rt_w1d_pqmul_run",
        [sym("+"), [sym("val->i64"), sym("d")], 11n],
        [sym("+"), [sym("val->i64"), sym("a")], 11n],
        [sym("+"), [sym("val->i64"), sym("b")], 11n],
        [sym("sar"), [sym("val->i64"), sym("spec")], 3n]
      ],
      [sym("ret"), sym("d")]
    ]
  ];
}

/** Complete NTT and NTT-domain product routine list merged into `xa-air-rt-w1d-aead-routines`. */
export function xaAirRtW1dPqNttRoutines(): unknown {
  return xaAppendFast(
    xaAirRtW1dPqNttSw(),
    xaAppendFast(
      xaAirRtW1dPqNttHw(),
      xaAppendFast(
        xaAirRtW1dPqNttBuiltins(),
        xaAppendFast(xaAirRtW1dPqmulSw(), xaAirRtW1dPqmulBuiltins())
      )
    )
  );
}

/** FIPS 180-4 SHA-512 round constants K[0..79] as (low32 high32) halves (Stage-0 never builds a 64-bit literal). */
export function xaAirRtW1dSha512KHalves(): unknown {
  return [
    [3609767458n, 1116352408n],
    [602891725n, 1899447441n],
    [3964484399n, 3049323471n],
    [2173295548n, 3921009573n],
    [4081628472n, 961987163n],
    [3053834265n, 1508970993n],
    [2937671579n, 2453635748n],
    [3664609560n, 2870763221n],
    [2734883394n, 3624381080n],
    [1164996542n, 310598401n],
    [1323610764n, 607225278n],
    [3590304994n, 1426881987n],
    [4068182383n, 1925078388n],
    [991336113n, 2162078206n],
    [633803317n, 2614888103n],
    [3479774868n, 3248222580n],
    [2666613458n, 3835390401n],
    [944711139n, 4022224774n],
    [2341262773n, 264347078n],
    [2007800933n, 604807628n],
    [1495990901n, 770255983n],
    [1856431235n, 1249150122n],
    [3175218132n, 1555081692n],
    [2198950837n, 1996064986n],
    [3999719339n, 2554220882n],
    [766784016n, 2821834349n],
    [2566594879n, 2952996808n],
    [3203337956n, 3210313671n],
    [1034457026n, 3336571891n],
    [2466948901n, 3584528711n],
    [3758326383n, 113926993n],
    [168717936n, 338241895n],
    [1188179964n, 666307205n],
    [1546045734n, 773529912n],
    [1522805485n, 1294757372n],
    [2643833823n, 1396182291n],
    [2343527390n, 1695183700n],
    [1014477480n, 1986661051n],
    [1206759142n, 2177026350n],
    [344077627n, 2456956037n],
    [1290863460n, 2730485921n],
    [3158454273n, 2820302411n],
    [3505952657n, 3259730800n],
    [106217008n, 3345764771n],
    [3606008344n, 3516065817n],
    [1432725776n, 3600352804n],
    [1467031594n, 4094571909n],
    [851169720n, 275423344n],
    [3100823752n, 430227734n],
    [1363258195n, 506948616n],
    [3750685593n, 659060556n],
    [3785050280n, 883997877n],
    [3318307427n, 958139571n],
    [3812723403n, 1322822218n],
    [2003034995n, 1537002063n],
    [3602036899n, 1747873779n],
    [1575990012n, 1955562222n],
    [1125592928n, 2024104815n],
    [2716904306n, 2227730452n],
    [442776044n, 2361852424n],
    [593698344n, 2428436474n],
    [3733110249n, 2756734187n],
    [2999351573n, 3204031479n],
    [3815920427n, 3329325298n],
    [3928383900n, 3391569614n],
    [566280711n, 3515267271n],
    [3454069534n, 3940187606n],
    [4000239992n, 4118630271n],
    [1914138554n, 116418474n],
    [2731055270n, 174292421n],
    [3203993006n, 289380356n],
    [320620315n, 460393269n],
    [587496836n, 685471733n],
    [1086792851n, 852142971n],
    [365543100n, 1017036298n],
    [2618297676n, 1126000580n],
    [3409855158n, 1288033470n],
    [4234509866n, 1501505948n],
    [987167468n, 1607167915n],
    [1246189591n, 1816402316n]
  ];
}

/** SHA-512 initial hash value H(0) as (low32 high32) halves. */
export function xaAirRtW1dSha512IvHalves(): unknown {
  return [
    [4089235720n, 1779033703n],
    [2227873595n, 3144134277n],
    [4271175723n, 1013904242n],
    [1595750129n, 2773480762n],
    [2917565137n, 1359893119n],
    [725511199n, 2600822924n],
    [4215389547n, 528734635n],
    [327033209n, 1541459225n]
  ];
}

/** SHA-384 initial hash value H(0) as (low32 high32) halves. */
export function xaAirRtW1dSha384IvHalves(): unknown {
  return [
    [3238371032n, 3418070365n],
    [914150663n, 1654270250n],
    [812702999n, 2438529370n],
    [4144912697n, 355462360n],
    [4290775857n, 1731405415n],
    [1750603025n, 2394180231n],
    [1694076839n, 3675008525n],
    [3204075428n, 1203062813n]
  ];
}

/** SHA-512 data: round constants, both initial hash values (little-endian u64 slots) and the lazy HW flag word. */
export function xaAirRtW1dSha512Data(): unknown {
  return [
    [sym("data"), "rt_d_sha512_k", "raw", xaAirRtW1dKkRcBytes(xaAirRtW1dSha512KHalves(), null)],
    [sym("data"), "rt_d_sha512_iv", "raw", xaAirRtW1dKkRcBytes(xaAirRtW1dSha512IvHalves(), null)],
    [sym("data"), "rt_d_sha384_iv", "raw", xaAirRtW1dKkRcBytes(xaAirRtW1dSha384IvHalves(), null)],
    [sym("data"), "rt_d_sha512_hw_flags", "raw", [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]]
  ];
}

/** 64-bit rotate right of the expression `x` by the constant `n`. */
export function xaAirRtW1dRotr64(x: unknown, n: unknown): unknown {
  return [sym("or"), [sym("shr"), x, n], [sym("shl"), x, (64n - n)]];
}

/**
 * Bindings producing the message word `w0` for round position `idx` (0..15): a big-endian block load, or with
 * `is-sched` the schedule W[t] = s1(W[t-2]) + W[t-7] + s0(W[t-15]) + W[t-16] over the rolling 16-word buffer `wp`.
 */
export function xaAirRtW1dSha512W(idx: unknown, isSched: unknown): unknown {
  if (al_truthy(isSched)) {
    return [
      [sym("y15"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), (8n * al_mod((idx + 1n), 16n))]],
      [sym("y2"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), (8n * al_mod((idx + 14n), 16n))]],
      [
        sym("w0"),
        sym("i64"),
        [
          sym("+"),
          [sym("load"), sym("i64"), sym("wp"), (8n * idx)],
          [sym("load"), sym("i64"), sym("wp"), (8n * al_mod((idx + 9n), 16n))],
          [
            sym("xor"),
            xaAirRtW1dRotr64(sym("y15"), 1n),
            xaAirRtW1dRotr64(sym("y15"), 8n),
            [sym("shr"), sym("y15"), 7n]
          ],
          [
            sym("xor"),
            xaAirRtW1dRotr64(sym("y2"), 19n),
            xaAirRtW1dRotr64(sym("y2"), 61n),
            [sym("shr"), sym("y2"), 6n]
          ]
        ]
      ]
    ];
  } else {
    return [[sym("w0"), sym("i64"), [sym("bswap64"), [sym("load"), sym("i64"), sym("bp"), (8n * idx)]]]];
  }
}

/** One unrolled SHA-512 round at position `idx` over the rotating state variable names `sv` (a..h). */
export function xaAirRtW1dSha512RoundForm(idx: unknown, isSched: unknown, sv: unknown): unknown {
  const va = nth(0n, sv);
  const vb = nth(1n, sv);
  const vc = nth(2n, sv);
  const vd = nth(3n, sv);
  const ve = nth(4n, sv);
  const vf = nth(5n, sv);
  const vg = nth(6n, sv);
  const vh = nth(7n, sv);
  return [
    sym("let*"),
    append(
      xaAirRtW1dSha512W(idx, isSched),
      [
        [
          sym("t1"),
          sym("i64"),
          [
            sym("+"),
            vh,
            [sym("xor"), xaAirRtW1dRotr64(ve, 14n), xaAirRtW1dRotr64(ve, 18n), xaAirRtW1dRotr64(ve, 41n)]
          ]
        ]
      ]
    ),
    [sym("store"), sym("i64"), sym("wp"), (idx * 8n), sym("w0")],
    [
      sym("set!"),
      sym("t1"),
      [
        sym("+"),
        sym("t1"),
        [sym("xor"), vg, [sym("and"), ve, [sym("xor"), vf, vg]]],
        [sym("load"), sym("i64"), sym("kp"), (idx * 8n)],
        sym("w0")
      ]
    ],
    [sym("set!"), vd, [sym("+"), vd, sym("t1")]],
    [
      sym("set!"),
      vh,
      [
        sym("+"),
        sym("t1"),
        [sym("xor"), xaAirRtW1dRotr64(va, 28n), xaAirRtW1dRotr64(va, 34n), xaAirRtW1dRotr64(va, 39n)],
        [sym("or"), [sym("and"), va, vb], [sym("and"), vc, [sym("or"), va, vb]]]
      ]
    ]
  ];
}

/** 16 consecutive SHA-512 round forms from position `idx`, rotating the state variable names each round. */
export function xaAirRtW1dSha512Rounds(idx: unknown, isSched: unknown, sv: unknown, acc: unknown): unknown {
  if ((idx >= 16n)) {
    return reverse(acc);
  } else {
    return xaAirRtW1dSha512Rounds((idx + 1n), isSched, [
      nth(7n, sv),
      nth(0n, sv),
      nth(1n, sv),
      nth(2n, sv),
      nth(3n, sv),
      nth(4n, sv),
      nth(5n, sv),
      nth(6n, sv)
    ], cons(xaAirRtW1dSha512RoundForm(idx, isSched, sv), acc));
  }
}

/**
 * Portable `rt_w1d_sha512_block_sw(st, blk, kp)`: one 128-byte block, rounds 0..15 from the block then 4 x 16
 * scheduled rounds, with the round constants at `kp`.
 */
export function xaAirRtW1dSha512BlockRoutine(): unknown {
  const sv = [sym("a"), sym("b"), sym("c"), sym("d"), sym("e"), sym("f"), sym("g"), sym("h")];
  return [
    sym("routine"),
    "rt_w1d_sha512_block_sw",
    [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")], [sym("kp0"), sym("ptr")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("wp"), sym("ptr"), [sym("alloca"), 128n]],
        [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
        [sym("kp"), sym("ptr"), sym("kp0")],
        [sym("a"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
        [sym("b"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8n]],
        [sym("c"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16n]],
        [sym("d"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24n]],
        [sym("e"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32n]],
        [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 40n]],
        [sym("g"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 48n]],
        [sym("h"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 56n]],
        [sym("rem"), sym("i64"), 4n]
      ],
      cons(sym("progn"), xaAirRtW1dSha512Rounds(0n, null, sv, null)),
      [
        sym("while"),
        [sym(">"), sym("rem"), 0n],
        cons(
          sym("progn"),
          cons(
            [sym("set!"), sym("kp"), [sym("ptr+"), sym("kp"), 128n]],
            append(
              xaAirRtW1dSha512Rounds(0n, true, sv, null),
              [[sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1n]]]
            )
          )
        )
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        0n,
        [sym("+"), [sym("load"), sym("i64"), sym("st"), 0n], sym("a")]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        8n,
        [sym("+"), [sym("load"), sym("i64"), sym("st"), 8n], sym("b")]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        16n,
        [sym("+"), [sym("load"), sym("i64"), sym("st"), 16n], sym("c")]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        24n,
        [sym("+"), [sym("load"), sym("i64"), sym("st"), 24n], sym("d")]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        32n,
        [sym("+"), [sym("load"), sym("i64"), sym("st"), 32n], sym("e")]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        40n,
        [sym("+"), [sym("load"), sym("i64"), sym("st"), 40n], sym("f")]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        48n,
        [sym("+"), [sym("load"), sym("i64"), sym("st"), 48n], sym("g")]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        56n,
        [sym("+"), [sym("load"), sym("i64"), sym("st"), 56n], sym("h")]
      ],
      [sym("call-void"), "rt_w1d_aead_zero_buf", sym("wp"), 128n]
    ]
  ];
}

/** SHA-512 multi-block driver, padding/finalization and the `bytes-sha512` / `bytes-sha384` builtin entrypoints. */
// local
function xaAirRtW1dSha512Drivers(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sha512_hw_flags",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha512_hw_flags"]]]],
          [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0n]]
        ],
        [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), sym("f")]],
        [
          sym("let"),
          [[sym("v"), sym("i64"), [sym("call"), "rt_sha512_hw_probe", 0n]]],
          [sym("store"), sym("i64"), sym("p"), 0n, sym("v")],
          [sym("ret"), sym("v")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sha512_blocks",
      [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("kp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha512_k"]]]],
          [sym("fl"), sym("i64"), [sym("call"), "rt_w1d_sha512_hw_flags"]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("n"), 0n], [sym("!="), [sym("and"), sym("fl"), 4n], 0n]],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                "rt_sha512_blocks_avx512",
                [sym("ptr->i64"), sym("st")],
                sym("blk"),
                sym("n"),
                [sym("ptr->i64"), sym("kp")]
              ],
              1n
            ],
            [sym("set!"), sym("i"), sym("n")]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("<"), sym("i"), sym("n")], [sym("!="), [sym("and"), sym("fl"), 2n], 0n]],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                "rt_sha512_blocks_hw",
                [sym("ptr->i64"), sym("st")],
                sym("blk"),
                sym("n"),
                [sym("ptr->i64"), sym("kp")]
              ],
              1n
            ],
            [sym("set!"), sym("i"), sym("n")]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("call-void"),
            "rt_w1d_sha512_block_sw",
            sym("st"),
            [sym("+"), sym("blk"), [sym("shl"), sym("i"), 7n]],
            sym("kp")
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sha512_raw",
      [
        [sym("mp"), sym("i64")],
        [sym("mlen"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("olen"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("iv"),
            sym("ptr"),
            [
              sym("i64->ptr"),
              [
                sym("if"),
                [sym("=="), sym("olen"), 48n],
                [sym("val->i64"), [sym("data"), "rt_d_sha384_iv"]],
                [sym("val->i64"), [sym("data"), "rt_d_sha512_iv"]]
              ]
            ]
          ],
          [sym("scr"), sym("ptr"), [sym("alloca"), 320n]],
          [sym("st"), sym("ptr"), sym("scr")],
          [sym("blk"), sym("ptr"), [sym("ptr+"), sym("scr"), 64n]],
          [sym("nfull"), sym("i64"), [sym("shr"), sym("mlen"), 7n]],
          [sym("rem"), sym("i64"), [sym("and"), sym("mlen"), 127n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("memcpy"), sym("st"), sym("iv"), 64n],
        [sym("call-void"), "rt_w1d_sha512_blocks", sym("st"), sym("mp"), sym("nfull")],
        [sym("memset"), sym("blk"), [sym("trunc"), sym("i8"), 0n], 256n],
        [
          sym("memcpy"),
          sym("blk"),
          [sym("i64->ptr"), [sym("+"), sym("mp"), [sym("shl"), sym("nfull"), 7n]]],
          sym("rem")
        ],
        [sym("store"), sym("i8"), sym("blk"), sym("rem"), [sym("trunc"), sym("i8"), 128n]],
        [
          sym("let"),
          [[sym("nb"), sym("i64"), [sym("if"), [sym(">="), sym("rem"), 112n], 2n, 1n]]],
          [
            sym("store"),
            sym("i64"),
            sym("blk"),
            [sym("-"), [sym("shl"), sym("nb"), 7n], 16n],
            [sym("bswap64"), [sym("shr"), sym("mlen"), 61n]]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("blk"),
            [sym("-"), [sym("shl"), sym("nb"), 7n], 8n],
            [sym("bswap64"), [sym("shl"), sym("mlen"), 3n]]
          ],
          [sym("call-void"), "rt_w1d_sha512_blocks", sym("st"), [sym("ptr->i64"), sym("blk")], sym("nb")]
        ],
        [
          sym("let"),
          [[sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("olen")],
            [
              sym("store"),
              sym("i64"),
              sym("o"),
              sym("i"),
              [sym("bswap64"), [sym("load"), sym("i64"), sym("st"), sym("i")]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
          ]
        ],
        [sym("memset"), sym("scr"), [sym("trunc"), sym("i8"), 0n], 320n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sha512_str",
      [[sym("s"), sym("val")], [sym("olen"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("call-void"),
            "rt_w1d_sb_charge",
            [
              sym("+"),
              1n,
              [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n], 7n]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("olen")]],
            [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]]
          ],
          [
            sym("call-void"),
            "rt_w1d_sha512_raw",
            [sym("+"), sym("os"), 16n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n],
            [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n],
            sym("olen")
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_sha512",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_sha512_str", sym("s"), 64n]
    ],
    [
      sym("routine"),
      "rt_b_bytes_sha384",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_w1d_sha512_str", sym("s"), 48n]
    ]
  ];
}

/** Complete SHA-512 / SHA-384 routine list merged into `xa-air-rt-w1d-aead-routines`. */
export function xaAirRtW1dSha512Routines(): unknown {
  return cons(xaAirRtW1dSha512BlockRoutine(), xaAirRtW1dSha512Drivers());
}

/** The cached ECC HW flag word and the field VM error string. */
export function xaAirRtW1dEccData(): unknown {
  return [
    [sym("data"), "rt_d_ecc_hw_flags", "raw", [0n, 0n, 0n, 0n, 0n, 0n, 0n, 0n]],
    [
      sym("data"),
      "rt_d_ecc_bad",
      "string",
      "i64-vec-ecc: invalid instruction, lane range or code range\n"
    ]
  ];
}

/** Portable 4 x 64-bit field arithmetic (part 1): 8-word schoolbook product and GF(2^255 - 19) fold/reduce. */
// local
function xaAirRtW1dEccArithLo(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_prod",
      [[sym("tp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [true, sym("ptr"), [sym("i64->ptr"), sym("tp")]],
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("store"), sym("i64"), true, 0n, 0n],
        [sym("store"), sym("i64"), true, 8n, 0n],
        [sym("store"), sym("i64"), true, 16n, 0n],
        [sym("store"), sym("i64"), true, 24n, 0n],
        [
          sym("while"),
          [sym("<"), sym("i"), 32n],
          [
            sym("let"),
            [
              [sym("bi"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("i")]],
              [sym("c"), sym("i64"), 0n],
              [sym("j"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), 32n],
              [
                sym("let*"),
                [
                  [sym("aj"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("j")]],
                  [sym("x"), sym("i64"), [sym("load"), sym("i64"), true, [sym("+"), sym("i"), sym("j")]]],
                  [sym("s"), sym("i64"), [sym("+"), sym("x"), [sym("*"), sym("aj"), sym("bi")]]],
                  [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
                ],
                [sym("store"), sym("i64"), true, [sym("+"), sym("i"), sym("j")], sym("s2")],
                [
                  sym("set!"),
                  sym("c"),
                  [
                    sym("+"),
                    [sym("umulh"), sym("aj"), sym("bi")],
                    [
                      sym("+"),
                      [sym("select"), [sym("u<"), sym("s"), sym("x")], 1n, 0n],
                      [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1n, 0n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
            ],
            [sym("store"), sym("i64"), true, [sym("+"), sym("i"), 32n], sym("c")]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_fold25519",
      [[sym("dp"), sym("i64")], [sym("k"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("c"), sym("i64"), sym("k")],
          [sym("r"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("r"), 2n],
          [
            sym("let"),
            [[sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), 32n],
              [
                sym("let"),
                [[sym("s"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("d"), sym("i")], sym("c")]]],
                [sym("store"), sym("i64"), sym("d"), sym("i"), sym("s")],
                [sym("set!"), sym("c"), [sym("select"), [sym("u<"), sym("s"), sym("c")], 1n, 0n]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
            ]
          ],
          [sym("set!"), sym("c"), [sym("*"), sym("c"), 38n]],
          [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_unfold25519",
      [[sym("dp"), sym("i64")], [sym("k"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("c"), sym("i64"), sym("k")],
          [sym("r"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("r"), 2n],
          [
            sym("let"),
            [[sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), 32n],
              [
                sym("let"),
                [[sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("i")]]],
                [sym("store"), sym("i64"), sym("d"), sym("i"), [sym("-"), sym("x"), sym("c")]],
                [sym("set!"), sym("c"), [sym("select"), [sym("u<"), sym("x"), sym("c")], 1n, 0n]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
            ]
          ],
          [sym("set!"), sym("c"), [sym("*"), sym("c"), 38n]],
          [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_red25519",
      [[sym("dp"), sym("i64")], [sym("tp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [true, sym("ptr"), [sym("i64->ptr"), sym("tp")]],
          [sym("c"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 32n],
          [
            sym("let*"),
            [
              [sym("h"), sym("i64"), [sym("load"), sym("i64"), true, [sym("+"), sym("i"), 32n]]],
              [sym("x"), sym("i64"), [sym("load"), sym("i64"), true, sym("i")]],
              [sym("s"), sym("i64"), [sym("+"), sym("x"), [sym("*"), sym("h"), 38n]]],
              [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
            ],
            [sym("store"), sym("i64"), sym("d"), sym("i"), sym("s2")],
            [
              sym("set!"),
              sym("c"),
              [
                sym("+"),
                [sym("umulh"), sym("h"), 38n],
                [
                  sym("+"),
                  [sym("select"), [sym("u<"), sym("s"), sym("x")], 1n, 0n],
                  [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1n, 0n]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [sym("call-void"), "rt_w1d_ecc_fold25519", sym("dp"), [sym("*"), sym("c"), 38n]]
      ]
    ]
  ];
}

/**
 * Portable 4 x 64-bit field arithmetic (part 2): P-256 Montgomery reduction (m = t[i] since -p^-1 = 1 mod 2^64)
 * and portable add, sub, mul, sqr entrypoints.
 */
// local
function xaAirRtW1dEccArithHi(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_pw",
      [[sym("i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("select"),
          [sym("=="), sym("i"), 0n],
          -1n,
          [
            sym("select"),
            [sym("=="), sym("i"), 1n],
            4294967295n,
            [sym("select"), [sym("=="), sym("i"), 2n], 0n, -4294967295n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_csubp",
      [[sym("dp"), sym("i64")], [sym("sp"), sym("i64")], [sym("top"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("s"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
          [sym("u"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("w"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 4n],
          [
            sym("let*"),
            [
              [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("s"), [sym("shl"), sym("i"), 3n]]],
              [sym("pj"), sym("i64"), [sym("call"), "rt_w1d_ecc_pw", sym("i")]],
              [sym("y"), sym("i64"), [sym("-"), sym("x"), sym("pj")]]
            ],
            [sym("store"), sym("i64"), sym("u"), [sym("shl"), sym("i"), 3n], [sym("-"), sym("y"), sym("w")]],
            [
              sym("set!"),
              sym("w"),
              [
                sym("+"),
                [sym("select"), [sym("u<"), sym("x"), sym("pj")], 1n, 0n],
                [sym("select"), [sym("u<"), sym("y"), sym("w")], 1n, 0n]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("let"),
          [
            [
              sym("keep"),
              sym("i64"),
              [sym("-"), 0n, [sym("select"), [sym("u<"), sym("top"), sym("w")], 1n, 0n]]
            ],
            [sym("j"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("j"), 32n],
            [
              sym("let"),
              [
                [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("s"), sym("j")]],
                [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("u"), sym("j")]]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("d"),
                sym("j"),
                [sym("xor"), sym("y"), [sym("and"), sym("keep"), [sym("xor"), sym("x"), sym("y")]]]
              ],
              [sym("store"), sym("i64"), sym("u"), sym("j"), 0n]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_redp256",
      [[sym("dp"), sym("i64")], [sym("tp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [true, sym("ptr"), [sym("i64->ptr"), sym("tp")]],
          [sym("top"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 4n],
          [
            sym("let"),
            [
              [sym("m"), sym("i64"), [sym("load"), sym("i64"), true, [sym("shl"), sym("i"), 3n]]],
              [sym("c"), sym("i64"), 0n],
              [sym("j"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), 4n],
              [
                sym("let*"),
                [
                  [sym("pj"), sym("i64"), [sym("call"), "rt_w1d_ecc_pw", sym("j")]],
                  [sym("o"), sym("i64"), [sym("shl"), [sym("+"), sym("i"), sym("j")], 3n]],
                  [sym("x"), sym("i64"), [sym("load"), sym("i64"), true, sym("o")]],
                  [sym("s"), sym("i64"), [sym("+"), sym("x"), [sym("*"), sym("m"), sym("pj")]]],
                  [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
                ],
                [sym("store"), sym("i64"), true, sym("o"), sym("s2")],
                [
                  sym("set!"),
                  sym("c"),
                  [
                    sym("+"),
                    [sym("umulh"), sym("m"), sym("pj")],
                    [
                      sym("+"),
                      [sym("select"), [sym("u<"), sym("s"), sym("x")], 1n, 0n],
                      [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1n, 0n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [
              sym("let"),
              [[sym("k"), sym("i64"), [sym("shl"), [sym("+"), sym("i"), 4n], 3n]]],
              [
                sym("while"),
                [sym("<"), sym("k"), 64n],
                [
                  sym("let"),
                  [[sym("s"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), true, sym("k")], sym("c")]]],
                  [sym("store"), sym("i64"), true, sym("k"), sym("s")],
                  [sym("set!"), sym("c"), [sym("select"), [sym("u<"), sym("s"), sym("c")], 1n, 0n]]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
              ]
            ],
            [sym("set!"), sym("top"), [sym("+"), sym("top"), sym("c")]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("call-void"), "rt_w1d_ecc_csubp", sym("dp"), [sym("+"), sym("tp"), 32n], sym("top")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_add",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("f"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("c"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 32n],
          [
            sym("let*"),
            [
              [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("i")]],
              [sym("s"), sym("i64"), [sym("+"), sym("x"), [sym("load"), sym("i64"), sym("b"), sym("i")]]],
              [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
            ],
            [sym("store"), sym("i64"), sym("d"), sym("i"), sym("s2")],
            [
              sym("set!"),
              sym("c"),
              [
                sym("+"),
                [sym("select"), [sym("u<"), sym("s"), sym("x")], 1n, 0n],
                [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1n, 0n]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("f"), 0n],
          [sym("call-void"), "rt_w1d_ecc_fold25519", sym("dp"), [sym("*"), sym("c"), 38n]],
          [sym("call-void"), "rt_w1d_ecc_csubp", sym("dp"), sym("dp"), sym("c")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_sub",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("f"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("w"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 32n],
          [
            sym("let*"),
            [
              [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("i")]],
              [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("i")]],
              [sym("z"), sym("i64"), [sym("-"), sym("x"), sym("y")]]
            ],
            [sym("store"), sym("i64"), sym("d"), sym("i"), [sym("-"), sym("z"), sym("w")]],
            [
              sym("set!"),
              sym("w"),
              [
                sym("+"),
                [sym("select"), [sym("u<"), sym("x"), sym("y")], 1n, 0n],
                [sym("select"), [sym("u<"), sym("z"), sym("w")], 1n, 0n]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("f"), 0n],
          [sym("call-void"), "rt_w1d_ecc_unfold25519", sym("dp"), [sym("*"), sym("w"), 38n]],
          [
            sym("let"),
            [
              [sym("m"), sym("i64"), [sym("-"), 0n, sym("w")]],
              [sym("c"), sym("i64"), 0n],
              [sym("j"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), 4n],
              [
                sym("let*"),
                [
                  [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("d"), [sym("shl"), sym("j"), 3n]]],
                  [
                    sym("s"),
                    sym("i64"),
                    [sym("+"), sym("x"), [sym("and"), sym("m"), [sym("call"), "rt_w1d_ecc_pw", sym("j")]]]
                  ],
                  [sym("s2"), sym("i64"), [sym("+"), sym("s"), sym("c")]]
                ],
                [sym("store"), sym("i64"), sym("d"), [sym("shl"), sym("j"), 3n], sym("s2")],
                [
                  sym("set!"),
                  sym("c"),
                  [
                    sym("+"),
                    [sym("select"), [sym("u<"), sym("s"), sym("x")], 1n, 0n],
                    [sym("select"), [sym("u<"), sym("s2"), sym("s")], 1n, 0n]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_mul",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("f"), sym("i64")],
        [sym("tp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_w1d_ecc_prod", sym("tp"), sym("ap"), sym("bp")],
      [
        sym("if"),
        [sym("=="), sym("f"), 0n],
        [sym("call-void"), "rt_w1d_ecc_red25519", sym("dp"), sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_redp256", sym("dp"), sym("tp")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_sqr",
      [
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("f"), sym("i64")],
        [sym("tp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("src"), sym("i64"), sym("ap")], [sym("k"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("k"), sym("n")],
          [sym("call-void"), "rt_w1d_ecc_prod", sym("tp"), sym("src"), sym("src")],
          [
            sym("if"),
            [sym("=="), sym("f"), 0n],
            [sym("call-void"), "rt_w1d_ecc_red25519", sym("dp"), sym("tp")],
            [sym("call-void"), "rt_w1d_ecc_redp256", sym("dp"), sym("tp")]
          ],
          [sym("set!"), sym("src"), sym("dp")],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ]
      ]
    ]
  ];
}

/** Slot moves and conversions of the field VM: masked swap / move / table scan, limb packing and canonical unpacking. */
// local
function xaAirRtW1dEccMoves(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_cswap",
      [[sym("ap"), sym("i64")], [sym("bp"), sym("i64")], [sym("n"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let*"),
            [
              [sym("o"), sym("i64"), [sym("shl"), sym("i"), 3n]],
              [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("a"), sym("o")]],
              [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("b"), sym("o")]],
              [sym("z"), sym("i64"), [sym("and"), sym("m"), [sym("xor"), sym("x"), sym("y")]]]
            ],
            [sym("store"), sym("i64"), sym("a"), sym("o"), [sym("xor"), sym("x"), sym("z")]],
            [sym("store"), sym("i64"), sym("b"), sym("o"), [sym("xor"), sym("y"), sym("z")]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_cmov",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let*"),
            [
              [sym("o"), sym("i64"), [sym("shl"), sym("i"), 3n]],
              [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("o")]]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("d"),
              sym("o"),
              [
                sym("xor"),
                sym("x"),
                [sym("and"), sym("m"), [sym("xor"), sym("x"), [sym("load"), sym("i64"), sym("a"), sym("o")]]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_lookup",
      [
        [sym("dp"), sym("i64")],
        [sym("tp"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("e"), sym("i64")],
        [sym("k"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]], [sym("j"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("n")],
          [sym("store"), sym("i64"), sym("d"), [sym("shl"), sym("j"), 3n], 0n],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("e")],
            [
              sym("let*"),
              [
                [sym("x"), sym("i64"), [sym("xor"), sym("i"), sym("k")]],
                [
                  sym("m"),
                  sym("i64"),
                  [sym("-"), [sym("shr"), [sym("or"), sym("x"), [sym("-"), 0n, sym("x")]], 63n], 1n]
                ],
                [
                  sym("a"),
                  sym("ptr"),
                  [sym("i64->ptr"), [sym("+"), sym("tp"), [sym("shl"), [sym("*"), sym("i"), sym("n")], 3n]]]
                ],
                [sym("q"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("q"), sym("n")],
                [
                  sym("let*"),
                  [
                    [sym("o"), sym("i64"), [sym("shl"), sym("q"), 3n]],
                    [sym("v"), sym("i64"), [sym("load"), sym("i64"), sym("d"), sym("o")]]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("d"),
                    sym("o"),
                    [
                      sym("xor"),
                      sym("v"),
                      [sym("and"), sym("m"), [sym("xor"), sym("v"), [sym("load"), sym("i64"), sym("a"), sym("o")]]]
                    ]
                  ]
                ],
                [sym("set!"), sym("q"), [sym("+"), sym("q"), 1n]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_pack",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("f"), sym("i64")], [sym("tp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("w"), sym("ptr"), [sym("i64->ptr"), sym("tp")]],
          [sym("r"), sym("i64"), [sym("+"), 51n, sym("f")]],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("store"), sym("i64"), sym("w"), 0n, 0n],
        [sym("store"), sym("i64"), sym("w"), 8n, 0n],
        [sym("store"), sym("i64"), sym("w"), 16n, 0n],
        [sym("store"), sym("i64"), sym("w"), 24n, 0n],
        [sym("store"), sym("i64"), sym("w"), 32n, 0n],
        [
          sym("while"),
          [sym("<"), sym("i"), 5n],
          [
            sym("let*"),
            [
              [
                sym("x"),
                sym("i64"),
                [sym("and"), [sym("load"), sym("i64"), sym("a"), [sym("shl"), sym("i"), 3n]], 4503599627370495n]
              ],
              [sym("s"), sym("i64"), [sym("*"), sym("i"), sym("r")]],
              [sym("o"), sym("i64"), [sym("and"), sym("s"), 63n]],
              [sym("k"), sym("i64"), [sym("shl"), [sym("shr"), sym("s"), 6n], 3n]],
              [sym("lo"), sym("i64"), [sym("shl"), sym("x"), sym("o")]],
              [sym("hi"), sym("i64"), [sym("shr"), [sym("shr"), sym("x"), 1n], [sym("-"), 63n, sym("o")]]],
              [sym("y"), sym("i64"), [sym("load"), sym("i64"), sym("w"), sym("k")]],
              [sym("s1"), sym("i64"), [sym("+"), sym("y"), sym("lo")]],
              [
                sym("c"),
                sym("i64"),
                [sym("+"), sym("hi"), [sym("select"), [sym("u<"), sym("s1"), sym("y")], 1n, 0n]]
              ],
              [sym("q"), sym("i64"), [sym("+"), sym("k"), 8n]]
            ],
            [sym("store"), sym("i64"), sym("w"), sym("k"), sym("s1")],
            [
              sym("while"),
              [sym("<"), sym("q"), 40n],
              [
                sym("let"),
                [[sym("z"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("w"), sym("q")], sym("c")]]],
                [sym("store"), sym("i64"), sym("w"), sym("q"), sym("z")],
                [sym("set!"), sym("c"), [sym("select"), [sym("u<"), sym("z"), sym("c")], 1n, 0n]]
              ],
              [sym("set!"), sym("q"), [sym("+"), sym("q"), 8n]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("f"), 0n],
          [
            sym("let"),
            [
              [
                sym("h"),
                sym("i64"),
                [
                  sym("or"),
                  [sym("shr"), [sym("load"), sym("i64"), sym("w"), 24n], 63n],
                  [sym("shl"), [sym("load"), sym("i64"), sym("w"), 32n], 1n]
                ]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("w"),
              24n,
              [sym("and"), [sym("load"), sym("i64"), sym("w"), 24n], 9223372036854775807n]
            ],
            [sym("call-void"), "rt_w1d_ecc_fold25519", sym("tp"), [sym("*"), sym("h"), 19n]]
          ],
          [
            sym("let"),
            [
              [sym("h"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 32n]],
              [sym("c"), sym("i64"), 0n],
              [sym("j"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), 4n],
              [
                sym("let*"),
                [
                  [sym("pj"), sym("i64"), [sym("call"), "rt_w1d_ecc_pw", sym("j")]],
                  [sym("x"), sym("i64"), [sym("load"), sym("i64"), sym("w"), [sym("shl"), sym("j"), 3n]]],
                  [sym("lo"), sym("i64"), [sym("*"), sym("h"), sym("pj")]],
                  [sym("y"), sym("i64"), [sym("-"), sym("x"), sym("lo")]]
                ],
                [sym("store"), sym("i64"), sym("w"), [sym("shl"), sym("j"), 3n], [sym("-"), sym("y"), sym("c")]],
                [
                  sym("set!"),
                  sym("c"),
                  [
                    sym("+"),
                    [sym("umulh"), sym("h"), sym("pj")],
                    [
                      sym("+"),
                      [sym("select"), [sym("u<"), sym("x"), sym("lo")], 1n, 0n],
                      [sym("select"), [sym("u<"), sym("y"), sym("c")], 1n, 0n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [sym("call-void"), "rt_w1d_ecc_csubp", sym("tp"), sym("tp"), [sym("-"), sym("h"), sym("c")]]
          ]
        ],
        [sym("memcpy"), sym("d"), sym("w"), 32n],
        [sym("store"), sym("i64"), sym("w"), 32n, 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_unpack",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("f"), sym("i64")], [sym("tp"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("w"), sym("ptr"), [sym("i64->ptr"), sym("tp")]]
        ],
        [sym("memcpy"), sym("w"), [sym("i64->ptr"), sym("ap")], 32n],
        [
          sym("if"),
          [sym("=="), sym("f"), 0n],
          [
            sym("let"),
            [[sym("h"), sym("i64"), [sym("shr"), [sym("load"), sym("i64"), sym("w"), 24n], 63n]]],
            [
              sym("store"),
              sym("i64"),
              sym("w"),
              24n,
              [sym("and"), [sym("load"), sym("i64"), sym("w"), 24n], 9223372036854775807n]
            ],
            [sym("call-void"), "rt_w1d_ecc_fold25519", sym("tp"), [sym("*"), sym("h"), 19n]],
            [
              sym("let*"),
              [
                [sym("v0"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 0n]],
                [sym("v1"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 8n]],
                [sym("v2"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 16n]],
                [sym("v3"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 24n]],
                [sym("s0"), sym("i64"), [sym("+"), sym("v0"), 19n]],
                [sym("c0"), sym("i64"), [sym("select"), [sym("u<"), sym("s0"), sym("v0")], 1n, 0n]],
                [sym("s1"), sym("i64"), [sym("+"), sym("v1"), sym("c0")]],
                [sym("c1"), sym("i64"), [sym("select"), [sym("u<"), sym("s1"), sym("v1")], 1n, 0n]],
                [sym("s2"), sym("i64"), [sym("+"), sym("v2"), sym("c1")]],
                [sym("c2"), sym("i64"), [sym("select"), [sym("u<"), sym("s2"), sym("v2")], 1n, 0n]],
                [sym("s3"), sym("i64"), [sym("+"), sym("v3"), sym("c2")]],
                [sym("m"), sym("i64"), [sym("-"), 0n, [sym("shr"), sym("s3"), 63n]]],
                [
                  sym("x0"),
                  sym("i64"),
                  [sym("xor"), sym("v0"), [sym("and"), sym("m"), [sym("xor"), sym("v0"), sym("s0")]]]
                ],
                [
                  sym("x1"),
                  sym("i64"),
                  [sym("xor"), sym("v1"), [sym("and"), sym("m"), [sym("xor"), sym("v1"), sym("s1")]]]
                ],
                [
                  sym("x2"),
                  sym("i64"),
                  [sym("xor"), sym("v2"), [sym("and"), sym("m"), [sym("xor"), sym("v2"), sym("s2")]]]
                ],
                [
                  sym("x3"),
                  sym("i64"),
                  [
                    sym("and"),
                    [sym("xor"), sym("v3"), [sym("and"), sym("m"), [sym("xor"), sym("v3"), sym("s3")]]],
                    9223372036854775807n
                  ]
                ],
                [sym("k"), sym("i64"), 2251799813685247n]
              ],
              [sym("store"), sym("i64"), sym("d"), 0n, [sym("and"), sym("x0"), sym("k")]],
              [
                sym("store"),
                sym("i64"),
                sym("d"),
                8n,
                [sym("and"), [sym("or"), [sym("shr"), sym("x0"), 51n], [sym("shl"), sym("x1"), 13n]], sym("k")]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("d"),
                16n,
                [sym("and"), [sym("or"), [sym("shr"), sym("x1"), 38n], [sym("shl"), sym("x2"), 26n]], sym("k")]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("d"),
                24n,
                [sym("and"), [sym("or"), [sym("shr"), sym("x2"), 25n], [sym("shl"), sym("x3"), 39n]], sym("k")]
              ],
              [sym("store"), sym("i64"), sym("d"), 32n, [sym("shr"), sym("x3"), 12n]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("v0"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 0n]],
              [sym("v1"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 8n]],
              [sym("v2"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 16n]],
              [sym("v3"), sym("i64"), [sym("load"), sym("i64"), sym("w"), 24n]],
              [sym("k"), sym("i64"), 4503599627370495n]
            ],
            [sym("store"), sym("i64"), sym("d"), 0n, [sym("and"), sym("v0"), sym("k")]],
            [
              sym("store"),
              sym("i64"),
              sym("d"),
              8n,
              [sym("and"), [sym("or"), [sym("shr"), sym("v0"), 52n], [sym("shl"), sym("v1"), 12n]], sym("k")]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("d"),
              16n,
              [sym("and"), [sym("or"), [sym("shr"), sym("v1"), 40n], [sym("shl"), sym("v2"), 24n]], sym("k")]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("d"),
              24n,
              [sym("and"), [sym("or"), [sym("shr"), sym("v2"), 28n], [sym("shl"), sym("v3"), 36n]], sym("k")]
            ],
            [sym("store"), sym("i64"), sym("d"), 32n, [sym("shr"), sym("v3"), 16n]]
          ]
        ]
      ]
    ]
  ];
}

/** Field VM HW flag cache and non-arithmetic op dispatcher (ops 4..11). */
// local
function xaAirRtW1dEccVmOps(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_hw_flags",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_ecc_hw_flags"]]]],
          [sym("f"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0n]]
        ],
        [sym("if"), [sym("!="), sym("f"), 0n], [sym("ret"), sym("f")]],
        [
          sym("let"),
          [[sym("v"), sym("i64"), [sym("call"), "rt_ecc_hw_probe", 0n]]],
          [sym("store"), sym("i64"), sym("p"), 0n, sym("v")],
          [sym("ret"), sym("v")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_ok",
      [[sym("w"), sym("i64")], [sym("n"), sym("i64")], [sym("cl"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("op"), sym("i64"), [sym("and"), sym("w"), 31n]],
          [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6n], 8191n]],
          [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19n], 65535n]],
          [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n]],
          [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48n], 255n]],
          [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56n]],
          [
            sym("cn"),
            sym("i64"),
            [sym("shl"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0n], 1n, 0n]], 2n]
          ],
          [
            sym("dn"),
            sym("i64"),
            [
              sym("select"),
              [sym("=="), sym("op"), 4n],
              1n,
              [
                sym("select"),
                [sym("=="), sym("op"), 7n],
                5n,
                [
                  sym("select"),
                  [
                    sym("or"),
                    [sym("=="), sym("op"), 5n],
                    [
                      sym("or"),
                      [sym("=="), sym("op"), 8n],
                      [sym("or"), [sym("=="), sym("op"), 9n], [sym("=="), sym("op"), 10n]]
                    ]
                  ],
                  sym("cn"),
                  4n
                ]
              ]
            ]
          ],
          [
            sym("an"),
            sym("i64"),
            [
              sym("select"),
              [
                sym("or"),
                [sym("=="), sym("op"), 4n],
                [sym("or"), [sym("=="), sym("op"), 5n], [sym("=="), sym("op"), 10n]]
              ],
              sym("cn"),
              [sym("select"), [sym("=="), sym("op"), 6n], 5n, 4n]
            ]
          ],
          [
            sym("bn"),
            sym("i64"),
            [
              sym("select"),
              [sym("=="), sym("op"), 4n],
              sym("cn"),
              [
                sym("select"),
                [
                  sym("or"),
                  [sym("=="), sym("op"), 5n],
                  [sym("or"), [sym("=="), sym("op"), 9n], [sym("=="), sym("op"), 11n]]
                ],
                1n,
                0n
              ]
            ]
          ],
          [
            sym("cv"),
            sym("i64"),
            [
              sym("shl"),
              [
                sym("+"),
                sym("a"),
                [sym("*"), [sym("shr"), sym("cn"), 2n], [sym("select"), [sym("=="), sym("op"), 9n], sym("e"), 1n]]
              ],
              5n
            ]
          ],
          [
            sym("aok"),
            sym("i64"),
            [
              sym("select"),
              [sym("or"), [sym("=="), sym("op"), 8n], [sym("=="), sym("op"), 9n]],
              [sym("select"), [sym("u<="), sym("cv"), sym("cl")], 1n, 0n],
              [sym("select"), [sym("u<="), [sym("+"), sym("a"), sym("an")], sym("n")], 1n, 0n]
            ]
          ]
        ],
        [
          sym("ret"),
          [
            sym("and"),
            [sym("select"), [sym("and"), [sym("u<"), sym("op"), 12n], [sym("u>="), sym("op"), 4n]], 1n, 0n],
            [
              sym("and"),
              [sym("select"), [sym("u<="), [sym("+"), sym("d"), sym("dn")], sym("n")], 1n, 0n],
              [
                sym("and"),
                sym("aok"),
                [sym("select"), [sym("u<="), [sym("+"), sym("b"), sym("bn")], sym("n")], 1n, 0n]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Portable point-doubling and mixed-addition fallbacks for `pdbl` (op 12) and `pmadd` (op 13). */
// local
function xaAirRtW1dEccPtSw(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_p256_dbl_sw",
      [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 288n]],
          [sym("t0"), sym("i64"), [sym("ptr->i64"), sym("st")]],
          [sym("t1"), sym("i64"), [sym("+"), sym("t0"), 32n]],
          [sym("t2"), sym("i64"), [sym("+"), sym("t0"), 64n]],
          [sym("t3"), sym("i64"), [sym("+"), sym("t0"), 96n]],
          [sym("t4"), sym("i64"), [sym("+"), sym("t0"), 128n]],
          [sym("t5"), sym("i64"), [sym("+"), sym("t0"), 160n]],
          [sym("t6"), sym("i64"), [sym("+"), sym("t0"), 192n]],
          [sym("tp"), sym("i64"), [sym("+"), sym("t0"), 224n]],
          [sym("px"), sym("i64"), sym("pp")],
          [sym("py"), sym("i64"), [sym("+"), sym("pp"), 32n]],
          [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 64n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [sym("call-void"), "rt_w1d_ecc_sqr", sym("t0"), sym("pz"), 1n, 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_sqr", sym("t1"), sym("py"), 1n, 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("t2"), sym("px"), sym("t1"), 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_sub", sym("t3"), sym("px"), sym("t0"), 1n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("px"), sym("t0"), 1n],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("t3"), sym("t3"), sym("t4"), 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("t3"), sym("t3"), 1n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("t3"), sym("t4"), sym("t3"), 1n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("t2"), sym("t2"), 1n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("t4"), sym("t4"), sym("t4"), 1n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("t5"), sym("t4"), sym("t4"), 1n],
          [sym("call-void"), "rt_w1d_ecc_sqr", sym("t6"), sym("t3"), 1n, 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_sub", sym("px"), sym("t6"), sym("t5"), 1n],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("t5"), sym("py"), sym("pz"), 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_add", sym("pz"), sym("t5"), sym("t5"), 1n],
          [sym("call-void"), "rt_w1d_ecc_sub", sym("t5"), sym("t4"), sym("px"), 1n],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("t5"), sym("t3"), sym("t5"), 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_sqr", sym("t6"), sym("t1"), 1n, 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t6"), sym("t6"), 1n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t6"), sym("t6"), 1n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t6"), sym("t6"), 1n],
          [sym("call-void"), "rt_w1d_ecc_sub", sym("py"), sym("t5"), sym("t6"), 1n],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("memset"), sym("st"), 0n, 288n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p256_madd_sw",
      [
        [sym("pp"), sym("i64")],
        [sym("qp"), sym("i64")],
        [sym("neg"), sym("i64")],
        [sym("out_r"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 352n]],
          [sym("t0"), sym("i64"), [sym("ptr->i64"), sym("st")]],
          [sym("t1"), sym("i64"), [sym("+"), sym("t0"), 32n]],
          [sym("t2"), sym("i64"), [sym("+"), sym("t0"), 64n]],
          [sym("t3"), sym("i64"), [sym("+"), sym("t0"), 96n]],
          [sym("t4"), sym("i64"), [sym("+"), sym("t0"), 128n]],
          [sym("t5"), sym("i64"), [sym("+"), sym("t0"), 160n]],
          [sym("t6"), sym("i64"), [sym("+"), sym("t0"), 192n]],
          [sym("qye"), sym("i64"), [sym("+"), sym("t0"), 224n]],
          [sym("z0"), sym("i64"), [sym("+"), sym("t0"), 256n]],
          [sym("tp"), sym("i64"), [sym("+"), sym("t0"), 288n]],
          [sym("px"), sym("i64"), sym("pp")],
          [sym("py"), sym("i64"), [sym("+"), sym("pp"), 32n]],
          [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 64n]],
          [sym("qx"), sym("i64"), sym("qp")],
          [sym("qy"), sym("i64"), [sym("+"), sym("qp"), 32n]],
          [sym("m"), sym("i64"), [sym("-"), 0n, [sym("and"), sym("neg"), 1n]]]
        ],
        [sym("memset"), [sym("i64->ptr"), sym("z0")], 0n, 32n],
        [sym("call-void"), "rt_w1d_ecc_sub", sym("t0"), sym("z0"), sym("qy"), 1n],
        [sym("memcpy"), [sym("i64->ptr"), sym("qye")], [sym("i64->ptr"), sym("qy")], 32n],
        [sym("call-void"), "rt_w1d_ecc_cmov", sym("qye"), sym("t0"), 4n, sym("m")],
        [sym("call-void"), "rt_w1d_ecc_sqr", sym("t0"), sym("pz"), 1n, 1n, sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_mul", sym("t1"), sym("qx"), sym("t0"), 1n, sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_mul", sym("t2"), sym("pz"), sym("t0"), 1n, sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_mul", sym("t2"), sym("qye"), sym("t2"), 1n, sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_sub", sym("t0"), sym("t1"), sym("px"), 1n],
        [sym("call-void"), "rt_w1d_ecc_sub", sym("t1"), sym("t2"), sym("py"), 1n],
        [
          sym("let"),
          [
            [
              sym("rnz"),
              sym("i64"),
              [
                sym("or"),
                [
                  sym("or"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("t1")], 0n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("t1")], 8n]
                ],
                [
                  sym("or"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("t1")], 16n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("t1")], 24n]
                ]
              ]
            ]
          ],
          [sym("call-void"), "rt_w1d_ecc_sqr", sym("t2"), sym("t0"), 1n, 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("t3"), sym("t0"), sym("t2"), 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("t4"), sym("px"), sym("t2"), 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_sqr", sym("t5"), sym("t1"), 1n, 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_sub", sym("t5"), sym("t5"), sym("t3"), 1n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("t6"), sym("t4"), sym("t4"), 1n],
          [sym("call-void"), "rt_w1d_ecc_sub", sym("px"), sym("t5"), sym("t6"), 1n],
          [sym("call-void"), "rt_w1d_ecc_sub", sym("t5"), sym("t4"), sym("px"), 1n],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("t5"), sym("t1"), sym("t5"), 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("t6"), sym("py"), sym("t3"), 1n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_sub", sym("py"), sym("t5"), sym("t6"), 1n],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("pz"), sym("pz"), sym("t0"), 1n, sym("tp")],
          [
            sym("let*"),
            [
              [
                sym("znz"),
                sym("i64"),
                [
                  sym("or"),
                  [
                    sym("or"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pz")], 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pz")], 8n]
                  ],
                  [
                    sym("or"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pz")], 16n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pz")], 24n]
                  ]
                ]
              ],
              [
                sym("zz"),
                sym("i64"),
                [sym("xor"), [sym("shr"), [sym("or"), sym("znz"), [sym("-"), 0n, sym("znz")]], 63n], 1n]
              ],
              [
                sym("rz"),
                sym("i64"),
                [sym("xor"), [sym("shr"), [sym("or"), sym("rnz"), [sym("-"), 0n, sym("rnz")]], 63n], 1n]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("out_r")],
              0n,
              [sym("or"), sym("zz"), [sym("shl"), sym("rz"), 1n]]
            ]
          ]
        ],
        [sym("memset"), sym("st"), 0n, 352n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_ed_dbl_sw",
      [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")], [sym("want_t"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 288n]],
          [sym("ta"), sym("i64"), [sym("ptr->i64"), sym("st")]],
          [sym("tb"), sym("i64"), [sym("+"), sym("ta"), 32n]],
          [sym("tc"), sym("i64"), [sym("+"), sym("ta"), 64n]],
          [sym("te"), sym("i64"), [sym("+"), sym("ta"), 96n]],
          [sym("tf"), sym("i64"), [sym("+"), sym("ta"), 128n]],
          [sym("tg"), sym("i64"), [sym("+"), sym("ta"), 160n]],
          [sym("th"), sym("i64"), [sym("+"), sym("ta"), 192n]],
          [sym("tp"), sym("i64"), [sym("+"), sym("ta"), 224n]],
          [sym("px"), sym("i64"), sym("pp")],
          [sym("py"), sym("i64"), [sym("+"), sym("pp"), 32n]],
          [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 64n]],
          [sym("pt"), sym("i64"), [sym("+"), sym("pp"), 96n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [sym("call-void"), "rt_w1d_ecc_sqr", sym("ta"), sym("px"), 1n, 0n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_sqr", sym("tb"), sym("py"), 1n, 0n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_sqr", sym("tc"), sym("pz"), 1n, 0n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_add", sym("tc"), sym("tc"), sym("tc"), 0n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("th"), sym("ta"), sym("tb"), 0n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("te"), sym("px"), sym("py"), 0n],
          [sym("call-void"), "rt_w1d_ecc_sqr", sym("te"), sym("te"), 1n, 0n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_sub", sym("te"), sym("th"), sym("te"), 0n],
          [sym("call-void"), "rt_w1d_ecc_sub", sym("tg"), sym("ta"), sym("tb"), 0n],
          [sym("call-void"), "rt_w1d_ecc_add", sym("tf"), sym("tc"), sym("tg"), 0n],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("px"), sym("te"), sym("tf"), 0n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("py"), sym("tg"), sym("th"), 0n, sym("tp")],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("pz"), sym("tf"), sym("tg"), 0n, sym("tp")],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("want_t"), 0n],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("pt"), sym("te"), sym("th"), 0n, sym("tp")]
        ],
        [sym("memset"), sym("st"), 0n, 288n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_ed_add_sw",
      [
        [sym("pp"), sym("i64")],
        [sym("qp"), sym("i64")],
        [sym("neg"), sym("i64")],
        [sym("flags"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 384n]],
          [sym("ta"), sym("i64"), [sym("ptr->i64"), sym("st")]],
          [sym("tb"), sym("i64"), [sym("+"), sym("ta"), 32n]],
          [sym("tc"), sym("i64"), [sym("+"), sym("ta"), 64n]],
          [sym("td"), sym("i64"), [sym("+"), sym("ta"), 96n]],
          [sym("te"), sym("i64"), [sym("+"), sym("ta"), 128n]],
          [sym("tf"), sym("i64"), [sym("+"), sym("ta"), 160n]],
          [sym("tg"), sym("i64"), [sym("+"), sym("ta"), 192n]],
          [sym("th"), sym("i64"), [sym("+"), sym("ta"), 224n]],
          [sym("q0"), sym("i64"), [sym("+"), sym("ta"), 256n]],
          [sym("q1"), sym("i64"), [sym("+"), sym("ta"), 288n]],
          [sym("tp"), sym("i64"), [sym("+"), sym("ta"), 320n]],
          [sym("px"), sym("i64"), sym("pp")],
          [sym("py"), sym("i64"), [sym("+"), sym("pp"), 32n]],
          [sym("pz"), sym("i64"), [sym("+"), sym("pp"), 64n]],
          [sym("pt"), sym("i64"), [sym("+"), sym("pp"), 96n]],
          [sym("m"), sym("i64"), [sym("-"), 0n, [sym("and"), sym("neg"), 1n]]]
        ],
        [sym("memcpy"), [sym("i64->ptr"), sym("q0")], [sym("i64->ptr"), sym("qp")], 32n],
        [sym("memcpy"), [sym("i64->ptr"), sym("q1")], [sym("i64->ptr"), [sym("+"), sym("qp"), 32n]], 32n],
        [sym("call-void"), "rt_w1d_ecc_cswap", sym("q0"), sym("q1"), 4n, sym("m")],
        [sym("call-void"), "rt_w1d_ecc_sub", sym("ta"), sym("py"), sym("px"), 0n],
        [sym("call-void"), "rt_w1d_ecc_add", sym("tb"), sym("py"), sym("px"), 0n],
        [sym("call-void"), "rt_w1d_ecc_mul", sym("ta"), sym("ta"), sym("q1"), 0n, sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_mul", sym("tb"), sym("tb"), sym("q0"), 0n, sym("tp")],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("flags"), 2n], 0n],
          [
            sym("progn"),
            [
              sym("call-void"),
              "rt_w1d_ecc_mul",
              sym("tc"),
              sym("pt"),
              [sym("+"), sym("qp"), 96n],
              0n,
              sym("tp")
            ],
            [
              sym("call-void"),
              "rt_w1d_ecc_mul",
              sym("td"),
              sym("pz"),
              [sym("+"), sym("qp"), 64n],
              0n,
              sym("tp")
            ]
          ],
          [
            sym("progn"),
            [
              sym("call-void"),
              "rt_w1d_ecc_mul",
              sym("tc"),
              sym("pt"),
              [sym("+"), sym("qp"), 64n],
              0n,
              sym("tp")
            ],
            [sym("call-void"), "rt_w1d_ecc_add", sym("td"), sym("pz"), sym("pz"), 0n]
          ]
        ],
        [sym("call-void"), "rt_w1d_ecc_sub", sym("te"), sym("tb"), sym("ta"), 0n],
        [sym("call-void"), "rt_w1d_ecc_add", sym("th"), sym("tb"), sym("ta"), 0n],
        [sym("call-void"), "rt_w1d_ecc_sub", sym("tf"), sym("td"), sym("tc"), 0n],
        [sym("call-void"), "rt_w1d_ecc_add", sym("tg"), sym("td"), sym("tc"), 0n],
        [sym("call-void"), "rt_w1d_ecc_cswap", sym("tf"), sym("tg"), 4n, sym("m")],
        [sym("call-void"), "rt_w1d_ecc_mul", sym("px"), sym("te"), sym("tf"), 0n, sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_mul", sym("py"), sym("tg"), sym("th"), 0n, sym("tp")],
        [sym("call-void"), "rt_w1d_ecc_mul", sym("pz"), sym("tf"), sym("tg"), 0n, sym("tp")],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("flags"), 1n], 0n],
          [sym("call-void"), "rt_w1d_ecc_mul", sym("pt"), sym("te"), sym("th"), 0n, sym("tp")]
        ],
        [sym("memset"), sym("st"), 0n, 384n]
      ]
    ]
  ];
}

/** Constant-time safegcd scalar inversion mod P-256 group order N (op 14). */
// local
function xaAirRtW1dEccInv(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_inv_n",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("st"), sym("ptr"), [sym("alloca"), 400n]],
          [sym("fp"), sym("ptr"), sym("st")],
          [sym("gp"), sym("ptr"), [sym("ptr+"), sym("st"), 80n]],
          [sym("dv"), sym("ptr"), [sym("ptr+"), sym("st"), 160n]],
          [sym("ev"), sym("ptr"), [sym("ptr+"), sym("st"), 240n]],
          [sym("mp"), sym("ptr"), [sym("ptr+"), sym("st"), 320n]],
          [sym("src"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("dst"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("mask"), sym("i64"), 67108863n],
          [sym("delta"), sym("i64"), 1n],
          [sym("k"), sym("i64"), 0n]
        ],
        [sym("memset"), sym("st"), 0n, 400n],
        [sym("store"), sym("i64"), sym("mp"), 0n, 6497617n],
        [sym("store"), sym("i64"), sym("mp"), 8n, 41070783n],
        [sym("store"), sym("i64"), sym("mp"), 16n, 32001851n],
        [sym("store"), sym("i64"), sym("mp"), 24n, 45522014n],
        [sym("store"), sym("i64"), sym("mp"), 32n, 62711546n],
        [sym("store"), sym("i64"), sym("mp"), 40n, sym("mask")],
        [sym("store"), sym("i64"), sym("mp"), 48n, sym("mask")],
        [sym("store"), sym("i64"), sym("mp"), 56n, 1023n],
        [sym("store"), sym("i64"), sym("mp"), 64n, 67043328n],
        [sym("store"), sym("i64"), sym("mp"), 72n, 4194303n],
        [sym("memcpy"), sym("fp"), sym("mp"), 80n],
        [sym("store"), sym("i64"), sym("ev"), 0n, 1n],
        [
          sym("let"),
          [[sym("j"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("j"), 5n],
            [
              sym("let"),
              [
                [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("src"), [sym("shl"), sym("j"), 3n]]],
                [sym("o"), sym("i64"), [sym("shl"), sym("j"), 4n]]
              ],
              [sym("store"), sym("i64"), sym("gp"), sym("o"), [sym("and"), sym("w"), sym("mask")]],
              [
                sym("store"),
                sym("i64"),
                sym("gp"),
                [sym("+"), sym("o"), 8n],
                [sym("and"), [sym("shr"), sym("w"), 26n], sym("mask")]
              ]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("k"), 23n],
          [
            sym("let"),
            [
              [sym("f0"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), 0n]],
              [sym("g0"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), 0n]],
              [sym("u"), sym("i64"), 1n],
              [sym("v"), sym("i64"), 0n],
              [sym("q"), sym("i64"), 0n],
              [sym("r"), sym("i64"), 1n],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), 26n],
              [
                sym("let*"),
                [
                  [
                    sym("x"),
                    sym("i64"),
                    [
                      sym("and"),
                      [sym("sar"), [sym("-"), 0n, sym("delta")], 63n],
                      [sym("-"), 0n, [sym("and"), sym("g0"), 1n]]
                    ]
                  ],
                  [
                    sym("nf"),
                    sym("i64"),
                    [sym("xor"), sym("f0"), [sym("and"), sym("x"), [sym("xor"), sym("f0"), sym("g0")]]]
                  ],
                  [
                    sym("ng"),
                    sym("i64"),
                    [sym("xor"), sym("g0"), [sym("and"), sym("x"), [sym("xor"), sym("g0"), [sym("-"), 0n, sym("f0")]]]]
                  ],
                  [
                    sym("nu"),
                    sym("i64"),
                    [sym("xor"), sym("u"), [sym("and"), sym("x"), [sym("xor"), sym("u"), sym("q")]]]
                  ],
                  [
                    sym("nv"),
                    sym("i64"),
                    [sym("xor"), sym("v"), [sym("and"), sym("x"), [sym("xor"), sym("v"), sym("r")]]]
                  ],
                  [
                    sym("nq"),
                    sym("i64"),
                    [sym("xor"), sym("q"), [sym("and"), sym("x"), [sym("xor"), sym("q"), [sym("-"), 0n, sym("u")]]]]
                  ],
                  [
                    sym("nr"),
                    sym("i64"),
                    [sym("xor"), sym("r"), [sym("and"), sym("x"), [sym("xor"), sym("r"), [sym("-"), 0n, sym("v")]]]]
                  ],
                  [sym("c"), sym("i64"), [sym("-"), 0n, [sym("and"), sym("ng"), 1n]]]
                ],
                [
                  sym("set!"),
                  sym("delta"),
                  [
                    sym("+"),
                    [
                      sym("xor"),
                      sym("delta"),
                      [sym("and"), sym("x"), [sym("xor"), sym("delta"), [sym("-"), 0n, sym("delta")]]]
                    ],
                    2n
                  ]
                ],
                [sym("set!"), sym("f0"), sym("nf")],
                [sym("set!"), sym("g0"), [sym("sar"), [sym("+"), sym("ng"), [sym("and"), sym("nf"), sym("c")]], 1n]],
                [sym("set!"), sym("u"), [sym("shl"), sym("nu"), 1n]],
                [sym("set!"), sym("v"), [sym("shl"), sym("nv"), 1n]],
                [sym("set!"), sym("q"), [sym("+"), sym("nq"), [sym("and"), sym("nu"), sym("c")]]],
                [sym("set!"), sym("r"), [sym("+"), sym("nr"), [sym("and"), sym("nv"), sym("c")]]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [
              sym("let*"),
              [
                [
                  sym("cf"),
                  sym("i64"),
                  [
                    sym("sar"),
                    [
                      sym("+"),
                      [sym("*"), sym("u"), [sym("load"), sym("i64"), sym("fp"), 0n]],
                      [sym("*"), sym("v"), [sym("load"), sym("i64"), sym("gp"), 0n]]
                    ],
                    26n
                  ]
                ],
                [
                  sym("cg"),
                  sym("i64"),
                  [
                    sym("sar"),
                    [
                      sym("+"),
                      [sym("*"), sym("q"), [sym("load"), sym("i64"), sym("fp"), 0n]],
                      [sym("*"), sym("r"), [sym("load"), sym("i64"), sym("gp"), 0n]]
                    ],
                    26n
                  ]
                ],
                [sym("j"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("j"), 9n],
                [
                  sym("let*"),
                  [
                    [sym("o"), sym("i64"), [sym("shl"), sym("j"), 3n]],
                    [sym("o1"), sym("i64"), [sym("+"), sym("o"), 8n]],
                    [sym("fj"), sym("i64"), [sym("load"), sym("i64"), sym("fp"), sym("o1")]],
                    [sym("gj"), sym("i64"), [sym("load"), sym("i64"), sym("gp"), sym("o1")]],
                    [
                      sym("af"),
                      sym("i64"),
                      [sym("+"), [sym("+"), [sym("*"), sym("u"), sym("fj")], [sym("*"), sym("v"), sym("gj")]], sym("cf")]
                    ],
                    [
                      sym("ag"),
                      sym("i64"),
                      [sym("+"), [sym("+"), [sym("*"), sym("q"), sym("fj")], [sym("*"), sym("r"), sym("gj")]], sym("cg")]
                    ]
                  ],
                  [sym("store"), sym("i64"), sym("fp"), sym("o"), [sym("and"), sym("af"), sym("mask")]],
                  [sym("store"), sym("i64"), sym("gp"), sym("o"), [sym("and"), sym("ag"), sym("mask")]],
                  [sym("set!"), sym("cf"), [sym("sar"), sym("af"), 26n]],
                  [sym("set!"), sym("cg"), [sym("sar"), sym("ag"), 26n]]
                ],
                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
              ],
              [sym("store"), sym("i64"), sym("fp"), 72n, sym("cf")],
              [sym("store"), sym("i64"), sym("gp"), 72n, sym("cg")]
            ],
            [
              sym("let*"),
              [
                [sym("sd"), sym("i64"), [sym("sar"), [sym("load"), sym("i64"), sym("dv"), 72n], 63n]],
                [sym("se"), sym("i64"), [sym("sar"), [sym("load"), sym("i64"), sym("ev"), 72n], 63n]],
                [sym("d0"), sym("i64"), [sym("load"), sym("i64"), sym("dv"), 0n]],
                [sym("e0"), sym("i64"), [sym("load"), sym("i64"), sym("ev"), 0n]],
                [
                  sym("md0"),
                  sym("i64"),
                  [sym("+"), [sym("and"), sym("u"), sym("sd")], [sym("and"), sym("v"), sym("se")]]
                ],
                [
                  sym("me0"),
                  sym("i64"),
                  [sym("+"), [sym("and"), sym("q"), sym("sd")], [sym("and"), sym("r"), sym("se")]]
                ],
                [
                  sym("ud0"),
                  sym("i64"),
                  [sym("+"), [sym("*"), sym("u"), sym("d0")], [sym("*"), sym("v"), sym("e0")]]
                ],
                [
                  sym("qd0"),
                  sym("i64"),
                  [sym("+"), [sym("*"), sym("q"), sym("d0")], [sym("*"), sym("r"), sym("e0")]]
                ],
                [
                  sym("md"),
                  sym("i64"),
                  [
                    sym("-"),
                    sym("md0"),
                    [
                      sym("and"),
                      [sym("+"), [sym("*"), 33506225n, [sym("and"), sym("ud0"), sym("mask")]], sym("md0")],
                      sym("mask")
                    ]
                  ]
                ],
                [
                  sym("me"),
                  sym("i64"),
                  [
                    sym("-"),
                    sym("me0"),
                    [
                      sym("and"),
                      [sym("+"), [sym("*"), 33506225n, [sym("and"), sym("qd0"), sym("mask")]], sym("me0")],
                      sym("mask")
                    ]
                  ]
                ],
                [sym("cd"), sym("i64"), [sym("sar"), [sym("+"), sym("ud0"), [sym("*"), sym("md"), 6497617n]], 26n]],
                [sym("ce"), sym("i64"), [sym("sar"), [sym("+"), sym("qd0"), [sym("*"), sym("me"), 6497617n]], 26n]],
                [sym("j"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("j"), 9n],
                [
                  sym("let*"),
                  [
                    [sym("o"), sym("i64"), [sym("shl"), sym("j"), 3n]],
                    [sym("o1"), sym("i64"), [sym("+"), sym("o"), 8n]],
                    [sym("dj"), sym("i64"), [sym("load"), sym("i64"), sym("dv"), sym("o1")]],
                    [sym("ej"), sym("i64"), [sym("load"), sym("i64"), sym("ev"), sym("o1")]],
                    [sym("mj"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), sym("o1")]],
                    [
                      sym("ad"),
                      sym("i64"),
                      [
                        sym("+"),
                        [sym("+"), [sym("*"), sym("u"), sym("dj")], [sym("*"), sym("v"), sym("ej")]],
                        [sym("+"), [sym("*"), sym("md"), sym("mj")], sym("cd")]
                      ]
                    ],
                    [
                      sym("ae"),
                      sym("i64"),
                      [
                        sym("+"),
                        [sym("+"), [sym("*"), sym("q"), sym("dj")], [sym("*"), sym("r"), sym("ej")]],
                        [sym("+"), [sym("*"), sym("me"), sym("mj")], sym("ce")]
                      ]
                    ]
                  ],
                  [sym("store"), sym("i64"), sym("dv"), sym("o"), [sym("and"), sym("ad"), sym("mask")]],
                  [sym("store"), sym("i64"), sym("ev"), sym("o"), [sym("and"), sym("ae"), sym("mask")]],
                  [sym("set!"), sym("cd"), [sym("sar"), sym("ad"), 26n]],
                  [sym("set!"), sym("ce"), [sym("sar"), sym("ae"), 26n]]
                ],
                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
              ],
              [sym("store"), sym("i64"), sym("dv"), 72n, sym("cd")],
              [sym("store"), sym("i64"), sym("ev"), 72n, sym("ce")]
            ]
          ],
          [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
        ],
        [
          sym("let"),
          [
            [sym("sf"), sym("i64"), [sym("sar"), [sym("load"), sym("i64"), sym("fp"), 72n], 63n]],
            [sym("pass"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("pass"), 3n],
            [
              sym("let"),
              [
                [
                  sym("m"),
                  sym("i64"),
                  [
                    sym("select"),
                    [sym("=="), sym("pass"), 1n],
                    sym("sf"),
                    [sym("sar"), [sym("load"), sym("i64"), sym("dv"), 72n], 63n]
                  ]
                ],
                [sym("c"), sym("i64"), 0n],
                [sym("j"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("j"), 10n],
                [
                  sym("let*"),
                  [
                    [sym("o"), sym("i64"), [sym("shl"), sym("j"), 3n]],
                    [sym("dj"), sym("i64"), [sym("load"), sym("i64"), sym("dv"), sym("o")]],
                    [
                      sym("tv"),
                      sym("i64"),
                      [
                        sym("+"),
                        sym("c"),
                        [
                          sym("select"),
                          [sym("=="), sym("pass"), 1n],
                          [sym("-"), [sym("xor"), sym("dj"), sym("m")], sym("m")],
                          [sym("+"), sym("dj"), [sym("and"), [sym("load"), sym("i64"), sym("mp"), sym("o")], sym("m")]]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("dv"),
                    sym("o"),
                    [sym("select"), [sym("=="), sym("j"), 9n], sym("tv"), [sym("and"), sym("tv"), sym("mask")]]
                  ],
                  [sym("set!"), sym("c"), [sym("sar"), sym("tv"), 26n]]
                ],
                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
              ]
            ],
            [sym("set!"), sym("pass"), [sym("+"), sym("pass"), 1n]]
          ]
        ],
        [
          sym("let"),
          [[sym("j"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("j"), 5n],
            [
              sym("let"),
              [[sym("o"), sym("i64"), [sym("shl"), sym("j"), 4n]]],
              [
                sym("store"),
                sym("i64"),
                sym("dst"),
                [sym("shl"), sym("j"), 3n],
                [
                  sym("or"),
                  [sym("load"), sym("i64"), sym("dv"), sym("o")],
                  [sym("shl"), [sym("load"), sym("i64"), sym("dv"), [sym("+"), sym("o"), 8n]], 26n]
                ]
              ]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
          ]
        ],
        [sym("memset"), sym("st"), 0n, 400n]
      ]
    ]
  ];
}

/** Public-data binary extended GCD mod P-256 order N (op 14, f = 0; verify only). */
// local
function xaAirRtW1dEccInvPub(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_halve_n",
      [[sym("p"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("x0"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 0n]],
          [sym("x1"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 8n]],
          [sym("x2"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 16n]],
          [sym("x3"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 24n]],
          [sym("odd"), sym("i64"), [sym("and"), sym("x0"), 1n]],
          [sym("r0"), sym("i64"), [sym("or"), [sym("shr"), sym("x0"), 1n], [sym("shl"), sym("x1"), 63n]]],
          [sym("r1"), sym("i64"), [sym("or"), [sym("shr"), sym("x1"), 1n], [sym("shl"), sym("x2"), 63n]]],
          [sym("r2"), sym("i64"), [sym("or"), [sym("shr"), sym("x2"), 1n], [sym("shl"), sym("x3"), 63n]]],
          [sym("r3"), sym("i64"), [sym("shr"), sym("x3"), 1n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("odd"), 0n],
          [
            sym("let*"),
            [
              [
                sym("t0"),
                sym("i64"),
                [sym("+"), sym("r0"), [sym("or"), [sym("shl"), 2044519777n, 32n], 2117178025n]]
              ],
              [sym("c0"), sym("i64"), [sym("select"), [sym("u<"), sym("t0"), sym("r0")], 1n, 0n]],
              [
                sym("t1a"),
                sym("i64"),
                [sym("+"), sym("r1"), [sym("or"), [sym("shl"), 3732110678n, 32n], 3549155138n]]
              ],
              [sym("t1"), sym("i64"), [sym("+"), sym("t1a"), sym("c0")]],
              [
                sym("c1"),
                sym("i64"),
                [
                  sym("or"),
                  [sym("select"), [sym("u<"), sym("t1a"), sym("r1")], 1n, 0n],
                  [sym("select"), [sym("u<"), sym("t1"), sym("c0")], 1n, 0n]
                ]
              ],
              [sym("t2a"), sym("i64"), [sym("+"), sym("r2"), [sym("shr"), -1n, 1n]]],
              [sym("t2"), sym("i64"), [sym("+"), sym("t2a"), sym("c1")]],
              [
                sym("c2"),
                sym("i64"),
                [
                  sym("or"),
                  [sym("select"), [sym("u<"), sym("t2a"), sym("r2")], 1n, 0n],
                  [sym("select"), [sym("u<"), sym("t2"), sym("c1")], 1n, 0n]
                ]
              ]
            ],
            [sym("set!"), sym("r0"), sym("t0")],
            [sym("set!"), sym("r1"), sym("t1")],
            [sym("set!"), sym("r2"), sym("t2")],
            [
              sym("set!"),
              sym("r3"),
              [
                sym("+"),
                [sym("+"), sym("r3"), [sym("or"), [sym("shl"), 2147483647n, 32n], 2147483648n]],
                sym("c2")
              ]
            ]
          ]
        ],
        [sym("store"), sym("i64"), sym("p"), 0n, sym("r0")],
        [sym("store"), sym("i64"), sym("p"), 8n, sym("r1")],
        [sym("store"), sym("i64"), sym("p"), 16n, sym("r2")],
        [sym("store"), sym("i64"), sym("p"), 24n, sym("r3")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_sub_n",
      [[sym("a"), sym("ptr")], [sym("b"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("a0"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 0n]],
          [sym("a1"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 8n]],
          [sym("a2"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 16n]],
          [sym("a3"), sym("i64"), [sym("load"), sym("i64"), sym("a"), 24n]],
          [sym("b0"), sym("i64"), [sym("load"), sym("i64"), sym("b"), 0n]],
          [sym("b1"), sym("i64"), [sym("load"), sym("i64"), sym("b"), 8n]],
          [sym("b2"), sym("i64"), [sym("load"), sym("i64"), sym("b"), 16n]],
          [sym("b3"), sym("i64"), [sym("load"), sym("i64"), sym("b"), 24n]],
          [sym("e0"), sym("i64"), [sym("select"), [sym("u<"), sym("a0"), sym("b0")], 1n, 0n]],
          [sym("r0"), sym("i64"), [sym("-"), sym("a0"), sym("b0")]],
          [sym("r1a"), sym("i64"), [sym("-"), sym("a1"), sym("b1")]],
          [
            sym("e1"),
            sym("i64"),
            [
              sym("or"),
              [sym("select"), [sym("u<"), sym("a1"), sym("b1")], 1n, 0n],
              [sym("select"), [sym("u<"), sym("r1a"), sym("e0")], 1n, 0n]
            ]
          ],
          [sym("r1"), sym("i64"), [sym("-"), sym("r1a"), sym("e0")]],
          [sym("r2a"), sym("i64"), [sym("-"), sym("a2"), sym("b2")]],
          [
            sym("e2"),
            sym("i64"),
            [
              sym("or"),
              [sym("select"), [sym("u<"), sym("a2"), sym("b2")], 1n, 0n],
              [sym("select"), [sym("u<"), sym("r2a"), sym("e1")], 1n, 0n]
            ]
          ],
          [sym("r2"), sym("i64"), [sym("-"), sym("r2a"), sym("e1")]],
          [sym("r3a"), sym("i64"), [sym("-"), sym("a3"), sym("b3")]],
          [
            sym("e3"),
            sym("i64"),
            [
              sym("or"),
              [sym("select"), [sym("u<"), sym("a3"), sym("b3")], 1n, 0n],
              [sym("select"), [sym("u<"), sym("r3a"), sym("e2")], 1n, 0n]
            ]
          ],
          [sym("r3"), sym("i64"), [sym("-"), sym("r3a"), sym("e2")]]
        ],
        [
          sym("if"),
          [sym("!="), sym("e3"), 0n],
          [
            sym("let*"),
            [
              [
                sym("t0"),
                sym("i64"),
                [sym("+"), sym("r0"), [sym("or"), [sym("shl"), 4089039554n, 32n], 4234356049n]]
              ],
              [sym("c0"), sym("i64"), [sym("select"), [sym("u<"), sym("t0"), sym("r0")], 1n, 0n]],
              [
                sym("t1a"),
                sym("i64"),
                [sym("+"), sym("r1"), [sym("or"), [sym("shl"), 3169254061n, 32n], 2803342980n]]
              ],
              [sym("t1"), sym("i64"), [sym("+"), sym("t1a"), sym("c0")]],
              [
                sym("c1"),
                sym("i64"),
                [
                  sym("or"),
                  [sym("select"), [sym("u<"), sym("t1a"), sym("r1")], 1n, 0n],
                  [sym("select"), [sym("u<"), sym("t1"), sym("c0")], 1n, 0n]
                ]
              ],
              [sym("t2a"), sym("i64"), [sym("+"), sym("r2"), -1n]],
              [sym("t2"), sym("i64"), [sym("+"), sym("t2a"), sym("c1")]],
              [
                sym("c2"),
                sym("i64"),
                [
                  sym("or"),
                  [sym("select"), [sym("u<"), sym("t2a"), sym("r2")], 1n, 0n],
                  [sym("select"), [sym("u<"), sym("t2"), sym("c1")], 1n, 0n]
                ]
              ]
            ],
            [sym("set!"), sym("r0"), sym("t0")],
            [sym("set!"), sym("r1"), sym("t1")],
            [sym("set!"), sym("r2"), sym("t2")],
            [sym("set!"), sym("r3"), [sym("+"), [sym("+"), sym("r3"), -4294967296n], sym("c2")]]
          ]
        ],
        [sym("store"), sym("i64"), sym("a"), 0n, sym("r0")],
        [sym("store"), sym("i64"), sym("a"), 8n, sym("r1")],
        [sym("store"), sym("i64"), sym("a"), 16n, sym("r2")],
        [sym("store"), sym("i64"), sym("a"), 24n, sym("r3")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_inv_n_pub",
      [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("xy"), sym("ptr"), [sym("alloca"), 64n]],
          [sym("xp"), sym("ptr"), sym("xy")],
          [sym("yp"), sym("ptr"), [sym("ptr+"), sym("xy"), 32n]],
          [sym("s"), sym("ptr"), [sym("i64->ptr"), sym("ap")]],
          [sym("dst"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
          [sym("a0"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 0n]],
          [sym("a1"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 8n]],
          [sym("a2"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 16n]],
          [sym("a3"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 24n]],
          [sym("a4"), sym("i64"), [sym("load"), sym("i64"), sym("s"), 32n]],
          [sym("u0"), sym("i64"), [sym("or"), sym("a0"), [sym("shl"), sym("a1"), 52n]]],
          [sym("u1"), sym("i64"), [sym("or"), [sym("shr"), sym("a1"), 12n], [sym("shl"), sym("a2"), 40n]]],
          [sym("u2"), sym("i64"), [sym("or"), [sym("shr"), sym("a2"), 24n], [sym("shl"), sym("a3"), 28n]]],
          [sym("u3"), sym("i64"), [sym("or"), [sym("shr"), sym("a3"), 36n], [sym("shl"), sym("a4"), 16n]]],
          [sym("v0"), sym("i64"), [sym("or"), [sym("shl"), 4089039554n, 32n], 4234356049n]],
          [sym("v1"), sym("i64"), [sym("or"), [sym("shl"), 3169254061n, 32n], 2803342980n]],
          [sym("v2"), sym("i64"), -1n],
          [sym("v3"), sym("i64"), -4294967296n]
        ],
        [sym("memset"), sym("xy"), 0n, 64n],
        [sym("store"), sym("i64"), sym("xp"), 0n, 1n],
        [
          sym("if"),
          [sym("!="), [sym("or"), sym("u0"), [sym("or"), sym("u1"), [sym("or"), sym("u2"), sym("u3")]]], 0n],
          [
            sym("while"),
            [
              sym("and"),
              [
                sym("and"),
                [sym("!="), [sym("or"), sym("u0"), [sym("or"), sym("u1"), [sym("or"), sym("u2"), sym("u3")]]], 0n],
                [sym("!="), [sym("or"), sym("v0"), [sym("or"), sym("v1"), [sym("or"), sym("v2"), sym("v3")]]], 0n]
              ],
              [
                sym("and"),
                [
                  sym("or"),
                  [sym("!="), sym("u0"), 1n],
                  [sym("!="), [sym("or"), sym("u1"), [sym("or"), sym("u2"), sym("u3")]], 0n]
                ],
                [
                  sym("or"),
                  [sym("!="), sym("v0"), 1n],
                  [sym("!="), [sym("or"), sym("v1"), [sym("or"), sym("v2"), sym("v3")]], 0n]
                ]
              ]
            ],
            [
              sym("while"),
              [
                sym("and"),
                [sym("=="), [sym("and"), sym("u0"), 1n], 0n],
                [sym("!="), [sym("or"), sym("u0"), [sym("or"), sym("u1"), [sym("or"), sym("u2"), sym("u3")]]], 0n]
              ],
              [sym("set!"), sym("u0"), [sym("or"), [sym("shr"), sym("u0"), 1n], [sym("shl"), sym("u1"), 63n]]],
              [sym("set!"), sym("u1"), [sym("or"), [sym("shr"), sym("u1"), 1n], [sym("shl"), sym("u2"), 63n]]],
              [sym("set!"), sym("u2"), [sym("or"), [sym("shr"), sym("u2"), 1n], [sym("shl"), sym("u3"), 63n]]],
              [sym("set!"), sym("u3"), [sym("shr"), sym("u3"), 1n]],
              [sym("call-void"), "rt_w1d_ecc_halve_n", sym("xp")]
            ],
            [
              sym("while"),
              [
                sym("and"),
                [sym("=="), [sym("and"), sym("v0"), 1n], 0n],
                [sym("!="), [sym("or"), sym("v0"), [sym("or"), sym("v1"), [sym("or"), sym("v2"), sym("v3")]]], 0n]
              ],
              [sym("set!"), sym("v0"), [sym("or"), [sym("shr"), sym("v0"), 1n], [sym("shl"), sym("v1"), 63n]]],
              [sym("set!"), sym("v1"), [sym("or"), [sym("shr"), sym("v1"), 1n], [sym("shl"), sym("v2"), 63n]]],
              [sym("set!"), sym("v2"), [sym("or"), [sym("shr"), sym("v2"), 1n], [sym("shl"), sym("v3"), 63n]]],
              [sym("set!"), sym("v3"), [sym("shr"), sym("v3"), 1n]],
              [sym("call-void"), "rt_w1d_ecc_halve_n", sym("yp")]
            ],
            [
              sym("let"),
              [
                [
                  sym("ge"),
                  sym("i64"),
                  [
                    sym("select"),
                    [sym("!="), sym("u3"), sym("v3")],
                    [sym("select"), [sym("u>"), sym("u3"), sym("v3")], 1n, 0n],
                    [
                      sym("select"),
                      [sym("!="), sym("u2"), sym("v2")],
                      [sym("select"), [sym("u>"), sym("u2"), sym("v2")], 1n, 0n],
                      [
                        sym("select"),
                        [sym("!="), sym("u1"), sym("v1")],
                        [sym("select"), [sym("u>"), sym("u1"), sym("v1")], 1n, 0n],
                        [sym("select"), [sym("u>="), sym("u0"), sym("v0")], 1n, 0n]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("ge"), 0n],
                [
                  sym("let*"),
                  [
                    [sym("b0"), sym("i64"), [sym("select"), [sym("u<"), sym("u0"), sym("v0")], 1n, 0n]],
                    [sym("d0"), sym("i64"), [sym("-"), sym("u0"), sym("v0")]],
                    [sym("d1a"), sym("i64"), [sym("-"), sym("u1"), sym("v1")]],
                    [
                      sym("b1"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("select"), [sym("u<"), sym("u1"), sym("v1")], 1n, 0n],
                        [sym("select"), [sym("u<"), sym("d1a"), sym("b0")], 1n, 0n]
                      ]
                    ],
                    [sym("d1"), sym("i64"), [sym("-"), sym("d1a"), sym("b0")]],
                    [sym("d2a"), sym("i64"), [sym("-"), sym("u2"), sym("v2")]],
                    [
                      sym("b2"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("select"), [sym("u<"), sym("u2"), sym("v2")], 1n, 0n],
                        [sym("select"), [sym("u<"), sym("d2a"), sym("b1")], 1n, 0n]
                      ]
                    ],
                    [sym("d2"), sym("i64"), [sym("-"), sym("d2a"), sym("b1")]]
                  ],
                  [sym("set!"), sym("u0"), sym("d0")],
                  [sym("set!"), sym("u1"), sym("d1")],
                  [sym("set!"), sym("u2"), sym("d2")],
                  [sym("set!"), sym("u3"), [sym("-"), [sym("-"), sym("u3"), sym("v3")], sym("b2")]],
                  [sym("call-void"), "rt_w1d_ecc_sub_n", sym("xp"), sym("yp")]
                ],
                [
                  sym("let*"),
                  [
                    [sym("b0"), sym("i64"), [sym("select"), [sym("u<"), sym("v0"), sym("u0")], 1n, 0n]],
                    [sym("d0"), sym("i64"), [sym("-"), sym("v0"), sym("u0")]],
                    [sym("d1a"), sym("i64"), [sym("-"), sym("v1"), sym("u1")]],
                    [
                      sym("b1"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("select"), [sym("u<"), sym("v1"), sym("u1")], 1n, 0n],
                        [sym("select"), [sym("u<"), sym("d1a"), sym("b0")], 1n, 0n]
                      ]
                    ],
                    [sym("d1"), sym("i64"), [sym("-"), sym("d1a"), sym("b0")]],
                    [sym("d2a"), sym("i64"), [sym("-"), sym("v2"), sym("u2")]],
                    [
                      sym("b2"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("select"), [sym("u<"), sym("v2"), sym("u2")], 1n, 0n],
                        [sym("select"), [sym("u<"), sym("d2a"), sym("b1")], 1n, 0n]
                      ]
                    ],
                    [sym("d2"), sym("i64"), [sym("-"), sym("d2a"), sym("b1")]]
                  ],
                  [sym("set!"), sym("v0"), sym("d0")],
                  [sym("set!"), sym("v1"), sym("d1")],
                  [sym("set!"), sym("v2"), sym("d2")],
                  [sym("set!"), sym("v3"), [sym("-"), [sym("-"), sym("v3"), sym("u3")], sym("b2")]],
                  [sym("call-void"), "rt_w1d_ecc_sub_n", sym("yp"), sym("xp")]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("rp"),
              sym("ptr"),
              [
                sym("select"),
                [
                  sym("and"),
                  [sym("=="), sym("u0"), 1n],
                  [sym("=="), [sym("or"), sym("u1"), [sym("or"), sym("u2"), sym("u3")]], 0n]
                ],
                sym("xp"),
                sym("yp")
              ]
            ],
            [sym("r0"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 0n]],
            [sym("r1"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 8n]],
            [sym("r2"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 16n]],
            [sym("r3"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 24n]],
            [sym("m52"), sym("i64"), 4503599627370495n]
          ],
          [sym("store"), sym("i64"), sym("dst"), 0n, [sym("and"), sym("r0"), sym("m52")]],
          [
            sym("store"),
            sym("i64"),
            sym("dst"),
            8n,
            [sym("and"), [sym("or"), [sym("shr"), sym("r0"), 52n], [sym("shl"), sym("r1"), 12n]], sym("m52")]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("dst"),
            16n,
            [sym("and"), [sym("or"), [sym("shr"), sym("r1"), 40n], [sym("shl"), sym("r2"), 24n]], sym("m52")]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("dst"),
            24n,
            [sym("and"), [sym("or"), [sym("shr"), sym("r2"), 28n], [sym("shl"), sym("r3"), 36n]], sym("m52")]
          ],
          [sym("store"), sym("i64"), sym("dst"), 32n, [sym("shr"), sym("r3"), 16n]]
        ]
      ]
    ]
  ];
}

/** Public-data P-256 and Ed25519 double-scalar Straus loops (op 15). */
// local
function xaAirRtW1dEccStraus(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_wnaf52",
      [[sym("out"), sym("ptr")], [sym("lp"), sym("ptr")], [sym("w"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("l0"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 0n]],
          [sym("l1"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 8n]],
          [sym("l2"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 16n]],
          [sym("l3"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 24n]],
          [sym("l4"), sym("i64"), [sym("load"), sym("i64"), sym("lp"), 32n]],
          [sym("m52"), sym("i64"), 4503599627370495n],
          [sym("full"), sym("i64"), [sym("shl"), 1n, sym("w")]],
          [sym("half"), sym("i64"), [sym("shl"), 1n, [sym("-"), sym("w"), 1n]]],
          [sym("mask"), sym("i64"), [sym("-"), [sym("shl"), 1n, sym("w")], 1n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [sym("memset"), sym("out"), 0n, 2064n],
        [
          sym("while"),
          [
            sym("and"),
            [sym("<="), sym("i"), 256n],
            [
              sym("!="),
              [
                sym("or"),
                [sym("or"), sym("l0"), sym("l1")],
                [sym("or"), sym("l2"), [sym("or"), sym("l3"), sym("l4")]]
              ],
              0n
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("l0"), 1n], 0n],
            [
              sym("let"),
              [[sym("u"), sym("i64"), [sym("and"), sym("l0"), sym("mask")]]],
              [
                sym("if"),
                [sym(">="), sym("u"), sym("half")],
                [
                  sym("let*"),
                  [
                    [sym("t0"), sym("i64"), [sym("+"), sym("l0"), [sym("-"), sym("full"), sym("u")]]],
                    [sym("c0"), sym("i64"), [sym("shr"), sym("t0"), 52n]],
                    [sym("t1"), sym("i64"), [sym("+"), sym("l1"), sym("c0")]],
                    [sym("c1"), sym("i64"), [sym("shr"), sym("t1"), 52n]],
                    [sym("t2"), sym("i64"), [sym("+"), sym("l2"), sym("c1")]],
                    [sym("c2"), sym("i64"), [sym("shr"), sym("t2"), 52n]],
                    [sym("t3"), sym("i64"), [sym("+"), sym("l3"), sym("c2")]],
                    [sym("c3"), sym("i64"), [sym("shr"), sym("t3"), 52n]]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("out"),
                    [sym("shl"), sym("i"), 3n],
                    [sym("-"), sym("u"), sym("full")]
                  ],
                  [sym("set!"), sym("l0"), [sym("and"), sym("t0"), sym("m52")]],
                  [sym("set!"), sym("l1"), [sym("and"), sym("t1"), sym("m52")]],
                  [sym("set!"), sym("l2"), [sym("and"), sym("t2"), sym("m52")]],
                  [sym("set!"), sym("l3"), [sym("and"), sym("t3"), sym("m52")]],
                  [sym("set!"), sym("l4"), [sym("+"), sym("l4"), sym("c3")]]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("out"), [sym("shl"), sym("i"), 3n], sym("u")],
                  [sym("set!"), sym("l0"), [sym("-"), sym("l0"), sym("u")]]
                ]
              ]
            ]
          ],
          [
            sym("set!"),
            sym("l0"),
            [sym("or"), [sym("shr"), sym("l0"), 1n], [sym("shl"), [sym("and"), sym("l1"), 1n], 51n]]
          ],
          [
            sym("set!"),
            sym("l1"),
            [sym("or"), [sym("shr"), sym("l1"), 1n], [sym("shl"), [sym("and"), sym("l2"), 1n], 51n]]
          ],
          [
            sym("set!"),
            sym("l2"),
            [sym("or"), [sym("shr"), sym("l2"), 1n], [sym("shl"), [sym("and"), sym("l3"), 1n], 51n]]
          ],
          [
            sym("set!"),
            sym("l3"),
            [sym("or"), [sym("shr"), sym("l3"), 1n], [sym("shl"), [sym("and"), sym("l4"), 1n], 51n]]
          ],
          [sym("set!"), sym("l4"), [sym("shr"), sym("l4"), 1n]],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p256_set",
      [
        [sym("sb"), sym("i64")],
        [sym("qp"), sym("i64")],
        [sym("neg"), sym("i64")],
        [sym("z0"), sym("i64")],
        [sym("hw"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("memcpy"), [sym("i64->ptr"), sym("sb")], [sym("i64->ptr"), sym("qp")], 64n],
      [
        sym("if"),
        [sym("!="), sym("neg"), 0n],
        [
          sym("if"),
          [sym("!="), sym("hw"), 0n],
          [
            sym("call-void"),
            "rt_p256_sub_hw",
            [sym("+"), sym("sb"), 32n],
            sym("z0"),
            [sym("+"), sym("sb"), 32n]
          ],
          [
            sym("call-void"),
            "rt_w1d_ecc_sub",
            [sym("+"), sym("sb"), 32n],
            sym("z0"),
            [sym("+"), sym("sb"), 32n],
            1n
          ]
        ]
      ],
      [
        sym("memcpy"),
        [sym("i64->ptr"), [sym("+"), sym("sb"), 64n]],
        [sym("i64->ptr"), [sym("+"), sym("sb"), 672n]],
        32n
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_p256_straus",
      [
        [sym("sb"), sym("i64")],
        [sym("gp"), sym("i64")],
        [sym("u2p"), sym("i64")],
        [sym("u1p"), sym("i64")],
        [sym("hw"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("wq"), sym("ptr"), [sym("alloca"), 2064n]],
          [sym("wg"), sym("ptr"), [sym("alloca"), 2064n]],
          [sym("z0"), sym("ptr"), [sym("alloca"), 32n]],
          [sym("z0i"), sym("i64"), [sym("ptr->i64"), sym("z0")]],
          [sym("stf"), sym("i64"), [sym("+"), sym("sb"), 320n]],
          [sym("inf"), sym("i64"), 1n],
          [sym("drun"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 256n]
        ],
        [sym("call-void"), "rt_w1d_ecc_wnaf52", sym("wq"), [sym("i64->ptr"), sym("u2p")], 5n],
        [sym("call-void"), "rt_w1d_ecc_wnaf52", sym("wg"), [sym("i64->ptr"), sym("u1p")], 8n],
        [sym("memset"), sym("z0"), 0n, 32n],
        [
          sym("while"),
          [sym(">="), sym("i"), 0n],
          [
            sym("let"),
            [
              [sym("dq"), sym("i64"), [sym("load"), sym("i64"), sym("wq"), [sym("shl"), sym("i"), 3n]]],
              [sym("dg"), sym("i64"), [sym("load"), sym("i64"), sym("wg"), [sym("shl"), sym("i"), 3n]]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("dq"), 0n], [sym("=="), sym("dg"), 0n]],
              [sym("if"), [sym("=="), sym("inf"), 0n], [sym("set!"), sym("drun"), [sym("+"), sym("drun"), 1n]]],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), sym("inf"), 0n],
                  [
                    sym("let"),
                    [[sym("dn"), sym("i64"), [sym("+"), sym("drun"), 1n]]],
                    [
                      sym("if"),
                      [sym("!="), sym("hw"), 0n],
                      [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), sym("dn")],
                      [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), sym("dn")]
                    ]
                  ]
                ],
                [sym("set!"), sym("drun"), 0n],
                [
                  sym("if"),
                  [sym("!="), sym("dq"), 0n],
                  [
                    sym("let*"),
                    [
                      [sym("neg"), sym("i64"), [sym("select"), [sym("<"), sym("dq"), 0n], 1n, 0n]],
                      [
                        sym("idx"),
                        sym("i64"),
                        [
                          sym("and"),
                          [sym("shr"), [sym("select"), [sym("<"), sym("dq"), 0n], [sym("-"), 0n, sym("dq")], sym("dq")], 1n],
                          7n
                        ]
                      ],
                      [
                        sym("qp"),
                        sym("i64"),
                        [sym("+"), sym("sb"), [sym("shl"), [sym("+"), 100n, [sym("*"), 12n, sym("idx")]], 3n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("inf"), 0n],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_w1d_ecc_p256_set", sym("sb"), sym("qp"), sym("neg"), sym("z0i"), sym("hw")],
                        [sym("set!"), sym("inf"), 0n]
                      ],
                      [
                        sym("progn"),
                        [
                          sym("if"),
                          [sym("!="), sym("hw"), 0n],
                          [sym("call-void"), "rt_p256_madd_hw", sym("sb"), sym("qp"), sym("neg"), sym("stf")],
                          [sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("sb"), sym("qp"), sym("neg"), sym("stf")]
                        ],
                        [
                          sym("let"),
                          [[sym("s"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stf")], 0n]]],
                          [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("s"), 1n], 0n],
                            [
                              sym("if"),
                              [sym("=="), sym("s"), 3n],
                              [
                                sym("progn"),
                                [sym("call-void"), "rt_w1d_ecc_p256_set", sym("sb"), sym("qp"), sym("neg"), sym("z0i"), sym("hw")],
                                [
                                  sym("if"),
                                  [sym("!="), sym("hw"), 0n],
                                  [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 1n],
                                  [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 1n]
                                ]
                              ],
                              [sym("set!"), sym("inf"), 1n]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("dg"), 0n],
                  [
                    sym("let*"),
                    [
                      [sym("neg"), sym("i64"), [sym("select"), [sym("<"), sym("dg"), 0n], 1n, 0n]],
                      [
                        sym("idx"),
                        sym("i64"),
                        [
                          sym("and"),
                          [sym("shr"), [sym("select"), [sym("<"), sym("dg"), 0n], [sym("-"), 0n, sym("dg")], sym("dg")], 1n],
                          63n
                        ]
                      ],
                      [sym("qp"), sym("i64"), [sym("+"), sym("gp"), [sym("shl"), sym("idx"), 6n]]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("inf"), 0n],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_w1d_ecc_p256_set", sym("sb"), sym("qp"), sym("neg"), sym("z0i"), sym("hw")],
                        [sym("set!"), sym("inf"), 0n]
                      ],
                      [
                        sym("progn"),
                        [
                          sym("if"),
                          [sym("!="), sym("hw"), 0n],
                          [sym("call-void"), "rt_p256_madd_hw", sym("sb"), sym("qp"), sym("neg"), sym("stf")],
                          [sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("sb"), sym("qp"), sym("neg"), sym("stf")]
                        ],
                        [
                          sym("let"),
                          [[sym("s"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("stf")], 0n]]],
                          [
                            sym("if"),
                            [sym("!="), [sym("and"), sym("s"), 1n], 0n],
                            [
                              sym("if"),
                              [sym("=="), sym("s"), 3n],
                              [
                                sym("progn"),
                                [sym("call-void"), "rt_w1d_ecc_p256_set", sym("sb"), sym("qp"), sym("neg"), sym("z0i"), sym("hw")],
                                [
                                  sym("if"),
                                  [sym("!="), sym("hw"), 0n],
                                  [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), 1n],
                                  [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), 1n]
                                ]
                              ],
                              [sym("set!"), sym("inf"), 1n]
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
          [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("inf"), 0n], [sym(">"), sym("drun"), 0n]],
          [
            sym("if"),
            [sym("!="), sym("hw"), 0n],
            [sym("call-void"), "rt_p256_dbl_hw", sym("sb"), sym("drun")],
            [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("sb"), sym("drun")]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 2024n, sym("inf")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_ed_straus",
      [
        [sym("sb"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("nsp"), sym("i64")],
        [sym("nkp"), sym("i64")],
        [sym("hw"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ns"), sym("ptr"), [sym("i64->ptr"), sym("nsp")]],
          [sym("nk"), sym("ptr"), [sym("i64->ptr"), sym("nkp")]],
          [sym("first"), sym("i64"), 1n],
          [sym("drun"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 255n]
        ],
        [
          sym("while"),
          [sym(">="), sym("i"), 0n],
          [
            sym("let"),
            [
              [sym("ds"), sym("i64"), [sym("load"), sym("i64"), sym("ns"), [sym("shl"), sym("i"), 3n]]],
              [sym("dk"), sym("i64"), [sym("load"), sym("i64"), sym("nk"), [sym("shl"), sym("i"), 3n]]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("ds"), 0n], [sym("=="), sym("dk"), 0n]],
              [sym("if"), [sym("=="), sym("first"), 0n], [sym("set!"), sym("drun"), [sym("+"), sym("drun"), 1n]]],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), sym("first"), 0n],
                  [
                    sym("let"),
                    [[sym("dn"), sym("i64"), [sym("+"), sym("drun"), 1n]]],
                    [
                      sym("if"),
                      [sym("!="), sym("hw"), 0n],
                      [sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("sb"), sym("dn"), 1n],
                      [sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("sb"), sym("dn"), 1n]
                    ]
                  ]
                ],
                [sym("set!"), sym("first"), 0n],
                [sym("set!"), sym("drun"), 0n],
                [
                  sym("if"),
                  [sym("!="), sym("ds"), 0n],
                  [
                    sym("let*"),
                    [
                      [sym("neg"), sym("i64"), [sym("select"), [sym("<"), sym("ds"), 0n], 1n, 0n]],
                      [
                        sym("idx"),
                        sym("i64"),
                        [
                          sym("and"),
                          [sym("shr"), [sym("select"), [sym("<"), sym("ds"), 0n], [sym("-"), 0n, sym("ds")], sym("ds")], 1n],
                          31n
                        ]
                      ],
                      [sym("qp"), sym("i64"), [sym("+"), sym("bp"), [sym("*"), sym("idx"), 96n]]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("hw"), 0n],
                      [sym("call-void"), "rt_fe25519_ed_add_hw", sym("sb"), sym("qp"), sym("neg"), 1n],
                      [sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("sb"), sym("qp"), sym("neg"), 1n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("dk"), 0n],
                  [
                    sym("let*"),
                    [
                      [sym("neg"), sym("i64"), [sym("select"), [sym("<"), sym("dk"), 0n], 1n, 0n]],
                      [
                        sym("idx"),
                        sym("i64"),
                        [
                          sym("and"),
                          [sym("shr"), [sym("select"), [sym("<"), sym("dk"), 0n], [sym("-"), 0n, sym("dk")], sym("dk")], 1n],
                          7n
                        ]
                      ],
                      [
                        sym("qp"),
                        sym("i64"),
                        [sym("+"), sym("sb"), [sym("shl"), [sym("+"), 120n, [sym("shl"), sym("idx"), 4n]], 3n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("hw"), 0n],
                      [sym("call-void"), "rt_fe25519_ed_add_hw", sym("sb"), sym("qp"), sym("neg"), 2n],
                      [sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("sb"), sym("qp"), sym("neg"), 2n]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("first"), 0n], [sym(">"), sym("drun"), 0n]],
          [
            sym("if"),
            [sym("!="), sym("hw"), 0n],
            [sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("sb"), sym("drun"), 0n],
            [sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("sb"), sym("drun"), 0n]
          ]
        ]
      ]
    ]
  ];
}

/** Field VM non-arithmetic op dispatcher (ops 4..15). */
// local
function xaAirRtW1dEccDispatch(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_op",
      [
        [sym("w"), sym("i64")],
        [sym("dp"), sym("i64")],
        [sym("ap"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("tp"), sym("i64")],
        [sym("sb"), sym("i64")],
        [sym("hw"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("op"), sym("i64"), [sym("and"), sym("w"), 31n]],
          [sym("f"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 5n], 1n]],
          [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48n], 255n]],
          [sym("c"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0n], 1n, 0n]]],
          [sym("cn"), sym("i64"), [sym("shl"), sym("c"), 2n]],
          [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 4n],
          [
            sym("call-void"),
            "rt_w1d_ecc_cswap",
            sym("ap"),
            sym("bp"),
            sym("cn"),
            [sym("-"), 0n, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dp")], 0n], 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 5n],
          [
            sym("call-void"),
            "rt_w1d_ecc_cmov",
            sym("dp"),
            sym("ap"),
            sym("cn"),
            [sym("-"), 0n, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n], 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 10n],
          [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("ap"), sym("cn"), -1n]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 6n],
          [sym("call-void"), "rt_w1d_ecc_pack", sym("dp"), sym("ap"), sym("f"), sym("tp")]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 7n],
          [sym("call-void"), "rt_w1d_ecc_unpack", sym("dp"), sym("ap"), sym("f"), sym("tp")]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 8n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), sym("dp")],
            [sym("i64->ptr"), sym("ap")],
            [sym("shl"), sym("c"), 5n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 9n],
          [
            sym("let"),
            [[sym("k"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("hw"), 0n],
                [sym("or"), [sym("=="), sym("c"), 2n], [sym("=="), sym("c"), 3n]]
              ],
              [sym("call-void"), "rt_ecc_lookup_hw", sym("dp"), sym("ap"), sym("c"), sym("e"), sym("k")],
              [sym("call-void"), "rt_w1d_ecc_lookup", sym("dp"), sym("ap"), sym("cn"), sym("e"), sym("k")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 11n],
          [
            sym("let"),
            [
              [
                sym("m"),
                sym("i64"),
                [sym("-"), 0n, [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n], 1n]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("hw"), 0n],
              [
                sym("if"),
                [sym("=="), sym("f"), 0n],
                [sym("call-void"), "rt_fe25519_sub_hw", sym("tp"), [sym("+"), sym("tp"), 64n], sym("ap")],
                [sym("call-void"), "rt_p256_sub_hw", sym("tp"), [sym("+"), sym("tp"), 64n], sym("ap")]
              ],
              [sym("call-void"), "rt_w1d_ecc_sub", sym("tp"), [sym("+"), sym("tp"), 64n], sym("ap"), sym("f")]
            ],
            [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("ap"), 4n, -1n],
            [sym("call-void"), "rt_w1d_ecc_cmov", sym("dp"), sym("tp"), 4n, sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_slow",
      [[sym("w"), sym("i64")], [sym("cx"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("cx")]],
          [sym("sb"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 0n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 8n]],
          [sym("cb"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 16n]],
          [sym("cl"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 24n]],
          [sym("hw"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 128n]],
          [sym("op"), sym("i64"), [sym("and"), sym("w"), 31n]],
          [sym("f"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 5n], 1n]],
          [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6n], 8191n]],
          [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19n], 65535n]],
          [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 12n],
          [
            sym("let"),
            [[sym("dn"), sym("i64"), [sym("select"), [sym("=="), sym("f"), 0n], 16n, 12n]]],
            [
              sym("if"),
              [sym("and"), [sym("u<="), [sym("+"), sym("d"), sym("dn")], sym("n")], [sym("!="), sym("b"), 0n]],
              [
                sym("let"),
                [
                  [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]]],
                  [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("f"), 0n],
                  [
                    sym("if"),
                    [sym("!="), sym("hw"), 0n],
                    [sym("call-void"), "rt_fe25519_ed_dbl_hw", sym("dp"), sym("b"), sym("e")],
                    [sym("call-void"), "rt_w1d_ecc_ed_dbl_sw", sym("dp"), sym("b"), sym("e")]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("hw"), 0n],
                    [sym("call-void"), "rt_p256_dbl_hw", sym("dp"), sym("b")],
                    [sym("call-void"), "rt_w1d_ecc_p256_dbl_sw", sym("dp"), sym("b")]
                  ]
                ],
                [sym("ret"), 1n]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 13n],
          [
            sym("let*"),
            [
              [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56n]],
              [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48n], 255n]],
              [sym("dn"), sym("i64"), [sym("select"), [sym("=="), sym("f"), 0n], 16n, 12n]],
              [
                sym("an"),
                sym("i64"),
                [
                  sym("select"),
                  [sym("=="), sym("f"), 0n],
                  [sym("select"), [sym("!="), [sym("and"), sym("e"), 2n], 0n], 16n, 12n],
                  8n
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<="), [sym("+"), sym("d"), sym("dn")], sym("n")],
                [sym("u<="), [sym("+"), sym("a"), sym("an")], sym("n")],
                [sym("or"), [sym("u>="), sym("b"), 8190n], [sym("u<"), sym("b"), sym("n")]],
                [sym("or"), [sym("=="), sym("f"), 0n], [sym("u<"), sym("c0"), sym("n")]]
              ],
              [
                sym("let"),
                [
                  [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]]],
                  [sym("ap"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]],
                  [
                    sym("neg"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("b"), 8191n],
                      0n,
                      [
                        sym("if"),
                        [sym("=="), sym("b"), 8190n],
                        1n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]]], 0n]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("f"), 0n],
                  [
                    sym("if"),
                    [sym("!="), sym("hw"), 0n],
                    [sym("call-void"), "rt_fe25519_ed_add_hw", sym("dp"), sym("ap"), sym("neg"), sym("e")],
                    [sym("call-void"), "rt_w1d_ecc_ed_add_sw", sym("dp"), sym("ap"), sym("neg"), sym("e")]
                  ],
                  [
                    sym("let"),
                    [[sym("rp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("c0"), 3n]]]],
                    [
                      sym("if"),
                      [sym("!="), sym("hw"), 0n],
                      [sym("call-void"), "rt_p256_madd_hw", sym("dp"), sym("ap"), sym("neg"), sym("rp")],
                      [sym("call-void"), "rt_w1d_ecc_p256_madd_sw", sym("dp"), sym("ap"), sym("neg"), sym("rp")]
                    ]
                  ]
                ],
                [sym("ret"), 1n]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("op"), 9n], [sym("!="), sym("hw"), 0n]],
          [
            sym("let*"),
            [
              [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48n], 255n]],
              [sym("c1"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0n], 1n, 0n]]],
              [sym("e"), sym("i64"), [sym("shr"), sym("w"), 56n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("=="), sym("c1"), 2n], [sym("=="), sym("c1"), 3n]],
                [sym("u<="), [sym("+"), sym("d"), [sym("shl"), sym("c1"), 2n]], sym("n")],
                [sym("u<"), sym("b"), sym("n")],
                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), [sym("*"), sym("c1"), sym("e")]], 5n], sym("cl")]
              ],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_ecc_lookup_hw",
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5n]],
                  sym("c1"),
                  sym("e"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]]], 0n]
                ],
                [sym("ret"), 1n]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 14n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u<="), [sym("+"), sym("d"), 5n], sym("n")],
              [sym("u<="), [sym("+"), sym("a"), 5n], sym("n")]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("=="), sym("f"), 1n],
                [
                  sym("call-void"),
                  "rt_w1d_ecc_inv_n",
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]
                ],
                [
                  sym("call-void"),
                  "rt_w1d_ecc_inv_n_pub",
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]
                ]
              ],
              [sym("ret"), 1n]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 15n],
          [
            sym("if"),
            [sym("=="), sym("f"), 1n],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<="), 256n, sym("n")],
                [sym("u<="), [sym("+"), sym("d"), 5n], sym("n")],
                [sym("u<="), [sym("+"), sym("b"), 5n], sym("n")],
                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 128n], 5n], sym("cl")]
              ],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_w1d_ecc_p256_straus",
                  sym("sb"),
                  [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]],
                  sym("hw")
                ],
                [sym("ret"), 1n]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<="), 310n, sym("n")],
                [sym("u<="), [sym("+"), sym("d"), 256n], sym("n")],
                [sym("u<="), [sym("+"), sym("b"), 256n], sym("n")],
                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 96n], 5n], sym("cl")]
              ],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_w1d_ecc_ed_straus",
                  sym("sb"),
                  [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]],
                  sym("hw")
                ],
                [sym("ret"), 1n]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 16n],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("f"), 1n],
              [sym("u<="), 220n, sym("n")],
              [sym("u<="), [sym("+"), sym("d"), 5n], sym("n")]
            ],
            [
              sym("if"),
              [sym("!="), [sym("shr"), sym("w"), 56n], 0n],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_w1d_ecc_p256_vmul",
                  sym("sb"),
                  [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                  sym("hw")
                ],
                [sym("ret"), 1n]
              ],
              [
                sym("if"),
                [sym("u<="), [sym("shl"), [sym("+"), sym("a"), 1024n], 5n], sym("cl")],
                [
                  sym("progn"),
                  [
                    sym("call-void"),
                    "rt_w1d_ecc_p256_comb",
                    sym("sb"),
                    [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5n]],
                    [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
                    sym("hw")
                  ],
                  [sym("ret"), 1n]
                ],
                [sym("ret"), 0n]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("code"),
              sym("i64"),
              [sym("select"), [sym("or"), [sym("=="), sym("op"), 8n], [sym("=="), sym("op"), 9n]], 1n, 0n]
            ],
            [sym("ok"), sym("i64"), [sym("call"), "rt_w1d_ecc_ok", sym("w"), sym("n"), sym("cl")]]
          ],
          [
            sym("if"),
            [sym("!="), sym("ok"), 0n],
            [
              sym("call-void"),
              "rt_w1d_ecc_op",
              sym("w"),
              [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]],
              [
                sym("select"),
                [sym("=="), sym("code"), 1n],
                [sym("+"), sym("cb"), [sym("shl"), sym("a"), 5n]],
                [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]
              ],
              [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]],
              [sym("+"), sym("cx"), 32n],
              sym("sb"),
              sym("hw")
            ]
          ],
          [sym("ret"), sym("ok")]
        ]
      ]
    ]
  ];
}

/** Field VM main interpreter loop and the `i64-vec-ecc` entrypoints. */
// local
function xaAirRtW1dEccVmEntry(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_ecc_run",
      [
        [sym("sb"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("cb"), sym("i64")],
        [sym("cl"), sym("i64")],
        [sym("lo"), sym("i64")],
        [sym("hi"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cx"), sym("ptr"), [sym("alloca"), 136n]],
          [sym("tp"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("cx")], 32n]],
          [sym("n4"), sym("i64"), [sym("-"), sym("n"), 4n]],
          [sym("pc"), sym("i64"), sym("lo")],
          [sym("ok"), sym("i64"), 1n],
          [sym("hw"), sym("i64"), [sym("and"), [sym("call"), "rt_w1d_ecc_hw_flags"], 2n]]
        ],
        [sym("memset"), [sym("i64->ptr"), [sym("+"), sym("tp"), 64n]], 0n, 32n],
        [sym("store"), sym("i64"), sym("cx"), 0n, sym("sb")],
        [sym("store"), sym("i64"), sym("cx"), 8n, sym("n")],
        [sym("store"), sym("i64"), sym("cx"), 16n, sym("cb")],
        [sym("store"), sym("i64"), sym("cx"), 24n, sym("cl")],
        [sym("store"), sym("i64"), sym("cx"), 128n, sym("hw")],
        [
          sym("while"),
          [sym("and"), [sym("<"), sym("pc"), sym("hi")], [sym("!="), sym("ok"), 0n]],
          [
            sym("let*"),
            [
              [
                sym("w"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cb")], [sym("shl"), sym("pc"), 3n]]
              ],
              [sym("op"), sym("i64"), [sym("and"), sym("w"), 63n]],
              [sym("k"), sym("i64"), [sym("and"), sym("w"), 31n]],
              [sym("d"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 6n], 8191n]],
              [sym("a"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 19n], 65535n]],
              [sym("b"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n]]
            ],
            [
              sym("if"),
              [sym("u<"), sym("k"), 4n],
              [
                sym("if"),
                [sym(">="), sym("n4"), 0n],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("u<="), sym("d"), sym("n4")],
                    [
                      sym("and"),
                      [sym("u<="), sym("a"), sym("n4")],
                      [sym("if"), [sym("=="), sym("k"), 1n], [sym("!="), sym("b"), 0n], [sym("u<="), sym("b"), sym("n4")]]
                    ]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("dp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("d"), 3n]]],
                      [sym("ap"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("a"), 3n]]],
                      [sym("bp"), sym("i64"), [sym("+"), sym("sb"), [sym("shl"), sym("b"), 3n]]],
                      [sym("f"), sym("i64"), [sym("shr"), sym("op"), 5n]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("k"), 0n],
                      [
                        sym("if"),
                        [sym("!="), sym("hw"), 0n],
                        [
                          sym("if"),
                          [sym("=="), sym("f"), 0n],
                          [sym("call-void"), "rt_fe25519_mul_hw", sym("dp"), sym("ap"), sym("bp")],
                          [sym("call-void"), "rt_p256_mont_mul_hw", sym("dp"), sym("ap"), sym("bp")]
                        ],
                        [sym("call-void"), "rt_w1d_ecc_mul", sym("dp"), sym("ap"), sym("bp"), sym("f"), sym("tp")]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("k"), 1n],
                        [
                          sym("if"),
                          [sym("!="), sym("hw"), 0n],
                          [
                            sym("if"),
                            [sym("=="), sym("f"), 0n],
                            [sym("call-void"), "rt_fe25519_sq_hw", sym("dp"), sym("ap"), sym("b")],
                            [sym("call-void"), "rt_p256_mont_sq_hw", sym("dp"), sym("ap"), sym("b")]
                          ],
                          [sym("call-void"), "rt_w1d_ecc_sqr", sym("dp"), sym("ap"), sym("b"), sym("f"), sym("tp")]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("hw"), 0n],
                          [
                            sym("if"),
                            [sym("=="), sym("k"), 2n],
                            [
                              sym("if"),
                              [sym("=="), sym("f"), 0n],
                              [sym("call-void"), "rt_fe25519_add_hw", sym("dp"), sym("ap"), sym("bp")],
                              [sym("call-void"), "rt_p256_add_hw", sym("dp"), sym("ap"), sym("bp")]
                            ],
                            [
                              sym("if"),
                              [sym("=="), sym("f"), 0n],
                              [sym("call-void"), "rt_fe25519_sub_hw", sym("dp"), sym("ap"), sym("bp")],
                              [sym("call-void"), "rt_p256_sub_hw", sym("dp"), sym("ap"), sym("bp")]
                            ]
                          ],
                          [
                            sym("progn"),
                            [
                              sym("if"),
                              [sym("=="), sym("k"), 2n],
                              [sym("call-void"), "rt_w1d_ecc_add", sym("tp"), sym("ap"), sym("bp"), sym("f")],
                              [sym("call-void"), "rt_w1d_ecc_sub", sym("tp"), sym("ap"), sym("bp"), sym("f")]
                            ],
                            [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("tp")], 32n]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("ok"), 0n]
                ],
                [sym("set!"), sym("ok"), 0n]
              ],
              [sym("set!"), sym("ok"), [sym("call"), "rt_w1d_ecc_slow", sym("w"), [sym("ptr->i64"), sym("cx")]]]
            ],
            [sym("set!"), sym("pc"), [sym("+"), sym("pc"), 1n]]
          ]
        ],
        [sym("memset"), [sym("i64->ptr"), sym("tp")], 0n, 64n],
        [sym("ret"), sym("ok")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_san",
      [[sym("sb"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("sb")]], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let"),
            [[sym("o"), sym("i64"), [sym("shl"), sym("i"), 3n]]],
            [
              sym("store"),
              sym("i64"),
              sym("p"),
              sym("o"),
              [sym("and"), [sym("load"), sym("i64"), sym("p"), sym("o")], 4503599627370495n]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_chk",
      [
        [sym("st"), sym("val")],
        [sym("code"), sym("val")],
        [sym("lo"), sym("val")],
        [sym("hi"), sym("val")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("st")]],
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("code")]],
          [sym("wl"), sym("i64"), [sym("val->i64"), sym("lo")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hi")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5n], 248n], 136n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("ws")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wc"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("or"), [sym("and"), sym("wl"), 7n], [sym("and"), sym("wh"), 7n]], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0n]]
        ],
        [
          sym("let*"),
          [
            [sym("u_lo"), sym("i64"), [sym("sar"), sym("wl"), 3n]],
            [sym("u_hi"), sym("i64"), [sym("sar"), sym("wh"), 3n]],
            [sym("r_hi"), sym("i64"), [sym("and"), sym("u_hi"), 4095n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("u_lo"), 0n],
              [sym("<"), sym("u_hi"), 0n],
              [sym(">="), sym("u_hi"), 8192n],
              [sym(">"), sym("u_lo"), sym("r_hi")],
              [
                sym("u>"),
                sym("r_hi"),
                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2n]], 8n], 3n]
              ]
            ],
            [sym("progn"), [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_ecc_bad"]], [sym("ret"), 0n]]
          ]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_exec",
      [
        [sym("ws"), sym("i64")],
        [sym("code"), sym("val")],
        [sym("lo"), sym("val")],
        [sym("hi"), sym("val")]
      ],
      sym("->"),
      null,
      [
        sym("let*"),
        [
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("code")]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3n]],
          [sym("u_hi"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("hi")], 3n]],
          [sym("r_hi"), sym("i64"), [sym("and"), sym("u_hi"), 4095n]]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [
              sym("call"),
              "rt_w1d_ecc_run",
              [sym("+"), sym("ws"), 11n],
              sym("n"),
              [sym("+"), sym("wc"), 14n],
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wc"), 2n]], 8n],
              [sym("sar"), [sym("val->i64"), sym("lo")], 3n],
              sym("r_hi")
            ],
            0n
          ],
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_ecc_bad"]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("u_hi"), 4096n], 0n],
          [sym("call-void"), "rt_w1d_ecc_san", [sym("+"), sym("ws"), 11n], sym("n")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ecc_fuel",
      [
        [sym("code"), sym("val")],
        [sym("lo"), sym("val")],
        [sym("hi"), sym("val")],
        [sym("n"), sym("i64")]
      ],
      sym("->"),
      null,
      [
        sym("let*"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("code")], 14n]]],
          [sym("pc"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("lo")], 3n]],
          [sym("flags"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("hi")], 3n]],
          [sym("end"), sym("i64"), [sym("and"), sym("flags"), 4095n]],
          [
            sym("cost"),
            sym("i64"),
            [
              sym("+"),
              1n,
              [
                sym("select"),
                [sym("=="), [sym("and"), sym("flags"), 4096n], 0n],
                sym("n"),
                [sym("shl"), sym("n"), 1n]
              ]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("pc"), sym("end")],
          [
            sym("let*"),
            [
              [sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("p"), [sym("shl"), sym("pc"), 3n]]],
              [sym("op"), sym("i64"), [sym("and"), sym("w"), 31n]],
              [sym("c0"), sym("i64"), [sym("and"), [sym("shr"), sym("w"), 48n], 255n]],
              [sym("c"), sym("i64"), [sym("+"), sym("c0"), [sym("select"), [sym("=="), sym("c0"), 0n], 1n, 0n]]]
            ],
            [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 4n]],
            [
              sym("if"),
              [sym("=="), sym("op"), 1n],
              [
                sym("set!"),
                sym("cost"),
                [sym("+"), sym("cost"), [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n], 2n]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("op"), 12n],
              [
                sym("set!"),
                sym("cost"),
                [sym("+"), sym("cost"), [sym("shl"), [sym("and"), [sym("shr"), sym("w"), 35n], 8191n], 6n]]
              ]
            ],
            [sym("if"), [sym("=="), sym("op"), 13n], [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 64n]]],
            [sym("if"), [sym("=="), sym("op"), 14n], [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 128n]]],
            [
              sym("if"),
              [sym("=="), sym("op"), 15n],
              [sym("set!"), sym("cost"), [sym("+"), sym("cost"), 24576n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("op"), 16n],
              [
                sym("set!"),
                sym("cost"),
                [
                  sym("+"),
                  sym("cost"),
                  [sym("select"), [sym("=="), [sym("shr"), sym("w"), 56n], 0n], 16384n, 24576n]
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("op"), 4n],
                [
                  sym("or"),
                  [sym("=="), sym("op"), 5n],
                  [
                    sym("or"),
                    [sym("=="), sym("op"), 8n],
                    [sym("or"), [sym("=="), sym("op"), 9n], [sym("=="), sym("op"), 10n]]
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("cost"),
                [
                  sym("+"),
                  sym("cost"),
                  [
                    sym("shl"),
                    [
                      sym("*"),
                      sym("c"),
                      [sym("select"), [sym("=="), sym("op"), 9n], [sym("+"), 1n, [sym("shr"), sym("w"), 56n]], 1n]
                    ],
                    2n
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("pc"), [sym("+"), sym("pc"), 1n]]
        ],
        [sym("call-void"), "rt_w1d_sb_charge", sym("cost")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_ecc",
      [
        [sym("st"), sym("val")],
        [sym("code"), sym("val")],
        [sym("lo"), sym("val")],
        [sym("hi"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_ecc_chk", sym("st"), sym("code"), sym("lo"), sym("hi")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("call-void"),
          "rt_w1d_ecc_fuel",
          sym("code"),
          sym("lo"),
          sym("hi"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("st")]], 3n]
        ]
      ],
      [
        sym("let*"),
        [
          [
            sym("cnt"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("st")]], 3n]
          ],
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("cnt"), 3n]]],
          [sym("pc"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), sym("pc")],
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 5n]],
          sym("totb")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("pc")],
          0n,
          [
            sym("and"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("st")], 5n]], 0n],
            -5n
          ]
        ],
        [sym("call-void"), "rt_w1d_ecc_exec", [sym("+"), sym("pc"), 5n], sym("code"), sym("lo"), sym("hi")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("pc"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_i64_vec_ecc",
      [
        [sym("st"), sym("val")],
        [sym("code"), sym("val")],
        [sym("lo"), sym("val")],
        [sym("hi"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("sar"), [sym("val->i64"), sym("hi")], 3n], 4096n], 0n],
          [sym("=="), [sym("call"), "rt_w1d_i64v_inplace", sym("st")], 0n]
        ],
        [sym("tailcall"), "rt_b_i64_vec_ecc", sym("st"), sym("code"), sym("lo"), sym("hi")]
      ],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_ecc_chk", sym("st"), sym("code"), sym("lo"), sym("hi")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("call-void"),
        "rt_w1d_ecc_exec",
        [sym("val->i64"), sym("st")],
        sym("code"),
        sym("lo"),
        sym("hi")
      ],
      [sym("ret"), sym("st")]
    ]
  ];
}

/** Complete field VM routine list merged into `xa-air-rt-w1d-aead-routines`. */
export function xaAirRtW1dEccRoutines(): unknown {
  return xaAppendFast(
    xaAirRtW1dEccArithLo(),
    xaAppendFast(
      xaAirRtW1dEccArithHi(),
      xaAppendFast(
        xaAirRtW1dEccMoves(),
        xaAppendFast(
          xaAirRtW1dEccVmOps(),
          xaAppendFast(
            xaAirRtW1dEccPtSw(),
            xaAppendFast(
              xaAirRtW1dEccInv(),
              xaAppendFast(
                xaAirRtW1dEccInvPub(),
                xaAppendFast(xaAirRtW1dEccStraus(), xaAppendFast(xaAirRtW1dEccDispatch(), xaAirRtW1dEccVmEntry()))
              )
            )
          )
        )
      )
    )
  );
}

/** Portable stubs for the 24 x86-64 HW leaf labels on targets without hand-written leaves (Apple, WASM, Windows). */
export function xaAirRtW1dAeadNonx64Stubs(): unknown {
  return xaAppendFast(
    xaAppendFast(xaAirRtW1dSimdX64Stubs(), xaAirRtW1dAesBlkStubs(null)),
    [
      [
        sym("routine"),
        "rt_sha512_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_sha512_blocks_hw",
        [[sym("st"), sym("i64")], [sym("blk"), sym("i64")], [sym("n"), sym("i64")], [sym("kp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_aead_aes128_ecb_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_aes128_gcm_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_aes256_gcm_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_chacha20_avx2",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_pqc_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_keccak4x_hw",
        [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_keccak1x_hw",
        [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_ntt_avx2",
        [
          [sym("vp"), sym("i64")],
          [sym("mode"), sym("i64")],
          [sym("zt"), sym("i64")],
          [sym("aux"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_pqmul_avx2",
        [
          [sym("dp"), sym("i64")],
          [sym("ap"), sym("i64")],
          [sym("bp"), sym("i64")],
          [sym("ctl"), sym("i64")],
          [sym("asb"), sym("i64")],
          [sym("zt"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_ecc_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_fe25519_mul_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_sq_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_mont_mul_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_mont_sq_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_add_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_sub_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_add_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_sub_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_dbl_hw",
        [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_madd_hw",
        [
          [sym("pp"), sym("i64")],
          [sym("qp"), sym("i64")],
          [sym("neg"), sym("i64")],
          [sym("rp"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_ed_dbl_hw",
        [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")], [sym("wt"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_ed_add_hw",
        [
          [sym("pp"), sym("i64")],
          [sym("qp"), sym("i64")],
          [sym("neg"), sym("i64")],
          [sym("fl"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_ecc_lookup_hw",
        [
          [sym("dp"), sym("i64")],
          [sym("tp"), sym("i64")],
          [sym("c"), sym("i64")],
          [sym("e"), sym("i64")],
          [sym("k"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ]
    ]
  );
}

/**
 * Linux AArch64 HW leaf stubs: the `a64-aead-hw` attribute makes the AArch64 backend replace each body with the
 * hand-written AESE/AESMC + PMULL/PMULL2, NEON ChaCha20 or SHA512H leaf from `xa_comp_aead_a64.aln` (tree-shaken
 * with the builtins that call them).
 */
export function xaAirRtW1dAeadA64Stubs(): unknown {
  return xaAppendFast(
    xaAppendFast(xaAirRtW1dSimdX64Stubs(), xaAirRtW1dAesBlkStubs(true)),
    [
      [
        sym("routine"),
        "rt_sha512_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_sha512_blocks_hw",
        [[sym("st"), sym("i64")], [sym("blk"), sym("i64")], [sym("n"), sym("i64")], [sym("kp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_aead_aes128_ecb_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_aes128_gcm_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_aes256_gcm_hw",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_aead_chacha20_avx2",
        [[sym("ctx"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_pqc_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_keccak4x_hw",
        [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_keccak1x_hw",
        [[sym("stp"), sym("i64")], [sym("rcp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_ntt_avx2",
        [
          [sym("vp"), sym("i64")],
          [sym("mode"), sym("i64")],
          [sym("zt"), sym("i64")],
          [sym("aux"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_pqmul_avx2",
        [
          [sym("dp"), sym("i64")],
          [sym("ap"), sym("i64")],
          [sym("bp"), sym("i64")],
          [sym("ctl"), sym("i64")],
          [sym("asb"), sym("i64")],
          [sym("zt"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard"), sym("noinline"), sym("a64-aead-hw")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_ecc_hw_probe",
        [[sym("dummy"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 1n]
      ],
      [
        sym("routine"),
        "rt_fe25519_mul_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_sq_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_mont_mul_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_mont_sq_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("n"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_add_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_sub_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_add_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_sub_hw",
        [[sym("dp"), sym("i64")], [sym("ap"), sym("i64")], [sym("bp"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_dbl_hw",
        [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_p256_madd_hw",
        [
          [sym("pp"), sym("i64")],
          [sym("qp"), sym("i64")],
          [sym("neg"), sym("i64")],
          [sym("rp"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_ed_dbl_hw",
        [[sym("pp"), sym("i64")], [sym("cnt"), sym("i64")], [sym("wt"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_fe25519_ed_add_hw",
        [
          [sym("pp"), sym("i64")],
          [sym("qp"), sym("i64")],
          [sym("neg"), sym("i64")],
          [sym("fl"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ],
      [
        sym("routine"),
        "rt_ecc_lookup_hw",
        [
          [sym("dp"), sym("i64")],
          [sym("tp"), sym("i64")],
          [sym("c"), sym("i64")],
          [sym("e"), sym("i64")],
          [sym("k"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [sym("ret"), 0n]
      ]
    ]
  );
}

/** Complete AEAD routine list merged into `xa-air-rt-w1d-routines`. */
export function xaAirRtW1dAeadRoutines(): unknown {
  return xaAppendFast(
    xaAirRtW1dAeadAesSw(),
    xaAppendFast(
      xaAirRtW1dAeadGhashSw(),
      xaAppendFast(
        xaAirRtW1dAeadGcmSw(),
        xaAppendFast(
          xaAirRtW1dAeadChachaSw(),
          xaAppendFast(
            xaAirRtW1dAeadPoly1305(),
            xaAppendFast(
              xaAirRtW1dAeadAesDispatch(),
              xaAppendFast(
                xaAirRtW1dAeadAesBuiltins(),
                xaAppendFast(
                  xaAirRtW1dAeadCcBuiltins(),
                  xaAppendFast(
                    xaAirRtW1dKeccakRoutines(),
                    xaAppendFast(
                      xaAirRtW1dPqNttRoutines(),
                      xaAppendFast(xaAirRtW1dSha512Routines(), xaAirRtW1dEccRoutines())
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

