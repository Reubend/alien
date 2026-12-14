// [Alien pure view (ts) | 15 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_str = (x: any): string => (typeof x === "symbol" ? (Symbol.keyFor(x) ?? x.description ?? "") : (x === null ? "nil" : (x === true ? "t" : (x === false ? "nil" : String(x))))); // str: symbols by name, nil/bool as nil/t, integers without n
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

/** Serialize a list of (low32 high32) 64-bit word pairs into little-endian bytes for static .rodata. */
// local
function xaAirRtW1dB2bU64Bytes(hs: unknown, acc: unknown): unknown {
  if ((hs === null)) {
    return reverse(acc);
  } else {
    const p = head(hs);
    const lo = head(p);
    const hi = head(tail(p));
    return xaAirRtW1dB2bU64Bytes(tail(hs), cons(
      ((hi >> 24n) & 255n),
      cons(
        ((hi >> 16n) & 255n),
        cons(
          ((hi >> 8n) & 255n),
          cons(
            (hi & 255n),
            cons(
              ((lo >> 24n) & 255n),
              cons(((lo >> 16n) & 255n), cons(((lo >> 8n) & 255n), cons((lo & 255n), acc)))
            )
          )
        )
      )
    ));
  }
}

/** Static BLAKE2b and Argon2 data: 64-byte little-endian IV table and parameter validation error messages. */
export function xaAirRtW1dBlake2bData(): unknown {
  return [
    [sym("data"), "rt_d_blake2b_iv", "raw", xaAirRtW1dB2bU64Bytes(xaAirRtW1dSha512IvHalves(), null)],
    [
      sym("data"),
      "rt_d_blake2b_bad",
      "string",
      "bytes-blake2b: invalid out-len (1..64), key (0..64), salt (0..16), or personal (0..16)\n"
    ],
    [
      sym("data"),
      "rt_d_argon2_bad",
      "string",
      "i32-vec-argon2-fill-block: invalid block vector, offset, or xor flag\n"
    ]
  ];
}

/** RFC 7693 Section 2.7 message-word permutation rows for rounds 0..11 (rows 10 and 11 repeat 0 and 1). */
// local
function xaAirRtW1dB2bSigma(): unknown {
  return [
    [0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n],
    [14n, 10n, 4n, 8n, 9n, 15n, 13n, 6n, 1n, 12n, 0n, 2n, 11n, 7n, 5n, 3n],
    [11n, 8n, 12n, 0n, 5n, 2n, 15n, 13n, 10n, 14n, 3n, 6n, 7n, 1n, 9n, 4n],
    [7n, 9n, 3n, 1n, 13n, 12n, 11n, 14n, 2n, 6n, 5n, 10n, 4n, 0n, 15n, 8n],
    [9n, 0n, 5n, 7n, 2n, 4n, 10n, 15n, 14n, 1n, 11n, 12n, 6n, 8n, 3n, 13n],
    [2n, 12n, 6n, 10n, 0n, 11n, 8n, 3n, 4n, 13n, 7n, 5n, 15n, 14n, 1n, 9n],
    [12n, 5n, 1n, 15n, 14n, 13n, 4n, 10n, 0n, 7n, 6n, 3n, 9n, 2n, 8n, 11n],
    [13n, 11n, 7n, 14n, 12n, 1n, 3n, 9n, 5n, 0n, 15n, 4n, 8n, 6n, 2n, 10n],
    [6n, 15n, 14n, 9n, 11n, 3n, 0n, 8n, 12n, 2n, 13n, 7n, 1n, 4n, 10n, 5n],
    [10n, 2n, 8n, 4n, 7n, 6n, 1n, 5n, 15n, 11n, 9n, 14n, 3n, 12n, 13n, 0n],
    [0n, 1n, 2n, 3n, 4n, 5n, 6n, 7n, 8n, 9n, 10n, 11n, 12n, 13n, 14n, 15n],
    [14n, 10n, 4n, 8n, 9n, 15n, 13n, 6n, 1n, 12n, 0n, 2n, 11n, 7n, 5n, 3n]
  ];
}

