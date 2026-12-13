// [Alien pure view (ts) | 29 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/**
 * Typed Alien-S unsigned lexicographic byte comparator (`rt_w1d_cmp_bytes`, 4-i64 flattened slice ABI, noguard).
 * Compares 8 bytes per step (little-endian words: the lowest differing byte is the first difference), then
 * one overlapping word ending at `lim` (ranked by its first differing byte); shorter slices use the byte loop; `tie`
 * (the length order) is computed first so the lengths are dead in the loops. Every `at`/`load-u64`
 * is checked, and the bounds facts (`lim <= len`, loop conditions, `i >= 0`) let the expander drop all checks.
 */
export function xaAirRtW1dCmpBytesRoutine(): unknown {
  return xaAirRtSExpand(
    [
      sym("def"),
      sym("rt_w1d_cmp_bytes"),
      [[sym("a"), [sym("slice"), sym("u8")]], [sym("b"), [sym("slice"), sym("u8")]]],
      sym("->"),
      sym("i64"),
      [
        sym("let*"),
        [
          [sym("la"), sym("i64"), [sym("len"), sym("a")]],
          [sym("lb"), sym("i64"), [sym("len"), sym("b")]],
          [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("la"), sym("lb")], sym("la"), sym("lb")]],
          [
            sym("tie"),
            sym("i64"),
            [
              sym("if"),
              [sym("<"), sym("la"), sym("lb")],
              -1n,
              [sym("if"), [sym(">"), sym("la"), sym("lb")], 1n, 0n]
            ]
          ],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym(">="), sym("lim"), 8n],
          [
            sym("let*"),
            [[sym("last"), sym("i64"), [sym("-"), sym("lim"), 8n]]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("last")],
              [
                sym("if"),
                [sym("!="), [sym("load-u64"), sym("a"), sym("i")], [sym("load-u64"), sym("b"), sym("i")]],
                [sym("break")]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
            ],
            [sym("if"), [sym(">"), sym("i"), sym("last")], [sym("set!"), sym("i"), sym("last")]],
            [
              sym("let*"),
              [
                [sym("wa"), sym("i64"), [sym("load-u64"), sym("a"), sym("i")]],
                [sym("wb"), sym("i64"), [sym("load-u64"), sym("b"), sym("i")]],
                [sym("x"), sym("i64"), [sym("bit-xor"), sym("wa"), sym("wb")]]
              ],
              [
                sym("if"),
                [sym("!="), sym("x"), 0n],
                [
                  sym("let*"),
                  [
                    [sym("low7"), sym("i64"), 9187201950435737471n],
                    [
                      sym("y"),
                      sym("i64"),
                      [
                        sym("bit-and"),
                        [sym("bit-or"), [sym("+"), [sym("bit-and"), sym("x"), sym("low7")], sym("low7")], sym("x")],
                        [sym("bit-xor"), sym("low7"), -1n]
                      ]
                    ],
                    [sym("f"), sym("i64"), [sym("bit-and"), sym("y"), [sym("-"), 0n, sym("y")]]],
                    [sym("m"), sym("i64"), [sym("-"), [sym("shl"), sym("f"), 1n], 1n]]
                  ],
                  [
                    sym("return"),
                    [
                      sym("if"),
                      [sym("u<"), [sym("bit-and"), sym("wa"), sym("m")], [sym("bit-and"), sym("wb"), sym("m")]],
                      -1n,
                      1n
                    ]
                  ]
                ]
              ]
            ],
            [sym("return"), sym("tie")]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym(">="), sym("lim"), 4n],
            [sym("="), [sym("load-u32"), sym("a"), 0n], [sym("load-u32"), sym("b"), 0n]]
          ],
          [sym("set!"), sym("i"), 4n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("lim")],
          [
            sym("let*"),
            [
              [sym("ca"), sym("i64"), [sym("at"), sym("a"), sym("i")]],
              [sym("cb"), sym("i64"), [sym("at"), sym("b"), sym("i")]]
            ],
            [
              sym("if"),
              [sym("!="), sym("ca"), sym("cb")],
              [sym("return"), [sym("if"), [sym("<"), sym("ca"), sym("cb")], -1n, 1n]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("return"), sym("tie")]
      ]
    ]
  );
}

/**
 * Typed Alien-S raw byte-slice equality leaf (`rt_w1d_eq_bytes_raw`, 4-i64 flattened slice ABI, noguard).
 * Equal lengths of 8+ bytes compare 8-byte words, finishing with one overlapping word ending at `n`;
 * shorter slices use the checked byte loop. `n = (len a) = (len b)` and the loop conditions prove every access.
 * On x86-64 it tail-calls the 16-byte SSE2 compare rt_w1x_eq_bytes (same result, same read range).
 */
export function xaAirRtW1dEqBytesRawRoutine(): unknown {
  return xaAirRtW1dWithX64Arm(xaAirRtW1dEqBytesRawPortable(), [
    [
      sym("tailcall"),
      "rt_w1x_eq_bytes",
      sym("xa-s-base-a"),
      sym("xa-s-len-a"),
      sym("xa-s-base-b"),
      sym("xa-s-len-b")
    ]
  ]);
}

/**
 * Wraps a `(routine name params -> rets (attrs ...) stmts...)` form's statements as the portable arm of an
 * `(impl ...)` whose x86-64 arm is `x86-stmts`.
 */
export function xaAirRtW1dWithX64Arm(rform: unknown, x86Stmts: unknown): unknown {
  return append(
    [nth(0n, rform), nth(1n, rform), nth(2n, rform), nth(3n, rform), nth(4n, rform), nth(5n, rform)],
    [
      [
        sym("impl"),
        cons(sym("x86-64"), x86Stmts),
        cons(sym("portable"), tail(tail(tail(tail(tail(tail(rform)))))))
      ]
    ]
  );
}

/** The typed Alien-S portable body of `rt_w1d_eq_bytes_raw` (see xa-air-rt-w1d-eq-bytes-raw-routine). */
export function xaAirRtW1dEqBytesRawPortable(): unknown {
  return xaAirRtSExpand(
    [
      sym("def"),
      sym("rt_w1d_eq_bytes_raw"),
      [[sym("a"), [sym("slice"), sym("u8")]], [sym("b"), [sym("slice"), sym("u8")]]],
      sym("->"),
      sym("i64"),
      [
        sym("let*"),
        [[sym("n"), sym("i64"), [sym("len"), sym("a")]], [sym("i"), sym("i64"), 0n]],
        [sym("if"), [sym("!="), sym("n"), [sym("len"), sym("b")]], [sym("return"), 0n]],
        [
          sym("if"),
          [sym(">="), sym("n"), 8n],
          [
            sym("let*"),
            [[sym("last"), sym("i64"), [sym("-"), sym("n"), 8n]]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("last")],
              [
                sym("if"),
                [sym("!="), [sym("load-u64"), sym("a"), sym("i")], [sym("load-u64"), sym("b"), sym("i")]],
                [sym("return"), 0n]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
            ],
            [
              sym("return"),
              [
                sym("if"),
                [sym("="), [sym("load-u64"), sym("a"), sym("last")], [sym("load-u64"), sym("b"), sym("last")]],
                1n,
                0n
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym(">="), sym("n"), 4n],
          [
            sym("return"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("="), [sym("load-u32"), sym("a"), 0n], [sym("load-u32"), sym("b"), 0n]],
                [
                  sym("="),
                  [sym("load-u32"), sym("a"), [sym("-"), sym("n"), 4n]],
                  [sym("load-u32"), sym("b"), [sym("-"), sym("n"), 4n]]
                ]
              ],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym(">="), sym("n"), 2n],
          [
            sym("return"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("="), [sym("load-u16"), sym("a"), 0n], [sym("load-u16"), sym("b"), 0n]],
                [
                  sym("="),
                  [sym("load-u16"), sym("a"), [sym("-"), sym("n"), 2n]],
                  [sym("load-u16"), sym("b"), [sym("-"), sym("n"), 2n]]
                ]
              ],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("="), sym("n"), 1n],
          [
            sym("return"),
            [sym("if"), [sym("="), [sym("at"), sym("a"), 0n], [sym("at"), sym("b"), 0n]], 1n, 0n]
          ]
        ],
        [sym("return"), 1n]
      ]
    ]
  );
}

/**
 * Part 1 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_hash_hnode` .. `rt_w1d_hash_cost` (7 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hash_hnode",
      [[sym("hn"), sym("val")], [sym("d"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("if"),
          [
            sym("=="),
            [
              sym("call"),
              "rt_w1d_sb_try_charge",
              [sym("tc-load"), sym("base")],
              [
                sym("+"),
                [
                  sym("shr"),
                  [
                    sym("-"),
                    [
                      sym("shr"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 0n],
                      8n
                    ],
                    16n
                  ],
                  3n
                ],
                1n
              ]
            ],
            0n
          ],
          [sym("ret"), 0n]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]],
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]],
          [sym("nslots"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]],
          [sym("acc"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("+"), sym("nslots"), 1n]], 0n],
          [sym("ret"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("nslots")],
          [
            sym("let*"),
            [
              [
                sym("el"),
                sym("val"),
                [
                  sym("loadx"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                  sym("i"),
                  8n,
                  16n
                ]
              ],
              [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("ew"), 7n], 1n],
              [
                sym("let*"),
                [
                  [sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1n]]],
                  [sym("ek"), sym("val"), [sym("load"), sym("val"), sym("ep"), 8n]],
                  [sym("ev"), sym("val"), [sym("load"), sym("val"), sym("ep"), 16n]],
                  [sym("hk"), sym("i64"), [sym("call"), "rt_w1d_hash_d", sym("ek"), sym("d")]],
                  [sym("hv"), sym("i64"), [sym("call"), "rt_w1d_hash_d", sym("ev"), sym("d")]],
                  [
                    sym("p"),
                    sym("i64"),
                    [sym("*"), [sym("xor"), [sym("*"), sym("hk"), 1099511628211n], sym("hv")], 1099511628211n]
                  ]
                ],
                [sym("set!"), sym("acc"), [sym("+"), sym("acc"), sym("p")]]
              ],
              [
                sym("set!"),
                sym("acc"),
                [sym("+"), sym("acc"), [sym("call"), "rt_w1d_hash_hnode", sym("el"), sym("d")]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hash_bytes_sb",
      [[sym("base"), sym("i64")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("=="),
          [
            sym("call"),
            "rt_w1d_sb_try_charge",
            [sym("tc-load"), sym("base")],
            [sym("+"), [sym("shr"), sym("slen"), 6n], 1n]
          ],
          0n
        ],
        [sym("ret"), 0n]
      ],
      [sym("tailcall"), "rt_w1d_hash_bytes_raw", sym("base"), sym("slen")]
    ],
    [
      sym("routine"),
      "rt_w1d_hash_bytes_raw",
      [[sym("base"), sym("i64")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("seed"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
          ],
          [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293n]],
          [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("base")]]
        ],
        [
          sym("if"),
          [sym("u<="), sym("slen"), 16n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym(">="), sym("slen"), 8n],
              [
                sym("let*"),
                [
                  [sym("a"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("bp"), 0n], sym("seed")]],
                  [
                    sym("b"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), sym("bp"), [sym("-"), sym("slen"), 8n]], sym("sn")]
                  ]
                ],
                [sym("ret"), [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("slen"), 4n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [sym("xor"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), 0n]], sym("seed")]
                  ],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("bp"), [sym("-"), sym("slen"), 4n]]],
                      sym("sn")
                    ]
                  ]
                ],
                [sym("ret"), [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("slen"), 0n],
              [
                sym("let*"),
                [
                  [
                    sym("w"),
                    sym("i64"),
                    [
                      sym("or"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), 0n]],
                      [
                        sym("or"),
                        [
                          sym("shl"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), [sym("shr"), sym("slen"), 1n]]],
                          8n
                        ],
                        [
                          sym("shl"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("bp"), [sym("-"), sym("slen"), 1n]]],
                          16n
                        ]
                      ]
                    ]
                  ],
                  [sym("a"), sym("i64"), [sym("xor"), sym("w"), sym("seed")]]
                ],
                [sym("ret"), [sym("xor"), [sym("*"), sym("a"), sym("sn")], [sym("umulh"), sym("a"), sym("sn")]]]
              ]
            ],
            [
              sym("ret"),
              [sym("xor"), [sym("*"), sym("seed"), sym("sn")], [sym("umulh"), sym("seed"), sym("sn")]]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("h"), sym("i64"), sym("sn")],
            [sym("p"), sym("ptr"), sym("bp")],
            [sym("rem"), sym("i64"), sym("slen")]
          ],
          [
            sym("while"),
            [sym(">"), sym("rem"), 16n],
            [
              sym("let*"),
              [
                [sym("a"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("p"), 0n], sym("seed")]],
                [sym("b"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("p"), 8n], sym("h")]]
              ],
              [
                sym("set!"),
                sym("h"),
                [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
              ],
              [sym("set!"), sym("p"), [sym("ptr+"), sym("p"), 16n]],
              [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 16n]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("ep"), sym("ptr"), [sym("ptr+"), sym("p"), sym("rem")]],
              [sym("a"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("ep"), -16n], sym("h")]],
              [sym("b"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("ep"), -8n], sym("sn")]]
            ],
            [sym("ret"), [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hash_bytes",
      [[sym("base"), sym("i64")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_w1d_hash_bytes_sb", sym("base"), sym("slen")]
      ],
      [sym("tailcall"), "rt_w1d_hash_bytes_raw", sym("base"), sym("slen")]
    ],
    [
      sym("routine"),
      "rt_w1d_mix_i64",
      [[sym("v"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("seed"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
          ],
          [sym("x"), sym("i64"), [sym("xor"), sym("v"), sym("seed")]],
          [
            sym("y"),
            sym("i64"),
            [sym("*"), [sym("xor"), sym("x"), [sym("shr"), sym("x"), 30n]], -4658895280553007687n]
          ],
          [
            sym("z"),
            sym("i64"),
            [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27n]], -7723592293110705685n]
          ]
        ],
        [sym("ret"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hash_seed",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]]
    ],
    [
      sym("routine"),
      "rt_w1d_hash_take",
      [[sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 63416n]]
        ],
        [
          sym("if"),
          [sym("<"), sym("b"), sym("n")],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 63416n, -1n],
            [sym("ret"), 0n]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 63416n, [sym("-"), sym("b"), sym("n")]],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hash_cost",
      [[sym("w"), sym("i64")], [sym("d"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
        [
          sym("if"),
          [sym("=="), sym("tg"), 1n],
          [sym("ret"), [sym("if"), [sym("<="), sym("d"), 0n], 0n, 1n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 6n],
          [
            sym("ret"),
            [
              sym("+"),
              [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 6n]], 16n], 6n],
              1n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("tg"), 5n], [sym(">"), sym("d"), 0n]],
          [
            sym("let*"),
            [
              [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n]],
              [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 104n],
              [
                sym("let"),
                [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]],
                [sym("ret"), [sym("+"), [sym("if"), [sym("<"), sym("n"), 32n], sym("n"), 32n], 1n]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
              [
                sym("let"),
                [[sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n], 3n]]],
                [sym("ret"), [sym("+"), [sym("if"), [sym("<"), sym("n"), 32n], sym("n"), 32n], 1n]]
              ]
            ]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/**
 * Piece 1 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
 */
// local
function xaAirRtW1dHashDPiece1(): unknown {
  return [
    sym("let*"),
    [
      [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
      [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
    ],
    [
      sym("if"),
      [sym("=="), sym("tg"), 3n],
      [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 3n]], 16n]]
    ],
    [
      sym("if"),
      [sym("=="), sym("tg"), 2n],
      [
        sym("let*"),
        [
          [sym("os"), sym("i64"), [sym("-"), sym("w"), 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("shr"), sym("slen"), 9n], 0n],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("shr"), sym("slen"), 9n]], 0n],
            [sym("ret"), -3750763034362895579n]
          ]
        ],
        [sym("tailcall"), "rt_w1d_hash_bytes", [sym("+"), sym("os"), 16n], sym("slen")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("tg"), 4n],
      [
        sym("tailcall"),
        "rt_w1d_mix_i64",
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 4n]], 8n]
      ]
    ],
    [
      sym("if"),
      [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("tg"), 7n]],
      [sym("tailcall"), "rt_w1d_mix_i64", sym("w")]
    ],
    [
      sym("if"),
      [sym("=="), sym("tg"), 6n],
      [
        sym("let*"),
        [
          [sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 6n]]],
          [sym("sign"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 8n]],
          [sym("nl"), sym("i64"), [sym("load"), sym("i64"), sym("bp"), 16n]],
          [sym("h"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579n, sym("sign")], 1099511628211n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("shr"), sym("nl"), 7n], 0n],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("shr"), sym("nl"), 7n]], 0n],
            [sym("ret"), -3750763034362895579n]
          ]
        ],
        [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("nl")], 1099511628211n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("nl")],
          [
            sym("let"),
            [
              [
                sym("limb"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bp"), sym("i"), 4n, 24n]]
              ]
            ],
            [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("limb")], 1099511628211n]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), sym("h")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("tg"), 1n],
      [
        sym("progn"),
        [sym("if"), [sym("<="), sym("d"), 0n], [sym("ret"), -3750763034362895579n]],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_w1d_hash_take", 1n], 0n],
          [sym("ret"), -3750763034362895579n]
        ],
        [
          sym("let*"),
          [
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 1n]]],
            [sym("a"), sym("val"), [sym("load"), sym("val"), sym("pp"), 8n]],
            [sym("b"), sym("val"), [sym("load"), sym("val"), sym("pp"), 16n]],
            [sym("h1"), sym("i64"), [sym("call"), "rt_w1d_hash_d", sym("a"), [sym("-"), sym("d"), 1n]]],
            [sym("h2"), sym("i64"), [sym("call"), "rt_w1d_hash_d", sym("b"), [sym("-"), sym("d"), 1n]]],
            [sym("m"), sym("i64"), [sym("*"), [sym("xor"), sym("h1"), -7046029254386353131n], 1099511628211n]]
          ],
          [sym("ret"), [sym("*"), [sym("xor"), sym("h2"), sym("m")], 1099511628211n]]
        ]
      ]
    ]
  ];
}

/**
 * Piece 2 of the oversized `rt_w1d_hash_d` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-hash-d-form.
 */