/** Emit one RFC 7693 G(v, a, b, c, d, m[mx], m[my]) quarter-round; two-step rotates match xa-air-rotl-match. */
// local
function xaAirRtW1dB2bG(va: unknown, vb: unknown, vc: unknown, vd: unknown, mx: unknown, my: unknown): unknown {
  return [
    [sym("set!"), va, [sym("+"), [sym("+"), va, vb], [sym("load"), sym("i64"), sym("bp"), (mx * 8n)]]],
    [sym("set!"), vd, [sym("xor"), vd, va]],
    [sym("set!"), vd, [sym("or"), [sym("shr"), vd, 32n], [sym("shl"), vd, 32n]]],
    [sym("set!"), vc, [sym("+"), vc, vd]],
    [sym("set!"), vb, [sym("xor"), vb, vc]],
    [sym("set!"), vb, [sym("or"), [sym("shr"), vb, 24n], [sym("shl"), vb, 40n]]],
    [sym("set!"), va, [sym("+"), [sym("+"), va, vb], [sym("load"), sym("i64"), sym("bp"), (my * 8n)]]],
    [sym("set!"), vd, [sym("xor"), vd, va]],
    [sym("set!"), vd, [sym("or"), [sym("shr"), vd, 16n], [sym("shl"), vd, 48n]]],
    [sym("set!"), vc, [sym("+"), vc, vd]],
    [sym("set!"), vb, [sym("xor"), vb, vc]],
    [sym("set!"), vb, [sym("or"), [sym("shr"), vb, 63n], [sym("shl"), vb, 1n]]]
  ];
}

/** Emit all eight G quarter-rounds (four column, four diagonal) for one SIGMA row. */
// local
function xaAirRtW1dB2bRound(row: unknown): unknown {
  const __th_1 = xaAirRtW1dB2bG(sym("v3"), sym("v4"), sym("v9"), sym("v14"), nth(14n, row), nth(15n, row));
  const __th_2 = xaAppendFast(
    xaAirRtW1dB2bG(sym("v2"), sym("v7"), sym("v8"), sym("v13"), nth(12n, row), nth(13n, row)),
    __th_1
  );
  const __th_3 = xaAppendFast(
    xaAirRtW1dB2bG(sym("v1"), sym("v6"), sym("v11"), sym("v12"), nth(10n, row), nth(11n, row)),
    __th_2
  );
  const __th_4 = xaAppendFast(
    xaAirRtW1dB2bG(sym("v0"), sym("v5"), sym("v10"), sym("v15"), nth(8n, row), nth(9n, row)),
    __th_3
  );
  const __th_5 = xaAppendFast(
    xaAirRtW1dB2bG(sym("v3"), sym("v7"), sym("v11"), sym("v15"), nth(6n, row), nth(7n, row)),
    __th_4
  );
  const __th_6 = xaAppendFast(
    xaAirRtW1dB2bG(sym("v2"), sym("v6"), sym("v10"), sym("v14"), nth(4n, row), nth(5n, row)),
    __th_5
  );
  const __th_7 = xaAppendFast(
    xaAirRtW1dB2bG(sym("v1"), sym("v5"), sym("v9"), sym("v13"), nth(2n, row), nth(3n, row)),
    __th_6
  );
  return xaAppendFast(
    xaAirRtW1dB2bG(sym("v0"), sym("v4"), sym("v8"), sym("v12"), nth(0n, row), nth(1n, row)),
    __th_7
  );
}

/** Flatten all twelve unrolled BLAKE2b rounds in order with compile-time constant message offsets. */
// local
function xaAirRtW1dB2bRounds(rows: unknown, acc: unknown): unknown {
  if ((rows === null)) {
    return acc;
  } else {
    return xaAirRtW1dB2bRounds(tail(rows), xaAppendFast(acc, xaAirRtW1dB2bRound(head(rows))));
  }
}

/** Fully unrolled constant-time 12-round RFC 7693 compression function `rt_w1d_blake2b_compress`. */
// local
function xaAirRtW1dBlake2bCompressRoutine(): unknown {
  const rounds = xaAirRtW1dB2bRounds(xaAirRtW1dB2bSigma(), null);
  return [
    sym("routine"),
    "rt_w1d_blake2b_compress",
    [
      [sym("st"), sym("ptr")],
      [sym("blk"), sym("i64")],
      [sym("t0"), sym("i64")],
      [sym("t1"), sym("i64")],
      [sym("f0"), sym("i64")]
    ],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("blk")]],
        [sym("iv"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_blake2b_iv"]]]],
        [sym("v0"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 0n]],
        [sym("v1"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 8n]],
        [sym("v2"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 16n]],
        [sym("v3"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 24n]],
        [sym("v4"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32n]],
        [sym("v5"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 40n]],
        [sym("v6"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 48n]],
        [sym("v7"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 56n]],
        [sym("v8"), sym("i64"), [sym("load"), sym("i64"), sym("iv"), 0n]],
        [sym("v9"), sym("i64"), [sym("load"), sym("i64"), sym("iv"), 8n]],
        [sym("v10"), sym("i64"), [sym("load"), sym("i64"), sym("iv"), 16n]],
        [sym("v11"), sym("i64"), [sym("load"), sym("i64"), sym("iv"), 24n]],
        [sym("v12"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("iv"), 32n], sym("t0")]],
        [sym("v13"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("iv"), 40n], sym("t1")]],
        [sym("v14"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("iv"), 48n], sym("f0")]],
        [sym("v15"), sym("i64"), [sym("load"), sym("i64"), sym("iv"), 56n]]
      ],
      cons(sym("progn"), rounds),
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        0n,
        [sym("xor"), [sym("load"), sym("i64"), sym("st"), 0n], [sym("xor"), sym("v0"), sym("v8")]]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        8n,
        [sym("xor"), [sym("load"), sym("i64"), sym("st"), 8n], [sym("xor"), sym("v1"), sym("v9")]]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        16n,
        [sym("xor"), [sym("load"), sym("i64"), sym("st"), 16n], [sym("xor"), sym("v2"), sym("v10")]]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        24n,
        [sym("xor"), [sym("load"), sym("i64"), sym("st"), 24n], [sym("xor"), sym("v3"), sym("v11")]]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        32n,
        [sym("xor"), [sym("load"), sym("i64"), sym("st"), 32n], [sym("xor"), sym("v4"), sym("v12")]]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        40n,
        [sym("xor"), [sym("load"), sym("i64"), sym("st"), 40n], [sym("xor"), sym("v5"), sym("v13")]]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        48n,
        [sym("xor"), [sym("load"), sym("i64"), sym("st"), 48n], [sym("xor"), sym("v6"), sym("v14")]]
      ],
      [
        sym("store"),
        sym("i64"),
        sym("st"),
        56n,
        [sym("xor"), [sym("load"), sym("i64"), sym("st"), 56n], [sym("xor"), sym("v7"), sym("v15")]]
      ]
    ]
  ];
}