// local
function xaAirRtW1dHashDPiece2(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("tg"), 5n],
      [
        sym("let*"),
        [
          [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]],
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]],
          [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 216n],
          [
            sym("let"),
            [[sym("bits"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]]],
            [sym("if"), [sym("=="), [sym("shl"), sym("bits"), 1n], 0n], [sym("set!"), sym("bits"), 0n]],
            [sym("tailcall"), "rt_w1d_mix_i64", sym("bits")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 72n],
          [sym("tailcall"), "rt_w1d_mix_i64", [sym("load"), sym("i64"), sym("op"), 8n]]
        ],
        [sym("if"), [sym("=="), sym("sub"), 176n], [sym("tailcall"), "rt_w1d_mix_i64", 45061n]],
        [
          sym("if"),
          [sym("=="), sym("sub"), 200n],
          [
            sym("let*"),
            [
              [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("op"), 8n]],
              [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16n]],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 24n]],
              [sym("bos"), sym("i64"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("shr"), sym("slen"), 9n], 0n],
              [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("shr"), sym("slen"), 9n]], 0n],
                [sym("ret"), -3750763034362895579n]
              ]
            ],
            [
              sym("tailcall"),
              "rt_w1d_hash_bytes",
              [sym("+"), [sym("+"), sym("bos"), 16n], sym("off")],
              sym("slen")
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 168n],
          [
            sym("progn"),
            [sym("if"), [sym("<="), sym("d"), 0n], [sym("ret"), -3750763034362895579n]],
            [
              sym("if"),
              [sym("=="), [sym("call"), "rt_w1d_hash_take", 1n], 0n],
              [sym("ret"), -3750763034362895579n]
            ],
            [
              sym("let*"),
              [
                [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
                [sym("root"), sym("val"), [sym("load"), sym("val"), sym("op"), 16n]],
                [
                  sym("base_h"),
                  sym("i64"),
                  [sym("xor"), [sym("*"), sym("cnt"), 1099511628211n], -7046029254386353131n]
                ]
              ],
              [sym("if"), [sym("=="), [sym("val->i64"), sym("root")], 7n], [sym("ret"), sym("base_h")]],
              [
                sym("let"),
                [[sym("eh"), sym("i64"), [sym("call"), "rt_w1d_hash_hnode", sym("root"), [sym("-"), sym("d"), 1n]]]],
                [
                  sym("if"),
                  [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]], 63416n], 0n],
                  [sym("ret"), sym("base_h")]
                ],
                [sym("ret"), [sym("+"), sym("base_h"), sym("eh")]]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 104n],
          [
            sym("progn"),
            [sym("if"), [sym("<="), sym("d"), 0n], [sym("ret"), -3750763034362895579n]],
            [
              sym("let*"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
                [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("n"), 32n], sym("n"), 32n]],
                [sym("h"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579n, sym("n")], 1099511628211n]],
                [sym("i"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("+"), sym("lim"), 1n]], 0n],
                [sym("ret"), -3750763034362895579n]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("lim")],
                [
                  sym("let"),
                  [
                    [
                      sym("eh"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_w1d_hash_d",
                        [
                          sym("loadx"),
                          sym("val"),
                          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 5n]],
                          sym("i"),
                          8n,
                          16n
                        ],
                        [sym("-"), sym("d"), 1n]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("eh")], 1099511628211n]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ],
              [sym("ret"), sym("h")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("sub"), 136n], [sym("=="), sym("sub"), 56n]],
          [
            sym("let*"),
            [
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
              [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("n"), 32n], sym("n"), 32n]],
              [sym("h"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579n, sym("sub")], 1099511628211n]],
              [sym("i"), sym("i64"), 0n]
            ],
            [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("n")], 1099511628211n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("lim")],
              [
                sym("let"),
                [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), sym("op"), sym("i"), 8n, 16n]]],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("sub"), 56n], [sym("=="), [sym("shl"), sym("v"), 1n], 0n]],
                  [sym("set!"), sym("v"), 0n]
                ],
                [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("v")], 1099511628211n]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ],
            [sym("ret"), sym("h")]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("sub"), 88n],
            [sym("=="), sym("sub"), 184n],
            [sym("=="), sym("sub"), 248n]
          ],
          [
            sym("let*"),
            [
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
              [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("n"), 32n], sym("n"), 32n]],
              [sym("h"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579n, sym("sub")], 1099511628211n]],
              [sym("i"), sym("i64"), 0n]
            ],
            [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("n")], 1099511628211n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("lim")],
              [
                sym("let"),
                [[sym("ev"), sym("i64"), 0n]],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 248n],
                  [
                    sym("set!"),
                    sym("ev"),
                    [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("op"), sym("i"), 1n, 16n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 184n],
                    [
                      sym("set!"),
                      sym("ev"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("op"), sym("i"), 4n, 16n]]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("set!"),
                        sym("ev"),
                        [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("op"), sym("i"), 4n, 16n]]
                      ],
                      [sym("if"), [sym("=="), [sym("shl"), sym("ev"), 33n], 0n], [sym("set!"), sym("ev"), 0n]]
                    ]
                  ]
                ],
                [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("ev")], 1099511628211n]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ],
            [sym("ret"), sym("h")]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
          [
            sym("progn"),
            [sym("if"), [sym("<="), sym("d"), 0n], [sym("ret"), -3750763034362895579n]],
            [
              sym("let*"),
              [
                [sym("op_i"), sym("i64"), [sym("-"), sym("w"), 5n]],
                [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n], 3n]],
                [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("n"), 32n], sym("n"), 32n]],
                [sym("h"), sym("i64"), [sym("*"), [sym("xor"), -3750763034362895579n, sym("n")], 1099511628211n]],
                [sym("i"), sym("i64"), 1n]
              ],
              [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_hash_take", [sym("+"), sym("lim"), 1n]], 0n],
                [sym("ret"), -3750763034362895579n]
              ],
              [
                sym("if"),
                [sym(">"), sym("lim"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("s0h"),
                      sym("i64"),
                      [
                        sym("call"),
                        "rt_w1d_hash_d",
                        [sym("load"), sym("val"), [sym("i64->ptr"), sym("op_i")], 8n],
                        [sym("-"), sym("d"), 1n]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("s0h")], 1099511628211n]]
                ]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("lim")],
                [
                  sym("let"),
                  [
                    [
                      sym("rv"),
                      sym("i64"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("op_i")], sym("i"), 8n, 8n]
                    ],
                    [sym("eh"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 120n],
                    [
                      sym("let"),
                      [[sym("bits"), sym("i64"), sym("rv")]],
                      [sym("if"), [sym("=="), [sym("shl"), sym("bits"), 1n], 0n], [sym("set!"), sym("bits"), 0n]],
                      [sym("set!"), sym("eh"), [sym("call"), "rt_w1d_mix_i64", sym("bits")]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("sar"), [sym("shl"), sym("rv"), 3n], 3n], sym("rv")],
                      [sym("set!"), sym("eh"), [sym("call"), "rt_w1d_mix_i64", [sym("shl"), sym("rv"), 3n]]],
                      [
                        sym("let*"),
                        [
                          [sym("sign"), sym("i64"), [sym("if"), [sym(">"), sym("rv"), 0n], 1n, -1n]],
                          [
                            sym("mag"),
                            sym("i64"),
                            [sym("if"), [sym(">"), sym("rv"), 0n], sym("rv"), [sym("-"), 0n, sym("rv")]]
                          ],
                          [sym("l0"), sym("i64"), [sym("and"), sym("mag"), 4294967295n]],
                          [sym("l1"), sym("i64"), [sym("shr"), sym("mag"), 32n]],
                          [
                            sym("bh0"),
                            sym("i64"),
                            [sym("*"), [sym("xor"), -3750763034362895579n, sym("sign")], 1099511628211n]
                          ],
                          [sym("bh1"), sym("i64"), [sym("*"), [sym("xor"), sym("bh0"), 2n], 1099511628211n]],
                          [sym("bh2"), sym("i64"), [sym("*"), [sym("xor"), sym("bh1"), sym("l0")], 1099511628211n]]
                        ],
                        [sym("set!"), sym("eh"), [sym("*"), [sym("xor"), sym("bh2"), sym("l1")], 1099511628211n]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("eh")], 1099511628211n]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ],
              [sym("ret"), sym("h")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("sub"), 64n], [sym("=="), sym("sub"), 96n]],
          [
            sym("progn"),
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_msg_eb_nothash"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("tailcall"), "rt_w1d_mix_i64", sym("sub")]
      ]
    ],
    [sym("tailcall"), "rt_w1d_mix_i64", sym("w")]
  ];
}

/**
 * Rebuilds the oversized `rt_w1d_hash_d` routine form from inline quoted heads and same-shard
 * pieces so no helper exceeds the function size cap; the result is `equal` to the original.
 */