/** BLAKE2b multi-block driver and builtin entrypoints (`bytes-blake2b` and `bytes-blake2b-param`). */
// local
function xaAirRtW1dBlake2bDrivers(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_blake2b_zero128",
      [[sym("p"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), sym("p"), 0n, 0n],
      [sym("store"), sym("i64"), sym("p"), 8n, 0n],
      [sym("store"), sym("i64"), sym("p"), 16n, 0n],
      [sym("store"), sym("i64"), sym("p"), 24n, 0n],
      [sym("store"), sym("i64"), sym("p"), 32n, 0n],
      [sym("store"), sym("i64"), sym("p"), 40n, 0n],
      [sym("store"), sym("i64"), sym("p"), 48n, 0n],
      [sym("store"), sym("i64"), sym("p"), 56n, 0n],
      [sym("store"), sym("i64"), sym("p"), 64n, 0n],
      [sym("store"), sym("i64"), sym("p"), 72n, 0n],
      [sym("store"), sym("i64"), sym("p"), 80n, 0n],
      [sym("store"), sym("i64"), sym("p"), 88n, 0n],
      [sym("store"), sym("i64"), sym("p"), 96n, 0n],
      [sym("store"), sym("i64"), sym("p"), 104n, 0n],
      [sym("store"), sym("i64"), sym("p"), 112n, 0n],
      [sym("store"), sym("i64"), sym("p"), 120n, 0n]
    ],
    [
      sym("routine"),
      "rt_w1d_blake2b_raw",
      [
        [sym("od"), sym("i64")],
        [sym("ok"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("oo"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("od")], 8n]],
          [sym("klen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ok")], 8n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]],
          [sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op")], 8n]],
          [sym("olen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oo")], 8n]],
          [sym("iv"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_blake2b_iv"]]]],
          [sym("scr"), sym("ptr"), [sym("alloca"), 192n]],
          [sym("st"), sym("ptr"), sym("scr")],
          [sym("blk"), sym("ptr"), [sym("ptr+"), sym("scr"), 64n]],
          [sym("t0"), sym("i64"), 0n],
          [sym("t1"), sym("i64"), 0n]
        ],
        [
          sym("store"),
          sym("i64"),
          sym("st"),
          0n,
          [
            sym("xor"),
            [sym("load"), sym("i64"), sym("iv"), 0n],
            [sym("or"), [sym("or"), sym("olen"), [sym("shl"), sym("klen"), 8n]], 16842752n]
          ]
        ],
        [sym("store"), sym("i64"), sym("st"), 8n, [sym("load"), sym("i64"), sym("iv"), 8n]],
        [sym("store"), sym("i64"), sym("st"), 16n, [sym("load"), sym("i64"), sym("iv"), 16n]],
        [sym("store"), sym("i64"), sym("st"), 24n, [sym("load"), sym("i64"), sym("iv"), 24n]],
        [sym("store"), sym("i64"), sym("st"), 32n, [sym("load"), sym("i64"), sym("iv"), 32n]],
        [sym("store"), sym("i64"), sym("st"), 40n, [sym("load"), sym("i64"), sym("iv"), 40n]],
        [sym("store"), sym("i64"), sym("st"), 48n, [sym("load"), sym("i64"), sym("iv"), 48n]],
        [sym("store"), sym("i64"), sym("st"), 56n, [sym("load"), sym("i64"), sym("iv"), 56n]],
        [
          sym("if"),
          [sym(">"), sym("slen"), 0n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), sym("blk"), 0n, 0n],
            [sym("store"), sym("i64"), sym("blk"), 8n, 0n],
            [sym("memcpy"), sym("blk"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]], sym("slen")],
            [
              sym("store"),
              sym("i64"),
              sym("st"),
              32n,
              [sym("xor"), [sym("load"), sym("i64"), sym("st"), 32n], [sym("load"), sym("i64"), sym("blk"), 0n]]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("st"),
              40n,
              [sym("xor"), [sym("load"), sym("i64"), sym("st"), 40n], [sym("load"), sym("i64"), sym("blk"), 8n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym(">"), sym("plen"), 0n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), sym("blk"), 0n, 0n],
            [sym("store"), sym("i64"), sym("blk"), 8n, 0n],
            [sym("memcpy"), sym("blk"), [sym("i64->ptr"), [sym("+"), sym("op"), 16n]], sym("plen")],
            [
              sym("store"),
              sym("i64"),
              sym("st"),
              48n,
              [sym("xor"), [sym("load"), sym("i64"), sym("st"), 48n], [sym("load"), sym("i64"), sym("blk"), 0n]]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("st"),
              56n,
              [sym("xor"), [sym("load"), sym("i64"), sym("st"), 56n], [sym("load"), sym("i64"), sym("blk"), 8n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym(">"), sym("klen"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w1d_blake2b_zero128", sym("blk")],
            [sym("memcpy"), sym("blk"), [sym("i64->ptr"), [sym("+"), sym("ok"), 16n]], sym("klen")],
            [sym("set!"), sym("t0"), 128n],
            [
              sym("if"),
              [sym("=="), sym("dlen"), 0n],
              [
                sym("call-void"),
                "rt_w1d_blake2b_compress",
                sym("st"),
                [sym("ptr->i64"), sym("blk")],
                128n,
                0n,
                -1n
              ],
              [
                sym("call-void"),
                "rt_w1d_blake2b_compress",
                sym("st"),
                [sym("ptr->i64"), sym("blk")],
                128n,
                0n,
                0n
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym(">"), sym("dlen"), 0n], [sym("=="), sym("klen"), 0n]],
          [
            sym("let"),
            [[sym("pos"), sym("i64"), 0n], [sym("dp"), sym("i64"), [sym("+"), sym("od"), 16n]]],
            [
              sym("while"),
              [sym(">"), [sym("-"), sym("dlen"), sym("pos")], 128n],
              [
                sym("let"),
                [[sym("nt0"), sym("i64"), [sym("+"), sym("t0"), 128n]]],
                [
                  sym("set!"),
                  sym("t1"),
                  [sym("+"), sym("t1"), [sym("select"), [sym("u<"), sym("nt0"), sym("t0")], 1n, 0n]]
                ],
                [sym("set!"), sym("t0"), sym("nt0")]
              ],
              [
                sym("call-void"),
                "rt_w1d_blake2b_compress",
                sym("st"),
                [sym("+"), sym("dp"), sym("pos")],
                sym("t0"),
                sym("t1"),
                0n
              ],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 128n]]
            ],
            [
              sym("let*"),
              [
                [sym("rem"), sym("i64"), [sym("-"), sym("dlen"), sym("pos")]],
                [sym("nt0"), sym("i64"), [sym("+"), sym("t0"), sym("rem")]]
              ],
              [
                sym("set!"),
                sym("t1"),
                [sym("+"), sym("t1"), [sym("select"), [sym("u<"), sym("nt0"), sym("t0")], 1n, 0n]]
              ],
              [sym("set!"), sym("t0"), sym("nt0")],
              [
                sym("if"),
                [sym("=="), sym("rem"), 128n],
                [
                  sym("call-void"),
                  "rt_w1d_blake2b_compress",
                  sym("st"),
                  [sym("+"), sym("dp"), sym("pos")],
                  sym("t0"),
                  sym("t1"),
                  -1n
                ],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w1d_blake2b_zero128", sym("blk")],
                  [
                    sym("if"),
                    [sym(">"), sym("rem"), 0n],
                    [sym("memcpy"), sym("blk"), [sym("i64->ptr"), [sym("+"), sym("dp"), sym("pos")]], sym("rem")]
                  ],
                  [
                    sym("call-void"),
                    "rt_w1d_blake2b_compress",
                    sym("st"),
                    [sym("ptr->i64"), sym("blk")],
                    sym("t0"),
                    sym("t1"),
                    -1n
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("memcpy"), [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]], sym("st"), sym("olen")],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("scr"), 192n],
        [sym("call-void"), "rt_w1d_blake2b_compress", sym("st"), [sym("ptr->i64"), sym("blk")], 0n, 0n, 0n],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("st"), 64n]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_blake2b_param",
      [
        [sym("data"), sym("val")],
        [sym("olen_v"), sym("val")],
        [sym("key"), sym("val")],
        [sym("salt"), sym("val")],
        [sym("pers"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wd"), sym("i64"), [sym("val->i64"), sym("data")]],
          [sym("wo"), sym("i64"), [sym("val->i64"), sym("olen_v")]],
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("salt")]],
          [sym("wp"), sym("i64"), [sym("val->i64"), sym("pers")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wd"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wp"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wo"), 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("olen"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [
              sym("dlen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wd"), 2n]], 8n]
            ],
            [
              sym("klen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n]
            ],
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
            ],
            [
              sym("plen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wp"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), [sym("-"), sym("olen"), 1n], 63n],
              [sym("u>"), sym("klen"), 64n],
              [sym("u>"), sym("slen"), 16n],
              [sym("u>"), sym("plen"), 16n]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_blake2b_bad"]],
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
                sym("+"),
                [sym("+"), 1n, [sym("select"), [sym(">"), sym("klen"), 0n], 1n, 0n]],
                [sym("shr"), sym("dlen"), 7n]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("olen")]],
              [sym("od"), sym("i64"), [sym("-"), [sym("val->i64"), sym("data")], 2n]],
              [sym("ok"), sym("i64"), [sym("-"), [sym("val->i64"), sym("key")], 2n]],
              [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("salt")], 2n]],
              [sym("op"), sym("i64"), [sym("-"), [sym("val->i64"), sym("pers")], 2n]],
              [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
            ],
            [sym("call-void"), "rt_w1d_blake2b_raw", sym("od"), sym("ok"), sym("os"), sym("op"), sym("oo")],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_blake2b",
      [[sym("data"), sym("val")], [sym("olen_v"), sym("val")], [sym("key"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("tailcall"),
        "rt_b_bytes_blake2b_param",
        sym("data"),
        sym("olen_v"),
        sym("key"),
        [sym("data"), "rt_d_empty"],
        [sym("data"), "rt_d_empty"]
      ]
    ]
  ];
}

/** Emit one RFC 9106 Argon2 GB(va, vb, vc, vd) quarter-round in native 64-bit i64 arithmetic. */
// local
function xaAirRtW1dA2Gb(va: unknown, vb: unknown, vc: unknown, vd: unknown): unknown {
  return [
    [
      sym("set!"),
      va,
      [
        sym("+"),
        [sym("+"), va, vb],
        [sym("shl"), [sym("*"), [sym("and"), va, 4294967295n], [sym("and"), vb, 4294967295n]], 1n]
      ]
    ],
    [sym("set!"), vd, [sym("xor"), vd, va]],
    [sym("set!"), vd, [sym("or"), [sym("shr"), vd, 32n], [sym("shl"), vd, 32n]]],
    [
      sym("set!"),
      vc,
      [
        sym("+"),
        [sym("+"), vc, vd],
        [sym("shl"), [sym("*"), [sym("and"), vc, 4294967295n], [sym("and"), vd, 4294967295n]], 1n]
      ]
    ],
    [sym("set!"), vb, [sym("xor"), vb, vc]],
    [sym("set!"), vb, [sym("or"), [sym("shr"), vb, 24n], [sym("shl"), vb, 40n]]],
    [
      sym("set!"),
      va,
      [
        sym("+"),
        [sym("+"), va, vb],
        [sym("shl"), [sym("*"), [sym("and"), va, 4294967295n], [sym("and"), vb, 4294967295n]], 1n]
      ]
    ],
    [sym("set!"), vd, [sym("xor"), vd, va]],
    [sym("set!"), vd, [sym("or"), [sym("shr"), vd, 16n], [sym("shl"), vd, 48n]]],
    [
      sym("set!"),
      vc,
      [
        sym("+"),
        [sym("+"), vc, vd],
        [sym("shl"), [sym("*"), [sym("and"), vc, 4294967295n], [sym("and"), vd, 4294967295n]], 1n]
      ]
    ],
    [sym("set!"), vb, [sym("xor"), vb, vc]],
    [sym("set!"), vb, [sym("or"), [sym("shr"), vb, 63n], [sym("shl"), vb, 1n]]]
  ];
}