// local
function xaAirRtW1dHashDForm(): unknown {
  return xaAirRtW1dConcat(
    [
      [
        sym("routine"),
        "rt_w1d_hash_d",
        [[sym("x"), sym("val")], [sym("d"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("let"),
            [[sym("cost"), sym("i64"), [sym("call"), "rt_w1d_hash_cost", [sym("val->i64"), sym("x")], sym("d")]]],
            [
              sym("if"),
              [sym(">"), sym("cost"), 0n],
              [
                sym("if"),
                [sym("=="), [sym("call"), "rt_w1d_sb_try_charge", [sym("tc-load"), sym("base")], sym("cost")], 0n],
                [sym("ret"), 0n]
              ]
            ]
          ]
        ]
      ],
      [xaAirRtW1dConcat([xaAirRtW1dHashDPiece1(), xaAirRtW1dHashDPiece2()])]
    ]
  );
}

/**
 * Part 2 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_sb_fuel_chk` .. `rt_w1d_hnode_replace_slow` (9 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sb_fuel_chk",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
            [sym("<"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n], 0n]
          ],
          [sym("call-void"), "rt_sandbox_fuel_err"]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_val_hash",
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
          [sym("=="), sym("tg"), 3n],
          [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 13n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("tg"), 7n]],
          [
            sym("let*"),
            [
              [
                sym("seed"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
              ],
              [sym("v"), sym("i64"), [sym("xor"), sym("w"), sym("seed")]],
              [
                sym("y"),
                sym("i64"),
                [sym("*"), [sym("xor"), sym("v"), [sym("shr"), sym("v"), 30n]], -4658895280553007687n]
              ],
              [
                sym("z"),
                sym("i64"),
                [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27n]], -7723592293110705685n]
              ]
            ],
            [sym("ret"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31n]]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 2n],
          [
            sym("let"),
            [[sym("os"), sym("i64"), [sym("-"), sym("w"), 2n]]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("let"),
                [
                  [
                    sym("h"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_w1d_hash_bytes",
                      [sym("+"), sym("os"), 16n],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]
                    ]
                  ]
                ],
                [sym("call-void"), "rt_w1d_sb_fuel_chk"],
                [sym("ret"), sym("h")]
              ]
            ],
            [
              sym("tailcall"),
              "rt_w1d_hash_bytes",
              [sym("+"), sym("os"), 16n],
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 4n],
          [
            sym("tailcall"),
            "rt_w1d_mix_i64",
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 4n]], 8n]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("tc-load"), sym("base")]], 63416n, 262144n],
        [
          sym("let"),
          [[sym("h"), sym("i64"), [sym("call"), "rt_w1d_hash_d", sym("x"), 16n]]],
          [sym("call-void"), "rt_w1d_sb_fuel_chk"],
          [sym("ret"), sym("h")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_alloc_slow",
      [[sym("cnt"), sym("i64")], [sym("root"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 24n]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, 6312n],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("cnt")],
        [sym("store"), sym("val"), sym("pp"), 16n, sym("root")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_alloc",
      [[sym("cnt"), sym("i64")], [sym("root"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 24n]]],
        [
          sym("if"),
          [sym("u<="), sym("nxt"), [sym("hl-get")]],
          [
            sym("progn"),
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, 6312n],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("cnt")],
              [sym("store"), sym("val"), sym("pp"), 16n, sym("root")],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_map_alloc_slow", sym("cnt"), sym("root")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_mk1_slow",
      [[sym("bmap"), sym("i64")], [sym("s0"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 24n]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, 6376n],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("bmap")],
        [sym("store"), sym("val"), sym("pp"), 16n, sym("s0")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_mk1",
      [[sym("bmap"), sym("i64")], [sym("s0"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 24n]]],
        [
          sym("if"),
          [sym("u<="), sym("nxt"), [sym("hl-get")]],
          [
            sym("progn"),
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, 6376n],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("bmap")],
              [sym("store"), sym("val"), sym("pp"), 16n, sym("s0")],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_hnode_mk1_slow", sym("bmap"), sym("s0")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_mk2_slow",
      [[sym("bmap"), sym("i64")], [sym("s0"), sym("val")], [sym("s1"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32n]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, 8424n],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("bmap")],
        [sym("store"), sym("val"), sym("pp"), 16n, sym("s0")],
        [sym("store"), sym("val"), sym("pp"), 24n, sym("s1")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_mk2",
      [[sym("bmap"), sym("i64")], [sym("s0"), sym("val")], [sym("s1"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 32n]]],
        [
          sym("if"),
          [sym("u<="), sym("nxt"), [sym("hl-get")]],
          [
            sym("progn"),
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, 8424n],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("bmap")],
              [sym("store"), sym("val"), sym("pp"), 16n, sym("s0")],
              [sym("store"), sym("val"), sym("pp"), 24n, sym("s1")],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_hnode_mk2_slow", sym("bmap"), sym("s0"), sym("s1")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_replace_slow",
      [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("newel"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("totb"),
            sym("i64"),
            [
              sym("shr"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 0n],
              8n
            ]
          ],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]
        ],
        [sym("memcpy"), [sym("i64->ptr"), sym("p")], [sym("i64->ptr"), sym("src")], sym("totb")],
        [sym("storex"), sym("val"), [sym("i64->ptr"), sym("p")], sym("idx"), 8n, 16n, sym("newel")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ]
  ];
}

/**
 * Part 3 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_hnode_replace` .. `rt_w1d_hnode_insert_slow` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hnode_replace",
      [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("newel"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
          [
            sym("totb"),
            sym("i64"),
            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 0n], 8n]
          ],
          [sym("cur"), sym("i64"), [sym("hp-get")]],
          [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
        ],
        [
          sym("if"),
          [sym("u<="), sym("nxt"), [sym("hl-get")]],
          [
            sym("progn"),
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]]
              ],
              [
                sym("if"),
                [sym(">"), sym("totb"), 64n],
                [
                  sym("let"),
                  [[sym("end64"), sym("i64"), [sym("-"), sym("nxt"), 64n]]],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    [sym("i64->ptr"), sym("end64")],
                    0n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 64n]]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    [sym("i64->ptr"), sym("end64")],
                    16n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 48n]]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    [sym("i64->ptr"), sym("end64")],
                    32n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 32n]]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    [sym("i64->ptr"), sym("end64")],
                    48n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 16n]]
                  ],
                  [
                    sym("while"),
                    [sym("u<"), [sym("ptr->i64"), sym("dp")], sym("end64")],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      0n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 0n]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      16n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 16n]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      32n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 32n]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      48n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 48n]
                    ],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64n]],
                    [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 64n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("totb"), 32n],
                  [
                    sym("progn"),
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      0n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 0n]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      16n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 16n]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      [sym("-"), sym("totb"), 32n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 32n]]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      [sym("-"), sym("totb"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 16n]]
                    ]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      0n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 0n]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      [sym("-"), sym("totb"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 16n]]
                    ]
                  ]
                ]
              ],
              [sym("storex"), sym("val"), [sym("i64->ptr"), sym("cur")], sym("idx"), 8n, 16n, sym("newel")]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
          ]
        ],
        [sym("tailcall"), "rt_w1d_hnode_replace_slow", sym("hn"), sym("idx"), sym("newel")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_replace_kv_slow",
      [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("npr"), sym("val"), [sym("call"), "rt_b_cons", sym("k"), sym("v")]]],
        [sym("tailcall"), "rt_w1d_hnode_replace", sym("hn"), sym("idx"), sym("npr")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_replace_kv",
      [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("totb"),
            sym("i64"),
            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("hn")]], -5n], 8n]
          ],
          [sym("need"), sym("i64"), [sym("+"), sym("totb"), 24n]]
        ],
        [
          sym("if"),
          [sym("u>"), [sym("+"), [sym("hp-get")], sym("need")], [sym("hl-get")]],
          [sym("tailcall"), "rt_w1d_hnode_replace_kv_slow", sym("hn"), sym("idx"), sym("k"), sym("v")]
        ],
        [
          sym("let*"),
          [
            [sym("cur"), sym("i64"), [sym("hp-get")]],
            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("need")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]
          ],
          [sym("hp-set"), sym("nxt")],
          [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
          [sym("store"), sym("val"), sym("pp"), 8n, sym("k")],
          [sym("store"), sym("val"), sym("pp"), 16n, sym("v")],
          [
            sym("let"),
            [
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 24n]]],
              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]]
            ],
            [
              sym("if"),
              [sym(">"), sym("totb"), 64n],
              [
                sym("let"),
                [[sym("end64"), sym("i64"), [sym("-"), sym("nxt"), 64n]]],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("end64")],
                  0n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 64n]]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("end64")],
                  16n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 48n]]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("end64")],
                  32n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 32n]]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("end64")],
                  48n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 16n]]
                ],
                [
                  sym("while"),
                  [sym("u<"), [sym("ptr->i64"), sym("dp")], sym("end64")],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    0n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 0n]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    16n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 16n]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    32n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 32n]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    48n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 48n]
                  ],
                  [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64n]],
                  [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 64n]]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("totb"), 32n],
                [
                  sym("progn"),
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    0n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 0n]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    16n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 16n]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    [sym("-"), sym("totb"), 32n],
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 32n]]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    [sym("-"), sym("totb"), 16n],
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 16n]]
                  ]
                ],
                [
                  sym("progn"),
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    0n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 0n]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    [sym("-"), sym("totb"), 16n],
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("totb"), 16n]]
                  ]
                ]
              ]
            ],
            [
              sym("storex"),
              sym("val"),
              [sym("i64->ptr"), [sym("+"), sym("cur"), 24n]],
              sym("idx"),
              8n,
              16n,
              [sym("i64->val"), [sym("or"), sym("cur"), 1n]]
            ]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("cur"), 24n], 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_insert_slow",
      [
        [sym("hn"), sym("val")],
        [sym("idx"), sym("i64")],
        [sym("newel"), sym("val")],
        [sym("nbmap"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("old_totb"),
            sym("i64"),
            [
              sym("shr"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 0n],
              8n
            ]
          ],
          [sym("nslots"), sym("i64"), [sym("shr"), [sym("-"), sym("old_totb"), 16n], 3n]],
          [sym("new_totb"), sym("i64"), [sym("+"), sym("old_totb"), 8n]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("new_totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("new_totb"), 8n], 232n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("nbmap")],
        [
          sym("if"),
          [sym(">"), sym("idx"), 0n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
            [sym("i64->ptr"), [sym("+"), sym("src"), 16n]],
            [sym("shl"), sym("idx"), 3n]
          ]
        ],
        [sym("storex"), sym("val"), sym("pp"), sym("idx"), 8n, 16n, sym("newel")],
        [
          sym("let"),
          [[sym("tail"), sym("i64"), [sym("-"), sym("nslots"), sym("idx")]]],
          [
            sym("if"),
            [sym(">"), sym("tail"), 0n],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("p"), [sym("+"), 24n, [sym("shl"), sym("idx"), 3n]]]],
              [sym("i64->ptr"), [sym("+"), sym("src"), [sym("+"), 16n, [sym("shl"), sym("idx"), 3n]]]],
              [sym("shl"), sym("tail"), 3n]
            ]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ]
  ];
}

/**
 * Part 4 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_hnode_insert` .. `rt_w1d_hnode_insert_kv` (3 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hnode_insert",
      [
        [sym("hn"), sym("val")],
        [sym("idx"), sym("i64")],
        [sym("newel"), sym("val")],
        [sym("nbmap"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("new_totb"),
            sym("i64"),
            [
              sym("+"),
              [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("hn")]], -5n], 8n],
              8n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), [sym("+"), [sym("hp-get")], sym("new_totb")], [sym("hl-get")]],
          [sym("tailcall"), "rt_w1d_hnode_insert_slow", sym("hn"), sym("idx"), sym("newel"), sym("nbmap")]
        ],
        [
          sym("let*"),
          [
            [sym("cur"), sym("i64"), [sym("hp-get")]],
            [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
            [sym("pre_b"), sym("i64"), [sym("shl"), sym("idx"), 3n]]
          ],
          [sym("hp-set"), [sym("+"), sym("cur"), sym("new_totb")]],
          [sym("store"), sym("i64"), sym("dp"), 0n, [sym("or"), [sym("shl"), sym("new_totb"), 8n], 232n]],
          [sym("store"), sym("i64"), sym("dp"), 8n, sym("nbmap")],
          [sym("store"), sym("val"), sym("dp"), [sym("+"), 16n, sym("pre_b")], sym("newel")],
          [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]]],
            [
              sym("if"),
              [sym(">"), sym("pre_b"), 0n],
              [
                sym("if"),
                [sym(">"), sym("pre_b"), 32n],
                [
                  sym("let"),
                  [
                    [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), 16n]],
                    [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), 16n]],
                    [sym("rem"), sym("i64"), sym("pre_b")]
                  ],
                  [
                    sym("while"),
                    [sym(">"), sym("rem"), 32n],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("cd"),
                      0n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 0n]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("cd"),
                      16n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 16n]
                    ],
                    [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 32n]],
                    [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 32n]],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32n]]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    [sym("-"), sym("pre_b"), 16n],
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("pre_b"), 16n]]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("dp"),
                    sym("pre_b"),
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pre_b")]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("pre_b"), 16n],
                  [
                    sym("progn"),
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      16n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 16n]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      sym("pre_b"),
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pre_b")]
                    ]
                  ],
                  [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("sp"), 16n]]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("tail_b"), sym("i64"), [sym("-"), [sym("-"), sym("new_totb"), 24n], sym("pre_b")]]],
              [
                sym("if"),
                [sym(">"), sym("tail_b"), 0n],
                [
                  sym("if"),
                  [sym(">"), sym("tail_b"), 32n],
                  [
                    sym("let"),
                    [
                      [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 24n, sym("pre_b")]]],
                      [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 16n, sym("pre_b")]]],
                      [sym("rem"), sym("i64"), sym("tail_b")]
                    ],
                    [
                      sym("while"),
                      [sym(">"), sym("rem"), 32n],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("cd"),
                        0n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 0n]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("cd"),
                        16n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 16n]
                      ],
                      [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 32n]],
                      [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 32n]],
                      [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32n]]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      [sym("-"), sym("new_totb"), 32n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("new_totb"), 40n]]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      [sym("-"), sym("new_totb"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("new_totb"), 24n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("tail_b"), 16n],
                    [
                      sym("let"),
                      [
                        [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 24n, sym("pre_b")]]],
                        [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 16n, sym("pre_b")]]]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("cd"),
                        0n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 0n]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("cd"),
                        [sym("-"), sym("tail_b"), 16n],
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("tail_b"), 16n]]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("dp"),
                      [sym("+"), 24n, sym("pre_b")],
                      [sym("load"), sym("i64"), sym("sp"), [sym("+"), 16n, sym("pre_b")]]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), [sym("i64->val"), [sym("+"), sym("cur"), 5n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_insert_kv_slow",
      [
        [sym("hn"), sym("val")],
        [sym("idx"), sym("i64")],
        [sym("nbmap"), sym("i64")],
        [sym("k"), sym("val")],
        [sym("v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("npr"), sym("val"), [sym("call"), "rt_b_cons", sym("k"), sym("v")]]],
        [sym("tailcall"), "rt_w1d_hnode_insert", sym("hn"), sym("idx"), sym("npr"), sym("nbmap")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_insert_kv",
      [
        [sym("hn"), sym("val")],
        [sym("idx"), sym("i64")],
        [sym("nbmap"), sym("i64")],
        [sym("k"), sym("val")],
        [sym("v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("need"),
            sym("i64"),
            [
              sym("+"),
              [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("hn")]], -5n], 8n],
              32n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), [sym("+"), [sym("hp-get")], sym("need")], [sym("hl-get")]],
          [
            sym("tailcall"),
            "rt_w1d_hnode_insert_kv_slow",
            sym("hn"),
            sym("idx"),
            sym("nbmap"),
            sym("k"),
            sym("v")
          ]
        ],
        [
          sym("let*"),
          [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
          [sym("hp-set"), [sym("+"), sym("cur"), sym("need")]],
          [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
          [sym("store"), sym("val"), sym("pp"), 8n, sym("k")],
          [sym("store"), sym("val"), sym("pp"), 16n, sym("v")],
          [sym("store"), sym("i64"), sym("pp"), 32n, sym("nbmap")],
          [
            sym("let*"),
            [
              [sym("hn_p"), sym("i64"), [sym("+"), sym("cur"), 24n]],
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("hn_p")]],
              [sym("new_totb"), sym("i64"), [sym("-"), sym("need"), 24n]],
              [sym("pre_b"), sym("i64"), [sym("shl"), sym("idx"), 3n]]
            ],
            [sym("store"), sym("i64"), sym("dp"), 0n, [sym("or"), [sym("shl"), sym("new_totb"), 8n], 232n]],
            [
              sym("store"),
              sym("val"),
              sym("dp"),
              [sym("+"), 16n, sym("pre_b")],
              [sym("i64->val"), [sym("+"), sym("cur"), 1n]]
            ],
            [
              sym("let"),
              [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]]],
              [
                sym("if"),
                [sym(">"), sym("pre_b"), 0n],
                [
                  sym("if"),
                  [sym(">"), sym("pre_b"), 32n],
                  [
                    sym("let"),
                    [
                      [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), 16n]],
                      [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), 16n]],
                      [sym("rem"), sym("i64"), sym("pre_b")]
                    ],
                    [
                      sym("while"),
                      [sym(">"), sym("rem"), 32n],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("cd"),
                        0n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 0n]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("cd"),
                        16n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 16n]
                      ],
                      [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 32n]],
                      [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 32n]],
                      [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32n]]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      [sym("-"), sym("pre_b"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("pre_b"), 16n]]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      sym("pre_b"),
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pre_b")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("pre_b"), 16n],
                    [
                      sym("progn"),
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dp"),
                        16n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 16n]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dp"),
                        sym("pre_b"),
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pre_b")]
                      ]
                    ],
                    [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("sp"), 16n]]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("tail_b"), sym("i64"), [sym("-"), [sym("-"), sym("new_totb"), 24n], sym("pre_b")]]],
                [
                  sym("if"),
                  [sym(">"), sym("tail_b"), 0n],
                  [
                    sym("if"),
                    [sym(">"), sym("tail_b"), 32n],
                    [
                      sym("let"),
                      [
                        [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 24n, sym("pre_b")]]],
                        [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 16n, sym("pre_b")]]],
                        [sym("rem"), sym("i64"), sym("tail_b")]
                      ],
                      [
                        sym("while"),
                        [sym(">"), sym("rem"), 32n],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("cd"),
                          0n,
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 0n]
                        ],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("cd"),
                          16n,
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 16n]
                        ],
                        [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 32n]],
                        [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 32n]],
                        [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 32n]]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dp"),
                        [sym("-"), sym("new_totb"), 32n],
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("new_totb"), 40n]]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dp"),
                        [sym("-"), sym("new_totb"), 16n],
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("new_totb"), 24n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("tail_b"), 16n],
                      [
                        sym("let"),
                        [
                          [sym("cd"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 24n, sym("pre_b")]]],
                          [sym("cs"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 16n, sym("pre_b")]]]
                        ],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("cd"),
                          0n,
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 0n]
                        ],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("cd"),
                          [sym("-"), sym("tail_b"), 16n],
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("tail_b"), 16n]]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("dp"),
                        [sym("+"), 24n, sym("pre_b")],
                        [sym("load"), sym("i64"), sym("sp"), [sym("+"), 16n, sym("pre_b")]]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), [sym("i64->val"), [sym("+"), sym("hn_p"), 5n]]]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 5 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_hnode_remove_slow` .. `rt_w1d_map_str_leaf_slow` (5 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hnode_remove_slow",
      [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("nbmap"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("old_totb"),
            sym("i64"),
            [
              sym("shr"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 0n],
              8n
            ]
          ],
          [sym("nslots"), sym("i64"), [sym("shr"), [sym("-"), sym("old_totb"), 16n], 3n]],
          [sym("new_totb"), sym("i64"), [sym("-"), sym("old_totb"), 8n]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("new_totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("new_totb"), 8n], 232n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("nbmap")],
        [
          sym("if"),
          [sym(">"), sym("idx"), 0n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
            [sym("i64->ptr"), [sym("+"), sym("src"), 16n]],
            [sym("shl"), sym("idx"), 3n]
          ]
        ],
        [
          sym("let"),
          [[sym("tail"), sym("i64"), [sym("-"), [sym("-"), sym("nslots"), sym("idx")], 1n]]],
          [
            sym("if"),
            [sym(">"), sym("tail"), 0n],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("p"), [sym("+"), 16n, [sym("shl"), sym("idx"), 3n]]]],
              [sym("i64->ptr"), [sym("+"), sym("src"), [sym("+"), 24n, [sym("shl"), sym("idx"), 3n]]]],
              [sym("shl"), sym("tail"), 3n]
            ]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_remove",
      [[sym("hn"), sym("val")], [sym("idx"), sym("i64")], [sym("nbmap"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
          [
            sym("old_totb"),
            sym("i64"),
            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 0n], 8n]
          ],
          [sym("new_totb"), sym("i64"), [sym("-"), sym("old_totb"), 8n]],
          [sym("cur"), sym("i64"), [sym("hp-get")]],
          [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("new_totb")]]
        ],
        [
          sym("if"),
          [sym("u<="), sym("nxt"), [sym("hl-get")]],
          [
            sym("progn"),
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]],
                [sym("pre_b"), sym("i64"), [sym("shl"), sym("idx"), 3n]]
              ],
              [sym("store"), sym("i64"), sym("dp"), 0n, [sym("or"), [sym("shl"), sym("new_totb"), 8n], 232n]],
              [sym("store"), sym("i64"), sym("dp"), 8n, sym("nbmap")],
              [
                sym("if"),
                [sym(">"), sym("pre_b"), 0n],
                [
                  sym("if"),
                  [sym("u>="), sym("pre_b"), 64n],
                  [sym("memcpy"), [sym("ptr+"), sym("dp"), 16n], [sym("ptr+"), sym("sp"), 16n], sym("pre_b")],
                  [
                    sym("if"),
                    [sym(">="), sym("pre_b"), 16n],
                    [
                      sym("let"),
                      [
                        [sym("dpre"), sym("ptr"), [sym("ptr+"), sym("dp"), 16n]],
                        [sym("spre"), sym("ptr"), [sym("ptr+"), sym("sp"), 16n]],
                        [sym("end"), sym("i64"), [sym("-"), sym("pre_b"), 16n]],
                        [sym("off"), sym("i64"), 0n]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dpre"),
                        sym("end"),
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("spre"), sym("end")]
                      ],
                      [
                        sym("while"),
                        [sym("<"), sym("off"), sym("end")],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("dpre"),
                          sym("off"),
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("spre"), sym("off")]
                        ],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), 16n]]
                      ]
                    ],
                    [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("sp"), 16n]]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("tail_b"), sym("i64"), [sym("-"), [sym("-"), sym("new_totb"), 16n], sym("pre_b")]]],
                [
                  sym("if"),
                  [sym(">"), sym("tail_b"), 0n],
                  [
                    sym("if"),
                    [sym("u>="), sym("tail_b"), 64n],
                    [
                      sym("memcpy"),
                      [sym("ptr+"), sym("dp"), [sym("+"), 16n, sym("pre_b")]],
                      [sym("ptr+"), sym("sp"), [sym("+"), 24n, sym("pre_b")]],
                      sym("tail_b")
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("tail_b"), 16n],
                      [
                        sym("let"),
                        [
                          [sym("dtail"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 16n, sym("pre_b")]]],
                          [sym("stail"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 24n, sym("pre_b")]]],
                          [sym("end"), sym("i64"), [sym("-"), sym("tail_b"), 16n]],
                          [sym("off"), sym("i64"), 0n]
                        ],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("dtail"),
                          sym("end"),
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("stail"), sym("end")]
                        ],
                        [
                          sym("while"),
                          [sym("<"), sym("off"), sym("end")],
                          [
                            sym("vstore"),
                            [sym("vec"), sym("i8"), 16n],
                            sym("dtail"),
                            sym("off"),
                            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("stail"), sym("off")]
                          ],
                          [sym("set!"), sym("off"), [sym("+"), sym("off"), 16n]]
                        ]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("dp"),
                        [sym("+"), 16n, sym("pre_b")],
                        [sym("load"), sym("i64"), sym("sp"), [sym("+"), 24n, sym("pre_b")]]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_hnode_remove_slow", sym("hn"), sym("idx"), sym("nbmap")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_merge2",
      [
        [sym("p0"), sym("val")],
        [sym("p1"), sym("val")],
        [sym("h0_rem"), sym("i64")],
        [sym("h1_rem"), sym("i64")],
        [sym("depth"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym(">="), sym("depth"), 65n],
        [sym("tailcall"), "rt_w1d_hnode_mk2", 4294967296n, sym("p0"), sym("p1")]
      ],
      [
        sym("let*"),
        [
          [sym("i0"), sym("i64"), [sym("and"), sym("h0_rem"), 31n]],
          [sym("i1"), sym("i64"), [sym("and"), sym("h1_rem"), 31n]],
          [
            sym("b0"),
            sym("i64"),
            [
              sym("zext"),
              sym("i64"),
              [
                sym("loadx"),
                sym("i32"),
                [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]],
                sym("i0"),
                4n,
                0n
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("i0"), sym("i1")],
          [
            sym("let"),
            [
              [
                sym("sub"),
                sym("val"),
                [
                  sym("call"),
                  "rt_w1d_hnode_merge2",
                  sym("p0"),
                  sym("p1"),
                  [sym("shr"), sym("h0_rem"), 5n],
                  [sym("shr"), sym("h1_rem"), 5n],
                  [sym("+"), sym("depth"), 5n]
                ]
              ]
            ],
            [sym("tailcall"), "rt_w1d_hnode_mk1", sym("b0"), sym("sub")]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("b1"),
              sym("i64"),
              [
                sym("zext"),
                sym("i64"),
                [
                  sym("loadx"),
                  sym("i32"),
                  [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]],
                  sym("i1"),
                  4n,
                  0n
                ]
              ]
            ],
            [sym("bm"), sym("i64"), [sym("or"), sym("b0"), sym("b1")]]
          ],
          [
            sym("if"),
            [sym("<"), sym("i0"), sym("i1")],
            [sym("tailcall"), "rt_w1d_hnode_mk2", sym("bm"), sym("p0"), sym("p1")],
            [sym("tailcall"), "rt_w1d_hnode_mk2", sym("bm"), sym("p1"), sym("p0")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_id_coll",
      [[sym("hn"), sym("val")], [sym("kw"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("ns"),
            sym("i64"),
            [
              sym("shr"),
              [
                sym("-"),
                [
                  sym("shr"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 0n],
                  8n
                ],
                16n
              ],
              3n
            ]
          ],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("ns")],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("and"), sym("i"), 63n], 63n],
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
            ],
            [sym("call-void"), "rt_w1d_sb_charge", 1n]
          ],
          [
            sym("let*"),
            [
              [
                sym("pr"),
                sym("val"),
                [
                  sym("loadx"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                  sym("i"),
                  8n,
                  16n
                ]
              ],
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 8n]], sym("kw")],
              [
                sym("if"),
                [sym("=="), sym("mode"), 1n],
                [sym("ret"), [sym("load"), sym("val"), sym("pp"), 16n]],
                [sym("if"), [sym("=="), sym("mode"), 2n], [sym("ret"), [sym("true")]], [sym("ret"), sym("pr")]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_str_leaf_slow",
      [[sym("el"), sym("val")], [sym("k"), sym("val")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("pkw"),
            sym("i64"),
            [
              sym("val->i64"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 1n]], 8n]
            ]
          ],
          [sym("ko"), sym("i64"), [sym("-"), [sym("val->i64"), sym("k")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ko")], 8n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("pkw"), 7n], 2n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("slen")]
          ],
          [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
        ],
        [
          sym("let"),
          [[sym("po"), sym("i64"), [sym("-"), sym("pkw"), 2n]]],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("call"),
                  "rt_w1d_eq_bytes",
                  [sym("+"), sym("po"), 16n],
                  [sym("+"), sym("ko"), 16n],
                  sym("slen")
                ],
                0n
              ],
              [
                sym("if"),
                [sym("=="), sym("mode"), 1n],
                [
                  sym("ret"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 1n]], 16n]
                ],
                [sym("if"), [sym("=="), sym("mode"), 2n], [sym("ret"), [sym("true")]], [sym("ret"), sym("el")]]
              ],
              [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
            ]
          ],
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("call"),
                "rt_w1d_eq_bytes_raw",
                [sym("+"), sym("po"), 16n],
                sym("slen"),
                [sym("+"), sym("ko"), 16n],
                sym("slen")
              ],
              0n
            ],
            [
              sym("if"),
              [sym("=="), sym("mode"), 1n],
              [
                sym("ret"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 1n]], 16n]
              ],
              [sym("if"), [sym("=="), sym("mode"), 2n], [sym("ret"), [sym("true")]], [sym("ret"), sym("el")]]
            ]
          ],
          [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
        ]
      ]
    ]
  ];
}

/**
 * Part 6 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_map_str_coll` .. `rt_w1d_map_str_leaf_get` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_map_str_coll",
      [[sym("hn"), sym("val")], [sym("k"), sym("val")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("ns"),
            sym("i64"),
            [
              sym("shr"),
              [
                sym("-"),
                [
                  sym("shr"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 0n],
                  8n
                ],
                16n
              ],
              3n
            ]
          ],
          [
            sym("slen"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("k")], 2n]], 8n]
          ],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("ns")],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("and"), sym("i"), 63n], 63n],
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
            ],
            [sym("call-void"), "rt_w1d_sb_charge", 1n]
          ],
          [
            sym("let*"),
            [
              [
                sym("pr"),
                sym("val"),
                [
                  sym("loadx"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                  sym("i"),
                  8n,
                  16n
                ]
              ],
              [
                sym("pkw"),
                sym("i64"),
                [
                  sym("val->i64"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]], 8n]
                ]
              ],
              [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]
            ],
            [
              sym("if"),
              [sym("=="), sym("pkw"), sym("kw")],
              [
                sym("if"),
                [sym("=="), sym("mode"), 1n],
                [
                  sym("ret"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]], 16n]
                ],
                [sym("if"), [sym("=="), sym("mode"), 2n], [sym("ret"), [sym("true")]], [sym("ret"), sym("pr")]]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("and"), sym("pkw"), 7n], 2n],
                [
                  sym("=="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("pkw"), 2n]], 8n],
                  sym("slen")
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("ko"), sym("i64"), [sym("-"), sym("kw"), 2n]],
                  [
                    sym("eq"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                      [
                        sym("call"),
                        "rt_w1d_eq_bytes",
                        [sym("+"), [sym("-"), sym("pkw"), 2n], 16n],
                        [sym("+"), sym("ko"), 16n],
                        sym("slen")
                      ],
                      [
                        sym("call"),
                        "rt_w1d_eq_bytes_raw",
                        [sym("+"), [sym("-"), sym("pkw"), 2n], 16n],
                        sym("slen"),
                        [sym("+"), sym("ko"), 16n],
                        sym("slen")
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("eq"), 0n],
                  [
                    sym("if"),
                    [sym("=="), sym("mode"), 1n],
                    [
                      sym("ret"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]], 16n]
                    ],
                    [sym("if"), [sym("=="), sym("mode"), 2n], [sym("ret"), [sym("true")]], [sym("ret"), sym("pr")]]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_find_slow_eq",
      [
        [sym("root"), sym("val")],
        [sym("k"), sym("val")],
        [sym("mode"), sym("i64")],
        [sym("rem"), sym("i64")],
        [sym("slim"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cur"), sym("val"), sym("root")],
          [sym("h_full"), sym("i64"), [sym("call"), "rt_val_hash", sym("k")]],
          [sym("h"), sym("i64"), sym("h_full")]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let*"),
            [
              [sym("cp_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cur")], 5n]],
              [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cp_i")]],
              [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
              [
                sym("let*"),
                [
                  [
                    sym("ns"),
                    sym("i64"),
                    [sym("shr"), [sym("-"), [sym("shr"), [sym("load"), sym("i64"), sym("cp"), 0n], 8n], 16n], 3n]
                  ],
                  [sym("i"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("ns")],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), [sym("and"), sym("i"), 63n], 63n],
                      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
                    ],
                    [sym("call-void"), "rt_w1d_sb_charge", 1n]
                  ],
                  [
                    sym("let*"),
                    [
                      [
                        sym("pr"),
                        sym("val"),
                        [
                          sym("loadx"),
                          sym("val"),
                          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 5n]],
                          sym("i"),
                          8n,
                          16n
                        ]
                      ],
                      [
                        sym("pk"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]], 8n]
                      ],
                      [
                        sym("eq"),
                        sym("i64"),
                        [sym("call"), "rt_w1d_key_eq_rem", sym("pk"), sym("k"), sym("rem"), sym("slim")]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("eq"), 1n],
                      [
                        sym("if"),
                        [sym("=="), sym("mode"), 1n],
                        [
                          sym("ret"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]], 16n]
                        ],
                        [sym("if"), [sym("=="), sym("mode"), 2n], [sym("ret"), [sym("true")]], [sym("ret"), sym("pr")]]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("eq"), 2n], [sym("ret"), [sym("i64->val"), 2n]]]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("bit"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [
                      sym("loadx"),
                      sym("i32"),
                      [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]],
                      [sym("and"), sym("h"), 31n],
                      4n,
                      0n
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
              ],
              [
                sym("let*"),
                [
                  [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                  [sym("el"), sym("val"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8n, 16n]],
                  [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("ew"), 7n], 1n],
                  [
                    sym("let*"),
                    [
                      [sym("pk"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1n]], 8n]],
                      [
                        sym("eq"),
                        sym("i64"),
                        [sym("call"), "rt_w1d_key_eq_rem", sym("pk"), sym("k"), [sym("or"), sym("rem"), 1n], sym("slim")]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("eq"), 1n],
                      [
                        sym("if"),
                        [sym("=="), sym("mode"), 1n],
                        [
                          sym("ret"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 1n]], 16n]
                        ],
                        [sym("if"), [sym("=="), sym("mode"), 2n], [sym("ret"), [sym("true")]], [sym("ret"), sym("el")]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("eq"), 2n],
                      [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_val_hash", sym("pk")], sym("h_full")],
                        [
                          sym("if"),
                          [sym("!="), [sym("and"), sym("rem"), 1n], 0n],
                          [sym("ret"), [sym("i64->val"), 2n]],
                          [sym("call-void"), "rt_err_depth"]
                        ]
                      ]
                    ],
                    [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
                  ]
                ],
                [sym("set!"), sym("cur"), sym("el")],
                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]]
              ]
            ]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_find_slow",
      [[sym("root"), sym("val")], [sym("k"), sym("val")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w1d_map_find_slow_eq", sym("root"), sym("k"), sym("mode"), 1024n, -1n]
    ],
    [
      sym("routine"),
      "rt_w1d_map_str_leaf_get",
      [[sym("el"), sym("val")], [sym("k"), sym("val")], [sym("pkw"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]],
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]
        ],
        [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7n], 2n], [sym("ret"), [null]]],
        [
          sym("let"),
          [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("slen")],
            [sym("ret"), [null]]
          ],
          [
            sym("if"),
            [sym(">="), sym("slen"), 8n],
            [
              sym("if"),
              [sym("<="), sym("slen"), 16n],
              [
                sym("let"),
                [
                  [
                    sym("eq"),
                    sym("b1"),
                    [
                      sym("=="),
                      [
                        sym("or"),
                        [
                          sym("xor"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                        ],
                        [
                          sym("xor"),
                          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 6n],
                          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 6n]
                        ]
                      ],
                      0n
                    ]
                  ],
                  [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                ],
                [sym("ret"), [sym("select"), sym("eq"), sym("v"), [null]]]
              ],
              [
                sym("let"),
                [
                  [
                    sym("d0"),
                    sym("i64"),
                    [
                      sym("or"),
                      [
                        sym("xor"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                      ],
                      [
                        sym("xor"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 22n],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22n]
                      ]
                    ]
                  ],
                  [
                    sym("d1"),
                    sym("i64"),
                    [
                      sym("or"),
                      [
                        sym("xor"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, -2n],
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, -2n]
                      ],
                      [
                        sym("xor"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 6n],
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 6n]
                      ]
                    ]
                  ],
                  [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                ],
                [sym("ret"), [sym("select"), [sym("=="), [sym("or"), sym("d0"), sym("d1")], 0n], sym("v"), [null]]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym(">="), sym("slen"), 4n],
            [
              sym("let"),
              [
                [
                  sym("eq"),
                  sym("b1"),
                  [
                    sym("=="),
                    [
                      sym("or"),
                      [
                        sym("xor"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]]
                      ],
                      [
                        sym("xor"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 10n]
                        ],
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 10n]
                        ]
                      ]
                    ],
                    0n
                  ]
                ],
                [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
              ],
              [sym("ret"), [sym("select"), sym("eq"), sym("v"), [null]]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("slen"), 0n],
            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
          ],
          [
            sym("let*"),
            [
              [sym("mid"), sym("i64"), [sym("shr"), sym("slen"), 1n]],
              [
                sym("d"),
                sym("i64"),
                [
                  sym("or"),
                  [
                    sym("xor"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]]
                  ],
                  [
                    sym("or"),
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 13n]
                      ],
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 13n]
                      ]
                    ],
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("mid"), 1n, 14n]
                      ],
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("mid"), 1n, 14n]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
            ],
            [sym("ret"), [sym("select"), [sym("=="), sym("d"), 0n], sym("v"), [null]]]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 7 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_map_str_leaf_has` .. `rt_w1d_map_str_long` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_map_str_leaf_has",
      [[sym("k"), sym("val")], [sym("pkw"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7n], 2n], [sym("ret"), [null]]],
        [
          sym("let"),
          [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("slen")],
            [sym("ret"), [null]]
          ],
          [
            sym("if"),
            [sym(">="), sym("slen"), 8n],
            [
              sym("if"),
              [sym("<="), sym("slen"), 16n],
              [
                sym("let"),
                [
                  [
                    sym("eq"),
                    sym("b1"),
                    [
                      sym("=="),
                      [
                        sym("or"),
                        [
                          sym("xor"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                        ],
                        [
                          sym("xor"),
                          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 6n],
                          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 6n]
                        ]
                      ],
                      0n
                    ]
                  ]
                ],
                [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [null]]]
              ],
              [
                sym("let"),
                [
                  [
                    sym("d0"),
                    sym("i64"),
                    [
                      sym("or"),
                      [
                        sym("xor"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                      ],
                      [
                        sym("xor"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 22n],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22n]
                      ]
                    ]
                  ],
                  [
                    sym("d1"),
                    sym("i64"),
                    [
                      sym("or"),
                      [
                        sym("xor"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, -2n],
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, -2n]
                      ],
                      [
                        sym("xor"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 6n],
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 6n]
                      ]
                    ]
                  ]
                ],
                [
                  sym("ret"),
                  [sym("select"), [sym("=="), [sym("or"), sym("d0"), sym("d1")], 0n], [sym("true")], [null]]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym(">="), sym("slen"), 4n],
            [
              sym("let"),
              [
                [
                  sym("eq"),
                  sym("b1"),
                  [
                    sym("=="),
                    [
                      sym("or"),
                      [
                        sym("xor"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]]
                      ],
                      [
                        sym("xor"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 10n]
                        ],
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 10n]
                        ]
                      ]
                    ],
                    0n
                  ]
                ]
              ],
              [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [null]]]
            ]
          ],
          [sym("if"), [sym("=="), sym("slen"), 0n], [sym("ret"), [sym("true")]]],
          [
            sym("let*"),
            [
              [sym("mid"), sym("i64"), [sym("shr"), sym("slen"), 1n]],
              [
                sym("d"),
                sym("i64"),
                [
                  sym("or"),
                  [
                    sym("xor"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]]
                  ],
                  [
                    sym("or"),
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 13n]
                      ],
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 13n]
                      ]
                    ],
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("mid"), 1n, 14n]
                      ],
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("mid"), 1n, 14n]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), [sym("select"), [sym("=="), sym("d"), 0n], [sym("true")], [null]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_str_leaf_pair",
      [[sym("el"), sym("val")], [sym("k"), sym("val")], [sym("pkw"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]],
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]
        ],
        [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7n], 2n], [sym("ret"), [sym("i64->val"), 0n]]],
        [
          sym("let"),
          [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("slen")],
            [sym("ret"), [sym("i64->val"), 0n]]
          ],
          [
            sym("if"),
            [sym(">="), sym("slen"), 8n],
            [
              sym("if"),
              [sym("<="), sym("slen"), 16n],
              [
                sym("let"),
                [
                  [
                    sym("eq"),
                    sym("b1"),
                    [
                      sym("=="),
                      [
                        sym("or"),
                        [
                          sym("xor"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                        ],
                        [
                          sym("xor"),
                          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 6n],
                          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 6n]
                        ]
                      ],
                      0n
                    ]
                  ]
                ],
                [sym("ret"), [sym("select"), sym("eq"), [sym("i64->val"), sym("ew")], [sym("i64->val"), 0n]]]
              ],
              [
                sym("let"),
                [
                  [
                    sym("d0"),
                    sym("i64"),
                    [
                      sym("or"),
                      [
                        sym("xor"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                      ],
                      [
                        sym("xor"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 22n],
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22n]
                      ]
                    ]
                  ],
                  [
                    sym("d1"),
                    sym("i64"),
                    [
                      sym("or"),
                      [
                        sym("xor"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, -2n],
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, -2n]
                      ],
                      [
                        sym("xor"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 6n],
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 6n]
                      ]
                    ]
                  ]
                ],
                [
                  sym("ret"),
                  [
                    sym("select"),
                    [sym("=="), [sym("or"), sym("d0"), sym("d1")], 0n],
                    [sym("i64->val"), sym("ew")],
                    [sym("i64->val"), 0n]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym(">="), sym("slen"), 4n],
            [
              sym("let"),
              [
                [
                  sym("eq"),
                  sym("b1"),
                  [
                    sym("=="),
                    [
                      sym("or"),
                      [
                        sym("xor"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]]
                      ],
                      [
                        sym("xor"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 10n]
                        ],
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 10n]
                        ]
                      ]
                    ],
                    0n
                  ]
                ]
              ],
              [sym("ret"), [sym("select"), sym("eq"), [sym("i64->val"), sym("ew")], [sym("i64->val"), 0n]]]
            ]
          ],
          [sym("if"), [sym("=="), sym("slen"), 0n], [sym("ret"), [sym("i64->val"), sym("ew")]]],
          [
            sym("let*"),
            [
              [sym("mid"), sym("i64"), [sym("shr"), sym("slen"), 1n]],
              [
                sym("d"),
                sym("i64"),
                [
                  sym("or"),
                  [
                    sym("xor"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]]
                  ],
                  [
                    sym("or"),
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 13n]
                      ],
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 13n]
                      ]
                    ],
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("mid"), 1n, 14n]
                      ],
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("mid"), 1n, 14n]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("ret"),
              [sym("select"), [sym("=="), sym("d"), 0n], [sym("i64->val"), sym("ew")], [sym("i64->val"), 0n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_str_probe_h",
      [
        [sym("root"), sym("val")],
        [sym("k"), sym("val")],
        [sym("h_in"), sym("i64")],
        [sym("mode"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cur_w"), sym("i64"), [sym("val->i64"), sym("root")]],
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [sym("h"), sym("i64"), sym("h_in")],
          [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
        ],
        [
          sym("while"),
          [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
          [
            sym("let"),
            [
              [
                sym("ew"),
                sym("i64"),
                [
                  sym("val->i64"),
                  [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
              [
                sym("if"),
                [
                  sym("=="),
                  [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                  sym("kw")
                ],
                [
                  sym("if"),
                  [sym("=="), sym("mode"), 1n],
                  [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]],
                  [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 2n], [sym("true")], [sym("i64->val"), sym("ew")]]]
                ],
                [sym("tailcall"), "rt_w1d_map_str_leaf_slow", [sym("i64->val"), sym("ew")], sym("k"), sym("mode")]
              ]
            ],
            [sym("set!"), sym("cur_w"), sym("ew")],
            [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
            [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
          ]
        ],
        [
          sym("let"),
          [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let"),
              [
                [
                  sym("bit"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                [
                  sym("if"),
                  [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                  [sym("tailcall"), "rt_w1d_map_str_coll", [sym("i64->val"), sym("cur_w")], sym("k"), sym("mode")],
                  [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                  [
                    sym("ew"),
                    sym("i64"),
                    [
                      sym("val->i64"),
                      [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                  [
                    sym("if"),
                    [
                      sym("=="),
                      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                      sym("kw")
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("mode"), 1n],
                      [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]],
                      [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 2n], [sym("true")], [sym("i64->val"), sym("ew")]]]
                    ],
                    [sym("tailcall"), "rt_w1d_map_str_leaf_slow", [sym("i64->val"), sym("ew")], sym("k"), sym("mode")]
                  ]
                ],
                [sym("set!"), sym("cur_w"), sym("ew")],
                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
              ]
            ]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("=="), sym("mode"), 0n], [sym("i64->val"), 0n], [null]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_str_long",
      [[sym("root"), sym("val")], [sym("k"), sym("val")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [
            sym("h"),
            sym("i64"),
            [
              sym("call"),
              "rt_w1d_hash_bytes",
              [sym("+"), sym("kw"), 14n],
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_map_str_probe_h", sym("root"), sym("k"), sym("h"), sym("mode")]
      ]
    ]
  ];
}

/**
 * Part 8 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_map_get_str`, verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart08(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_map_get_str",
      [[sym("root"), sym("val")], [sym("k"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_w1d_map_find_slow", sym("root"), sym("k"), 1n]
      ],
      [
        sym("let*"),
        [
          [sym("rw"), sym("i64"), [sym("val->i64"), sym("root")]],
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("slen"), 32n],
          [
            sym("tailcall"),
            "rt_w1d_map_str_long",
            [sym("i64->val"), sym("rw")],
            [sym("i64->val"), sym("kw")],
            1n
          ]
        ],
        [
          sym("let*"),
          [
            [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
            [
              sym("seed"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
            ],
            [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293n]],
            [sym("h"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym(">="), sym("slen"), 8n],
            [
              sym("if"),
              [sym("<="), sym("slen"), 16n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n], sym("seed")]
                  ],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 6n],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("a0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n], sym("seed")]
                  ],
                  [
                    sym("b0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22n], sym("sn")]
                  ],
                  [
                    sym("h0"),
                    sym("i64"),
                    [sym("xor"), [sym("*"), sym("a0"), sym("b0")], [sym("umulh"), sym("a0"), sym("b0")]]
                  ],
                  [
                    sym("a1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, -2n],
                      sym("h0")
                    ]
                  ],
                  [
                    sym("b1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 6n],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("a1"), sym("b1")], [sym("umulh"), sym("a1"), sym("b1")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("slen"), 4n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]],
                      sym("seed")
                    ]
                  ],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 10n]
                      ],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("slen"), 0n],
                [
                  sym("let*"),
                  [
                    [
                      sym("w"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]],
                        [
                          sym("or"),
                          [
                            sym("shl"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("slen"), 1n], 1n, 14n]
                            ],
                            8n
                          ],
                          [
                            sym("shl"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 13n]
                            ],
                            16n
                          ]
                        ]
                      ]
                    ],
                    [sym("a"), sym("i64"), [sym("xor"), sym("w"), sym("seed")]]
                  ],
                  [
                    sym("set!"),
                    sym("h"),
                    [sym("xor"), [sym("*"), sym("a"), sym("sn")], [sym("umulh"), sym("a"), sym("sn")]]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("seed"), sym("sn")], [sym("umulh"), sym("seed"), sym("sn")]]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("cur_w"), sym("i64"), sym("rw")],
              [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
              [
                sym("while"),
                [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
                [
                  sym("let"),
                  [
                    [
                      sym("ew"),
                      sym("i64"),
                      [
                        sym("val->i64"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                    [
                      sym("let"),
                      [
                        [
                          sym("pkw"),
                          sym("i64"),
                          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("pkw"), sym("kw")],
                        [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]],
                        [
                          sym("tailcall"),
                          "rt_w1d_map_str_leaf_get",
                          [sym("i64->val"), sym("ew")],
                          [sym("i64->val"), sym("kw")],
                          sym("pkw")
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("cur_w"), sym("ew")],
                  [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                  [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("bit"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ]
                ],
                [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n], [sym("ret"), [null]]],
                [
                  sym("let*"),
                  [
                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                    [
                      sym("ew"),
                      sym("i64"),
                      [
                        sym("val->i64"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("cur_w"), sym("ew")],
                      [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                      [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("pkw"),
                          sym("i64"),
                          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("pkw"), sym("kw")],
                        [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                      ],
                      [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7n], 2n], [sym("ret"), [null]]],
                      [
                        sym("let"),
                        [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
                        [
                          sym("if"),
                          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("kl")],
                          [sym("ret"), [null]]
                        ],
                        [
                          sym("if"),
                          [sym("u>"), sym("kl"), 16n],
                          [
                            sym("tailcall"),
                            "rt_w1d_map_str_leaf_get",
                            [sym("i64->val"), sym("ew")],
                            [sym("i64->val"), sym("kw")],
                            sym("pkw")
                          ]
                        ],
                        [
                          sym("if"),
                          [sym(">="), sym("kl"), 8n],
                          [
                            sym("let"),
                            [
                              [
                                sym("eq"),
                                sym("b1"),
                                [
                                  sym("=="),
                                  [
                                    sym("or"),
                                    [
                                      sym("xor"),
                                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                                    ],
                                    [
                                      sym("xor"),
                                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 6n],
                                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 6n]
                                    ]
                                  ],
                                  0n
                                ]
                              ]
                            ],
                            [
                              sym("ret"),
                              [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n], [null]]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym(">="), sym("kl"), 4n],
                          [
                            sym("let"),
                            [
                              [
                                sym("eq"),
                                sym("b1"),
                                [
                                  sym("=="),
                                  [
                                    sym("or"),
                                    [
                                      sym("xor"),
                                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
                                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]]
                                    ],
                                    [
                                      sym("xor"),
                                      [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 10n]
                                      ],
                                      [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 10n]
                                      ]
                                    ]
                                  ],
                                  0n
                                ]
                              ]
                            ],
                            [
                              sym("ret"),
                              [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n], [null]]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("kl"), 0n],
                          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                        ],
                        [
                          sym("let"),
                          [
                            [
                              sym("d"),
                              sym("i64"),
                              [
                                sym("or"),
                                [
                                  sym("xor"),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]]
                                ],
                                [
                                  sym("or"),
                                  [
                                    sym("xor"),
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 13n]
                                    ],
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 13n]
                                    ]
                                  ],
                                  [
                                    sym("xor"),
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                                    ],
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                                    ]
                                  ]
                                ]
                              ]
                            ]
                          ],
                          [
                            sym("ret"),
                            [
                              sym("select"),
                              [sym("=="), sym("d"), 0n],
                              [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n],
                              [null]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [
                  [
                    sym("bit"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                  [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                    [
                      sym("tailcall"),
                      "rt_w1d_map_str_coll",
                      [sym("i64->val"), sym("cur_w")],
                      [sym("i64->val"), sym("kw")],
                      1n
                    ],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                    [
                      sym("ew"),
                      sym("i64"),
                      [
                        sym("val->i64"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                    [sym("progn"), [sym("set!"), sym("cur_w"), sym("ew")], [sym("break")]]
                  ],
                  [sym("set!"), sym("cur_w"), sym("ew")],
                  [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                  [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("pkw"),
                  sym("i64"),
                  [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 7n]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("pkw"), sym("kw")],
                [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15n]]
              ],
              [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7n], 2n], [sym("ret"), [null]]],
              [
                sym("let"),
                [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
                [
                  sym("if"),
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("kl")],
                  [sym("ret"), [null]]
                ],
                [
                  sym("if"),
                  [sym("u>"), sym("kl"), 16n],
                  [
                    sym("tailcall"),
                    "rt_w1d_map_str_leaf_get",
                    [sym("i64->val"), sym("cur_w")],
                    [sym("i64->val"), sym("kw")],
                    sym("pkw")
                  ]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("kl"), 8n],
                  [
                    sym("let"),
                    [
                      [
                        sym("eq"),
                        sym("b1"),
                        [
                          sym("=="),
                          [
                            sym("or"),
                            [
                              sym("xor"),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                            ],
                            [
                              sym("xor"),
                              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 6n],
                              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 6n]
                            ]
                          ],
                          0n
                        ]
                      ]
                    ],
                    [
                      sym("ret"),
                      [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15n], [null]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("kl"), 4n],
                  [
                    sym("let"),
                    [
                      [
                        sym("eq"),
                        sym("b1"),
                        [
                          sym("=="),
                          [
                            sym("or"),
                            [
                              sym("xor"),
                              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
                              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]]
                            ],
                            [
                              sym("xor"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 10n]
                              ],
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 10n]
                              ]
                            ]
                          ],
                          0n
                        ]
                      ]
                    ],
                    [
                      sym("ret"),
                      [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15n], [null]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("kl"), 0n],
                  [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15n]]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("d"),
                      sym("i64"),
                      [
                        sym("or"),
                        [
                          sym("xor"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]]
                        ],
                        [
                          sym("or"),
                          [
                            sym("xor"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 13n]
                            ],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 13n]
                            ]
                          ],
                          [
                            sym("xor"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                            ],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("ret"),
                    [
                      sym("select"),
                      [sym("=="), sym("d"), 0n],
                      [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15n],
                      [null]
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

/**
 * Part 9 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_map_has_str`, verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart09(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_map_has_str",
      [[sym("root"), sym("val")], [sym("k"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_w1d_map_find_slow", sym("root"), sym("k"), 2n]
      ],
      [
        sym("let*"),
        [
          [sym("rw"), sym("i64"), [sym("val->i64"), sym("root")]],
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("slen"), 32n],
          [
            sym("tailcall"),
            "rt_w1d_map_str_long",
            [sym("i64->val"), sym("rw")],
            [sym("i64->val"), sym("kw")],
            2n
          ]
        ],
        [
          sym("let*"),
          [
            [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], 3n]],
            [
              sym("seed"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
            ],
            [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293n]],
            [sym("h"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym(">="), sym("slen"), 8n],
            [
              sym("if"),
              [sym("<="), sym("slen"), 16n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n], sym("seed")]
                  ],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 6n],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("a0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n], sym("seed")]
                  ],
                  [
                    sym("b0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22n], sym("sn")]
                  ],
                  [
                    sym("h0"),
                    sym("i64"),
                    [sym("xor"), [sym("*"), sym("a0"), sym("b0")], [sym("umulh"), sym("a0"), sym("b0")]]
                  ],
                  [
                    sym("a1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, -2n],
                      sym("h0")
                    ]
                  ],
                  [
                    sym("b1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 6n],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("a1"), sym("b1")], [sym("umulh"), sym("a1"), sym("b1")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("slen"), 4n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]],
                      sym("seed")
                    ]
                  ],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 10n]
                      ],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("slen"), 0n],
                [
                  sym("let*"),
                  [
                    [
                      sym("w"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]],
                        [
                          sym("or"),
                          [
                            sym("shl"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("slen"), 1n], 1n, 14n]
                            ],
                            8n
                          ],
                          [
                            sym("shl"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 13n]
                            ],
                            16n
                          ]
                        ]
                      ]
                    ],
                    [sym("a"), sym("i64"), [sym("xor"), sym("w"), sym("seed")]]
                  ],
                  [
                    sym("set!"),
                    sym("h"),
                    [sym("xor"), [sym("*"), sym("a"), sym("sn")], [sym("umulh"), sym("a"), sym("sn")]]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("seed"), sym("sn")], [sym("umulh"), sym("seed"), sym("sn")]]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("cur_w"), sym("i64"), sym("rw")],
              [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
              [
                sym("while"),
                [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
                [
                  sym("let"),
                  [
                    [
                      sym("ew"),
                      sym("i64"),
                      [
                        sym("val->i64"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                    [
                      sym("let"),
                      [
                        [
                          sym("pkw"),
                          sym("i64"),
                          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("pkw"), sym("kw")],
                        [sym("ret"), [sym("true")]],
                        [sym("tailcall"), "rt_w1d_map_str_leaf_has", [sym("i64->val"), sym("kw")], sym("pkw")]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("cur_w"), sym("ew")],
                  [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                  [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("bit"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ]
                ],
                [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n], [sym("ret"), [null]]],
                [
                  sym("let*"),
                  [
                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                    [
                      sym("ew"),
                      sym("i64"),
                      [
                        sym("val->i64"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("cur_w"), sym("ew")],
                      [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                      [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("pkw"),
                          sym("i64"),
                          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]]
                        ]
                      ],
                      [sym("if"), [sym("=="), sym("pkw"), sym("kw")], [sym("ret"), [sym("true")]]],
                      [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7n], 2n], [sym("ret"), [null]]],
                      [
                        sym("let"),
                        [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
                        [
                          sym("if"),
                          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("kl")],
                          [sym("ret"), [null]]
                        ],
                        [
                          sym("if"),
                          [sym("u>"), sym("kl"), 16n],
                          [sym("tailcall"), "rt_w1d_map_str_leaf_has", [sym("i64->val"), sym("kw")], sym("pkw")]
                        ],
                        [
                          sym("if"),
                          [sym(">="), sym("kl"), 8n],
                          [
                            sym("let"),
                            [
                              [
                                sym("eq"),
                                sym("b1"),
                                [
                                  sym("=="),
                                  [
                                    sym("or"),
                                    [
                                      sym("xor"),
                                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                                    ],
                                    [
                                      sym("xor"),
                                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 6n],
                                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 6n]
                                    ]
                                  ],
                                  0n
                                ]
                              ]
                            ],
                            [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [null]]]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym(">="), sym("kl"), 4n],
                          [
                            sym("let"),
                            [
                              [
                                sym("eq"),
                                sym("b1"),
                                [
                                  sym("=="),
                                  [
                                    sym("or"),
                                    [
                                      sym("xor"),
                                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
                                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]]
                                    ],
                                    [
                                      sym("xor"),
                                      [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 10n]
                                      ],
                                      [
                                        sym("zext"),
                                        sym("i64"),
                                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 10n]
                                      ]
                                    ]
                                  ],
                                  0n
                                ]
                              ]
                            ],
                            [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [null]]]
                          ]
                        ],
                        [sym("if"), [sym("=="), sym("kl"), 0n], [sym("ret"), [sym("true")]]],
                        [
                          sym("let"),
                          [
                            [
                              sym("d"),
                              sym("i64"),
                              [
                                sym("or"),
                                [
                                  sym("xor"),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]]
                                ],
                                [
                                  sym("or"),
                                  [
                                    sym("xor"),
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 13n]
                                    ],
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 13n]
                                    ]
                                  ],
                                  [
                                    sym("xor"),
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                                    ],
                                    [
                                      sym("zext"),
                                      sym("i64"),
                                      [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                                    ]
                                  ]
                                ]
                              ]
                            ]
                          ],
                          [sym("ret"), [sym("select"), [sym("=="), sym("d"), 0n], [sym("true")], [null]]]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [
                  [
                    sym("bit"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                  [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                    [
                      sym("tailcall"),
                      "rt_w1d_map_str_coll",
                      [sym("i64->val"), sym("cur_w")],
                      [sym("i64->val"), sym("kw")],
                      2n
                    ],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                    [
                      sym("ew"),
                      sym("i64"),
                      [
                        sym("val->i64"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                    [sym("progn"), [sym("set!"), sym("cur_w"), sym("ew")], [sym("break")]]
                  ],
                  [sym("set!"), sym("cur_w"), sym("ew")],
                  [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                  [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("pkw"),
                  sym("i64"),
                  [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 7n]]
                ]
              ],
              [sym("if"), [sym("=="), sym("pkw"), sym("kw")], [sym("ret"), [sym("true")]]],
              [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7n], 2n], [sym("ret"), [null]]],
              [
                sym("let"),
                [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
                [
                  sym("if"),
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("kl")],
                  [sym("ret"), [null]]
                ],
                [
                  sym("if"),
                  [sym("u>"), sym("kl"), 16n],
                  [sym("tailcall"), "rt_w1d_map_str_leaf_has", [sym("i64->val"), sym("kw")], sym("pkw")]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("kl"), 8n],
                  [
                    sym("let"),
                    [
                      [
                        sym("eq"),
                        sym("b1"),
                        [
                          sym("=="),
                          [
                            sym("or"),
                            [
                              sym("xor"),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                            ],
                            [
                              sym("xor"),
                              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 6n],
                              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 6n]
                            ]
                          ],
                          0n
                        ]
                      ]
                    ],
                    [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [null]]]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("kl"), 4n],
                  [
                    sym("let"),
                    [
                      [
                        sym("eq"),
                        sym("b1"),
                        [
                          sym("=="),
                          [
                            sym("or"),
                            [
                              sym("xor"),
                              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
                              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]]
                            ],
                            [
                              sym("xor"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 10n]
                              ],
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 10n]
                              ]
                            ]
                          ],
                          0n
                        ]
                      ]
                    ],
                    [sym("ret"), [sym("select"), sym("eq"), [sym("true")], [null]]]
                  ]
                ],
                [sym("if"), [sym("=="), sym("kl"), 0n], [sym("ret"), [sym("true")]]],
                [
                  sym("let"),
                  [
                    [
                      sym("d"),
                      sym("i64"),
                      [
                        sym("or"),
                        [
                          sym("xor"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]]
                        ],
                        [
                          sym("or"),
                          [
                            sym("xor"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 13n]
                            ],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 13n]
                            ]
                          ],
                          [
                            sym("xor"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                            ],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("ret"), [sym("select"), [sym("=="), sym("d"), 0n], [sym("true")], [null]]]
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
 * Part 10 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_map_find_str` .. `rt_w1d_map_find_pair` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart10(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_map_find_str",
      [[sym("root"), sym("val")], [sym("k"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_w1d_map_find_slow", sym("root"), sym("k"), 0n]
      ],
      [
        sym("let*"),
        [
          [sym("rw"), sym("i64"), [sym("val->i64"), sym("root")]],
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("slen"), 32n],
          [
            sym("tailcall"),
            "rt_w1d_map_str_long",
            [sym("i64->val"), sym("rw")],
            [sym("i64->val"), sym("kw")],
            0n
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("seed"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
            ],
            [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293n]],
            [sym("h"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym(">="), sym("slen"), 8n],
            [
              sym("if"),
              [sym("<="), sym("slen"), 16n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n], sym("seed")]
                  ],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("kw"), sym("slen")]], 6n],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("a0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n], sym("seed")]
                  ],
                  [
                    sym("b0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22n], sym("sn")]
                  ],
                  [
                    sym("h0"),
                    sym("i64"),
                    [sym("xor"), [sym("*"), sym("a0"), sym("b0")], [sym("umulh"), sym("a0"), sym("b0")]]
                  ],
                  [
                    sym("a1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("kw"), sym("slen")]], -2n],
                      sym("h0")
                    ]
                  ],
                  [
                    sym("b1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("kw"), sym("slen")]], 6n],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("a1"), sym("b1")], [sym("umulh"), sym("a1"), sym("b1")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("slen"), 4n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]],
                      sym("seed")
                    ]
                  ],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("kw"), sym("slen")]], 10n]
                      ],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("slen"), 0n],
                [
                  sym("let*"),
                  [
                    [
                      sym("w"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]],
                        [
                          sym("or"),
                          [
                            sym("shl"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [
                                sym("load"),
                                sym("i8"),
                                [sym("i64->ptr"), [sym("+"), sym("kw"), [sym("shr"), sym("slen"), 1n]]],
                                14n
                              ]
                            ],
                            8n
                          ],
                          [
                            sym("shl"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("kw"), sym("slen")]], 13n]
                            ],
                            16n
                          ]
                        ]
                      ]
                    ],
                    [sym("a"), sym("i64"), [sym("xor"), sym("w"), sym("seed")]]
                  ],
                  [
                    sym("set!"),
                    sym("h"),
                    [sym("xor"), [sym("*"), sym("a"), sym("sn")], [sym("umulh"), sym("a"), sym("sn")]]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h"),
                  [sym("xor"), [sym("*"), sym("seed"), sym("sn")], [sym("umulh"), sym("seed"), sym("sn")]]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("cur_w"), sym("i64"), sym("rw")],
              [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
            ],
            [
              sym("while"),
              [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
              [
                sym("let"),
                [
                  [
                    sym("ew"),
                    sym("i64"),
                    [
                      sym("val->i64"),
                      [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("pkw"),
                        sym("i64"),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("pkw"), sym("kw")],
                      [sym("ret"), [sym("i64->val"), sym("ew")]],
                      [
                        sym("tailcall"),
                        "rt_w1d_map_str_leaf_pair",
                        [sym("i64->val"), sym("ew")],
                        [sym("i64->val"), sym("kw")],
                        sym("pkw")
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("cur_w"), sym("ew")],
                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
              ]
            ],
            [
              sym("let"),
              [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [
                  sym("let*"),
                  [
                    [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cur_w")]],
                    [
                      sym("bit"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                    [
                      sym("if"),
                      [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                      [
                        sym("tailcall"),
                        "rt_w1d_map_str_coll",
                        [sym("i64->val"), sym("cur_w")],
                        [sym("i64->val"), sym("kw")],
                        0n
                      ],
                      [sym("ret"), [sym("i64->val"), 0n]]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                      [
                        sym("ew"),
                        sym("i64"),
                        [sym("val->i64"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8n, 11n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("pkw"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("pkw"), sym("kw")],
                          [sym("ret"), [sym("i64->val"), sym("ew")]],
                          [
                            sym("tailcall"),
                            "rt_w1d_map_str_leaf_pair",
                            [sym("i64->val"), sym("ew")],
                            [sym("i64->val"), sym("kw")],
                            sym("pkw")
                          ]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("cur_w"), sym("ew")],
                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), [sym("i64->val"), 0n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_find_pair",
      [[sym("m"), sym("val")], [sym("k"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("cur_w"),
            sym("i64"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
          ]
        ],
        [sym("if"), [sym("=="), sym("cur_w"), 7n], [sym("ret"), [sym("i64->val"), 0n]]],
        [
          sym("let*"),
          [
            [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
            [sym("tg"), sym("i64"), [sym("and"), sym("kw"), 7n]],
            [sym("h"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("tg"), 3n],
            [sym("set!"), sym("h"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13n]],
            [
              sym("if"),
              [sym("u<="), [sym("and"), [sym("+"), sym("kw"), 1n], 7n], 1n],
              [
                sym("let*"),
                [
                  [
                    sym("seed"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
                  ],
                  [sym("x"), sym("i64"), [sym("xor"), sym("kw"), sym("seed")]],
                  [
                    sym("y"),
                    sym("i64"),
                    [sym("*"), [sym("xor"), sym("x"), [sym("shr"), sym("x"), 30n]], -4658895280553007687n]
                  ],
                  [
                    sym("z"),
                    sym("i64"),
                    [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27n]], -7723592293110705685n]
                  ]
                ],
                [sym("set!"), sym("h"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31n]]]
              ],
              [
                sym("if"),
                [sym("=="), sym("tg"), 2n],
                [sym("tailcall"), "rt_w1d_map_find_str", [sym("i64->val"), sym("cur_w")], sym("k")],
                [sym("tailcall"), "rt_w1d_map_find_slow", [sym("i64->val"), sym("cur_w")], sym("k"), 0n]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let*"),
                [
                  [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cur_w")]],
                  [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 3n]],
                  [
                    sym("bit"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                  [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                    [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 0n],
                    [sym("ret"), [sym("i64->val"), 0n]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                    [
                      sym("ew"),
                      sym("i64"),
                      [sym("val->i64"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8n, 11n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                    [
                      sym("if"),
                      [
                        sym("=="),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                        sym("kw")
                      ],
                      [sym("ret"), [sym("i64->val"), sym("ew")]],
                      [sym("ret"), [sym("i64->val"), 0n]]
                    ]
                  ],
                  [sym("set!"), sym("cur_w"), sym("ew")],
                  [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]]
                ]
              ]
            ]
          ],
          [sym("ret"), [sym("i64->val"), 0n]]
        ]
      ]
    ]
  ];
}

/**
 * Part 11 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_hnode_no_nan` .. `rt_b_map_len` (5 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart11(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hnode_no_nan",
      [[sym("hn"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("hdr"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 0n]
          ],
          [sym("ns"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("ns")],
          [
            sym("let*"),
            [
              [
                sym("el"),
                sym("val"),
                [
                  sym("loadx"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                  sym("i"),
                  8n,
                  16n
                ]
              ],
              [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("ew"), 7n], 1n],
              [
                sym("let*"),
                [
                  [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1n]]],
                  [sym("kw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 8n]]],
                  [sym("vw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 16n]]]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("kw"), 3n], 1n],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("kw"), 7n], 1n],
                    [sym("ret"), 2n],
                    [
                      sym("let*"),
                      [
                        [sym("kp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("kw"), 5n]]],
                        [sym("ksub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("kp"), 0n], 248n]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("ksub"), 216n],
                        [
                          sym("let"),
                          [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("kp"), 8n]]],
                          [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("=="), sym("ksub"), 56n],
                            [sym("=="), sym("ksub"), 88n],
                            [sym("=="), sym("ksub"), 104n],
                            [sym("=="), sym("ksub"), 120n],
                            [sym("=="), sym("ksub"), 168n],
                            [sym("=="), sym("ksub"), 232n]
                          ],
                          [sym("ret"), 2n]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("vw"), 3n], 1n],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("vw"), 7n], 1n],
                    [sym("ret"), 2n],
                    [
                      sym("let*"),
                      [
                        [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5n]]],
                        [sym("vsub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("vsub"), 216n],
                        [
                          sym("let"),
                          [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("vp"), 8n]]],
                          [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("=="), sym("vsub"), 56n],
                            [sym("=="), sym("vsub"), 88n],
                            [sym("=="), sym("vsub"), 104n],
                            [sym("=="), sym("vsub"), 120n],
                            [sym("=="), sym("vsub"), 168n],
                            [sym("=="), sym("vsub"), 232n]
                          ],
                          [sym("ret"), 2n]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan", sym("el")]]],
                [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_no_nan_sb",
      [[sym("hn"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("hdr"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 0n]
          ],
          [sym("ns"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("ns")],
          [sym("call-void"), "rt_w1d_sb_charge", 1n],
          [
            sym("let*"),
            [
              [
                sym("el"),
                sym("val"),
                [
                  sym("loadx"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                  sym("i"),
                  8n,
                  16n
                ]
              ],
              [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("ew"), 7n], 1n],
              [
                sym("let*"),
                [
                  [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1n]]],
                  [sym("kw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 8n]]],
                  [sym("vw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 16n]]]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("kw"), 3n], 1n],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("kw"), 7n], 1n],
                    [sym("ret"), 2n],
                    [
                      sym("let*"),
                      [
                        [sym("kp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("kw"), 5n]]],
                        [sym("ksub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("kp"), 0n], 248n]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("ksub"), 216n],
                        [
                          sym("let"),
                          [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("kp"), 8n]]],
                          [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("=="), sym("ksub"), 56n],
                            [sym("=="), sym("ksub"), 88n],
                            [sym("=="), sym("ksub"), 104n],
                            [sym("=="), sym("ksub"), 120n],
                            [sym("=="), sym("ksub"), 168n],
                            [sym("=="), sym("ksub"), 232n]
                          ],
                          [sym("ret"), 2n]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("vw"), 3n], 1n],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("vw"), 7n], 1n],
                    [sym("ret"), 2n],
                    [
                      sym("let*"),
                      [
                        [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5n]]],
                        [sym("vsub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("vsub"), 216n],
                        [
                          sym("let"),
                          [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("vp"), 8n]]],
                          [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("=="), sym("vsub"), 56n],
                            [sym("=="), sym("vsub"), 88n],
                            [sym("=="), sym("vsub"), 104n],
                            [sym("=="), sym("vsub"), 120n],
                            [sym("=="), sym("vsub"), 168n],
                            [sym("=="), sym("vsub"), 232n]
                          ],
                          [sym("ret"), 2n]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan_sb", sym("el")]]],
                [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_b_make_map",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [sym("i64->val"), [sym("or"), [sym("val->i64"), [sym("data"), "rt_d_empty_map_raw"]], 5n]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_mapp",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 5n], [sym("ret"), [null]]],
        [
          sym("ret"),
          [
            sym("select"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 6312n],
            [sym("true")],
            [null]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_map_len",
      [[sym("m"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_map_val"]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 6312n],
          [sym("tailcall"), "rt_w1d_err_not_map_val"]
        ],
        [
          sym("ret"),
          [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n], 3n]]
        ]
      ]
    ]
  ];
}

/**
 * Part 11b of the Group B HAMT map routine bundle: lockstep leaf and collision-node equality helpers
 * (`rt_w1d_hnode_eq_leaf`, `rt_w1d_hnode_eq_coll`).
 */
// local
function xaAirRtW1dHamtPart11b(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hnode_eq_leaf",
      [
        [sym("el1"), sym("val")],
        [sym("el2"), sym("val")],
        [sym("rem"), sym("i64")],
        [sym("slim"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("k1"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el1")], 1n]], 8n]
          ],
          [
            sym("k2"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el2")], 1n]], 8n]
          ],
          [sym("kw1"), sym("i64"), [sym("val->i64"), sym("k1")]],
          [sym("kw2"), sym("i64"), [sym("val->i64"), sym("k2")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("kw1"), sym("kw2")],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("kw1"), 3n], 1n],
            [sym("if"), [sym("=="), [sym("call"), "rt_w1d_eq_self_fast", sym("kw1")], 0n], [sym("ret"), 0n]]
          ],
          [
            sym("let"),
            [[sym("tk1"), sym("i64"), [sym("and"), sym("kw1"), 7n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), sym("tk1"), [sym("and"), sym("kw2"), 7n]],
                [sym("=="), sym("tk1"), 0n],
                [sym("=="), sym("tk1"), 3n],
                [sym("=="), sym("tk1"), 4n],
                [sym("=="), sym("tk1"), 7n]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("let"),
              [
                [
                  sym("eq"),
                  sym("i64"),
                  [sym("call"), "rt_w1d_key_eq_rem", sym("k1"), sym("k2"), 1025n, sym("slim")]
                ]
              ],
              [sym("if"), [sym("=="), sym("eq"), 0n], [sym("ret"), 0n]],
              [
                sym("if"),
                [sym("=="), sym("eq"), 2n],
                [
                  sym("if"),
                  [sym("!="), [sym("call"), "rt_val_hash", sym("k1")], [sym("call"), "rt_val_hash", sym("k2")]],
                  [sym("ret"), 0n],
                  [sym("ret"), 2n]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("v1"),
              sym("val"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el1")], 1n]], 16n]
            ],
            [
              sym("v2"),
              sym("val"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el2")], 1n]], 16n]
            ],
            [sym("vw1"), sym("i64"), [sym("val->i64"), sym("v1")]],
            [sym("vw2"), sym("i64"), [sym("val->i64"), sym("v2")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("vw1"), sym("vw2")],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("vw1"), 3n], 1n],
              [sym("ret"), 1n],
              [sym("tailcall"), "rt_w1d_eq_self_fast", sym("vw1")]
            ]
          ],
          [
            sym("let"),
            [[sym("tv1"), sym("i64"), [sym("and"), sym("vw1"), 7n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), sym("tv1"), [sym("and"), sym("vw2"), 7n]],
                [sym("=="), sym("tv1"), 0n],
                [sym("=="), sym("tv1"), 3n],
                [sym("=="), sym("tv1"), 4n],
                [sym("=="), sym("tv1"), 7n]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("tv1"), 2n], [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]],
              [
                sym("let"),
                [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vw1")], 6n]]],
                [
                  sym("if"),
                  [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vw2")], 6n]],
                  [sym("ret"), 0n]
                ],
                [
                  sym("tailcall"),
                  "rt_w1d_eq_bytes_raw",
                  [sym("+"), sym("vw1"), 14n],
                  sym("la"),
                  [sym("+"), sym("vw2"), 14n],
                  sym("la")
                ]
              ]
            ],
            [sym("tailcall"), "rt_w1d_eq_rec", sym("v1"), sym("v2"), [sym("or"), sym("rem"), 1n], sym("slim")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_eq_coll",
      [
        [sym("hn1"), sym("val")],
        [sym("hn2"), sym("val")],
        [sym("rem"), sym("i64")],
        [sym("slim"), sym("i64")],
        [sym("sb"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("ns1"),
            sym("i64"),
            [
              sym("shr"),
              [
                sym("-"),
                [
                  sym("shr"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5n]], 0n],
                  8n
                ],
                16n
              ],
              3n
            ]
          ],
          [
            sym("ns2"),
            sym("i64"),
            [
              sym("shr"),
              [
                sym("-"),
                [
                  sym("shr"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5n]], 0n],
                  8n
                ],
                16n
              ],
              3n
            ]
          ]
        ],
        [sym("if"), [sym("!="), sym("ns1"), sym("ns2")], [sym("ret"), 0n]],
        [
          sym("let"),
          [[sym("und"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("ns1")],
            [sym("if"), [sym("!="), sym("sb"), 0n], [sym("call-void"), "rt_w1d_sb_charge", 1n]],
            [
              sym("let*"),
              [
                [
                  sym("el1"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5n]],
                    sym("i"),
                    8n,
                    16n
                  ]
                ],
                [
                  sym("k1"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el1")], 1n]], 8n]
                ],
                [
                  sym("v1"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el1")], 1n]], 16n]
                ],
                [sym("found"), sym("i64"), 0n],
                [sym("saw_u"), sym("i64"), 0n],
                [sym("j"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("j"), sym("ns2")],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("sb"), 0n], [sym("=="), [sym("and"), sym("j"), 63n], 63n]],
                  [sym("call-void"), "rt_w1d_sb_charge", 1n]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("el2"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5n]],
                        sym("j"),
                        8n,
                        16n
                      ]
                    ],
                    [
                      sym("k2"),
                      sym("val"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el2")], 1n]], 8n]
                    ],
                    [
                      sym("eq"),
                      sym("i64"),
                      [sym("call"), "rt_w1d_key_eq_rem", sym("k1"), sym("k2"), 1025n, sym("slim")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("eq"), 1n],
                    [
                      sym("let*"),
                      [
                        [
                          sym("v2"),
                          sym("val"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el2")], 1n]], 16n]
                        ],
                        [
                          sym("vr"),
                          sym("i64"),
                          [sym("call"), "rt_w1d_eq_rec", sym("v1"), sym("v2"), [sym("or"), sym("rem"), 1n], sym("slim")]
                        ]
                      ],
                      [sym("if"), [sym("=="), sym("vr"), 0n], [sym("ret"), 0n]],
                      [sym("if"), [sym("=="), sym("vr"), 2n], [sym("set!"), sym("und"), 1n]],
                      [sym("set!"), sym("found"), 1n],
                      [sym("break")]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("eq"), 2n], [sym("set!"), sym("saw_u"), 1n]]
                ],
                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("found"), 0n],
                [sym("if"), [sym("!="), sym("saw_u"), 0n], [sym("set!"), sym("und"), 1n], [sym("ret"), 0n]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("if"), [sym("=="), sym("und"), 0n], [sym("ret"), 1n]],
          [sym("if"), [sym("!="), [sym("and"), sym("rem"), 1n], 0n], [sym("ret"), 2n]],
          [sym("call-void"), "rt_err_depth"],
          [sym("ret"), 0n]
        ]
      ]
    ]
  ];
}

/**
 * Part 11c of the Group B HAMT map routine bundle: single-pass lockstep structural HAMT equality
 * (`rt_w1d_hnode_eq`, `rt_w1d_hnode_eq_sb`).
 */
// local
function xaAirRtW1dHamtPart11c(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hnode_eq",
      [
        [sym("hn1"), sym("val")],
        [sym("hn2"), sym("val")],
        [sym("rem"), sym("i64")],
        [sym("slim"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("hn1")], [sym("val->i64"), sym("hn2")]],
        [
          sym("let"),
          [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan", sym("hn1")]]],
          [sym("if"), [sym("!="), sym("r"), 2n], [sym("ret"), sym("r")]],
          [sym("tailcall"), "rt_w1d_has_nan_eq", [sym("val->i64"), sym("hn1")]]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("p1"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5n]]],
          [sym("p2"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5n]]],
          [sym("bm1"), sym("i64"), [sym("load"), sym("i64"), sym("p1"), 8n]],
          [sym("bm2"), sym("i64"), [sym("load"), sym("i64"), sym("p2"), 8n]]
        ],
        [sym("if"), [sym("!="), sym("bm1"), sym("bm2")], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("!="), [sym("shr"), sym("bm1"), 32n], 0n],
          [sym("tailcall"), "rt_w1d_hnode_eq_coll", sym("hn1"), sym("hn2"), sym("rem"), sym("slim"), 0n]
        ],
        [
          sym("let"),
          [
            [
              sym("ns"),
              sym("i64"),
              [sym("shr"), [sym("-"), [sym("shr"), [sym("load"), sym("i64"), sym("p1"), 0n], 8n], 16n], 3n]
            ],
            [sym("has_same"), sym("i64"), 0n],
            [sym("und"), sym("i64"), 0n],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("ns")],
            [
              sym("let*"),
              [
                [
                  sym("el1"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5n]],
                    sym("i"),
                    8n,
                    16n
                  ]
                ],
                [
                  sym("el2"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5n]],
                    sym("i"),
                    8n,
                    16n
                  ]
                ],
                [sym("ew1"), sym("i64"), [sym("val->i64"), sym("el1")]],
                [sym("ew2"), sym("i64"), [sym("val->i64"), sym("el2")]]
              ],
              [
                sym("if"),
                [sym("=="), sym("ew1"), sym("ew2")],
                [sym("set!"), sym("has_same"), 1n],
                [
                  sym("let"),
                  [[sym("t1"), sym("i64"), [sym("and"), sym("ew1"), 7n]]],
                  [sym("if"), [sym("!="), sym("t1"), [sym("and"), sym("ew2"), 7n]], [sym("ret"), 0n]],
                  [
                    sym("let"),
                    [
                      [
                        sym("r"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym("=="), sym("t1"), 1n],
                          [sym("call"), "rt_w1d_hnode_eq_leaf", sym("el1"), sym("el2"), sym("rem"), sym("slim")],
                          [sym("call"), "rt_w1d_hnode_eq", sym("el1"), sym("el2"), [sym("or"), sym("rem"), 1n], sym("slim")]
                        ]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("r"), 0n], [sym("ret"), 0n]],
                    [sym("if"), [sym("=="), sym("r"), 2n], [sym("set!"), sym("und"), 1n]]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("has_same"), 0n],
            [
              sym("let"),
              [[sym("j"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("j"), sym("ns")],
                [
                  sym("let*"),
                  [
                    [
                      sym("el1"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5n]],
                        sym("j"),
                        8n,
                        16n
                      ]
                    ],
                    [
                      sym("el2"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5n]],
                        sym("j"),
                        8n,
                        16n
                      ]
                    ],
                    [sym("ew1"), sym("i64"), [sym("val->i64"), sym("el1")]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("ew1"), [sym("val->i64"), sym("el2")]],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("ew1"), 7n], 1n],
                      [
                        sym("let*"),
                        [
                          [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ew1"), 1n]]],
                          [sym("kw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 8n]]],
                          [sym("vw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 16n]]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), [sym("and"), sym("kw"), 3n], 1n],
                          [sym("if"), [sym("=="), [sym("call"), "rt_w1d_eq_self_fast", sym("kw")], 0n], [sym("ret"), 0n]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), [sym("and"), sym("vw"), 3n], 1n],
                          [sym("if"), [sym("=="), [sym("call"), "rt_w1d_eq_self_fast", sym("vw")], 0n], [sym("ret"), 0n]]
                        ]
                      ],
                      [
                        sym("let"),
                        [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan", sym("el1")]]],
                        [sym("if"), [sym("=="), sym("r"), 0n], [sym("ret"), 0n]],
                        [
                          sym("if"),
                          [sym("=="), sym("r"), 2n],
                          [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan_eq", sym("ew1")], 0n], [sym("ret"), 0n]]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("und"), 0n], [sym("ret"), 1n]],
          [sym("if"), [sym("!="), [sym("and"), sym("rem"), 1n], 0n], [sym("ret"), 2n]],
          [sym("call-void"), "rt_err_depth"],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_eq_sb",
      [
        [sym("hn1"), sym("val")],
        [sym("hn2"), sym("val")],
        [sym("rem"), sym("i64")],
        [sym("slim"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("hn1")], [sym("val->i64"), sym("hn2")]],
        [
          sym("let"),
          [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan_sb", sym("hn1")]]],
          [sym("if"), [sym("!="), sym("r"), 2n], [sym("ret"), sym("r")]],
          [sym("tailcall"), "rt_w1d_has_nan_eq", [sym("val->i64"), sym("hn1")]]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("p1"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5n]]],
          [sym("p2"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5n]]],
          [sym("bm1"), sym("i64"), [sym("load"), sym("i64"), sym("p1"), 8n]],
          [sym("bm2"), sym("i64"), [sym("load"), sym("i64"), sym("p2"), 8n]]
        ],
        [sym("if"), [sym("!="), sym("bm1"), sym("bm2")], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("!="), [sym("shr"), sym("bm1"), 32n], 0n],
          [sym("tailcall"), "rt_w1d_hnode_eq_coll", sym("hn1"), sym("hn2"), sym("rem"), sym("slim"), 1n]
        ],
        [
          sym("let"),
          [
            [
              sym("ns"),
              sym("i64"),
              [sym("shr"), [sym("-"), [sym("shr"), [sym("load"), sym("i64"), sym("p1"), 0n], 8n], 16n], 3n]
            ],
            [sym("has_same"), sym("i64"), 0n],
            [sym("und"), sym("i64"), 0n],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("ns")],
            [sym("call-void"), "rt_w1d_sb_charge", 1n],
            [
              sym("let*"),
              [
                [
                  sym("el1"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5n]],
                    sym("i"),
                    8n,
                    16n
                  ]
                ],
                [
                  sym("el2"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5n]],
                    sym("i"),
                    8n,
                    16n
                  ]
                ],
                [sym("ew1"), sym("i64"), [sym("val->i64"), sym("el1")]],
                [sym("ew2"), sym("i64"), [sym("val->i64"), sym("el2")]]
              ],
              [
                sym("if"),
                [sym("=="), sym("ew1"), sym("ew2")],
                [sym("set!"), sym("has_same"), 1n],
                [
                  sym("let"),
                  [[sym("t1"), sym("i64"), [sym("and"), sym("ew1"), 7n]]],
                  [sym("if"), [sym("!="), sym("t1"), [sym("and"), sym("ew2"), 7n]], [sym("ret"), 0n]],
                  [
                    sym("let"),
                    [
                      [
                        sym("r"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym("=="), sym("t1"), 1n],
                          [sym("call"), "rt_w1d_hnode_eq_leaf", sym("el1"), sym("el2"), sym("rem"), sym("slim")],
                          [
                            sym("call"),
                            "rt_w1d_hnode_eq_sb",
                            sym("el1"),
                            sym("el2"),
                            [sym("or"), sym("rem"), 1n],
                            sym("slim")
                          ]
                        ]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("r"), 0n], [sym("ret"), 0n]],
                    [sym("if"), [sym("=="), sym("r"), 2n], [sym("set!"), sym("und"), 1n]]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("has_same"), 0n],
            [
              sym("let"),
              [[sym("j"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("j"), sym("ns")],
                [
                  sym("let*"),
                  [
                    [
                      sym("el1"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn1")], 5n]],
                        sym("j"),
                        8n,
                        16n
                      ]
                    ],
                    [
                      sym("el2"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn2")], 5n]],
                        sym("j"),
                        8n,
                        16n
                      ]
                    ],
                    [sym("ew1"), sym("i64"), [sym("val->i64"), sym("el1")]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("ew1"), [sym("val->i64"), sym("el2")]],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("ew1"), 7n], 1n],
                      [
                        sym("let*"),
                        [
                          [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ew1"), 1n]]],
                          [sym("kw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 8n]]],
                          [sym("vw"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("pp"), 16n]]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), [sym("and"), sym("kw"), 3n], 1n],
                          [sym("if"), [sym("=="), [sym("call"), "rt_w1d_eq_self_fast", sym("kw")], 0n], [sym("ret"), 0n]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), [sym("and"), sym("vw"), 3n], 1n],
                          [sym("if"), [sym("=="), [sym("call"), "rt_w1d_eq_self_fast", sym("vw")], 0n], [sym("ret"), 0n]]
                        ]
                      ],
                      [
                        sym("let"),
                        [[sym("r"), sym("i64"), [sym("call"), "rt_w1d_hnode_no_nan_sb", sym("el1")]]],
                        [sym("if"), [sym("=="), sym("r"), 0n], [sym("ret"), 0n]],
                        [
                          sym("if"),
                          [sym("=="), sym("r"), 2n],
                          [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan_eq", sym("ew1")], 0n], [sym("ret"), 0n]]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("und"), 0n], [sym("ret"), 1n]],
          [sym("if"), [sym("!="), [sym("and"), sym("rem"), 1n], 0n], [sym("ret"), 2n]],
          [sym("call-void"), "rt_err_depth"],
          [sym("ret"), 0n]
        ]
      ]
    ]
  ];
}

/**
 * Part 12 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_b_map_get_raw` .. `rt_b_map_has_raw` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart12(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_map_get_raw",
      [[sym("m"), sym("val")], [sym("k"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("cur_w"),
            sym("i64"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
          ]
        ],
        [sym("if"), [sym("=="), sym("cur_w"), 7n], [sym("ret"), [null]]],
        [
          sym("let*"),
          [
            [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
            [sym("tg"), sym("i64"), [sym("and"), sym("kw"), 7n]],
            [sym("h"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("tg"), 2n],
            [sym("tailcall"), "rt_w1d_map_get_str", [sym("i64->val"), sym("cur_w")], sym("k")]
          ],
          [
            sym("let"),
            [[sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]],
            [
              sym("if"),
              [sym("u<="), [sym("and"), [sym("+"), sym("kw"), 1n], 7n], 1n],
              [
                sym("let*"),
                [
                  [
                    sym("seed"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
                  ],
                  [sym("x"), sym("i64"), [sym("xor"), sym("kw"), sym("seed")]],
                  [
                    sym("y"),
                    sym("i64"),
                    [sym("*"), [sym("xor"), sym("x"), [sym("shr"), sym("x"), 30n]], -4658895280553007687n]
                  ],
                  [
                    sym("z"),
                    sym("i64"),
                    [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27n]], -7723592293110705685n]
                  ]
                ],
                [sym("set!"), sym("h"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31n]]]
              ],
              [
                sym("if"),
                [sym("=="), sym("tg"), 3n],
                [sym("set!"), sym("h"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13n]],
                [sym("tailcall"), "rt_w1d_map_find_slow", [sym("i64->val"), sym("cur_w")], sym("k"), 1n]
              ]
            ],
            [
              sym("let"),
              [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
              [
                sym("if"),
                [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
                [
                  sym("while"),
                  [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
                  [
                    sym("let"),
                    [
                      [
                        sym("ew"),
                        sym("i64"),
                        [
                          sym("val->i64"),
                          [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("hit"),
                            sym("b1"),
                            [
                              sym("=="),
                              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                              sym("kw")
                            ]
                          ],
                          [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                        ],
                        [sym("ret"), [sym("select"), sym("hit"), sym("v"), [null]]]
                      ]
                    ],
                    [sym("set!"), sym("cur_w"), sym("ew")],
                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("bit"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n], [sym("ret"), [null]]],
                  [
                    sym("let*"),
                    [
                      [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                      [
                        sym("ew"),
                        sym("i64"),
                        [
                          sym("val->i64"),
                          [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("cur_w"), sym("ew")],
                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                        [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("hit"),
                            sym("b1"),
                            [
                              sym("=="),
                              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                              sym("kw")
                            ]
                          ],
                          [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                        ],
                        [sym("ret"), [sym("select"), sym("hit"), sym("v"), [null]]]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [
                  sym("let"),
                  [
                    [
                      sym("bit"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                    [
                      sym("if"),
                      [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                      [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 1n],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                      [
                        sym("ew"),
                        sym("i64"),
                        [
                          sym("val->i64"),
                          [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("hit"),
                            sym("b1"),
                            [
                              sym("=="),
                              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                              sym("kw")
                            ]
                          ],
                          [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                        ],
                        [sym("ret"), [sym("select"), sym("hit"), sym("v"), [null]]]
                      ]
                    ],
                    [sym("set!"), sym("cur_w"), sym("ew")],
                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                  ]
                ]
              ]
            ],
            [sym("ret"), [null]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_map_has_raw",
      [[sym("m"), sym("val")], [sym("k"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("cur_w"),
            sym("i64"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
          ]
        ],
        [sym("if"), [sym("=="), sym("cur_w"), 7n], [sym("ret"), [null]]],
        [
          sym("let*"),
          [
            [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
            [sym("tg"), sym("i64"), [sym("and"), sym("kw"), 7n]],
            [sym("h"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("tg"), 2n],
            [sym("tailcall"), "rt_w1d_map_has_str", [sym("i64->val"), sym("cur_w")], sym("k")]
          ],
          [
            sym("let"),
            [[sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]],
            [
              sym("if"),
              [sym("u<="), [sym("and"), [sym("+"), sym("kw"), 1n], 7n], 1n],
              [
                sym("let*"),
                [
                  [
                    sym("seed"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
                  ],
                  [sym("x"), sym("i64"), [sym("xor"), sym("kw"), sym("seed")]],
                  [
                    sym("y"),
                    sym("i64"),
                    [sym("*"), [sym("xor"), sym("x"), [sym("shr"), sym("x"), 30n]], -4658895280553007687n]
                  ],
                  [
                    sym("z"),
                    sym("i64"),
                    [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27n]], -7723592293110705685n]
                  ]
                ],
                [sym("set!"), sym("h"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31n]]]
              ],
              [
                sym("if"),
                [sym("=="), sym("tg"), 3n],
                [sym("set!"), sym("h"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13n]],
                [sym("tailcall"), "rt_w1d_map_find_slow", [sym("i64->val"), sym("cur_w")], sym("k"), 2n]
              ]
            ],
            [
              sym("let"),
              [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
              [
                sym("if"),
                [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
                [
                  sym("while"),
                  [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
                  [
                    sym("let"),
                    [
                      [
                        sym("ew"),
                        sym("i64"),
                        [
                          sym("val->i64"),
                          [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                      [
                        sym("ret"),
                        [
                          sym("select"),
                          [
                            sym("=="),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                            sym("kw")
                          ],
                          [sym("true")],
                          [null]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("cur_w"), sym("ew")],
                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("bit"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n], [sym("ret"), [null]]],
                  [
                    sym("let*"),
                    [
                      [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                      [
                        sym("ew"),
                        sym("i64"),
                        [
                          sym("val->i64"),
                          [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("cur_w"), sym("ew")],
                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                        [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                      ],
                      [
                        sym("ret"),
                        [
                          sym("select"),
                          [
                            sym("=="),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                            sym("kw")
                          ],
                          [sym("true")],
                          [null]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [
                  sym("let"),
                  [
                    [
                      sym("bit"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                    [
                      sym("if"),
                      [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                      [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 2n],
                      [sym("ret"), [null]]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                      [
                        sym("ew"),
                        sym("i64"),
                        [
                          sym("val->i64"),
                          [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                      [
                        sym("ret"),
                        [
                          sym("select"),
                          [
                            sym("=="),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                            sym("kw")
                          ],
                          [sym("true")],
                          [null]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("cur_w"), sym("ew")],
                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                  ]
                ]
              ]
            ],
            [sym("ret"), [null]]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 13 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_b_map_get`, verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart13(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_map_get",
      [[sym("m"), sym("val")], [sym("k"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_map_val"]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 6312n],
          [sym("tailcall"), "rt_w1d_err_not_map_val"]
        ],
        [sym("tailcall"), "rt_b_map_get_raw", sym("m"), sym("k")]
      ]
    ]
  ];
}

/**
 * Part 14 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_b_map_has` .. `rt_w1d_map_sym_find` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart14(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_map_has",
      [[sym("m"), sym("val")], [sym("k"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_map_val"]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 6312n],
          [sym("tailcall"), "rt_w1d_err_not_map_val"]
        ],
        [sym("tailcall"), "rt_b_map_has_raw", sym("m"), sym("k")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_sym_find",
      [[sym("m"), sym("val")], [sym("symk"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("kw"), sym("i64"), [sym("val->i64"), sym("symk")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("kw"), 7n], 3n],
          [sym("tailcall"), "rt_w1d_map_find_pair", sym("m"), [sym("i64->val"), sym("kw")]]
        ],
        [
          sym("let"),
          [
            [
              sym("cur_w"),
              sym("i64"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
            ]
          ],
          [sym("if"), [sym("=="), sym("cur_w"), 7n], [sym("ret"), [sym("i64->val"), 0n]]],
          [
            sym("let"),
            [
              [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13n]],
              [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
            ],
            [
              sym("while"),
              [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
              [
                sym("let"),
                [
                  [
                    sym("ew"),
                    sym("i64"),
                    [
                      sym("val->i64"),
                      [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                  [
                    sym("if"),
                    [
                      sym("=="),
                      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                      sym("kw")
                    ],
                    [sym("ret"), [sym("i64->val"), sym("ew")]],
                    [sym("ret"), [sym("i64->val"), 0n]]
                  ]
                ],
                [sym("set!"), sym("cur_w"), sym("ew")],
                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
              ]
            ],
            [
              sym("let"),
              [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [
                  sym("let"),
                  [
                    [
                      sym("bit"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                    [
                      sym("if"),
                      [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                      [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 0n],
                      [sym("ret"), [sym("i64->val"), 0n]]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                      [
                        sym("ew"),
                        sym("i64"),
                        [
                          sym("val->i64"),
                          [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                          sym("kw")
                        ],
                        [sym("ret"), [sym("i64->val"), sym("ew")]],
                        [sym("ret"), [sym("i64->val"), 0n]]
                      ]
                    ],
                    [sym("set!"), sym("cur_w"), sym("ew")],
                    [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                    [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), [sym("i64->val"), 0n]]
        ]
      ]
    ]
  ];
}

/**
 * Part 15 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_b_map_get_sym_raw` .. `rt_b_map_has_sym_raw` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart15(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_map_get_sym_raw",
      [[sym("m"), sym("val")], [sym("k"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("kw"), 7n], 3n],
          [sym("tailcall"), "rt_b_map_get_raw", sym("m"), [sym("i64->val"), sym("kw")]]
        ],
        [
          sym("let"),
          [
            [
              sym("cur_w"),
              sym("i64"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
            ]
          ],
          [sym("if"), [sym("=="), sym("cur_w"), 7n], [sym("ret"), [null]]],
          [
            sym("let"),
            [
              [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13n]],
              [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]],
              [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
              [
                sym("let"),
                [
                  [
                    sym("bit"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ]
                ],
                [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n], [sym("ret"), [null]]],
                [
                  sym("let*"),
                  [
                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                    [
                      sym("ew"),
                      sym("i64"),
                      [
                        sym("val->i64"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("cur_w"), sym("ew")],
                      [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                      [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("hit"),
                          sym("b1"),
                          [
                            sym("=="),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                            sym("kw")
                          ]
                        ],
                        [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                      ],
                      [sym("ret"), [sym("select"), sym("hit"), sym("v"), [null]]]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("ew"),
                    sym("i64"),
                    [
                      sym("val->i64"),
                      [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("hit"),
                        sym("b1"),
                        [
                          sym("=="),
                          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                          sym("kw")
                        ]
                      ],
                      [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                    ],
                    [sym("ret"), [sym("select"), sym("hit"), sym("v"), [null]]]
                  ]
                ],
                [sym("set!"), sym("cur_w"), sym("ew")],
                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
              ]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [
                  [
                    sym("bit"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                  [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                    [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 1n],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                    [
                      sym("ew"),
                      sym("i64"),
                      [
                        sym("val->i64"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                    [
                      sym("let"),
                      [
                        [
                          sym("hit"),
                          sym("b1"),
                          [
                            sym("=="),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                            sym("kw")
                          ]
                        ],
                        [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                      ],
                      [sym("ret"), [sym("select"), sym("hit"), sym("v"), [null]]]
                    ]
                  ],
                  [sym("set!"), sym("cur_w"), sym("ew")],
                  [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                  [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                ]
              ]
            ],
            [sym("ret"), [null]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_map_has_sym_raw",
      [[sym("m"), sym("val")], [sym("k"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("kw"), 7n], 3n],
          [sym("tailcall"), "rt_b_map_has_raw", sym("m"), [sym("i64->val"), sym("kw")]]
        ],
        [
          sym("let"),
          [
            [
              sym("cur_w"),
              sym("i64"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
            ]
          ],
          [sym("if"), [sym("=="), sym("cur_w"), 7n], [sym("ret"), [null]]],
          [
            sym("let"),
            [
              [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 13n]],
              [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]],
              [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
              [
                sym("let"),
                [
                  [
                    sym("bit"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ]
                ],
                [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n], [sym("ret"), [null]]],
                [
                  sym("let*"),
                  [
                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                    [
                      sym("ew"),
                      sym("i64"),
                      [
                        sym("val->i64"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("cur_w"), sym("ew")],
                      [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                      [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                    ],
                    [
                      sym("ret"),
                      [
                        sym("select"),
                        [
                          sym("=="),
                          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                          sym("kw")
                        ],
                        [sym("true")],
                        [null]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("ew"),
                    sym("i64"),
                    [
                      sym("val->i64"),
                      [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                  [
                    sym("ret"),
                    [
                      sym("select"),
                      [
                        sym("=="),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                        sym("kw")
                      ],
                      [sym("true")],
                      [null]
                    ]
                  ]
                ],
                [sym("set!"), sym("cur_w"), sym("ew")],
                [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
              ]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [
                  [
                    sym("bit"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                  [
                    sym("if"),
                    [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                    [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 2n],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                    [
                      sym("ew"),
                      sym("i64"),
                      [
                        sym("val->i64"),
                        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                    [
                      sym("ret"),
                      [
                        sym("select"),
                        [
                          sym("=="),
                          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                          sym("kw")
                        ],
                        [sym("true")],
                        [null]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("cur_w"), sym("ew")],
                  [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                  [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                ]
              ]
            ],
            [sym("ret"), [null]]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 15b of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_b_map_get_id_sub` (1 non-cold sub-node continuation for inline identity-key root probes).
 */
// local
function xaAirRtW1dHamtPart15b(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_map_get_id_sub",
      [[sym("node"), sym("val")], [sym("k"), sym("val")], [sym("h0"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cur_w"), sym("i64"), [sym("val->i64"), sym("node")]],
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [sym("h"), sym("i64"), [sym("shr"), sym("h0"), 5n]],
          [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]],
          [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
          [
            sym("let"),
            [
              [
                sym("bit"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
              [
                sym("if"),
                [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 1n],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                [
                  sym("ew"),
                  sym("i64"),
                  [
                    sym("val->i64"),
                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                [
                  sym("progn"),
                  [sym("set!"), sym("cur_w"), sym("ew")],
                  [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                  [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("hit"),
                      sym("b1"),
                      [
                        sym("=="),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                        sym("kw")
                      ]
                    ],
                    [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                  ],
                  [sym("ret"), [sym("select"), sym("hit"), sym("v"), [null]]]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("ew"),
                sym("i64"),
                [
                  sym("val->i64"),
                  [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
              [
                sym("let"),
                [
                  [
                    sym("hit"),
                    sym("b1"),
                    [
                      sym("=="),
                      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                      sym("kw")
                    ]
                  ],
                  [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                ],
                [sym("ret"), [sym("select"), sym("hit"), sym("v"), [null]]]
              ]
            ],
            [sym("set!"), sym("cur_w"), sym("ew")],
            [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
            [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [
                sym("bit"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
              [
                sym("if"),
                [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                [sym("tailcall"), "rt_w1d_map_id_coll", [sym("i64->val"), sym("cur_w")], sym("kw"), 1n],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                [
                  sym("ew"),
                  sym("i64"),
                  [
                    sym("val->i64"),
                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("hit"),
                      sym("b1"),
                      [
                        sym("=="),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                        sym("kw")
                      ]
                    ],
                    [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                  ],
                  [sym("ret"), [sym("select"), sym("hit"), sym("v"), [null]]]
                ]
              ],
              [sym("set!"), sym("cur_w"), sym("ew")],
              [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
              [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
            ]
          ]
        ],
        [sym("ret"), [null]]
      ]
    ]
  ];
}

/**
 * Part 15c of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_b_map_get_str_sub` (1 non-cold sub-node continuation for inline short-string root probes).
 */
// local
function xaAirRtW1dHamtPart15c(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_map_get_str_sub",
      [[sym("node"), sym("val")], [sym("k"), sym("val")], [sym("h0"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cur_w"), sym("i64"), [sym("val->i64"), sym("node")]],
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [sym("h"), sym("i64"), [sym("shr"), sym("h0"), 5n]],
          [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]],
          [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
          [
            sym("while"),
            [sym("=="), [sym("trunc"), sym("i32"), sym("bm")], -1n],
            [
              sym("let"),
              [
                [
                  sym("ew"),
                  sym("i64"),
                  [
                    sym("val->i64"),
                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], [sym("and"), sym("h"), 31n], 8n, 11n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("pkw"),
                      sym("i64"),
                      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("pkw"), sym("kw")],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]],
                    [
                      sym("tailcall"),
                      "rt_w1d_map_str_leaf_get",
                      [sym("i64->val"), sym("ew")],
                      [sym("i64->val"), sym("kw")],
                      sym("pkw")
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("cur_w"), sym("ew")],
              [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
              [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("bit"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
              [
                sym("if"),
                [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                [
                  sym("tailcall"),
                  "rt_w1d_map_str_coll",
                  [sym("i64->val"), sym("cur_w")],
                  [sym("i64->val"), sym("kw")],
                  1n
                ],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                [
                  sym("ew"),
                  sym("i64"),
                  [
                    sym("val->i64"),
                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                [
                  sym("progn"),
                  [sym("set!"), sym("cur_w"), sym("ew")],
                  [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
                  [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("pkw"),
                      sym("i64"),
                      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("pkw"), sym("kw")],
                    [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                  ],
                  [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7n], 2n], [sym("ret"), [null]]],
                  [
                    sym("let"),
                    [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
                    [
                      sym("if"),
                      [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("kl")],
                      [sym("ret"), [null]]
                    ],
                    [
                      sym("if"),
                      [sym("u>"), sym("kl"), 16n],
                      [
                        sym("tailcall"),
                        "rt_w1d_map_str_leaf_get",
                        [sym("i64->val"), sym("ew")],
                        [sym("i64->val"), sym("kw")],
                        sym("pkw")
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("kl"), 8n],
                      [
                        sym("let"),
                        [
                          [
                            sym("eq"),
                            sym("b1"),
                            [
                              sym("=="),
                              [
                                sym("or"),
                                [
                                  sym("xor"),
                                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                                ],
                                [
                                  sym("xor"),
                                  [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 6n],
                                  [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 6n]
                                ]
                              ],
                              0n
                            ]
                          ]
                        ],
                        [
                          sym("ret"),
                          [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n], [null]]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("kl"), 4n],
                      [
                        sym("let"),
                        [
                          [
                            sym("eq"),
                            sym("b1"),
                            [
                              sym("=="),
                              [
                                sym("or"),
                                [
                                  sym("xor"),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]]
                                ],
                                [
                                  sym("xor"),
                                  [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 10n]
                                  ],
                                  [
                                    sym("zext"),
                                    sym("i64"),
                                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 10n]
                                  ]
                                ]
                              ],
                              0n
                            ]
                          ]
                        ],
                        [
                          sym("ret"),
                          [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n], [null]]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("kl"), 0n],
                      [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("d"),
                          sym("i64"),
                          [
                            sym("or"),
                            [
                              sym("xor"),
                              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]]
                            ],
                            [
                              sym("or"),
                              [
                                sym("xor"),
                                [
                                  sym("zext"),
                                  sym("i64"),
                                  [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 13n]
                                ],
                                [
                                  sym("zext"),
                                  sym("i64"),
                                  [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 13n]
                                ]
                              ],
                              [
                                sym("xor"),
                                [
                                  sym("zext"),
                                  sym("i64"),
                                  [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                                ],
                                [
                                  sym("zext"),
                                  sym("i64"),
                                  [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                                ]
                              ]
                            ]
                          ]
                        ]
                      ],
                      [
                        sym("ret"),
                        [
                          sym("select"),
                          [sym("=="), sym("d"), 0n],
                          [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n],
                          [null]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [
                sym("bit"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
              [
                sym("if"),
                [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                [
                  sym("tailcall"),
                  "rt_w1d_map_str_coll",
                  [sym("i64->val"), sym("cur_w")],
                  [sym("i64->val"), sym("kw")],
                  1n
                ],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
                [
                  sym("ew"),
                  sym("i64"),
                  [
                    sym("val->i64"),
                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cur_w")], sym("slot_idx"), 8n, 11n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
                [sym("progn"), [sym("set!"), sym("cur_w"), sym("ew")], [sym("break")]]
              ],
              [sym("set!"), sym("cur_w"), sym("ew")],
              [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]],
              [sym("set!"), sym("bm"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur_w")], 3n]]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("pkw"),
              sym("i64"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 7n]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("pkw"), sym("kw")],
            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15n]]
          ],
          [sym("if"), [sym("!="), [sym("and"), sym("pkw"), 7n], 2n], [sym("ret"), [null]]],
          [
            sym("let"),
            [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("kl")],
              [sym("ret"), [null]]
            ],
            [
              sym("if"),
              [sym("u>"), sym("kl"), 16n],
              [
                sym("tailcall"),
                "rt_w1d_map_str_leaf_get",
                [sym("i64->val"), sym("cur_w")],
                [sym("i64->val"), sym("kw")],
                sym("pkw")
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("kl"), 8n],
              [
                sym("let"),
                [
                  [
                    sym("eq"),
                    sym("b1"),
                    [
                      sym("=="),
                      [
                        sym("or"),
                        [
                          sym("xor"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 14n]
                        ],
                        [
                          sym("xor"),
                          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 6n],
                          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 6n]
                        ]
                      ],
                      0n
                    ]
                  ]
                ],
                [
                  sym("ret"),
                  [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15n], [null]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("kl"), 4n],
              [
                sym("let"),
                [
                  [
                    sym("eq"),
                    sym("b1"),
                    [
                      sym("=="),
                      [
                        sym("or"),
                        [
                          sym("xor"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
                          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]]
                        ],
                        [
                          sym("xor"),
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 10n]
                          ],
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 10n]
                          ]
                        ]
                      ],
                      0n
                    ]
                  ]
                ],
                [
                  sym("ret"),
                  [sym("select"), sym("eq"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15n], [null]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("kl"), 0n],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("d"),
                  sym("i64"),
                  [
                    sym("or"),
                    [
                      sym("xor"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]]
                    ],
                    [
                      sym("or"),
                      [
                        sym("xor"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("kl"), 1n, 13n]
                        ],
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("kl"), 1n, 13n]
                        ]
                      ],
                      [
                        sym("xor"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                        ],
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("kl"), 1n], 1n, 14n]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("ret"),
                [
                  sym("select"),
                  [sym("=="), sym("d"), 0n],
                  [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur_w")], 15n],
                  [null]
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
 * Part 16 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-hamt-a-routines:
 * `rt_w1d_hnode_put` .. `rt_w1d_map_put_root_split_do` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart16(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hnode_put",
      [
        [sym("hn"), sym("val")],
        [sym("h_rem"), sym("i64")],
        [sym("depth"), sym("i64")],
        [sym("k"), sym("val")],
        [sym("v"), sym("val")]
      ],
      sym("->"),
      [sym("val"), sym("i64")],
      [
        sym("let"),
        [
          [
            sym("bm"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 8n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
          [
            sym("let*"),
            [
              [
                sym("hdr"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 0n]
              ],
              [sym("ns"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("ns")],
              [
                sym("let*"),
                [
                  [
                    sym("pr"),
                    sym("val"),
                    [
                      sym("loadx"),
                      sym("val"),
                      [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                      sym("i"),
                      8n,
                      16n
                    ]
                  ],
                  [
                    sym("pk"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]], 8n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("call"), "rt_w1d_key_eq", sym("pk"), sym("k")], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("pv"),
                        sym("val"),
                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]], 16n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("val->i64"), sym("pv")], [sym("val->i64"), sym("v")]],
                      [sym("ret"), sym("hn"), 0n]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("nhn"),
                          sym("val"),
                          [sym("call"), "rt_w1d_hnode_replace_kv", sym("hn"), sym("i"), sym("k"), sym("v")]
                        ]
                      ],
                      [sym("ret"), sym("nhn"), 0n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("nhn"),
                  sym("val"),
                  [sym("call"), "rt_w1d_hnode_insert_kv", sym("hn"), sym("ns"), 4294967296n, sym("k"), sym("v")]
                ]
              ],
              [sym("ret"), sym("nhn"), 1n]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("bit"),
              sym("i64"),
              [
                sym("zext"),
                sym("i64"),
                [
                  sym("loadx"),
                  sym("i32"),
                  [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]],
                  [sym("and"), sym("h_rem"), 31n],
                  4n,
                  0n
                ]
              ]
            ],
            [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
            [
              sym("let"),
              [
                [
                  sym("nhn"),
                  sym("val"),
                  [
                    sym("call"),
                    "rt_w1d_hnode_insert_kv",
                    sym("hn"),
                    sym("slot_idx"),
                    [sym("or"), sym("bm"), sym("bit")],
                    sym("k"),
                    sym("v")
                  ]
                ]
              ],
              [sym("ret"), sym("nhn"), 1n]
            ]
          ],
          [
            sym("let*"),
            [
              [
                sym("el"),
                sym("val"),
                [
                  sym("loadx"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                  sym("slot_idx"),
                  8n,
                  16n
                ]
              ],
              [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
              [
                sym("let-mv"),
                [[sym("nc"), sym("val")], [sym("added"), sym("i64")]],
                [
                  sym("call"),
                  "rt_w1d_hnode_put",
                  sym("el"),
                  [sym("shr"), sym("h_rem"), 5n],
                  [sym("+"), sym("depth"), 5n],
                  sym("k"),
                  sym("v")
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("val->i64"), sym("nc")], [sym("val->i64"), sym("el")]],
                  [sym("ret"), sym("hn"), 0n]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("nhn"),
                      sym("val"),
                      [sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("slot_idx"), sym("nc")]
                    ]
                  ],
                  [sym("ret"), sym("nhn"), sym("added")]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("pk"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                [sym("pkw"), sym("i64"), [sym("val->i64"), sym("pk")]],
                [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
                [sym("ktg"), sym("i64"), [sym("and"), sym("kw"), 7n]],
                [sym("matched"), sym("i64"), 0n],
                [sym("h_old"), sym("i64"), 0n],
                [sym("have_h"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("ktg"), 3n], [sym("=="), sym("ktg"), 0n], [sym("=="), sym("ktg"), 7n]],
                [sym("if"), [sym("=="), sym("pkw"), sym("kw")], [sym("set!"), sym("matched"), 1n]],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("ktg"), 2n], [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]],
                  [
                    sym("if"),
                    [sym("=="), sym("pkw"), sym("kw")],
                    [sym("set!"), sym("matched"), 1n],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("pkw"), 7n], 2n],
                      [
                        sym("let"),
                        [[sym("kl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
                        [
                          sym("if"),
                          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("kl")],
                          [
                            sym("set!"),
                            sym("matched"),
                            [
                              sym("call"),
                              "rt_w1d_eq_bytes_raw",
                              [sym("+"), sym("pkw"), 14n],
                              sym("kl"),
                              [sym("+"), sym("kw"), 14n],
                              sym("kl")
                            ]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("matched"), [sym("call"), "rt_w1d_key_eq_rem", sym("pk"), sym("k"), 1025n, -1n]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("matched"), 1n],
                [
                  sym("let"),
                  [
                    [
                      sym("pv"),
                      sym("val"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("el")]], 15n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("val->i64"), sym("pv")], [sym("val->i64"), sym("v")]],
                    [sym("ret"), sym("hn"), 0n]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("nhn"),
                        sym("val"),
                        [sym("call"), "rt_w1d_hnode_replace_kv", sym("hn"), sym("slot_idx"), sym("k"), sym("v")]
                      ]
                    ],
                    [sym("ret"), sym("nhn"), 0n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("matched"), 2n],
                [
                  sym("progn"),
                  [sym("set!"), sym("h_old"), [sym("call"), "rt_val_hash", sym("pk")]],
                  [sym("set!"), sym("have_h"), 1n],
                  [
                    sym("if"),
                    [
                      sym("=="),
                      [sym("if"), [sym("<"), sym("depth"), 64n], [sym("shr"), sym("h_old"), sym("depth")], 0n],
                      sym("h_rem")
                    ],
                    [sym("call-void"), "rt_err_depth"]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("npr"), sym("val"), [sym("call"), "rt_b_cons", sym("k"), sym("v")]],
                  [
                    sym("pk2"),
                    sym("val"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("el")]], 7n]
                  ],
                  [sym("pk2w"), sym("i64"), [sym("val->i64"), sym("pk2")]],
                  [sym("pk2t"), sym("i64"), [sym("and"), sym("pk2w"), 7n]],
                  [sym("h0"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("have_h"), 0n],
                  [sym("set!"), sym("h0"), sym("h_old")],
                  [
                    sym("if"),
                    [sym("=="), sym("pk2t"), 3n],
                    [sym("set!"), sym("h0"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pk2w")], 13n]],
                    [
                      sym("if"),
                      [sym("or"), [sym("=="), sym("pk2t"), 0n], [sym("=="), sym("pk2t"), 7n]],
                      [
                        sym("let*"),
                        [
                          [
                            sym("seed"),
                            sym("i64"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
                          ],
                          [sym("x"), sym("i64"), [sym("xor"), sym("pk2w"), sym("seed")]],
                          [
                            sym("y"),
                            sym("i64"),
                            [sym("*"), [sym("xor"), sym("x"), [sym("shr"), sym("x"), 30n]], -4658895280553007687n]
                          ],
                          [
                            sym("z"),
                            sym("i64"),
                            [sym("*"), [sym("xor"), sym("y"), [sym("shr"), sym("y"), 27n]], -7723592293110705685n]
                          ]
                        ],
                        [sym("set!"), sym("h0"), [sym("xor"), sym("z"), [sym("shr"), sym("z"), 31n]]]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("pk2t"), 2n], [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]],
                        [
                          sym("set!"),
                          sym("h0"),
                          [
                            sym("call"),
                            "rt_w1d_hash_bytes_raw",
                            [sym("+"), sym("pk2w"), 14n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pk2w")], 6n]
                          ]
                        ],
                        [sym("set!"), sym("h0"), [sym("call"), "rt_val_hash", sym("pk2")]]
                      ]
                    ]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("ndepth"), sym("i64"), [sym("+"), sym("depth"), 5n]],
                    [
                      sym("h0_next"),
                      sym("i64"),
                      [sym("if"), [sym("<"), sym("ndepth"), 64n], [sym("shr"), sym("h0"), sym("ndepth")], 0n]
                    ],
                    [
                      sym("sub"),
                      sym("val"),
                      [
                        sym("call"),
                        "rt_w1d_hnode_merge2",
                        sym("el"),
                        sym("npr"),
                        sym("h0_next"),
                        [sym("shr"), sym("h_rem"), 5n],
                        sym("ndepth")
                      ]
                    ],
                    [
                      sym("nhn"),
                      sym("val"),
                      [sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("slot_idx"), sym("sub")]
                    ]
                  ],
                  [sym("ret"), sym("nhn"), 1n]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_put_root_split_do",
      [
        [sym("m"), sym("val")],
        [sym("k"), sym("val")],
        [sym("v"), sym("val")],
        [sym("slot_idx"), sym("i64")],
        [sym("i01"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("rw"),
            sym("i64"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
          ],
          [
            sym("totb"),
            sym("i64"),
            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 8n]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), [sym("+"), [sym("hp-get")], [sym("+"), sym("totb"), 80n]], [sym("hl-get")]],
          [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
        ],
        [
          sym("let*"),
          [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
          [sym("hp-set"), [sym("+"), sym("cur"), [sym("+"), sym("totb"), 80n]]],
          [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
          [sym("store"), sym("val"), sym("pp"), 8n, sym("k")],
          [sym("store"), sym("val"), sym("pp"), 16n, sym("v")],
          [
            sym("let*"),
            [
              [sym("i0"), sym("i64"), [sym("and"), sym("i01"), 31n]],
              [sym("i1"), sym("i64"), [sym("shr"), sym("i01"), 8n]],
              [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]],
              [
                sym("cbm"),
                sym("i64"),
                [
                  sym("or"),
                  [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), sym("i0"), 4n, 0n]],
                  [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), sym("i1"), 4n, 0n]]
                ]
              ],
              [
                sym("r_src"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]],
                  5n
                ]
              ],
              [
                sym("old_el"),
                sym("val"),
                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("r_src")], sym("slot_idx"), 8n, 16n]
              ],
              [sym("new_pr"), sym("val"), [sym("i64->val"), [sym("+"), sym("cur"), 1n]]]
            ],
            [sym("store"), sym("i64"), sym("pp"), 24n, 8424n],
            [sym("store"), sym("i64"), sym("pp"), 32n, sym("cbm")],
            [
              sym("if"),
              [sym("<"), sym("i0"), sym("i1")],
              [
                sym("progn"),
                [sym("store"), sym("val"), sym("pp"), 40n, sym("old_el")],
                [sym("store"), sym("val"), sym("pp"), 48n, sym("new_pr")]
              ],
              [
                sym("progn"),
                [sym("store"), sym("val"), sym("pp"), 40n, sym("new_pr")],
                [sym("store"), sym("val"), sym("pp"), 48n, sym("old_el")]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("rt_p"), sym("i64"), [sym("+"), sym("cur"), 56n]],
                [sym("mp_new"), sym("i64"), [sym("+"), sym("rt_p"), sym("totb")]],
                [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("mp_new")]]
              ],
              [sym("store"), sym("i64"), sym("np"), 0n, 6312n],
              [
                sym("store"),
                sym("i64"),
                sym("np"),
                8n,
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 3n], 1n]
              ],
              [sym("store"), sym("val"), sym("np"), 16n, [sym("i64->val"), [sym("+"), sym("rt_p"), 5n]]],
              [
                sym("let"),
                [
                  [sym("cd"), sym("ptr"), [sym("i64->ptr"), sym("rt_p")]],
                  [sym("cs"), sym("ptr"), [sym("i64->ptr"), sym("r_src")]]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("totb"), 32n],
                  [
                    sym("let"),
                    [[sym("end32"), sym("i64"), [sym("-"), sym("mp_new"), 32n]]],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      [sym("i64->ptr"), sym("end32")],
                      0n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("totb"), 32n]]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      [sym("i64->ptr"), sym("end32")],
                      16n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("totb"), 16n]]
                    ],
                    [
                      sym("while"),
                      [sym("u<"), [sym("ptr->i64"), sym("cd")], sym("end32")],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("cd"),
                        0n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 0n]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("cd"),
                        16n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 16n]
                      ],
                      [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 32n]],
                      [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 32n]]
                    ]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("cd"),
                      0n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 0n]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("cd"),
                      [sym("-"), sym("totb"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("totb"), 16n]]
                    ]
                  ]
                ]
              ],
              [
                sym("storex"),
                sym("val"),
                [sym("i64->ptr"), sym("rt_p")],
                sym("slot_idx"),
                8n,
                16n,
                [sym("i64->val"), [sym("+"), sym("cur"), 29n]]
              ],
              [sym("ret"), [sym("i64->val"), [sym("+"), sym("mp_new"), 5n]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Returns the first half of the Group B persistent HAMT map routine bundle, in template order;
 * xa-air-rt-w1d-map-routines (xa_air_rt_w1_data_hamt_b.aln) appends the second half.
 */
export function xaAirRtW1dHamtARoutines(): unknown {
  return xaAirRtW1dConcat(
    [
      xaAirRtW1dHamtPart01(),
      [xaAirRtW1dHashDForm()],
      xaAirRtW1dHamtPart02(),
      xaAirRtW1dHamtPart03(),
      xaAirRtW1dHamtPart04(),
      xaAirRtW1dHamtPart05(),
      xaAirRtW1dHamtPart06(),
      xaAirRtW1dHamtPart07(),
      xaAirRtW1dHamtPart08(),
      xaAirRtW1dHamtPart09(),
      xaAirRtW1dHamtPart10(),
      xaAirRtW1dHamtPart11(),
      xaAirRtW1dHamtPart11b(),
      xaAirRtW1dHamtPart11c(),
      xaAirRtW1dHamtPart12(),
      xaAirRtW1dHamtPart13(),
      xaAirRtW1dHamtPart14(),
      xaAirRtW1dHamtPart15(),
      xaAirRtW1dHamtPart15b(),
      xaAirRtW1dHamtPart15c(),
      xaAirRtW1dHamtPart16()
    ]
  );
}

/** Pure 4-arg `(ext-bytes-f32-beam-search q eb meta s)` copying & FBIP in-place builtin entrypoints. */
export function xaAirRtW1dExtBytesF32BeamApi(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_eb_beam_chk",
      [[sym("q"), sym("val")], [sym("eb"), sym("val")], [sym("meta"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [
          [sym("wq"), sym("i64"), [sym("val->i64"), sym("q")]],
          [sym("we"), sym("i64"), [sym("val->i64"), sym("eb")]],
          [sym("wm"), sym("i64"), [sym("val->i64"), sym("meta")]],
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wq"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], -5n], 248n], 88n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wq")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("we"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], -5n], 248n], 64n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wm"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wm")], -5n], 248n], 136n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i64v", sym("wm")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5n], 248n], 56n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("ws")], [sym("ret"), 0n]]
        ],
        [
          sym("let-mv"),
          [[sym("_base"), sym("i64")], [sym("blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
          [
            sym("let"),
            [
              [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wm")], 3n]],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3n]],
              [sym("qlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], 3n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("mlen"), 9n], [sym("<"), sym("slen"), 4n]],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
            ],
            [
              sym("let*"),
              [
                [sym("mp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wm"), 11n]]],
                [sym("vec_off"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 0n]],
                [sym("dim"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 8n]],
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 16n]],
                [sym("opos"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 24n]],
                [sym("npos"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 32n]],
                [sym("e0"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 40n]],
                [sym("pk_off"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 48n]],
                [sym("su"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 56n]],
                [sym("ef"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 64n]],
                [
                  sym("ccap"),
                  sym("i64"),
                  [sym("f64->i64"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11n]], 16n]]
                ],
                [sym("vw"), sym("i64"), [sym("shr"), [sym("+"), sym("n"), 63n], 6n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<"), sym("dim"), 1n],
                  [sym(">"), sym("dim"), sym("qlen")],
                  [sym(">"), sym("dim"), 268435456n],
                  [sym("<"), sym("n"), 1n],
                  [sym(">"), sym("n"), 2147483647n],
                  [sym("<"), sym("su"), 0n],
                  [sym(">="), sym("su"), sym("n")],
                  [sym("<"), sym("ef"), 1n],
                  [sym(">"), sym("ef"), sym("n")],
                  [sym(">"), sym("ef"), 4096n],
                  [sym("<"), sym("ccap"), 1n],
                  [sym(">"), sym("ccap"), 1048576n],
                  [sym("<"), sym("e0"), 0n],
                  [sym(">"), sym("e0"), 268435456n],
                  [sym("<"), sym("vec_off"), 0n],
                  [sym(">"), sym("vec_off"), sym("blen")],
                  [
                    sym(">"),
                    sym("n"),
                    [sym("udiv"), [sym("-"), sym("blen"), sym("vec_off")], [sym("shl"), sym("dim"), 2n]]
                  ],
                  [sym("<"), sym("opos"), 0n],
                  [sym(">"), sym("opos"), sym("blen")],
                  [sym(">"), [sym("+"), sym("n"), 1n], [sym("udiv"), [sym("-"), sym("blen"), sym("opos")], 4n]],
                  [sym("<"), sym("npos"), 0n],
                  [sym(">"), sym("npos"), sym("blen")],
                  [sym(">"), sym("e0"), [sym("udiv"), [sym("-"), sym("blen"), sym("npos")], 4n]],
                  [sym("<"), sym("pk_off"), 0n],
                  [sym(">"), sym("pk_off"), sym("blen")],
                  [sym(">"), sym("n"), [sym("udiv"), [sym("-"), sym("blen"), sym("pk_off")], 24n]],
                  [
                    sym(">"),
                    [sym("+"), [sym("+"), 4n, [sym("shl"), [sym("+"), sym("ef"), sym("ccap")], 1n]], sym("vw")],
                    sym("slen")
                  ]
                ],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
              ],
              [sym("ret"), 1n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_ext_bytes_f32_beam_search",
      [[sym("q"), sym("val")], [sym("eb"), sym("val")], [sym("meta"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_eb_beam_chk", sym("q"), sym("eb"), sym("meta"), sym("s")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("let"),
        [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
        [
          sym("let-mv"),
          [[sym("base"), sym("i64")], [sym("_blen"), sym("i64")]],
          [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                "rt_w1d_eb_beam_run",
                [sym("val->i64"), sym("q")],
                sym("base"),
                [sym("val->i64"), sym("meta")],
                [sym("val->i64"), sym("c")]
              ],
              0n
            ],
            [sym("ret"), [null]]
          ]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_ext_bytes_f32_beam_search",
      [[sym("q"), sym("val")], [sym("eb"), sym("val")], [sym("meta"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
        [sym("tailcall"), "rt_b_ext_bytes_f32_beam_search", sym("q"), sym("eb"), sym("meta"), sym("s")]
      ],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_eb_beam_chk", sym("q"), sym("eb"), sym("meta"), sym("s")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("let-mv"),
        [[sym("base"), sym("i64")], [sym("_blen"), sym("i64")]],
        [sym("call"), "rt_ext_bytes_resolve", sym("eb")],
        [
          sym("if"),
          [
            sym("=="),
            [
              sym("call"),
              "rt_w1d_eb_beam_run",
              [sym("val->i64"), sym("q")],
              sym("base"),
              [sym("val->i64"), sym("meta")],
              [sym("val->i64"), sym("s")]
            ],
            0n
          ],
          [sym("ret"), [null]]
        ]
      ],
      [sym("ret"), sym("s")]
    ]
  ];
}