/** Flatten all eight RFC 9106 Argon2 P quarter-rounds (four column, four diagonal) over v0..v15. */
// local
function xaAirRtW1dA2POps(): unknown {
  const __th_1 = xaAirRtW1dA2Gb(sym("v3"), sym("v4"), sym("v9"), sym("v14"));
  const __th_2 = xaAppendFast(xaAirRtW1dA2Gb(sym("v2"), sym("v7"), sym("v8"), sym("v13")), __th_1);
  const __th_3 = xaAppendFast(xaAirRtW1dA2Gb(sym("v1"), sym("v6"), sym("v11"), sym("v12")), __th_2);
  const __th_4 = xaAppendFast(xaAirRtW1dA2Gb(sym("v0"), sym("v5"), sym("v10"), sym("v15")), __th_3);
  const __th_5 = xaAppendFast(xaAirRtW1dA2Gb(sym("v3"), sym("v7"), sym("v11"), sym("v15")), __th_4);
  const __th_6 = xaAppendFast(xaAirRtW1dA2Gb(sym("v2"), sym("v6"), sym("v10"), sym("v14")), __th_5);
  const __th_7 = xaAppendFast(xaAirRtW1dA2Gb(sym("v1"), sym("v5"), sym("v9"), sym("v13")), __th_6);
  return xaAppendFast(xaAirRtW1dA2Gb(sym("v0"), sym("v4"), sym("v8"), sym("v12")), __th_7);
}

/** Build `let*` bindings loading v0..v15 from `base` with 128-bit pair stride `pstep` (16 for row, 128 for col). */
// local
function xaAirRtW1dA2Loads(i: unknown, pstep: unknown, acc: unknown): unknown {
  if ((i === 16n)) {
    return reverse(acc);
  } else {
    const pair = al_div(i, 2n);
    const word = al_mod(i, 2n);
    const off = ((pair * pstep) + (word * 8n));
    const nm = stringToSymbol(("v" + al_str(i)));
    return xaAirRtW1dA2Loads((i + 1n), pstep, cons([nm, sym("i64"), [sym("load"), sym("i64"), sym("base"), off]], acc));
  }
}

/** Build stores writing v0..v15 back to `base` with 128-bit pair stride `pstep` (16 for row, 128 for col). */
// local
function xaAirRtW1dA2Stores(i: unknown, pstep: unknown, acc: unknown): unknown {
  if ((i === 16n)) {
    return reverse(acc);
  } else {
    const pair = al_div(i, 2n);
    const word = al_mod(i, 2n);
    const off = ((pair * pstep) + (word * 8n));
    const nm = stringToSymbol(("v" + al_str(i)));
    return xaAirRtW1dA2Stores((i + 1n), pstep, cons([sym("store"), sym("i64"), sym("base"), off, nm], acc));
  }
}

/** Build one portable 64-bit RFC 9106 Argon2 permutation routine (`rt_w1d_argon2_p_row` or `rt_w1d_argon2_p_col`). */
// local
function xaAirRtW1dA2PRoutine(rname: unknown, pstep: unknown): unknown {
  return [
    sym("routine"),
    rname,
    [[sym("base"), sym("ptr")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      xaAirRtW1dA2Loads(0n, pstep, null),
      cons(sym("progn"), xaAppendFast(xaAirRtW1dA2POps(), xaAirRtW1dA2Stores(0n, pstep, null)))
    ]
  ];
}

/** Portable 64-bit Argon2 block compression driver, SIMD dispatch, and pure/FBIP `i32-vec-argon2-fill-block` entries. */
// local
function xaAirRtW1dArgon2Drivers(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_argon2_fill_block_sw",
      [
        [sym("dstp"), sym("i64")],
        [sym("prevp"), sym("i64")],
        [sym("refp"), sym("i64")],
        [sym("xorp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("scr"), sym("ptr"), [sym("alloca"), 2048n]],
          [sym("rbuf"), sym("ptr"), sym("scr")],
          [sym("zbuf"), sym("ptr"), [sym("ptr+"), sym("scr"), 1024n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 1024n],
          [
            sym("let"),
            [[sym("w"), sym("i64"), 0n]],
            [
              sym("if"),
              [sym("!="), sym("prevp"), 0n],
              [
                sym("set!"),
                sym("w"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("prevp"), sym("i")]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("refp"), 0n],
              [
                sym("set!"),
                sym("w"),
                [
                  sym("xor"),
                  sym("w"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("refp"), sym("i")]], 0n]
                ]
              ]
            ],
            [sym("store"), sym("i64"), sym("rbuf"), sym("i"), sym("w")],
            [sym("store"), sym("i64"), sym("zbuf"), sym("i"), sym("w")]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("let"),
          [[sym("r"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("r"), 8n],
            [sym("call-void"), "rt_w1d_argon2_p_row", [sym("ptr+"), sym("zbuf"), [sym("shl"), sym("r"), 7n]]],
            [sym("set!"), sym("r"), [sym("+"), sym("r"), 1n]]
          ]
        ],
        [
          sym("let"),
          [[sym("c"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("c"), 8n],
            [sym("call-void"), "rt_w1d_argon2_p_col", [sym("ptr+"), sym("zbuf"), [sym("shl"), sym("c"), 4n]]],
            [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
          ]
        ],
        [sym("set!"), sym("i"), 0n],
        [
          sym("while"),
          [sym("<"), sym("i"), 1024n],
          [
            sym("let"),
            [
              [
                sym("o"),
                sym("i64"),
                [
                  sym("xor"),
                  [sym("load"), sym("i64"), sym("rbuf"), sym("i")],
                  [sym("load"), sym("i64"), sym("zbuf"), sym("i")]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("xorp"), 0n],
              [
                sym("set!"),
                sym("o"),
                [
                  sym("xor"),
                  sym("o"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("dstp"), sym("i")]], 0n]
                ]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("dstp"), sym("i")]], 0n, sym("o")]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [sym("call-void"), "rt_w1d_aead_zero_buf", sym("scr"), 2048n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_argon2_fill_block_raw",
      [
        [sym("dstp"), sym("i64")],
        [sym("prevp"), sym("i64")],
        [sym("refp"), sym("i64")],
        [sym("xorp"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("prevp"), 0n], [sym("!="), sym("refp"), 0n]],
        [
          sym("let"),
          [[sym("fl"), sym("i64"), [sym("call"), "rt_w1d_aead_hw_flags"]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("fl"), 16n], 0n],
            [
              sym("if"),
              [
                sym("=="),
                [sym("call"), "rt_argon2_fill_block_avx512", sym("dstp"), sym("prevp"), sym("refp"), sym("xorp")],
                1n
              ],
              [sym("ret")]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("fl"), 4n], 0n],
            [
              sym("if"),
              [
                sym("=="),
                [sym("call"), "rt_argon2_fill_block_avx2", sym("dstp"), sym("prevp"), sym("refp"), sym("xorp")],
                1n
              ],
              [sym("ret")]
            ]
          ]
        ]
      ],
      [
        sym("call-void"),
        "rt_w1d_argon2_fill_block_sw",
        sym("dstp"),
        sym("prevp"),
        sym("refp"),
        sym("xorp")
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_argon2_fill_block",
      [
        [sym("affine"), sym("i64")],
        [sym("dst"), sym("val")],
        [sym("doffv"), sym("val")],
        [sym("prev"), sym("val")],
        [sym("poffv"), sym("val")],
        [sym("ref"), sym("val")],
        [sym("roffv"), sym("val")],
        [sym("xorpv"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("dw"), sym("i64"), [sym("val->i64"), sym("dst")]],
          [sym("pw"), sym("i64"), [sym("val->i64"), sym("prev")]],
          [sym("rw"), sym("i64"), [sym("val->i64"), sym("ref")]],
          [sym("wd"), sym("i64"), [sym("val->i64"), sym("doffv")]],
          [sym("wp"), sym("i64"), [sym("val->i64"), sym("poffv")]],
          [sym("wr"), sym("i64"), [sym("val->i64"), sym("roffv")]],
          [sym("wx"), sym("i64"), [sym("val->i64"), sym("xorpv")]],
          [sym("nilw"), sym("i64"), [sym("val->i64"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("dw")]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 184n],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("dw")]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("or"), sym("wd"), sym("wp")], [sym("or"), sym("wr"), sym("wx")]], 7n],
            0n
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("doff"), sym("i64"), [sym("sar"), sym("wd"), 3n]],
            [sym("poff"), sym("i64"), [sym("sar"), sym("wp"), 3n]],
            [sym("roff"), sym("i64"), [sym("sar"), sym("wr"), 3n]],
            [sym("xorp"), sym("i64"), [sym("sar"), sym("wx"), 3n]],
            [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("xorp"), 0n], [sym(">"), sym("xorp"), 1n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_argon2_bad"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("doff"), 0n], [sym(">"), sym("doff"), [sym("-"), sym("dlen"), 256n]]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("=="), sym("pw"), sym("nilw")],
            [
              sym("if"),
              [sym("!="), sym("poff"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_argon2_bad"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("pw"), 7n], 5n],
                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("pw")]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], -5n], 248n], 184n],
                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("pw")]
              ],
              [
                sym("let"),
                [[sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pw")], 3n]]],
                [
                  sym("if"),
                  [sym("or"), [sym("<"), sym("poff"), 0n], [sym(">"), sym("poff"), [sym("-"), sym("plen"), 256n]]],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("rw"), sym("nilw")],
            [
              sym("if"),
              [sym("!="), sym("roff"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_argon2_bad"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("rw"), 7n], 5n],
                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("rw")]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 248n], 184n],
                [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("rw")]
              ],
              [
                sym("let"),
                [[sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]]],
                [
                  sym("if"),
                  [sym("or"), [sym("<"), sym("roff"), 0n], [sym(">"), sym("roff"), [sym("-"), sym("rlen"), 256n]]],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
              [sym("reuse"), sym("i64"), 0n],
              [sym("obj"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("affine"), 0n],
                [sym("!="), sym("sb"), 2n],
                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("dst")], 5n]], 1n]
              ],
              [sym("set!"), sym("reuse"), 1n]
            ],
            [
              sym("if"),
              [sym("=="), sym("sb"), 2n],
              [
                sym("call-void"),
                "rt_w1d_sb_charge",
                [
                  sym("+"),
                  16n,
                  [
                    sym("if"),
                    [sym("=="), sym("reuse"), 0n],
                    [sym("shr"), [sym("and"), [sym("+"), [sym("shl"), sym("dlen"), 2n], 23n], -8n], 6n],
                    0n
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("reuse"), 1n],
              [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]],
              [
                sym("let"),
                [[sym("total"), sym("i64"), [sym("and"), [sym("+"), [sym("shl"), sym("dlen"), 2n], 23n], -8n]]],
                [sym("set!"), sym("obj"), [sym("call"), "rt_alloc", sym("total")]],
                [
                  sym("let"),
                  [[sym("dsrc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]]],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("obj"), 8n]],
                    [sym("i64->ptr"), [sym("+"), sym("dsrc"), 8n]],
                    [sym("-"), sym("total"), 8n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("obj")],
                    0n,
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dsrc")], 0n], -5n]
                  ]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]],
                [sym("dstp"), sym("i64"), [sym("+"), [sym("+"), sym("obj"), 16n], [sym("shl"), sym("doff"), 2n]]],
                [
                  sym("prevp"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), sym("prev")], sym("nilw")],
                    0n,
                    [
                      sym("+"),
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("prev")], 5n], 16n],
                      [sym("shl"), sym("poff"), 2n]
                    ]
                  ]
                ],
                [
                  sym("refp"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), sym("ref")], sym("nilw")],
                    0n,
                    [
                      sym("+"),
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("ref")], 5n], 16n],
                      [sym("shl"), sym("roff"), 2n]
                    ]
                  ]
                ]
              ],
              [
                sym("call-void"),
                "rt_w1d_argon2_fill_block_raw",
                sym("dstp"),
                sym("prevp"),
                sym("refp"),
                sym("xorp")
              ],
              [sym("ret"), sym("res")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i32_vec_argon2_fill_block",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("prev"), sym("val")],
        [sym("poff"), sym("val")],
        [sym("ref"), sym("val")],
        [sym("roff"), sym("val")],
        [sym("xorp"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1d_argon2_fill_block",
        0n,
        sym("dst"),
        sym("doff"),
        sym("prev"),
        sym("poff"),
        sym("ref"),
        sym("roff"),
        sym("xorp")
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_i32_vec_argon2_fill_block",
      [
        [sym("dst"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("prev"), sym("val")],
        [sym("poff"), sym("val")],
        [sym("ref"), sym("val")],
        [sym("roff"), sym("val")],
        [sym("xorp"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1d_argon2_fill_block",
        1n,
        sym("dst"),
        sym("doff"),
        sym("prev"),
        sym("poff"),
        sym("ref"),
        sym("roff"),
        sym("xorp")
      ]
    ]
  ];
}

/** Complete BLAKE2b and Argon2 routine list merged into `xa-air-rt-w1d-routines`. */
export function xaAirRtW1dBlake2bRoutines(): unknown {
  return cons(
    xaAirRtW1dBlake2bCompressRoutine(),
    xaAppendFast(
      xaAirRtW1dBlake2bDrivers(),
      cons(
        xaAirRtW1dA2PRoutine("rt_w1d_argon2_p_row", 16n),
        cons(xaAirRtW1dA2PRoutine("rt_w1d_argon2_p_col", 128n), xaAirRtW1dArgon2Drivers())
      )
    )
  );
}

