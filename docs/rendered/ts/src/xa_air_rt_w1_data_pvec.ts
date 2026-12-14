// [Alien pure view (ts) | 29 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/**
 * Typed Alien-S raw byte-scan leaf (`rt_w1d_find_byte_raw`, flattened slice + start + target -> i64, noguard).
 * Scans from `max(0, start)` 8 bytes at a time (SWAR zero-byte test of `word xor target*0x01..01`: borrows
 * only mark lanes above a match, so the lowest marked lane is the first match), then byte by byte; a target
 * outside 0..255 can never match a byte, so it returns -1 at once. All reads are checked and proven in bounds.
 */
export function xaAirRtW1dFindByteRawRoutine(): unknown {
  return xaAirRtSExpand(
    [
      sym("def"),
      sym("rt_w1d_find_byte_raw"),
      [[sym("bytes"), [sym("slice"), sym("u8")]], [sym("start"), sym("i64")], [sym("target"), sym("i64")]],
      sym("->"),
      sym("i64"),
      [
        sym("let*"),
        [
          [sym("n"), sym("i64"), [sym("len"), sym("bytes")]],
          [sym("i"), sym("i64"), [sym("if"), [sym("<"), sym("start"), 0n], 0n, sym("start")]]
        ],
        [sym("if"), [sym("u>"), sym("target"), 255n], [sym("return"), -1n]],
        [
          sym("if"),
          [sym(">="), sym("n"), 8n],
          [
            sym("let*"),
            [
              [sym("last"), sym("i64"), [sym("-"), sym("n"), 8n]],
              [sym("ones"), sym("i64"), 72340172838076673n],
              [sym("highs"), sym("i64"), -9187201950435737472n],
              [sym("pat"), sym("i64"), [sym("*"), sym("target"), sym("ones")]]
            ],
            [
              sym("while"),
              [sym("<="), sym("i"), sym("last")],
              [
                sym("let*"),
                [
                  [sym("x"), sym("i64"), [sym("bit-xor"), [sym("load-u64"), sym("bytes"), sym("i")], sym("pat")]],
                  [
                    sym("hit"),
                    sym("i64"),
                    [
                      sym("bit-and"),
                      [sym("bit-and"), [sym("-"), sym("x"), sym("ones")], [sym("bit-xor"), sym("x"), -1n]],
                      sym("highs")
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("hit"), 0n],
                  [sym("return"), [sym("+"), sym("i"), [sym("shr"), [sym("ctz"), sym("hit")], 3n]]]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("if"),
            [sym("="), [sym("at"), sym("bytes"), sym("i")], sym("target")],
            [sym("return"), sym("i")]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("return"), -1n]
      ]
    ]
  );
}

/**
 * Part 1 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_b_i64_vecp` .. `rt_w1d_i64_vec_set_slow` (7 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_i64_vecp",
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
            sym("if"),
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              136n
            ],
            [sym("true")],
            [null]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_len",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n], 136n],
            [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("vp"), 8n], 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_i64_vec_make_slow",
      [[sym("n"), sym("i64")], [sym("init"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6n], 1n]]
      ],
      [
        sym("let*"),
        [
          [sym("iv"), sym("i64"), [sym("call"), "rt_w1d_val_to_i64", sym("init")]],
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 136n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
        [
          sym("tailcall"),
          "rt_w1x_fill64",
          [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
          sym("n"),
          sym("iv"),
          [sym("i64->val"), [sym("or"), sym("p"), 5n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_make",
      [[sym("n_v"), sym("val")], [sym("init"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wn"), sym("i64"), [sym("val->i64"), sym("n_v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wn"), 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3n]]],
          [sym("if"), [sym("u>"), sym("n"), 33554432n], [sym("tailcall"), "rt_w1d_err_vsz_val", 33554432n]],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("init")]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
              ],
              [sym("tailcall"), "rt_w1d_i64_vec_make_slow", sym("n"), sym("init")]
            ],
            [
              sym("let*"),
              [
                [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
                [sym("cur"), sym("i64"), [sym("hp-get")]],
                [sym("lim"), sym("i64"), [sym("hl-get")]],
                [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), sym("lim")]],
                [sym("tailcall"), "rt_w1d_i64_vec_make_slow", sym("n"), sym("init")]
              ],
              [sym("hp-set"), sym("nxt")],
              [
                sym("let"),
                [
                  [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                  [sym("iv"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 136n]],
                [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
                [
                  sym("if"),
                  [sym(">="), sym("n"), 24n],
                  [
                    sym("tailcall"),
                    "rt_w1x_fill64",
                    sym("dp"),
                    sym("n"),
                    sym("iv"),
                    [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("k"), sym("i64"), sym("n")]],
                  [
                    sym("while"),
                    [sym(">="), sym("k"), 8n],
                    [sym("store"), sym("i64"), sym("dp"), 0n, sym("iv")],
                    [sym("store"), sym("i64"), sym("dp"), 8n, sym("iv")],
                    [sym("store"), sym("i64"), sym("dp"), 16n, sym("iv")],
                    [sym("store"), sym("i64"), sym("dp"), 24n, sym("iv")],
                    [sym("store"), sym("i64"), sym("dp"), 32n, sym("iv")],
                    [sym("store"), sym("i64"), sym("dp"), 40n, sym("iv")],
                    [sym("store"), sym("i64"), sym("dp"), 48n, sym("iv")],
                    [sym("store"), sym("i64"), sym("dp"), 56n, sym("iv")],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64n]],
                    [sym("set!"), sym("k"), [sym("-"), sym("k"), 8n]]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("k"), 4n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), sym("dp"), 0n, sym("iv")],
                      [sym("store"), sym("i64"), sym("dp"), 8n, sym("iv")],
                      [sym("store"), sym("i64"), sym("dp"), 16n, sym("iv")],
                      [sym("store"), sym("i64"), sym("dp"), 24n, sym("iv")],
                      [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                      [sym("set!"), sym("k"), [sym("-"), sym("k"), 4n]]
                    ]
                  ],
                  [
                    sym("while"),
                    [sym(">"), sym("k"), 0n],
                    [sym("store"), sym("i64"), sym("dp"), 0n, sym("iv")],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8n]],
                    [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
                  ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_from_list",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("lst")], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", 1n]
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
          [
            sym("if"),
            [sym(">"), sym("n"), 33554432n],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("n"), 8n]]],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
            [sym("c2"), sym("val"), sym("lst")],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 136n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]]],
                [sym("el"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
                [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
                [sym("ev"), sym("i64"), [sym("call"), "rt_w1d_val_to_i64", sym("el")]]
              ],
              [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 16n, sym("ev")],
              [sym("set!"), sym("c2"), sym("tl")],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_ref",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("ptr"), [sym("i64->ptr"), sym("w")]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("ov"), -5n], 248n], 136n],
            [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
          ],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("ov"), 3n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("i"), sym("n")],
                [
                  sym("progn"),
                  [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                  [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("x"), sym("i64"), [sym("loadx"), sym("i64"), sym("ov"), sym("i"), 8n, 11n]],
                  [sym("sx"), sym("i64"), [sym("shl"), sym("x"), 3n]]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("sar"), sym("sx"), 3n], sym("x")],
                  [sym("ret"), [sym("fix-word"), sym("sx")]]
                ],
                [sym("tailcall"), "rt_w1d_i64_to_val", sym("x")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_i64_vec_set_slow",
      [[sym("v"), sym("val")], [sym("i"), sym("i64")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("n"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 8n]
          ],
          [sym("nv"), sym("i64"), [sym("call"), "rt_w1d_val_to_i64", sym("val_v")]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6n], 1n]]
        ],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("p"), 8n]],
            [sym("i64->ptr"), [sym("+"), sym("ov"), 8n]],
            [sym("-"), sym("totb"), 8n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("p")],
            0n,
            [sym("or"), [sym("shl"), sym("totb"), 8n], 136n]
          ],
          [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 16n, sym("nv")],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ]
  ];
}

/**
 * Part 2 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_b_i64_vec_set` .. `rt_b_i64_vec_sum` (5 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_i64_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 136n],
            [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
          ],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("i"), sym("n")],
                [
                  sym("progn"),
                  [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                  [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                ]
              ],
              [
                sym("let"),
                [[sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), [sym("and"), sym("wv"), 7n], 0n],
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
                      [sym("cur"), sym("i64"), [sym("hp-get")]],
                      [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("u>="), sym("nxt"), sym("cur")], [sym("u<="), sym("nxt"), [sym("hl-get")]]],
                      [
                        sym("progn"),
                        [sym("hp-set"), sym("nxt")],
                        [
                          sym("memcpy"),
                          [sym("i64->ptr"), [sym("+"), sym("cur"), 8n]],
                          [sym("i64->ptr"), [sym("+"), sym("ov"), 8n]],
                          [sym("-"), sym("totb"), 8n]
                        ],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("cur")],
                          0n,
                          [sym("or"), [sym("shl"), sym("totb"), 8n], 136n]
                        ],
                        [
                          sym("storex"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("cur")],
                          sym("i"),
                          8n,
                          16n,
                          [sym("sar"), sym("wv"), 3n]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
                      ]
                    ]
                  ]
                ],
                [sym("tailcall"), "rt_w1d_i64_vec_set_slow", sym("v"), sym("i"), sym("val_v")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_i64_vec_set_slow",
      [[sym("v"), sym("val")], [sym("i"), sym("i64")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("nv"), sym("i64"), [sym("call"), "rt_w1d_val_to_i64", sym("val_v")]]],
        [
          sym("storex"),
          sym("i64"),
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
          sym("i"),
          8n,
          16n,
          sym("nv")
        ],
        [sym("ret"), sym("v")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_i64_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_b_i64_vec_set", sym("v"), sym("idx"), sym("val_v")]
      ],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 136n],
            [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
          ],
          [
            sym("let*"),
            [
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
              [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
              [sym("lo"), sym("i64"), [sym("select"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("u<"), sym("ov"), sym("lo")], [sym("u>="), sym("ov"), sym("ne")]],
                [
                  sym("or"),
                  [sym("!="), sym("ab"), 0n],
                  [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
                  [
                    sym("and"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 0n],
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 3n]
                  ],
                  [sym("u<"), sym("ov"), [sym("tc-load"), sym("old-start")]],
                  [sym("u>="), sym("ov"), [sym("tc-load"), sym("old-bump")]]
                ]
              ],
              [sym("tailcall"), "rt_b_i64_vec_set", sym("v"), sym("idx"), sym("val_v")]
            ],
            [
              sym("let"),
              [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
              [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
              [
                sym("let"),
                [
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
                  [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
                ],
                [
                  sym("if"),
                  [sym("u>="), sym("i"), sym("n")],
                  [
                    sym("progn"),
                    [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                    [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("wv"), 7n], 0n],
                    [
                      sym("progn"),
                      [
                        sym("storex"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("ov")],
                        sym("i"),
                        8n,
                        16n,
                        [sym("sar"), sym("wv"), 3n]
                      ],
                      [sym("ret"), sym("v")]
                    ]
                  ],
                  [sym("tailcall"), "rt_w1d_fbip_i64_vec_set_slow", sym("v"), sym("i"), sym("val_v")]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_i64_sum_lanes",
      [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("and"),
              [sym(">="), sym("n"), 8n],
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                0n
              ]
            ],
            [sym("tailcall"), "rt_w1x_i64_sum_avx", sym("p"), sym("n")]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("k"), sym("i64"), [sym("shr"), sym("n"), 2n]],
          [sym("sh"), sym("i64"), 0n],
          [sym("sl"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym(">"), sym("k"), 0n],
          [
            sym("set!"),
            sym("sl"),
            [
              sym("+"),
              sym("sl"),
              [
                sym("+"),
                [
                  sym("+"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 0n]],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 8n]]
                ],
                [
                  sym("+"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 16n]],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 24n]]
                ]
              ]
            ]
          ],
          [
            sym("set!"),
            sym("sh"),
            [
              sym("+"),
              sym("sh"),
              [
                sym("+"),
                [
                  sym("+"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 4n]],
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 12n]]
                ],
                [
                  sym("+"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 20n]],
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 28n]]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 32n]],
          [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
        ],
        [sym("set!"), sym("k"), [sym("and"), sym("n"), 3n]],
        [
          sym("while"),
          [sym(">"), sym("k"), 0n],
          [
            sym("set!"),
            sym("sl"),
            [sym("+"), sym("sl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 0n]]]
          ],
          [
            sym("set!"),
            sym("sh"),
            [sym("+"), sym("sh"), [sym("sext"), sym("i64"), [sym("load"), sym("i32"), sym("c"), 4n]]]
          ],
          [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 8n]],
          [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
        ],
        [
          sym("let*"),
          [
            [sym("l1"), sym("i64"), [sym("shl"), sym("sh"), 32n]],
            [sym("lo"), sym("i64"), [sym("+"), sym("l1"), sym("sl")]],
            [
              sym("hi"),
              sym("i64"),
              [sym("+"), [sym("sar"), sym("sh"), 32n], [sym("if"), [sym("u<"), sym("lo"), sym("l1")], 1n, 0n]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("hi"), [sym("sar"), sym("lo"), 63n]],
            [
              sym("let"),
              [[sym("sx"), sym("i64"), [sym("shl"), sym("lo"), 3n]]],
              [
                sym("if"),
                [sym("=="), [sym("sar"), sym("sx"), 3n], sym("lo")],
                [sym("ret"), [sym("fix-word"), sym("sx")]]
              ]
            ]
          ],
          [sym("tailcall"), "rt_w1d_i128_to_val", sym("lo"), sym("hi")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_i64_vec_sum_sb",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("n"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], 3n]
          ]
        ],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("n"), 1n]],
        [sym("tailcall"), "rt_w1d_i64_sum_lanes", [sym("+"), [sym("val->i64"), sym("v")], 11n], sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_sum",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 248n], 136n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("w")]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("tailcall"), "rt_w1d_i64_vec_sum_sb", sym("v")]
        ],
        [
          sym("tailcall"),
          "rt_w1d_i64_sum_lanes",
          [sym("+"), sym("w"), 11n],
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n]
        ]
      ]
    ]
  ];
}

/**
 * Part 3 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_b_f64_vecp` .. `rt_w1d_fbip_f64_vec_set_slow` (7 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_f64_vecp",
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
            sym("if"),
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              56n
            ],
            [sym("true")],
            [null]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_len",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n], 56n],
            [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("vp"), 8n], 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_from_list",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("lst")], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", 1n]
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
          [
            sym("if"),
            [sym(">"), sym("n"), 33554432n],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("n"), 8n]]],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
            [sym("c2"), sym("val"), sym("lst")],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]]],
                [sym("el"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
                [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
                [sym("fv"), sym("f64"), [sym("call"), "rt_w1d_val_to_f64", sym("el")]]
              ],
              [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 16n, sym("fv")],
              [sym("set!"), sym("c2"), sym("tl")],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_ref",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("ptr"), [sym("i64->ptr"), sym("w")]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("ov"), -5n], 248n], 56n],
            [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
          ],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("ov"), 3n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("i"), sym("n")],
                [
                  sym("progn"),
                  [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                  [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                ]
              ],
              [sym("tailcall"), "rt_f64_box", [sym("loadx"), sym("f64"), sym("ov"), sym("i"), 8n, 11n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f64_vec_set_slow",
      [[sym("v"), sym("val")], [sym("i"), sym("i64")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("n"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 8n]
          ],
          [sym("fv"), sym("f64"), [sym("call"), "rt_w1d_val_to_f64", sym("val_v")]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6n], 1n]]
        ],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("p"), 8n]],
            [sym("i64->ptr"), [sym("+"), sym("ov"), 8n]],
            [sym("-"), sym("totb"), 8n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("p")],
            0n,
            [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]
          ],
          [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 16n, sym("fv")],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 56n],
            [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
          ],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("i"), sym("n")],
                [
                  sym("progn"),
                  [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                  [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                [
                  sym("let*"),
                  [
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("wv"), 7n]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("tg"), 0n],
                      [
                        sym("and"),
                        [sym("=="), sym("tg"), 5n],
                        [
                          sym("=="),
                          [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 0n], 248n],
                          216n
                        ]
                      ]
                    ],
                    [
                      sym("let*"),
                      [
                        [
                          sym("fv"),
                          sym("f64"),
                          [
                            sym("if"),
                            [sym("=="), sym("tg"), 0n],
                            [sym("i64->f64"), [sym("sar"), sym("wv"), 3n]],
                            [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 8n]
                          ]
                        ],
                        [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
                        [sym("cur"), sym("i64"), [sym("hp-get")]],
                        [sym("lim"), sym("i64"), [sym("hl-get")]],
                        [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("nxt"), sym("cur")], [sym("u<="), sym("nxt"), sym("lim")]],
                        [
                          sym("progn"),
                          [sym("hp-set"), sym("nxt")],
                          [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("cur"), 8n]],
                            [sym("i64->ptr"), [sym("+"), sym("ov"), 8n]],
                            [sym("-"), sym("totb"), 8n]
                          ],
                          [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("cur")],
                            0n,
                            [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]
                          ],
                          [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("cur")], sym("i"), 8n, 16n, sym("fv")],
                          [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("tailcall"), "rt_w1d_f64_vec_set_slow", sym("v"), sym("i"), sym("val_v")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_f64_vec_set_slow",
      [[sym("v"), sym("val")], [sym("i"), sym("i64")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("fv"), sym("f64"), [sym("call"), "rt_w1d_val_to_f64", sym("val_v")]]],
        [
          sym("storex"),
          sym("f64"),
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
          sym("i"),
          8n,
          16n,
          sym("fv")
        ],
        [sym("ret"), sym("v")]
      ]
    ]
  ];
}

/**
 * Part 4 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_fbip_f64_vec_set`, verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_fbip_f64_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_b_f64_vec_set", sym("v"), sym("idx"), sym("val_v")]
      ],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 56n],
            [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("w")]
          ],
          [
            sym("let*"),
            [
              [sym("oh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n]],
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
              [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
              [sym("lo"), sym("i64"), [sym("select"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("u<"), sym("ov"), sym("lo")], [sym("u>="), sym("ov"), sym("ne")]],
                [
                  sym("or"),
                  [sym("!="), sym("ab"), 0n],
                  [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
                  [
                    sym("and"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 0n],
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 3n]
                  ],
                  [
                    sym("and"),
                    [
                      sym("or"),
                      [sym("u<"), sym("ov"), [sym("tc-load"), sym("old-start")]],
                      [sym("u>="), sym("ov"), [sym("tc-load"), sym("old-bump")]]
                    ],
                    [
                      sym("not"),
                      [
                        sym("and"),
                        [sym("=="), [sym("and"), sym("ov"), 4095n], 16n],
                        [sym("!="), [sym("and"), sym("oh"), 4n], 0n],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ov")], -8n], 1n],
                        [
                          sym("=="),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ov"), [sym("shr"), sym("oh"), 8n]]], 0n],
                          0n
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("tailcall"), "rt_b_f64_vec_set", sym("v"), sym("idx"), sym("val_v")]
            ],
            [
              sym("let"),
              [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
              [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
              [
                sym("let"),
                [
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
                  [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
                ],
                [
                  sym("if"),
                  [sym("u>="), sym("i"), sym("n")],
                  [
                    sym("progn"),
                    [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                    [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]],
                    [sym("tg"), sym("i64"), [sym("and"), sym("wv"), 7n]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), sym("tg"), 5n],
                      [
                        sym("=="),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 0n], 248n],
                        216n
                      ]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("storex"),
                        sym("f64"),
                        [sym("i64->ptr"), sym("ov")],
                        sym("i"),
                        8n,
                        16n,
                        [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 8n]
                      ],
                      [sym("ret"), sym("v")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("tg"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("storex"),
                        sym("f64"),
                        [sym("i64->ptr"), sym("ov")],
                        sym("i"),
                        8n,
                        16n,
                        [sym("i64->f64"), [sym("sar"), sym("wv"), 3n]]
                      ],
                      [sym("ret"), sym("v")]
                    ]
                  ],
                  [sym("tailcall"), "rt_w1d_fbip_f64_vec_set_slow", sym("v"), sym("i"), sym("val_v")]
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
 * Part 5 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_w1d_f64_sum_chunk`, verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f64_sum_chunk",
      [
        [sym("v"), sym("val")],
        [sym("start"), sym("i64")],
        [sym("m"), sym("i64")],
        [sym("has_avx"), sym("i64")]
      ],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("let"),
            [
              [
                sym("cur"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5n], 16n],
                    [sym("shl"), sym("start"), 3n]
                  ]
                ]
              ],
              [
                sym("avx"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("avx"), 0n], [sym(">="), sym("m"), 4n]],
              [sym("tailcall"), "rt_w1x_f64_sum_avx", sym("cur"), sym("m")]
            ],
            [sym("tailcall"), "rt_w1x_f64_sum_sse", sym("cur"), sym("m")]
          ]
        ],
        [
          sym("aarch64"),
          [
            sym("let"),
            [
              [
                sym("cur"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5n], 16n],
                    [sym("shl"), sym("start"), 3n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("has_avx"), 0n], [sym("<"), sym("m"), 4n]],
              [sym("tailcall"), "rt_w1x_f64_sum_sse", sym("cur"), sym("m")]
            ],
            [sym("tailcall"), "rt_w1x_f64_sum_avx", sym("cur"), sym("m")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("cur"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5n], 16n],
                    [sym("shl"), sym("start"), 3n]
                  ]
                ]
              ],
              [sym("k"), sym("i64"), 0n],
              [sym("res"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("has_avx"), 0n], [sym(">="), sym("m"), 4n]],
              [
                sym("let"),
                [
                  [sym("y00"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y01"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y02"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y03"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y10"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y11"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y12"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y13"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y20"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y21"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y22"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y23"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y30"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y31"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y32"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y33"), sym("f64"), [sym("f"), 0.0]],
                  [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("lim16")],
                  [sym("set!"), sym("y00"), [sym("fadd"), sym("y00"), [sym("load"), sym("f64"), sym("cur"), 0n]]],
                  [sym("set!"), sym("y01"), [sym("fadd"), sym("y01"), [sym("load"), sym("f64"), sym("cur"), 8n]]],
                  [sym("set!"), sym("y02"), [sym("fadd"), sym("y02"), [sym("load"), sym("f64"), sym("cur"), 16n]]],
                  [sym("set!"), sym("y03"), [sym("fadd"), sym("y03"), [sym("load"), sym("f64"), sym("cur"), 24n]]],
                  [sym("set!"), sym("y10"), [sym("fadd"), sym("y10"), [sym("load"), sym("f64"), sym("cur"), 32n]]],
                  [sym("set!"), sym("y11"), [sym("fadd"), sym("y11"), [sym("load"), sym("f64"), sym("cur"), 40n]]],
                  [sym("set!"), sym("y12"), [sym("fadd"), sym("y12"), [sym("load"), sym("f64"), sym("cur"), 48n]]],
                  [sym("set!"), sym("y13"), [sym("fadd"), sym("y13"), [sym("load"), sym("f64"), sym("cur"), 56n]]],
                  [sym("set!"), sym("y20"), [sym("fadd"), sym("y20"), [sym("load"), sym("f64"), sym("cur"), 64n]]],
                  [sym("set!"), sym("y21"), [sym("fadd"), sym("y21"), [sym("load"), sym("f64"), sym("cur"), 72n]]],
                  [sym("set!"), sym("y22"), [sym("fadd"), sym("y22"), [sym("load"), sym("f64"), sym("cur"), 80n]]],
                  [sym("set!"), sym("y23"), [sym("fadd"), sym("y23"), [sym("load"), sym("f64"), sym("cur"), 88n]]],
                  [sym("set!"), sym("y30"), [sym("fadd"), sym("y30"), [sym("load"), sym("f64"), sym("cur"), 96n]]],
                  [sym("set!"), sym("y31"), [sym("fadd"), sym("y31"), [sym("load"), sym("f64"), sym("cur"), 104n]]],
                  [sym("set!"), sym("y32"), [sym("fadd"), sym("y32"), [sym("load"), sym("f64"), sym("cur"), 112n]]],
                  [sym("set!"), sym("y33"), [sym("fadd"), sym("y33"), [sym("load"), sym("f64"), sym("cur"), 120n]]],
                  [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 128n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
                ],
                [sym("set!"), sym("y00"), [sym("fadd"), sym("y00"), sym("y10")]],
                [sym("set!"), sym("y01"), [sym("fadd"), sym("y01"), sym("y11")]],
                [sym("set!"), sym("y02"), [sym("fadd"), sym("y02"), sym("y12")]],
                [sym("set!"), sym("y03"), [sym("fadd"), sym("y03"), sym("y13")]],
                [sym("set!"), sym("y20"), [sym("fadd"), sym("y20"), sym("y30")]],
                [sym("set!"), sym("y21"), [sym("fadd"), sym("y21"), sym("y31")]],
                [sym("set!"), sym("y22"), [sym("fadd"), sym("y22"), sym("y32")]],
                [sym("set!"), sym("y23"), [sym("fadd"), sym("y23"), sym("y33")]],
                [sym("set!"), sym("y00"), [sym("fadd"), sym("y00"), sym("y20")]],
                [sym("set!"), sym("y01"), [sym("fadd"), sym("y01"), sym("y21")]],
                [sym("set!"), sym("y02"), [sym("fadd"), sym("y02"), sym("y22")]],
                [sym("set!"), sym("y03"), [sym("fadd"), sym("y03"), sym("y23")]],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("k"), 4n], sym("m")],
                  [sym("set!"), sym("y00"), [sym("fadd"), sym("y00"), [sym("load"), sym("f64"), sym("cur"), 0n]]],
                  [sym("set!"), sym("y01"), [sym("fadd"), sym("y01"), [sym("load"), sym("f64"), sym("cur"), 8n]]],
                  [sym("set!"), sym("y02"), [sym("fadd"), sym("y02"), [sym("load"), sym("f64"), sym("cur"), 16n]]],
                  [sym("set!"), sym("y03"), [sym("fadd"), sym("y03"), [sym("load"), sym("f64"), sym("cur"), 24n]]],
                  [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 32n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 4n]]
                ],
                [
                  sym("let"),
                  [
                    [sym("x0"), sym("f64"), [sym("fadd"), sym("y00"), sym("y02")]],
                    [sym("x1"), sym("f64"), [sym("fadd"), sym("y01"), sym("y03")]]
                  ],
                  [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("k"), 2n], sym("m")],
                    [sym("set!"), sym("x0"), [sym("fadd"), sym("x0"), [sym("load"), sym("f64"), sym("cur"), 0n]]],
                    [sym("set!"), sym("x1"), [sym("fadd"), sym("x1"), [sym("load"), sym("f64"), sym("cur"), 8n]]],
                    [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 16n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 2n]]
                  ],
                  [sym("set!"), sym("res"), [sym("fadd"), sym("x0"), sym("x1")]],
                  [
                    sym("if"),
                    [sym("<"), sym("k"), sym("m")],
                    [sym("set!"), sym("res"), [sym("fadd"), sym("res"), [sym("load"), sym("f64"), sym("cur"), 0n]]]
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("x00"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x01"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x10"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x11"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x20"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x21"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x30"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x31"), sym("f64"), [sym("f"), 0.0]],
                  [sym("lim8"), sym("i64"), [sym("and"), sym("m"), -8n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("lim8")],
                  [sym("set!"), sym("x00"), [sym("fadd"), sym("x00"), [sym("load"), sym("f64"), sym("cur"), 0n]]],
                  [sym("set!"), sym("x01"), [sym("fadd"), sym("x01"), [sym("load"), sym("f64"), sym("cur"), 8n]]],
                  [sym("set!"), sym("x10"), [sym("fadd"), sym("x10"), [sym("load"), sym("f64"), sym("cur"), 16n]]],
                  [sym("set!"), sym("x11"), [sym("fadd"), sym("x11"), [sym("load"), sym("f64"), sym("cur"), 24n]]],
                  [sym("set!"), sym("x20"), [sym("fadd"), sym("x20"), [sym("load"), sym("f64"), sym("cur"), 32n]]],
                  [sym("set!"), sym("x21"), [sym("fadd"), sym("x21"), [sym("load"), sym("f64"), sym("cur"), 40n]]],
                  [sym("set!"), sym("x30"), [sym("fadd"), sym("x30"), [sym("load"), sym("f64"), sym("cur"), 48n]]],
                  [sym("set!"), sym("x31"), [sym("fadd"), sym("x31"), [sym("load"), sym("f64"), sym("cur"), 56n]]],
                  [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 64n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                ],
                [sym("set!"), sym("x00"), [sym("fadd"), sym("x00"), sym("x10")]],
                [sym("set!"), sym("x01"), [sym("fadd"), sym("x01"), sym("x11")]],
                [sym("set!"), sym("x20"), [sym("fadd"), sym("x20"), sym("x30")]],
                [sym("set!"), sym("x21"), [sym("fadd"), sym("x21"), sym("x31")]],
                [sym("set!"), sym("x00"), [sym("fadd"), sym("x00"), sym("x20")]],
                [sym("set!"), sym("x01"), [sym("fadd"), sym("x01"), sym("x21")]],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("k"), 2n], sym("m")],
                  [sym("set!"), sym("x00"), [sym("fadd"), sym("x00"), [sym("load"), sym("f64"), sym("cur"), 0n]]],
                  [sym("set!"), sym("x01"), [sym("fadd"), sym("x01"), [sym("load"), sym("f64"), sym("cur"), 8n]]],
                  [sym("set!"), sym("cur"), [sym("ptr+"), sym("cur"), 16n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 2n]]
                ],
                [sym("set!"), sym("res"), [sym("fadd"), sym("x00"), sym("x01")]],
                [
                  sym("if"),
                  [sym("<"), sym("k"), sym("m")],
                  [sym("set!"), sym("res"), [sym("fadd"), sym("res"), [sym("load"), sym("f64"), sym("cur"), 0n]]]
                ]
              ]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 6 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_w1d_f64_dot_chunk` .. `rt_b_f64_vec_sum` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f64_dot_chunk",
      [
        [sym("a"), sym("val")],
        [sym("b"), sym("val")],
        [sym("start"), sym("i64")],
        [sym("m"), sym("i64")],
        [sym("has_avx"), sym("i64")]
      ],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("let"),
            [
              [
                sym("ca"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("a")], 5n], 16n],
                    [sym("shl"), sym("start"), 3n]
                  ]
                ]
              ],
              [
                sym("cb"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("b")], 5n], 16n],
                    [sym("shl"), sym("start"), 3n]
                  ]
                ]
              ],
              [
                sym("avx"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("avx"), 0n],
              [
                sym("if"),
                [sym(">="), sym("m"), 4n],
                [sym("tailcall"), "rt_w1x_f64_dot_avx", sym("ca"), sym("cb"), sym("m")]
              ]
            ],
            [sym("tailcall"), "rt_w1x_f64_dot_sse", sym("ca"), sym("cb"), sym("m")]
          ]
        ],
        [
          sym("aarch64"),
          [
            sym("let"),
            [
              [
                sym("ca"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("a")], 5n], 16n],
                    [sym("shl"), sym("start"), 3n]
                  ]
                ]
              ],
              [
                sym("cb"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("b")], 5n], 16n],
                    [sym("shl"), sym("start"), 3n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("has_avx"), 0n], [sym("<"), sym("m"), 4n]],
              [sym("tailcall"), "rt_w1x_f64_dot_sse", sym("ca"), sym("cb"), sym("m")]
            ],
            [sym("tailcall"), "rt_w1x_f64_dot_avx", sym("ca"), sym("cb"), sym("m")]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("ca"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("a")], 5n], 16n],
                    [sym("shl"), sym("start"), 3n]
                  ]
                ]
              ],
              [
                sym("cb"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("b")], 5n], 16n],
                    [sym("shl"), sym("start"), 3n]
                  ]
                ]
              ],
              [sym("k"), sym("i64"), 0n],
              [sym("res"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("has_avx"), 0n], [sym(">="), sym("m"), 4n]],
              [
                sym("let"),
                [
                  [sym("y00"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y01"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y02"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y03"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y10"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y11"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y12"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y13"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y20"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y21"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y22"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y23"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y30"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y31"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y32"), sym("f64"), [sym("f"), 0.0]],
                  [sym("y33"), sym("f64"), [sym("f"), 0.0]],
                  [sym("lim16"), sym("i64"), [sym("and"), sym("m"), -16n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("lim16")],
                  [
                    sym("set!"),
                    sym("y00"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 0n],
                      [sym("load"), sym("f64"), sym("cb"), 0n],
                      sym("y00")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y01"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 8n],
                      [sym("load"), sym("f64"), sym("cb"), 8n],
                      sym("y01")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y02"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 16n],
                      [sym("load"), sym("f64"), sym("cb"), 16n],
                      sym("y02")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y03"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 24n],
                      [sym("load"), sym("f64"), sym("cb"), 24n],
                      sym("y03")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y10"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 32n],
                      [sym("load"), sym("f64"), sym("cb"), 32n],
                      sym("y10")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y11"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 40n],
                      [sym("load"), sym("f64"), sym("cb"), 40n],
                      sym("y11")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y12"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 48n],
                      [sym("load"), sym("f64"), sym("cb"), 48n],
                      sym("y12")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y13"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 56n],
                      [sym("load"), sym("f64"), sym("cb"), 56n],
                      sym("y13")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y20"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 64n],
                      [sym("load"), sym("f64"), sym("cb"), 64n],
                      sym("y20")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y21"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 72n],
                      [sym("load"), sym("f64"), sym("cb"), 72n],
                      sym("y21")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y22"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 80n],
                      [sym("load"), sym("f64"), sym("cb"), 80n],
                      sym("y22")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y23"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 88n],
                      [sym("load"), sym("f64"), sym("cb"), 88n],
                      sym("y23")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y30"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 96n],
                      [sym("load"), sym("f64"), sym("cb"), 96n],
                      sym("y30")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y31"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 104n],
                      [sym("load"), sym("f64"), sym("cb"), 104n],
                      sym("y31")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y32"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 112n],
                      [sym("load"), sym("f64"), sym("cb"), 112n],
                      sym("y32")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y33"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 120n],
                      [sym("load"), sym("f64"), sym("cb"), 120n],
                      sym("y33")
                    ]
                  ],
                  [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 128n]],
                  [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 128n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
                ],
                [sym("set!"), sym("y00"), [sym("fadd"), sym("y00"), sym("y10")]],
                [sym("set!"), sym("y01"), [sym("fadd"), sym("y01"), sym("y11")]],
                [sym("set!"), sym("y02"), [sym("fadd"), sym("y02"), sym("y12")]],
                [sym("set!"), sym("y03"), [sym("fadd"), sym("y03"), sym("y13")]],
                [sym("set!"), sym("y20"), [sym("fadd"), sym("y20"), sym("y30")]],
                [sym("set!"), sym("y21"), [sym("fadd"), sym("y21"), sym("y31")]],
                [sym("set!"), sym("y22"), [sym("fadd"), sym("y22"), sym("y32")]],
                [sym("set!"), sym("y23"), [sym("fadd"), sym("y23"), sym("y33")]],
                [sym("set!"), sym("y00"), [sym("fadd"), sym("y00"), sym("y20")]],
                [sym("set!"), sym("y01"), [sym("fadd"), sym("y01"), sym("y21")]],
                [sym("set!"), sym("y02"), [sym("fadd"), sym("y02"), sym("y22")]],
                [sym("set!"), sym("y03"), [sym("fadd"), sym("y03"), sym("y23")]],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("k"), 4n], sym("m")],
                  [
                    sym("set!"),
                    sym("y00"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 0n],
                      [sym("load"), sym("f64"), sym("cb"), 0n],
                      sym("y00")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y01"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 8n],
                      [sym("load"), sym("f64"), sym("cb"), 8n],
                      sym("y01")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y02"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 16n],
                      [sym("load"), sym("f64"), sym("cb"), 16n],
                      sym("y02")
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("y03"),
                    [
                      sym("fma"),
                      [sym("load"), sym("f64"), sym("ca"), 24n],
                      [sym("load"), sym("f64"), sym("cb"), 24n],
                      sym("y03")
                    ]
                  ],
                  [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 32n]],
                  [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 32n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 4n]]
                ],
                [
                  sym("let"),
                  [
                    [sym("x0"), sym("f64"), [sym("fadd"), sym("y00"), sym("y02")]],
                    [sym("x1"), sym("f64"), [sym("fadd"), sym("y01"), sym("y03")]]
                  ],
                  [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("k"), 2n], sym("m")],
                    [
                      sym("set!"),
                      sym("x0"),
                      [
                        sym("fadd"),
                        sym("x0"),
                        [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0n], [sym("load"), sym("f64"), sym("cb"), 0n]]
                      ]
                    ],
                    [
                      sym("set!"),
                      sym("x1"),
                      [
                        sym("fadd"),
                        sym("x1"),
                        [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 8n], [sym("load"), sym("f64"), sym("cb"), 8n]]
                      ]
                    ],
                    [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16n]],
                    [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16n]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 2n]]
                  ],
                  [sym("set!"), sym("res"), [sym("fadd"), sym("x0"), sym("x1")]],
                  [
                    sym("if"),
                    [sym("<"), sym("k"), sym("m")],
                    [
                      sym("set!"),
                      sym("res"),
                      [
                        sym("fadd"),
                        sym("res"),
                        [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0n], [sym("load"), sym("f64"), sym("cb"), 0n]]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("x00"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x01"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x10"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x11"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x20"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x21"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x30"), sym("f64"), [sym("f"), 0.0]],
                  [sym("x31"), sym("f64"), [sym("f"), 0.0]],
                  [sym("lim8"), sym("i64"), [sym("and"), sym("m"), -8n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("lim8")],
                  [
                    sym("set!"),
                    sym("x00"),
                    [
                      sym("fadd"),
                      sym("x00"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0n], [sym("load"), sym("f64"), sym("cb"), 0n]]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("x01"),
                    [
                      sym("fadd"),
                      sym("x01"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 8n], [sym("load"), sym("f64"), sym("cb"), 8n]]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("x10"),
                    [
                      sym("fadd"),
                      sym("x10"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 16n], [sym("load"), sym("f64"), sym("cb"), 16n]]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("x11"),
                    [
                      sym("fadd"),
                      sym("x11"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 24n], [sym("load"), sym("f64"), sym("cb"), 24n]]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("x20"),
                    [
                      sym("fadd"),
                      sym("x20"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 32n], [sym("load"), sym("f64"), sym("cb"), 32n]]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("x21"),
                    [
                      sym("fadd"),
                      sym("x21"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 40n], [sym("load"), sym("f64"), sym("cb"), 40n]]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("x30"),
                    [
                      sym("fadd"),
                      sym("x30"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 48n], [sym("load"), sym("f64"), sym("cb"), 48n]]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("x31"),
                    [
                      sym("fadd"),
                      sym("x31"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 56n], [sym("load"), sym("f64"), sym("cb"), 56n]]
                    ]
                  ],
                  [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 64n]],
                  [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 64n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                ],
                [sym("set!"), sym("x00"), [sym("fadd"), sym("x00"), sym("x10")]],
                [sym("set!"), sym("x01"), [sym("fadd"), sym("x01"), sym("x11")]],
                [sym("set!"), sym("x20"), [sym("fadd"), sym("x20"), sym("x30")]],
                [sym("set!"), sym("x21"), [sym("fadd"), sym("x21"), sym("x31")]],
                [sym("set!"), sym("x00"), [sym("fadd"), sym("x00"), sym("x20")]],
                [sym("set!"), sym("x01"), [sym("fadd"), sym("x01"), sym("x21")]],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("k"), 2n], sym("m")],
                  [
                    sym("set!"),
                    sym("x00"),
                    [
                      sym("fadd"),
                      sym("x00"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0n], [sym("load"), sym("f64"), sym("cb"), 0n]]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("x01"),
                    [
                      sym("fadd"),
                      sym("x01"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 8n], [sym("load"), sym("f64"), sym("cb"), 8n]]
                    ]
                  ],
                  [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 16n]],
                  [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 16n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 2n]]
                ],
                [sym("set!"), sym("res"), [sym("fadd"), sym("x00"), sym("x01")]],
                [
                  sym("if"),
                  [sym("<"), sym("k"), sym("m")],
                  [
                    sym("set!"),
                    sym("res"),
                    [
                      sym("fadd"),
                      sym("res"),
                      [sym("fmul"), [sym("load"), sym("f64"), sym("ca"), 0n], [sym("load"), sym("f64"), sym("cb"), 0n]]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_sum",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("s"), sym("f64"), [sym("call"), "rt_b_f64_vec_sum_u", sym("v")]]],
        [sym("tailcall"), "rt_f64_box", sym("s")]
      ]
    ]
  ];
}

/**
 * Part 7 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_w1d_f64_add_lanes` .. `rt_b_f64_vec_mul` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f64_add_lanes",
      [
        [sym("dp"), sym("i64")],
        [sym("pa"), sym("i64")],
        [sym("pb"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("res"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ],
            [sym("tailcall"), "rt_w1x_f64_add_sse", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
          ],
          [sym("tailcall"), "rt_w1x_f64_add_avx", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
        ],
        [
          sym("aarch64"),
          [sym("tailcall"), "rt_w1x_f64_add_sse", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
              [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
              [sym("y"), sym("ptr"), [sym("i64->ptr"), sym("pb")]],
              [sym("k"), sym("i64"), [sym("shr"), sym("n"), 2n]]
            ],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                0n,
                [sym("fadd"), [sym("load"), sym("f64"), sym("x"), 0n], [sym("load"), sym("f64"), sym("y"), 0n]]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                8n,
                [sym("fadd"), [sym("load"), sym("f64"), sym("x"), 8n], [sym("load"), sym("f64"), sym("y"), 8n]]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                16n,
                [sym("fadd"), [sym("load"), sym("f64"), sym("x"), 16n], [sym("load"), sym("f64"), sym("y"), 16n]]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                24n,
                [sym("fadd"), [sym("load"), sym("f64"), sym("x"), 24n], [sym("load"), sym("f64"), sym("y"), 24n]]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 32n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 32n]],
              [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 32n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("set!"), sym("k"), [sym("and"), sym("n"), 3n]],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                0n,
                [sym("fadd"), [sym("load"), sym("f64"), sym("x"), 0n], [sym("load"), sym("f64"), sym("y"), 0n]]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 8n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 8n]],
              [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 8n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f64_ew_slow",
      [
        [sym("a"), sym("val")],
        [sym("b"), sym("val")],
        [sym("na"), sym("i64")],
        [sym("is_mul"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("na"), 1n]]
      ],
      [
        sym("let*"),
        [
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("na"), 3n]]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("na")],
        [
          sym("if"),
          [sym("=="), sym("is_mul"), 0n],
          [
            sym("tailcall"),
            "rt_w1d_f64_add_lanes",
            [sym("+"), sym("p"), 16n],
            [sym("+"), [sym("val->i64"), sym("a")], 11n],
            [sym("+"), [sym("val->i64"), sym("b")], 11n],
            sym("na"),
            [sym("i64->val"), [sym("or"), sym("p"), 5n]]
          ],
          [
            sym("tailcall"),
            "rt_w1d_f64_mul_lanes",
            [sym("+"), sym("p"), 16n],
            [sym("+"), [sym("val->i64"), sym("a")], 11n],
            [sym("+"), [sym("val->i64"), sym("b")], 11n],
            sym("na"),
            [sym("i64->val"), [sym("or"), sym("p"), 5n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_add",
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
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5n], 248n], 56n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wa")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5n], 248n], 56n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wb")]
        ],
        [
          sym("let"),
          [[sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3n]]],
          [
            sym("if"),
            [sym("!="), sym("na"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3n]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("tailcall"), "rt_w1d_f64_ew_slow", sym("a"), sym("b"), sym("na"), 0n]
          ],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("na"), 3n]]],
              [sym("cur"), sym("i64"), [sym("hp-get")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
              [sym("tailcall"), "rt_w1d_f64_ew_slow", sym("a"), sym("b"), sym("na"), 0n]
            ],
            [sym("hp-set"), sym("nxt")],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("cur")],
              0n,
              [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("na")],
            [
              sym("tailcall"),
              "rt_w1d_f64_add_lanes",
              [sym("+"), sym("cur"), 16n],
              [sym("+"), sym("wa"), 11n],
              [sym("+"), sym("wb"), 11n],
              sym("na"),
              [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f64_mul_lanes",
      [
        [sym("dp"), sym("i64")],
        [sym("pa"), sym("i64")],
        [sym("pb"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("res"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ],
            [sym("tailcall"), "rt_w1x_f64_mul_sse", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
          ],
          [sym("tailcall"), "rt_w1x_f64_mul_avx", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
        ],
        [
          sym("aarch64"),
          [sym("tailcall"), "rt_w1x_f64_mul_sse", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
              [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
              [sym("y"), sym("ptr"), [sym("i64->ptr"), sym("pb")]],
              [sym("k"), sym("i64"), [sym("shr"), sym("n"), 2n]]
            ],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                0n,
                [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0n], [sym("load"), sym("f64"), sym("y"), 0n]]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                8n,
                [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 8n], [sym("load"), sym("f64"), sym("y"), 8n]]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                16n,
                [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 16n], [sym("load"), sym("f64"), sym("y"), 16n]]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                24n,
                [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 24n], [sym("load"), sym("f64"), sym("y"), 24n]]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 32n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 32n]],
              [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 32n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("set!"), sym("k"), [sym("and"), sym("n"), 3n]],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                0n,
                [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0n], [sym("load"), sym("f64"), sym("y"), 0n]]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 8n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 8n]],
              [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 8n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_mul",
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
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5n], 248n], 56n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wa")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5n], 248n], 56n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wb")]
        ],
        [
          sym("let"),
          [[sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3n]]],
          [
            sym("if"),
            [sym("!="), sym("na"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3n]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("tailcall"), "rt_w1d_f64_ew_slow", sym("a"), sym("b"), sym("na"), 1n]
          ],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("na"), 3n]]],
              [sym("cur"), sym("i64"), [sym("hp-get")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
              [sym("tailcall"), "rt_w1d_f64_ew_slow", sym("a"), sym("b"), sym("na"), 1n]
            ],
            [sym("hp-set"), sym("nxt")],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("cur")],
              0n,
              [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("na")],
            [
              sym("tailcall"),
              "rt_w1d_f64_mul_lanes",
              [sym("+"), sym("cur"), 16n],
              [sym("+"), sym("wa"), 11n],
              [sym("+"), sym("wb"), 11n],
              sym("na"),
              [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 8 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_w1d_f64_scale_lanes` .. `rt_b_f64_vec_axpy` (5 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart08(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f64_scale_lanes",
      [[sym("dp"), sym("i64")], [sym("pv"), sym("i64")], [sym("n"), sym("i64")], [sym("sc"), sym("f64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ],
            [sym("tailcall"), "rt_w1x_f64_scale_sse", sym("dp"), sym("pv"), sym("n"), sym("sc")]
          ],
          [sym("tailcall"), "rt_w1x_f64_scale_avx", sym("dp"), sym("pv"), sym("n"), sym("sc")]
        ],
        [
          sym("aarch64"),
          [sym("tailcall"), "rt_w1x_f64_scale_sse", sym("dp"), sym("pv"), sym("n"), sym("sc")]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
              [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("pv")]],
              [sym("k"), sym("i64"), [sym("shr"), sym("n"), 2n]]
            ],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                0n,
                [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0n], sym("sc")]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                8n,
                [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 8n], sym("sc")]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                16n,
                [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 16n], sym("sc")]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                24n,
                [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 24n], sym("sc")]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 32n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 32n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("set!"), sym("k"), [sym("and"), sym("n"), 3n]],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                0n,
                [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0n], sym("sc")]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 8n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 8n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("ret")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_scale",
      [[sym("v"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]
        ],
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
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 0n], 248n],
              216n
            ]
          ],
          [sym("tailcall"), "rt_w1n_err_not_f64_val", sym("ws")]
        ],
        [
          sym("tailcall"),
          "rt_b_f64_vec_scale_u",
          sym("v"),
          [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 8n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_dot",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("s"), sym("f64"), [sym("call"), "rt_b_f64_vec_dot_u", sym("a"), sym("b")]]],
        [sym("tailcall"), "rt_f64_box", sym("s")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f64_axpy_lanes",
      [
        [sym("dp"), sym("i64")],
        [sym("px"), sym("i64")],
        [sym("py"), sym("i64")],
        [sym("nf"), sym("i64")],
        [sym("nu"), sym("i64")],
        [sym("sc"), sym("f64")],
        [sym("res"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ],
            [
              sym("if"),
              [sym(">"), sym("nf"), 0n],
              [
                sym("tailcall"),
                "rt_w1x_f64_axpy_avx",
                sym("dp"),
                sym("px"),
                sym("py"),
                sym("nf"),
                sym("nu"),
                sym("sc"),
                sym("res")
              ]
            ]
          ],
          [
            sym("tailcall"),
            "rt_w1x_f64_axpy_sse",
            sym("dp"),
            sym("px"),
            sym("py"),
            [sym("+"), [sym("shl"), sym("nf"), 2n], sym("nu")],
            sym("sc"),
            sym("res")
          ]
        ],
        [
          sym("aarch64"),
          [
            sym("if"),
            [sym(">"), sym("nf"), 0n],
            [
              sym("tailcall"),
              "rt_w1x_f64_axpy_avx",
              sym("dp"),
              sym("px"),
              sym("py"),
              sym("nf"),
              sym("nu"),
              sym("sc"),
              sym("res")
            ]
          ],
          [
            sym("tailcall"),
            "rt_w1x_f64_axpy_sse",
            sym("dp"),
            sym("px"),
            sym("py"),
            sym("nu"),
            sym("sc"),
            sym("res")
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
              [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("px")]],
              [sym("y"), sym("ptr"), [sym("i64->ptr"), sym("py")]],
              [sym("k"), sym("i64"), sym("nf")]
            ],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                0n,
                [
                  sym("fma"),
                  sym("sc"),
                  [sym("load"), sym("f64"), sym("x"), 0n],
                  [sym("load"), sym("f64"), sym("y"), 0n]
                ]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                8n,
                [
                  sym("fma"),
                  sym("sc"),
                  [sym("load"), sym("f64"), sym("x"), 8n],
                  [sym("load"), sym("f64"), sym("y"), 8n]
                ]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                16n,
                [
                  sym("fma"),
                  sym("sc"),
                  [sym("load"), sym("f64"), sym("x"), 16n],
                  [sym("load"), sym("f64"), sym("y"), 16n]
                ]
              ],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                24n,
                [
                  sym("fma"),
                  sym("sc"),
                  [sym("load"), sym("f64"), sym("x"), 24n],
                  [sym("load"), sym("f64"), sym("y"), 24n]
                ]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 32n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 32n]],
              [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 32n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("set!"), sym("k"), sym("nu")],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f64"),
                sym("d"),
                0n,
                [
                  sym("fadd"),
                  [sym("fmul"), [sym("load"), sym("f64"), sym("x"), 0n], sym("sc")],
                  [sym("load"), sym("f64"), sym("y"), 0n]
                ]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 8n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 8n]],
              [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 8n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_axpy",
      [[sym("a"), sym("val")], [sym("x"), sym("val")], [sym("y"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 0n], 248n],
              216n
            ]
          ],
          [sym("tailcall"), "rt_w1n_err_not_f64_val", sym("wa")]
        ],
        [
          sym("tailcall"),
          "rt_b_f64_vec_axpy_u",
          [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 8n],
          sym("x"),
          sym("y")
        ]
      ]
    ]
  ];
}

/**
 * Part 9 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_fbip_f64_vec_axpy` .. `rt_b_f32_vec_from_list` (6 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart09(): unknown {
  return [
    [
      sym("routine"),
      "rt_fbip_f64_vec_axpy",
      [[sym("a"), sym("val")], [sym("x"), sym("val")], [sym("y"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 0n], 248n],
              216n
            ]
          ],
          [sym("tailcall"), "rt_w1n_err_not_f64_val", sym("wa")]
        ],
        [
          sym("tailcall"),
          "rt_fbip_f64_vec_axpy_u",
          [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 8n],
          sym("x"),
          sym("y")
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f32_vecp",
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
            sym("if"),
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              88n
            ],
            [sym("true")],
            [null]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f32_vec_len",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n], 88n],
            [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("w")]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("vp"), 8n], 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f32_vec_make_slow",
      [[sym("n"), sym("i64")], [sym("init"), sym("val")]],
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
          [
            sym("u32"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("call"), "rt_w1d_val_to_f32_bits", sym("init")]]
          ],
          [
            sym("totb"),
            sym("i64"),
            [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
          ],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("nw"), sym("i64"), [sym("shr"), sym("n"), 1n]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 88n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("n"), 1n], 0n],
          [sym("store"), sym("i64"), sym("pp"), [sym("+"), 16n, [sym("shl"), sym("nw"), 3n]], sym("u32")]
        ],
        [
          sym("tailcall"),
          "rt_w1x_fill64",
          [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
          sym("nw"),
          [sym("or"), sym("u32"), [sym("shl"), sym("u32"), 32n]],
          [sym("i64->val"), [sym("or"), sym("p"), 5n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f32_vec_make",
      [[sym("n_v"), sym("val")], [sym("init"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wn"), sym("i64"), [sym("val->i64"), sym("n_v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wn"), 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3n]]],
          [sym("if"), [sym("u>"), sym("n"), 134217724n], [sym("tailcall"), "rt_w1d_err_vsz_val", 134217724n]],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("tailcall"), "rt_w1d_f32_vec_make_slow", sym("n"), sym("init")]
          ],
          [
            sym("let*"),
            [
              [sym("wi"), sym("i64"), [sym("val->i64"), sym("init")]],
              [sym("tg"), sym("i64"), [sym("and"), sym("wi"), 7n]],
              [sym("u32"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("tg"), 5n],
                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], -5n], 248n], 216n]
              ],
              [
                sym("set!"),
                sym("u32"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("f32->bits"), [sym("f64->f32"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("wi")], 3n]]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("tg"), 0n],
                [
                  sym("let"),
                  [[sym("iv"), sym("i64"), [sym("sar"), sym("wi"), 3n]]],
                  [
                    sym("if"),
                    [sym("u>"), [sym("+"), sym("iv"), 16777216n], 33554432n],
                    [sym("tailcall"), "rt_w1d_f32_vec_make_slow", sym("n"), [sym("i64->val"), sym("wi")]]
                  ],
                  [
                    sym("set!"),
                    sym("u32"),
                    [sym("zext"), sym("i64"), [sym("f32->bits"), [sym("f64->f32"), [sym("i64->f64"), sym("iv")]]]]
                  ]
                ],
                [sym("tailcall"), "rt_w1d_f32_vec_make_slow", sym("n"), [sym("i64->val"), sym("wi")]]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("totb"),
                  sym("i64"),
                  [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
                ],
                [sym("cur"), sym("i64"), [sym("hp-get")]],
                [sym("lim"), sym("i64"), [sym("hl-get")]],
                [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), sym("lim")]],
                [sym("tailcall"), "rt_w1d_f32_vec_make_slow", sym("n"), [sym("i64->val"), sym("wi")]]
              ],
              [sym("hp-set"), sym("nxt")],
              [
                sym("let"),
                [
                  [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                  [sym("w64"), sym("i64"), [sym("or"), sym("u32"), [sym("shl"), sym("u32"), 32n]]],
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
                  [sym("nw"), sym("i64"), [sym("shr"), sym("n"), 1n]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 88n]],
                [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("n"), 1n], 0n],
                  [sym("store"), sym("i64"), sym("dp"), [sym("shl"), sym("nw"), 3n], sym("u32")]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("nw"), 24n],
                  [
                    sym("tailcall"),
                    "rt_w1x_fill64",
                    sym("dp"),
                    sym("nw"),
                    sym("w64"),
                    [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("q"), sym("i64"), sym("nw")]],
                  [
                    sym("while"),
                    [sym(">="), sym("q"), 4n],
                    [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")],
                    [sym("store"), sym("i64"), sym("dp"), 8n, sym("w64")],
                    [sym("store"), sym("i64"), sym("dp"), 16n, sym("w64")],
                    [sym("store"), sym("i64"), sym("dp"), 24n, sym("w64")],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                    [sym("set!"), sym("q"), [sym("-"), sym("q"), 4n]]
                  ],
                  [
                    sym("while"),
                    [sym(">"), sym("q"), 0n],
                    [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8n]],
                    [sym("set!"), sym("q"), [sym("-"), sym("q"), 1n]]
                  ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f32_vec_from_list",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("lst")], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", 1n]
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
          [
            sym("if"),
            [sym(">"), sym("n"), 134217724n],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("totb"),
              sym("i64"),
              [sym("and"), [sym("+"), [sym("+"), 16n, [sym("*"), sym("n"), 4n]], 7n], -8n]
            ],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
            [sym("c2"), sym("val"), sym("lst")],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 88n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
          [
            sym("if"),
            [sym(">"), sym("n"), 0n],
            [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]]],
                [sym("el"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
                [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
                [sym("fb"), sym("i32"), [sym("call"), "rt_w1d_val_to_f32_bits", sym("el")]]
              ],
              [sym("storex"), sym("i32"), [sym("i64->ptr"), sym("p")], sym("i"), 4n, 16n, sym("fb")],
              [sym("set!"), sym("c2"), sym("tl")],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ]
  ];
}

/**
 * Part 10 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_b_f32_vec_ref` .. `rt_w1d_f32_sum4_lanes` (6 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart10(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_f32_vec_ref",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("ptr"), [sym("i64->ptr"), sym("w")]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("ov"), -5n], 248n], 88n],
            [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("w")]
          ],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("ov"), 3n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("i"), sym("n")],
                [
                  sym("progn"),
                  [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                  [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                ]
              ],
              [
                sym("tailcall"),
                "rt_f64_box",
                [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("ov"), sym("i"), 4n, 11n]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f32_vec_set_slow",
      [[sym("v"), sym("val")], [sym("i"), sym("i64")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("n"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 8n]
          ],
          [sym("fb"), sym("i32"), [sym("call"), "rt_w1d_val_to_f32_bits", sym("val_v")]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6n], 1n]]
        ],
        [
          sym("let*"),
          [
            [
              sym("totb"),
              sym("i64"),
              [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
            ],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("p"), 8n]],
            [sym("i64->ptr"), [sym("+"), sym("ov"), 8n]],
            [sym("-"), sym("totb"), 8n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("p")],
            0n,
            [sym("or"), [sym("shl"), sym("totb"), 8n], 88n]
          ],
          [sym("storex"), sym("i32"), [sym("i64->ptr"), sym("p")], sym("i"), 4n, 16n, sym("fb")],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f32_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 88n],
            [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("w")]
          ],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("i"), sym("n")],
                [
                  sym("progn"),
                  [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                  [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                ]
              ],
              [
                sym("let"),
                [[sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                    [sym("=="), [sym("and"), sym("wv"), 7n], 5n],
                    [
                      sym("=="),
                      [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 0n], 248n],
                      216n
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [
                        sym("fb"),
                        sym("i32"),
                        [
                          sym("f32->bits"),
                          [sym("f64->f32"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 8n]]
                        ]
                      ],
                      [
                        sym("totb"),
                        sym("i64"),
                        [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
                      ],
                      [sym("cur"), sym("i64"), [sym("hp-get")]],
                      [sym("lim"), sym("i64"), [sym("hl-get")]],
                      [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("u>="), sym("nxt"), sym("cur")], [sym("u<="), sym("nxt"), sym("lim")]],
                      [
                        sym("progn"),
                        [sym("hp-set"), sym("nxt")],
                        [
                          sym("memcpy"),
                          [sym("i64->ptr"), [sym("+"), sym("cur"), 8n]],
                          [sym("i64->ptr"), [sym("+"), sym("ov"), 8n]],
                          [sym("-"), sym("totb"), 8n]
                        ],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("cur")],
                          0n,
                          [sym("or"), [sym("shl"), sym("totb"), 8n], 88n]
                        ],
                        [sym("storex"), sym("i32"), [sym("i64->ptr"), sym("cur")], sym("i"), 4n, 16n, sym("fb")],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
                      ]
                    ]
                  ]
                ],
                [sym("tailcall"), "rt_w1d_f32_vec_set_slow", sym("v"), sym("i"), sym("val_v")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_f32_vec_set_slow",
      [[sym("v"), sym("val")], [sym("i"), sym("i64")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("fb"), sym("i32"), [sym("call"), "rt_w1d_val_to_f32_bits", sym("val_v")]]],
        [
          sym("storex"),
          sym("i32"),
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
          sym("i"),
          4n,
          16n,
          sym("fb")
        ],
        [sym("ret"), sym("v")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f32_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_b_f32_vec_set", sym("v"), sym("idx"), sym("val_v")]
      ],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 88n],
            [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("w")]
          ],
          [
            sym("let*"),
            [
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
              [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
              [sym("lo"), sym("i64"), [sym("select"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("u<"), sym("ov"), sym("lo")], [sym("u>="), sym("ov"), sym("ne")]],
                [
                  sym("or"),
                  [sym("!="), sym("ab"), 0n],
                  [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
                  [
                    sym("and"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 0n],
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 3n]
                  ],
                  [sym("u<"), sym("ov"), [sym("tc-load"), sym("old-start")]],
                  [sym("u>="), sym("ov"), [sym("tc-load"), sym("old-bump")]]
                ]
              ],
              [sym("tailcall"), "rt_b_f32_vec_set", sym("v"), sym("idx"), sym("val_v")]
            ],
            [
              sym("let"),
              [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
              [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
              [
                sym("let"),
                [
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
                  [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
                ],
                [
                  sym("if"),
                  [sym("u>="), sym("i"), sym("n")],
                  [
                    sym("progn"),
                    [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                    [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), [sym("and"), sym("wv"), 7n], 5n],
                      [
                        sym("=="),
                        [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 0n], 248n],
                        216n
                      ]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("storex"),
                        sym("i32"),
                        [sym("i64->ptr"), sym("ov")],
                        sym("i"),
                        4n,
                        16n,
                        [
                          sym("f32->bits"),
                          [sym("f64->f32"), [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 8n]]
                        ]
                      ],
                      [sym("ret"), sym("v")]
                    ]
                  ],
                  [sym("tailcall"), "rt_w1d_fbip_f32_vec_set_slow", sym("v"), sym("i"), sym("val_v")]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f32_sum4_lanes",
      [[sym("p"), sym("i64")], [sym("nb"), sym("i64")], [sym("out"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("k"), sym("i64"), sym("nb")],
          [sym("s0"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("out")], 0n]],
          [sym("s1"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("out")], 8n]],
          [sym("s2"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("out")], 16n]],
          [sym("s3"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("out")], 24n]]
        ],
        [
          sym("while"),
          [sym(">"), sym("k"), 0n],
          [
            sym("set!"),
            sym("s0"),
            [sym("fadd"), sym("s0"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("c"), 0n]]]
          ],
          [
            sym("set!"),
            sym("s1"),
            [sym("fadd"), sym("s1"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("c"), 4n]]]
          ],
          [
            sym("set!"),
            sym("s2"),
            [sym("fadd"), sym("s2"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("c"), 8n]]]
          ],
          [
            sym("set!"),
            sym("s3"),
            [sym("fadd"), sym("s3"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("c"), 12n]]]
          ],
          [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 64n]],
          [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
        ],
        [
          sym("let"),
          [[sym("o"), sym("ptr"), [sym("i64->ptr"), sym("out")]]],
          [sym("store"), sym("f64"), sym("o"), 0n, sym("s0")],
          [sym("store"), sym("f64"), sym("o"), 8n, sym("s1")],
          [sym("store"), sym("f64"), sym("o"), 16n, sym("s2")],
          [sym("store"), sym("f64"), sym("o"), 24n, sym("s3")]
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/**
 * Part 11 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_w1d_f32_dot4_lanes` .. `rt_w1d_f32_red_tiled` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart11(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f32_dot4_lanes",
      [
        [sym("pa"), sym("i64")],
        [sym("pb"), sym("i64")],
        [sym("nb"), sym("i64")],
        [sym("out"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ca"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
          [sym("cb"), sym("ptr"), [sym("i64->ptr"), sym("pb")]],
          [sym("k"), sym("i64"), sym("nb")],
          [sym("s0"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("out")], 0n]],
          [sym("s1"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("out")], 8n]],
          [sym("s2"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("out")], 16n]],
          [sym("s3"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("out")], 24n]]
        ],
        [
          sym("while"),
          [sym(">"), sym("k"), 0n],
          [
            sym("set!"),
            sym("s0"),
            [
              sym("fma"),
              [sym("f32->f64"), [sym("load"), sym("f32"), sym("ca"), 0n]],
              [sym("f32->f64"), [sym("load"), sym("f32"), sym("cb"), 0n]],
              sym("s0")
            ]
          ],
          [
            sym("set!"),
            sym("s1"),
            [
              sym("fma"),
              [sym("f32->f64"), [sym("load"), sym("f32"), sym("ca"), 4n]],
              [sym("f32->f64"), [sym("load"), sym("f32"), sym("cb"), 4n]],
              sym("s1")
            ]
          ],
          [
            sym("set!"),
            sym("s2"),
            [
              sym("fma"),
              [sym("f32->f64"), [sym("load"), sym("f32"), sym("ca"), 8n]],
              [sym("f32->f64"), [sym("load"), sym("f32"), sym("cb"), 8n]],
              sym("s2")
            ]
          ],
          [
            sym("set!"),
            sym("s3"),
            [
              sym("fma"),
              [sym("f32->f64"), [sym("load"), sym("f32"), sym("ca"), 12n]],
              [sym("f32->f64"), [sym("load"), sym("f32"), sym("cb"), 12n]],
              sym("s3")
            ]
          ],
          [sym("set!"), sym("ca"), [sym("ptr+"), sym("ca"), 64n]],
          [sym("set!"), sym("cb"), [sym("ptr+"), sym("cb"), 64n]],
          [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
        ],
        [
          sym("let"),
          [[sym("o"), sym("ptr"), [sym("i64->ptr"), sym("out")]]],
          [sym("store"), sym("f64"), sym("o"), 0n, sym("s0")],
          [sym("store"), sym("f64"), sym("o"), 8n, sym("s1")],
          [sym("store"), sym("f64"), sym("o"), 16n, sym("s2")],
          [sym("store"), sym("f64"), sym("o"), 24n, sym("s3")]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f32_red_tiled",
      [
        [sym("ca"), sym("i64")],
        [sym("cb"), sym("i64")],
        [sym("nb"), sym("i64")],
        [sym("dot"), sym("i64")],
        [sym("yi"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("y"), sym("ptr"), [sym("i64->ptr"), sym("yi")]],
          [sym("j"), sym("i64"), 0n],
          [true, sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), 16n],
          [sym("storex"), sym("i64"), sym("y"), sym("j"), 8n, 0n, 0n],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [
          sym("while"),
          [sym("<"), true, sym("nb")],
          [
            sym("let*"),
            [
              [
                sym("tb"),
                sym("i64"),
                [sym("if"), [sym("<"), [sym("-"), sym("nb"), true], 128n], [sym("-"), sym("nb"), true], 128n]
              ],
              [sym("off"), sym("i64"), [sym("shl"), true, 6n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("dot"), 0n],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_w1d_f32_dot4_lanes",
                  [sym("+"), sym("ca"), sym("off")],
                  [sym("+"), sym("cb"), sym("off")],
                  sym("tb"),
                  sym("yi")
                ],
                [
                  sym("call-void"),
                  "rt_w1d_f32_dot4_lanes",
                  [sym("+"), sym("ca"), [sym("+"), sym("off"), 16n]],
                  [sym("+"), sym("cb"), [sym("+"), sym("off"), 16n]],
                  sym("tb"),
                  [sym("+"), sym("yi"), 32n]
                ],
                [
                  sym("call-void"),
                  "rt_w1d_f32_dot4_lanes",
                  [sym("+"), sym("ca"), [sym("+"), sym("off"), 32n]],
                  [sym("+"), sym("cb"), [sym("+"), sym("off"), 32n]],
                  sym("tb"),
                  [sym("+"), sym("yi"), 64n]
                ],
                [
                  sym("call-void"),
                  "rt_w1d_f32_dot4_lanes",
                  [sym("+"), sym("ca"), [sym("+"), sym("off"), 48n]],
                  [sym("+"), sym("cb"), [sym("+"), sym("off"), 48n]],
                  sym("tb"),
                  [sym("+"), sym("yi"), 96n]
                ]
              ],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1d_f32_sum4_lanes", [sym("+"), sym("ca"), sym("off")], sym("tb"), sym("yi")],
                [
                  sym("call-void"),
                  "rt_w1d_f32_sum4_lanes",
                  [sym("+"), sym("ca"), [sym("+"), sym("off"), 16n]],
                  sym("tb"),
                  [sym("+"), sym("yi"), 32n]
                ],
                [
                  sym("call-void"),
                  "rt_w1d_f32_sum4_lanes",
                  [sym("+"), sym("ca"), [sym("+"), sym("off"), 32n]],
                  sym("tb"),
                  [sym("+"), sym("yi"), 64n]
                ],
                [
                  sym("call-void"),
                  "rt_w1d_f32_sum4_lanes",
                  [sym("+"), sym("ca"), [sym("+"), sym("off"), 48n]],
                  sym("tb"),
                  [sym("+"), sym("yi"), 96n]
                ]
              ]
            ],
            [sym("set!"), true, [sym("+"), true, sym("tb")]]
          ]
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/**
 * Part 12 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_w1d_f32_red_chunk`, verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart12(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f32_red_chunk",
      [
        [sym("a"), sym("val")],
        [sym("b"), sym("val")],
        [sym("start"), sym("i64")],
        [sym("m"), sym("i64")],
        [sym("has_avx"), sym("i64")],
        [sym("dot"), sym("i64")]
      ],
      sym("->"),
      [sym("f64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("let"),
            [
              [
                sym("ca"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("a")], 5n], 16n],
                  [sym("shl"), sym("start"), 2n]
                ]
              ],
              [
                sym("cb"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("b")], 5n], 16n],
                  [sym("shl"), sym("start"), 2n]
                ]
              ],
              [
                sym("avx"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("avx"), 0n],
              [
                sym("if"),
                [sym(">="), sym("m"), 8n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("!="), sym("dot"), 0n],
                    [sym("tailcall"), "rt_w1x_f32_dot_avx", sym("ca"), sym("cb"), sym("m")]
                  ],
                  [sym("tailcall"), "rt_w1x_f32_sum_avx", sym("ca"), sym("m")]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("ca")]],
                [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("cb")]],
                [sym("k"), sym("i64"), 0n],
                [sym("acc"), sym("f64"), [sym("f"), 0.0]]
              ],
              [
                sym("if"),
                [sym("!="), sym("dot"), 0n],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("m")],
                  [
                    sym("set!"),
                    sym("acc"),
                    [
                      sym("fadd"),
                      sym("acc"),
                      [
                        sym("fmul"),
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]],
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0n]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
                  [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("m")],
                  [
                    sym("set!"),
                    sym("acc"),
                    [sym("fadd"), sym("acc"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]]]
                  ],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ],
              [sym("ret"), sym("acc")]
            ]
          ]
        ],
        [
          sym("aarch64"),
          [
            sym("let"),
            [
              [
                sym("ca"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("a")], 5n], 16n],
                  [sym("shl"), sym("start"), 2n]
                ]
              ],
              [
                sym("cb"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("b")], 5n], 16n],
                  [sym("shl"), sym("start"), 2n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("has_avx"), 0n], [sym(">="), sym("m"), 8n]],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("dot"), 0n],
                  [sym("tailcall"), "rt_w1x_f32_dot_avx", sym("ca"), sym("cb"), sym("m")]
                ],
                [sym("tailcall"), "rt_w1x_f32_sum_avx", sym("ca"), sym("m")]
              ]
            ],
            [
              sym("let"),
              [
                [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("ca")]],
                [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("cb")]],
                [sym("k"), sym("i64"), 0n],
                [sym("acc"), sym("f64"), [sym("f"), 0.0]]
              ],
              [
                sym("if"),
                [sym("!="), sym("dot"), 0n],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("m")],
                  [
                    sym("set!"),
                    sym("acc"),
                    [
                      sym("fadd"),
                      sym("acc"),
                      [
                        sym("fmul"),
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]],
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0n]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
                  [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("m")],
                  [
                    sym("set!"),
                    sym("acc"),
                    [sym("fadd"), sym("acc"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]]]
                  ],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ],
              [sym("ret"), sym("acc")]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("ca"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("a")], 5n], 16n],
                  [sym("shl"), sym("start"), 2n]
                ]
              ],
              [
                sym("cb"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("-"), [sym("val->i64"), sym("b")], 5n], 16n],
                  [sym("shl"), sym("start"), 2n]
                ]
              ],
              [sym("k"), sym("i64"), 0n],
              [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("has_avx"), 0n], [sym(">="), sym("m"), 8n]],
              [
                sym("let"),
                [
                  [sym("ys"), sym("ptr"), [sym("alloca"), 128n]],
                  [sym("nb"), sym("i64"), [sym("shr"), sym("m"), 4n]]
                ],
                [
                  sym("call-void"),
                  "rt_w1d_f32_red_tiled",
                  sym("ca"),
                  sym("cb"),
                  sym("nb"),
                  sym("dot"),
                  [sym("ptr->i64"), sym("ys")]
                ],
                [sym("set!"), sym("k"), [sym("and"), sym("m"), -16n]],
                [
                  sym("let"),
                  [
                    [sym("pa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ca"), [sym("shl"), sym("k"), 2n]]]],
                    [sym("pb"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cb"), [sym("shl"), sym("k"), 2n]]]],
                    [
                      sym("y0"),
                      sym("f64"),
                      [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 0n], [sym("load"), sym("f64"), sym("ys"), 32n]]
                    ],
                    [
                      sym("y1"),
                      sym("f64"),
                      [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 8n], [sym("load"), sym("f64"), sym("ys"), 40n]]
                    ],
                    [
                      sym("y2"),
                      sym("f64"),
                      [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 16n], [sym("load"), sym("f64"), sym("ys"), 48n]]
                    ],
                    [
                      sym("y3"),
                      sym("f64"),
                      [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 24n], [sym("load"), sym("f64"), sym("ys"), 56n]]
                    ],
                    [
                      sym("z0"),
                      sym("f64"),
                      [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 64n], [sym("load"), sym("f64"), sym("ys"), 96n]]
                    ],
                    [
                      sym("z1"),
                      sym("f64"),
                      [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 72n], [sym("load"), sym("f64"), sym("ys"), 104n]]
                    ],
                    [
                      sym("z2"),
                      sym("f64"),
                      [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 80n], [sym("load"), sym("f64"), sym("ys"), 112n]]
                    ],
                    [
                      sym("z3"),
                      sym("f64"),
                      [sym("fadd"), [sym("load"), sym("f64"), sym("ys"), 88n], [sym("load"), sym("f64"), sym("ys"), 120n]]
                    ]
                  ],
                  [sym("set!"), sym("y0"), [sym("fadd"), sym("y0"), sym("z0")]],
                  [sym("set!"), sym("y1"), [sym("fadd"), sym("y1"), sym("z1")]],
                  [sym("set!"), sym("y2"), [sym("fadd"), sym("y2"), sym("z2")]],
                  [sym("set!"), sym("y3"), [sym("fadd"), sym("y3"), sym("z3")]],
                  [
                    sym("if"),
                    [sym("!="), sym("dot"), 0n],
                    [
                      sym("while"),
                      [sym("<="), [sym("+"), sym("k"), 4n], sym("m")],
                      [
                        sym("set!"),
                        sym("y0"),
                        [
                          sym("fma"),
                          [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]],
                          [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0n]],
                          sym("y0")
                        ]
                      ],
                      [
                        sym("set!"),
                        sym("y1"),
                        [
                          sym("fma"),
                          [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 4n]],
                          [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 4n]],
                          sym("y1")
                        ]
                      ],
                      [
                        sym("set!"),
                        sym("y2"),
                        [
                          sym("fma"),
                          [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 8n]],
                          [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 8n]],
                          sym("y2")
                        ]
                      ],
                      [
                        sym("set!"),
                        sym("y3"),
                        [
                          sym("fma"),
                          [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 12n]],
                          [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 12n]],
                          sym("y3")
                        ]
                      ],
                      [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 16n]],
                      [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 16n]],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 4n]]
                    ],
                    [
                      sym("while"),
                      [sym("<="), [sym("+"), sym("k"), 4n], sym("m")],
                      [
                        sym("set!"),
                        sym("y0"),
                        [sym("fadd"), sym("y0"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]]]
                      ],
                      [
                        sym("set!"),
                        sym("y1"),
                        [sym("fadd"), sym("y1"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 4n]]]
                      ],
                      [
                        sym("set!"),
                        sym("y2"),
                        [sym("fadd"), sym("y2"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 8n]]]
                      ],
                      [
                        sym("set!"),
                        sym("y3"),
                        [sym("fadd"), sym("y3"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 12n]]]
                      ],
                      [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 16n]],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 4n]]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("acc"),
                    [
                      sym("fadd"),
                      [sym("fadd"), [sym("fadd"), [sym("fadd"), sym("acc"), sym("y0")], sym("y1")], sym("y2")],
                      sym("y3")
                    ]
                  ],
                  [sym("set!"), sym("ca"), [sym("ptr->i64"), sym("pa")]],
                  [sym("set!"), sym("cb"), [sym("ptr->i64"), sym("pb")]]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [sym("pa"), sym("ptr"), [sym("i64->ptr"), sym("ca")]],
                [sym("pb"), sym("ptr"), [sym("i64->ptr"), sym("cb")]]
              ],
              [
                sym("if"),
                [sym("!="), sym("dot"), 0n],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("m")],
                  [
                    sym("set!"),
                    sym("acc"),
                    [
                      sym("fadd"),
                      sym("acc"),
                      [
                        sym("fmul"),
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]],
                        [sym("f32->f64"), [sym("load"), sym("f32"), sym("pb"), 0n]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
                  [sym("set!"), sym("pb"), [sym("ptr+"), sym("pb"), 4n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("m")],
                  [
                    sym("set!"),
                    sym("acc"),
                    [sym("fadd"), sym("acc"), [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]]]
                  ],
                  [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ]
            ],
            [sym("ret"), sym("acc")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 13 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_b_f32_vec_sum` .. `rt_b_f32_vec_scale` (5 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart13(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_f32_vec_sum",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("w")], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 88n],
            [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("w")], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
              [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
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
                [sym(">="), sym("n"), 32768n],
                [
                  sym("let*"),
                  [
                    [sym("ch"), sym("i64"), [sym("and"), [sym("shr"), sym("n"), 2n], -16n]],
                    [
                      sym("c0"),
                      sym("f64"),
                      [sym("call"), "rt_w1d_f32_red_chunk", sym("v"), sym("v"), 0n, sym("ch"), sym("has_avx"), 0n]
                    ],
                    [
                      sym("c1"),
                      sym("f64"),
                      [sym("call"), "rt_w1d_f32_red_chunk", sym("v"), sym("v"), sym("ch"), sym("ch"), sym("has_avx"), 0n]
                    ],
                    [
                      sym("c2"),
                      sym("f64"),
                      [
                        sym("call"),
                        "rt_w1d_f32_red_chunk",
                        sym("v"),
                        sym("v"),
                        [sym("*"), sym("ch"), 2n],
                        sym("ch"),
                        sym("has_avx"),
                        0n
                      ]
                    ],
                    [sym("s3"), sym("i64"), [sym("*"), sym("ch"), 3n]],
                    [
                      sym("c3"),
                      sym("f64"),
                      [
                        sym("call"),
                        "rt_w1d_f32_red_chunk",
                        sym("v"),
                        sym("v"),
                        sym("s3"),
                        [sym("-"), sym("n"), sym("s3")],
                        sym("has_avx"),
                        0n
                      ]
                    ]
                  ],
                  [
                    sym("set!"),
                    sym("acc"),
                    [sym("fadd"), [sym("fadd"), sym("c0"), sym("c1")], [sym("fadd"), sym("c2"), sym("c3")]]
                  ]
                ],
                [
                  sym("set!"),
                  sym("acc"),
                  [sym("call"), "rt_w1d_f32_red_chunk", sym("v"), sym("v"), 0n, sym("n"), sym("has_avx"), 0n]
                ]
              ]
            ],
            [sym("tailcall"), "rt_f64_box", sym("acc")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f32_add_lanes",
      [
        [sym("dp"), sym("i64")],
        [sym("pa"), sym("i64")],
        [sym("pb"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("res"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ],
            [sym("tailcall"), "rt_w1x_f32_add_sse", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
          ],
          [sym("tailcall"), "rt_w1x_f32_add_avx", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
        ],
        [
          sym("aarch64"),
          [sym("tailcall"), "rt_w1x_f32_add_sse", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
              [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
              [sym("y"), sym("ptr"), [sym("i64->ptr"), sym("pb")]],
              [sym("k"), sym("i64"), [sym("shr"), sym("n"), 2n]]
            ],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f32"),
                sym("d"),
                0n,
                [sym("f32-add"), [sym("load"), sym("f32"), sym("x"), 0n], [sym("load"), sym("f32"), sym("y"), 0n]]
              ],
              [
                sym("store"),
                sym("f32"),
                sym("d"),
                4n,
                [sym("f32-add"), [sym("load"), sym("f32"), sym("x"), 4n], [sym("load"), sym("f32"), sym("y"), 4n]]
              ],
              [
                sym("store"),
                sym("f32"),
                sym("d"),
                8n,
                [sym("f32-add"), [sym("load"), sym("f32"), sym("x"), 8n], [sym("load"), sym("f32"), sym("y"), 8n]]
              ],
              [
                sym("store"),
                sym("f32"),
                sym("d"),
                12n,
                [sym("f32-add"), [sym("load"), sym("f32"), sym("x"), 12n], [sym("load"), sym("f32"), sym("y"), 12n]]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 16n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 16n]],
              [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 16n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("set!"), sym("k"), [sym("and"), sym("n"), 3n]],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f32"),
                sym("d"),
                0n,
                [sym("f32-add"), [sym("load"), sym("f32"), sym("x"), 0n], [sym("load"), sym("f32"), sym("y"), 0n]]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 4n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 4n]],
              [sym("set!"), sym("y"), [sym("ptr+"), sym("y"), 4n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f32_vec_add_slow",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("na"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 3n]
          ]
        ],
        [
          sym("if"),
          [
            sym("!="),
            sym("na"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 3n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_f32add_len"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("na"), 1n]]
        ],
        [
          sym("let*"),
          [
            [
              sym("totb"),
              sym("i64"),
              [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("na"), 2n]], 7n], -8n]
            ],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 88n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("na")],
          [
            sym("if"),
            [sym(">"), sym("na"), 0n],
            [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
          ],
          [
            sym("tailcall"),
            "rt_w1d_f32_add_lanes",
            [sym("+"), sym("p"), 16n],
            [sym("+"), [sym("val->i64"), sym("a")], 11n],
            [sym("+"), [sym("val->i64"), sym("b")], 11n],
            sym("na"),
            [sym("i64->val"), [sym("or"), sym("p"), 5n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f32_vec_add",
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
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5n], 248n], 88n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("wa")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5n], 248n], 88n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("wb")]
        ],
        [
          sym("let"),
          [[sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), sym("na"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3n]],
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
            ],
            [sym("tailcall"), "rt_w1d_f32_vec_add_slow", sym("a"), sym("b")]
          ],
          [
            sym("let*"),
            [
              [
                sym("totb"),
                sym("i64"),
                [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("na"), 2n]], 7n], -8n]
              ],
              [sym("cur"), sym("i64"), [sym("hp-get")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
              [sym("tailcall"), "rt_w1d_f32_vec_add_slow", sym("a"), sym("b")]
            ],
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 88n]],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("na")],
              [
                sym("if"),
                [sym(">"), sym("na"), 0n],
                [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
              ]
            ],
            [
              sym("tailcall"),
              "rt_w1d_f32_add_lanes",
              [sym("+"), sym("cur"), 16n],
              [sym("+"), sym("wa"), 11n],
              [sym("+"), sym("wb"), 11n],
              sym("na"),
              [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f32_scale_lanes",
      [
        [sym("dp"), sym("i64")],
        [sym("pv"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("sc64"), sym("f64")],
        [sym("res"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ],
            [sym("tailcall"), "rt_w1x_f32_scale_sse", sym("dp"), sym("pv"), sym("n"), sym("sc64"), sym("res")]
          ],
          [sym("tailcall"), "rt_w1x_f32_scale_avx", sym("dp"), sym("pv"), sym("n"), sym("sc64"), sym("res")]
        ],
        [
          sym("aarch64"),
          [sym("tailcall"), "rt_w1x_f32_scale_sse", sym("dp"), sym("pv"), sym("n"), sym("sc64"), sym("res")]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
              [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("pv")]],
              [sym("sc"), sym("f32"), [sym("f64->f32"), sym("sc64")]],
              [sym("k"), sym("i64"), [sym("shr"), sym("n"), 2n]]
            ],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f32"),
                sym("d"),
                0n,
                [sym("f32-mul"), [sym("load"), sym("f32"), sym("x"), 0n], sym("sc")]
              ],
              [
                sym("store"),
                sym("f32"),
                sym("d"),
                4n,
                [sym("f32-mul"), [sym("load"), sym("f32"), sym("x"), 4n], sym("sc")]
              ],
              [
                sym("store"),
                sym("f32"),
                sym("d"),
                8n,
                [sym("f32-mul"), [sym("load"), sym("f32"), sym("x"), 8n], sym("sc")]
              ],
              [
                sym("store"),
                sym("f32"),
                sym("d"),
                12n,
                [sym("f32-mul"), [sym("load"), sym("f32"), sym("x"), 12n], sym("sc")]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 16n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 16n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("set!"), sym("k"), [sym("and"), sym("n"), 3n]],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("f32"),
                sym("d"),
                0n,
                [sym("f32-mul"), [sym("load"), sym("f32"), sym("x"), 0n], sym("sc")]
              ],
              [sym("set!"), sym("d"), [sym("ptr+"), sym("d"), 4n]],
              [sym("set!"), sym("x"), [sym("ptr+"), sym("x"), 4n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_f32_vec_scale_slow",
      [[sym("v"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("sc"), sym("f32"), [sym("bits->f32"), [sym("call"), "rt_w1d_val_to_f32_bits", sym("s")]]],
          [
            sym("n"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], 3n]
          ],
          [
            sym("totb"),
            sym("i64"),
            [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("n"), 1n]]
        ],
        [
          sym("let*"),
          [
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 88n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
          [
            sym("if"),
            [sym(">"), sym("n"), 0n],
            [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
          ],
          [
            sym("tailcall"),
            "rt_w1d_f32_scale_lanes",
            [sym("+"), sym("p"), 16n],
            [sym("+"), [sym("val->i64"), sym("v")], 11n],
            sym("n"),
            [sym("f32->f64"), sym("sc")],
            [sym("i64->val"), [sym("or"), sym("p"), 5n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f32_vec_scale",
      [[sym("v"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5n], 248n], 88n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f32v_val", sym("wv")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5n], 248n], 216n],
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
          ],
          [sym("tailcall"), "rt_w1d_f32_vec_scale_slow", sym("v"), sym("s")]
        ],
        [
          sym("let*"),
          [
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3n]],
            [
              sym("totb"),
              sym("i64"),
              [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
            ],
            [sym("cur"), sym("i64"), [sym("hp-get")]],
            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
            [sym("tailcall"), "rt_w1d_f32_vec_scale_slow", sym("v"), sym("s")]
          ],
          [sym("hp-set"), sym("nxt")],
          [
            sym("let"),
            [
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
              [
                sym("sc64"),
                sym("f64"),
                [sym("f32->f64"), [sym("f64->f32"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("ws")], 3n]]]
              ]
            ],
            [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 88n]],
            [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
            [
              sym("if"),
              [sym(">"), sym("n"), 0n],
              [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
            ],
            [
              sym("tailcall"),
              "rt_w1d_f32_scale_lanes",
              [sym("+"), sym("cur"), 16n],
              [sym("+"), sym("wv"), 11n],
              sym("n"),
              sym("sc64"),
              [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 14 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_b_f32_vec_dot` .. `rt_b_i32_vec_from_list` (6 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart14(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_f32_vec_dot",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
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
              88n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wa")], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 0n], 248n],
              88n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wb")], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 8n]],
            [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 8n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("na"), sym("nb")],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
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
              ],
              [sym("acc"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("if"),
              [sym(">="), sym("na"), 32768n],
              [
                sym("let*"),
                [
                  [sym("ch"), sym("i64"), [sym("and"), [sym("shr"), sym("na"), 2n], -16n]],
                  [
                    sym("c0"),
                    sym("f64"),
                    [sym("call"), "rt_w1d_f32_red_chunk", sym("a"), sym("b"), 0n, sym("ch"), sym("has_avx"), 1n]
                  ],
                  [
                    sym("c1"),
                    sym("f64"),
                    [sym("call"), "rt_w1d_f32_red_chunk", sym("a"), sym("b"), sym("ch"), sym("ch"), sym("has_avx"), 1n]
                  ],
                  [
                    sym("c2"),
                    sym("f64"),
                    [
                      sym("call"),
                      "rt_w1d_f32_red_chunk",
                      sym("a"),
                      sym("b"),
                      [sym("*"), sym("ch"), 2n],
                      sym("ch"),
                      sym("has_avx"),
                      1n
                    ]
                  ],
                  [sym("s3"), sym("i64"), [sym("*"), sym("ch"), 3n]],
                  [
                    sym("c3"),
                    sym("f64"),
                    [
                      sym("call"),
                      "rt_w1d_f32_red_chunk",
                      sym("a"),
                      sym("b"),
                      sym("s3"),
                      [sym("-"), sym("na"), sym("s3")],
                      sym("has_avx"),
                      1n
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("acc"),
                  [sym("fadd"), [sym("fadd"), sym("c0"), sym("c1")], [sym("fadd"), sym("c2"), sym("c3")]]
                ]
              ],
              [
                sym("set!"),
                sym("acc"),
                [sym("call"), "rt_w1d_f32_red_chunk", sym("a"), sym("b"), 0n, sym("na"), sym("has_avx"), 1n]
              ]
            ],
            [sym("tailcall"), "rt_f64_box", sym("acc")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i32_vecp",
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
            sym("if"),
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              184n
            ],
            [sym("true")],
            [null]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i32_vec_len",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n], 184n],
            [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("w")]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("vp"), 8n], 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_i32_vec_make_slow",
      [[sym("n"), sym("i64")], [sym("init"), sym("val")]],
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
          [sym("u32"), sym("i64"), [sym("and"), [sym("call"), "rt_w1d_val_to_i32", sym("init")], 4294967295n]],
          [
            sym("totb"),
            sym("i64"),
            [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
          ],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("nw"), sym("i64"), [sym("shr"), sym("n"), 1n]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("n"), 1n], 0n],
          [sym("store"), sym("i64"), sym("pp"), [sym("+"), 16n, [sym("shl"), sym("nw"), 3n]], sym("u32")]
        ],
        [
          sym("tailcall"),
          "rt_w1x_fill64",
          [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
          sym("nw"),
          [sym("or"), sym("u32"), [sym("shl"), sym("u32"), 32n]],
          [sym("i64->val"), [sym("or"), sym("p"), 5n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i32_vec_make",
      [[sym("n_v"), sym("val")], [sym("init"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wn"), sym("i64"), [sym("val->i64"), sym("n_v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wn"), 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3n]]],
          [sym("if"), [sym("u>"), sym("n"), 134217724n], [sym("tailcall"), "rt_w1d_err_vsz_val", 134217724n]],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("init")]]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("tailcall"), "rt_w1d_i32_vec_make_slow", sym("n"), [sym("i64->val"), sym("wi")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("wi"), 7n], 6n],
                [sym("tailcall"), "rt_w1d_err_i32_rng_val"],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
              ]
            ],
            [
              sym("let"),
              [[sym("iv"), sym("i64"), [sym("sar"), sym("wi"), 3n]]],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("iv"), -2147483648n], [sym(">"), sym("iv"), 2147483647n]],
                [sym("tailcall"), "rt_w1d_err_i32_rng_val"]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("totb"),
                    sym("i64"),
                    [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
                  ],
                  [sym("cur"), sym("i64"), [sym("hp-get")]],
                  [sym("lim"), sym("i64"), [sym("hl-get")]],
                  [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), sym("lim")]],
                  [sym("tailcall"), "rt_w1d_i32_vec_make_slow", sym("n"), [sym("i64->val"), sym("wi")]]
                ],
                [sym("hp-set"), sym("nxt")],
                [
                  sym("let*"),
                  [
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                    [sym("u32"), sym("i64"), [sym("and"), sym("iv"), 4294967295n]],
                    [sym("w64"), sym("i64"), [sym("or"), sym("u32"), [sym("shl"), sym("u32"), 32n]]],
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
                    [sym("nw"), sym("i64"), [sym("shr"), sym("n"), 1n]]
                  ],
                  [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]],
                  [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("n"), 1n], 0n],
                    [sym("store"), sym("i64"), sym("dp"), [sym("shl"), sym("nw"), 3n], sym("u32")]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("nw"), 24n],
                    [
                      sym("tailcall"),
                      "rt_w1x_fill64",
                      sym("dp"),
                      sym("nw"),
                      sym("w64"),
                      [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("q"), sym("i64"), sym("nw")]],
                    [
                      sym("while"),
                      [sym(">="), sym("q"), 4n],
                      [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")],
                      [sym("store"), sym("i64"), sym("dp"), 8n, sym("w64")],
                      [sym("store"), sym("i64"), sym("dp"), 16n, sym("w64")],
                      [sym("store"), sym("i64"), sym("dp"), 24n, sym("w64")],
                      [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                      [sym("set!"), sym("q"), [sym("-"), sym("q"), 4n]]
                    ],
                    [
                      sym("while"),
                      [sym(">"), sym("q"), 0n],
                      [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")],
                      [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8n]],
                      [sym("set!"), sym("q"), [sym("-"), sym("q"), 1n]]
                    ]
                  ],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i32_vec_from_list",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("lst")], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", 1n]
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
          [
            sym("if"),
            [sym(">"), sym("n"), 134217724n],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("totb"),
              sym("i64"),
              [sym("and"), [sym("+"), [sym("+"), 16n, [sym("*"), sym("n"), 4n]], 7n], -8n]
            ],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
            [sym("c2"), sym("val"), sym("lst")],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
          [
            sym("if"),
            [sym(">"), sym("n"), 0n],
            [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]]],
                [sym("el"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
                [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
                [sym("iv"), sym("i32"), [sym("trunc"), sym("i32"), [sym("call"), "rt_w1d_val_to_i32", sym("el")]]]
              ],
              [sym("storex"), sym("i32"), [sym("i64->ptr"), sym("p")], sym("i"), 4n, 16n, sym("iv")],
              [sym("set!"), sym("c2"), sym("tl")],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ]
  ];
}

/**
 * Part 15 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_b_i32_vec_ref` .. `rt_fbip_i32_vec_set` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart15(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_i32_vec_ref",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("ptr"), [sym("i64->ptr"), sym("w")]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("ov"), -5n], 248n], 184n],
            [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("w")]
          ],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("ov"), 3n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("i"), sym("n")],
                [
                  sym("progn"),
                  [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                  [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                ]
              ],
              [
                sym("ret"),
                [
                  sym("fix-word"),
                  [
                    sym("shl"),
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ov"), sym("i"), 4n, 11n]],
                    3n
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_i32_vec_set_slow",
      [[sym("v"), sym("val")], [sym("i"), sym("i64")], [sym("iv"), sym("i32")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("n"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 8n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6n], 1n]]
        ],
        [
          sym("let*"),
          [
            [
              sym("totb"),
              sym("i64"),
              [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
            ],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("p"), 8n]],
            [sym("i64->ptr"), [sym("+"), sym("ov"), 8n]],
            [sym("-"), sym("totb"), 8n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("p")],
            0n,
            [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]
          ],
          [sym("storex"), sym("i32"), [sym("i64->ptr"), sym("p")], sym("i"), 4n, 16n, sym("iv")],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i32_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 184n],
            [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("w")]
          ],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("i"), sym("n")],
                [
                  sym("progn"),
                  [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                  [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                ]
              ],
              [
                sym("let"),
                [[sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("wv"), 7n], 0n],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("wv"), 7n], 6n],
                    [sym("tailcall"), "rt_w1d_err_i32_rng_val"],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("iv"), sym("i64"), [sym("sar"), sym("wv"), 3n]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("iv")]], sym("iv")],
                    [sym("tailcall"), "rt_w1d_err_i32_rng_val"]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                    [
                      sym("let*"),
                      [
                        [
                          sym("totb"),
                          sym("i64"),
                          [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
                        ],
                        [sym("cur"), sym("i64"), [sym("hp-get")]],
                        [sym("lim"), sym("i64"), [sym("hl-get")]],
                        [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("nxt"), sym("cur")], [sym("u<="), sym("nxt"), sym("lim")]],
                        [
                          sym("progn"),
                          [sym("hp-set"), sym("nxt")],
                          [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("cur"), 8n]],
                            [sym("i64->ptr"), [sym("+"), sym("ov"), 8n]],
                            [sym("-"), sym("totb"), 8n]
                          ],
                          [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("cur")],
                            0n,
                            [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]
                          ],
                          [
                            sym("storex"),
                            sym("i32"),
                            [sym("i64->ptr"), sym("cur")],
                            sym("i"),
                            4n,
                            16n,
                            [sym("trunc"), sym("i32"), sym("iv")]
                          ],
                          [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("tailcall"),
                    "rt_w1d_i32_vec_set_slow",
                    sym("v"),
                    sym("i"),
                    [sym("trunc"), sym("i32"), sym("iv")]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_i32_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_b_i32_vec_set", sym("v"), sym("idx"), sym("val_v")]
      ],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 184n],
            [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("w")]
          ],
          [
            sym("let*"),
            [
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
              [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
              [sym("lo"), sym("i64"), [sym("select"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("u<"), sym("ov"), sym("lo")], [sym("u>="), sym("ov"), sym("ne")]],
                [
                  sym("or"),
                  [sym("!="), sym("ab"), 0n],
                  [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
                  [
                    sym("and"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 0n],
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 3n]
                  ],
                  [sym("u<"), sym("ov"), [sym("tc-load"), sym("old-start")]],
                  [sym("u>="), sym("ov"), [sym("tc-load"), sym("old-bump")]]
                ]
              ],
              [sym("tailcall"), "rt_b_i32_vec_set", sym("v"), sym("idx"), sym("val_v")]
            ],
            [
              sym("let"),
              [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
              [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
              [
                sym("let"),
                [
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
                  [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
                ],
                [
                  sym("if"),
                  [sym("u>="), sym("i"), sym("n")],
                  [
                    sym("progn"),
                    [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                    [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wv"), 7n], 0n],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("wv"), 7n], 6n],
                      [sym("tailcall"), "rt_w1d_err_i32_rng_val"],
                      [sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("iv"), sym("i64"), [sym("sar"), sym("wv"), 3n]]],
                    [
                      sym("if"),
                      [sym("!="), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("iv")]], sym("iv")],
                      [sym("tailcall"), "rt_w1d_err_i32_rng_val"]
                    ],
                    [
                      sym("storex"),
                      sym("i32"),
                      [sym("i64->ptr"), sym("ov")],
                      sym("i"),
                      4n,
                      16n,
                      [sym("trunc"), sym("i32"), sym("iv")]
                    ],
                    [sym("ret"), sym("v")]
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
 * Part 16 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_w1d_i32_sum_lanes` .. `rt_b_i32_vec_add` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart16(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_i32_sum_lanes",
      [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ],
            [sym("tailcall"), "rt_w1x_i32_sum_avx", sym("p"), sym("n")]
          ],
          [
            sym("let"),
            [
              [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
              [sym("i"), sym("i64"), 0n],
              [sym("n4"), sym("i64"), [sym("and"), sym("n"), -4n]],
              [sym("s"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("n4")],
              [
                sym("set!"),
                sym("s"),
                [
                  sym("+"),
                  sym("s"),
                  [
                    sym("+"),
                    [
                      sym("+"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("c"), sym("i"), 4n, 0n]],
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("c"), sym("i"), 4n, 4n]]
                    ],
                    [
                      sym("+"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("c"), sym("i"), 4n, 8n]],
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("c"), sym("i"), 4n, 12n]]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 4n]]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("n")],
              [
                sym("set!"),
                sym("s"),
                [
                  sym("+"),
                  sym("s"),
                  [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("c"), sym("i"), 4n, 0n]]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), sym("s")]
          ]
        ],
        [sym("aarch64"), [sym("tailcall"), "rt_w1x_i32_sum_avx", sym("p"), sym("n")]],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
              [sym("i"), sym("i64"), 0n],
              [sym("n4"), sym("i64"), [sym("and"), sym("n"), -4n]],
              [sym("s"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("n4")],
              [
                sym("set!"),
                sym("s"),
                [
                  sym("+"),
                  sym("s"),
                  [
                    sym("+"),
                    [
                      sym("+"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("c"), sym("i"), 4n, 0n]],
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("c"), sym("i"), 4n, 4n]]
                    ],
                    [
                      sym("+"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("c"), sym("i"), 4n, 8n]],
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("c"), sym("i"), 4n, 12n]]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 4n]]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("n")],
              [
                sym("set!"),
                sym("s"),
                [
                  sym("+"),
                  sym("s"),
                  [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("c"), sym("i"), 4n, 0n]]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), sym("s")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i32_vec_sum",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("w")], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 184n],
            [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("w")], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("n"), 1n]]
            ],
            [
              sym("tailcall"),
              "rt_w1d_i64_to_val",
              [sym("call"), "rt_w1d_i32_sum_lanes", [sym("+"), [sym("val->i64"), sym("v")], 11n], sym("n")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_i32_add_lanes",
      [
        [sym("dp"), sym("i64")],
        [sym("pa"), sym("i64")],
        [sym("pb"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("res"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ],
            [sym("tailcall"), "rt_w1x_i32_add_sse", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
          ],
          [sym("tailcall"), "rt_w1x_i32_add_avx", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
        ],
        [
          sym("aarch64"),
          [sym("tailcall"), "rt_w1x_i32_add_sse", sym("dp"), sym("pa"), sym("pb"), sym("n"), sym("res")]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("d"), sym("ptr"), [sym("i64->ptr"), sym("dp")]],
              [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
              [sym("y"), sym("ptr"), [sym("i64->ptr"), sym("pb")]],
              [sym("i"), sym("i64"), 0n],
              [sym("n2"), sym("i64"), [sym("and"), sym("n"), -2n]]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("n2")],
              [
                sym("storex"),
                sym("i32"),
                sym("d"),
                sym("i"),
                4n,
                0n,
                [
                  sym("trunc"),
                  sym("i32"),
                  [
                    sym("+"),
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 0n]],
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 0n]]
                  ]
                ]
              ],
              [
                sym("storex"),
                sym("i32"),
                sym("d"),
                sym("i"),
                4n,
                4n,
                [
                  sym("trunc"),
                  sym("i32"),
                  [
                    sym("+"),
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 4n]],
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 4n]]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 2n]]
            ],
            [
              sym("if"),
              [sym("<"), sym("i"), sym("n")],
              [
                sym("storex"),
                sym("i32"),
                sym("d"),
                sym("i"),
                4n,
                0n,
                [
                  sym("trunc"),
                  sym("i32"),
                  [
                    sym("+"),
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 0n]],
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 0n]]
                  ]
                ]
              ]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_i32_vec_add_slow",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("na"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 3n]
          ]
        ],
        [
          sym("if"),
          [
            sym("!="),
            sym("na"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 3n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_i32add_len"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("na"), 1n]]
        ],
        [
          sym("let*"),
          [
            [
              sym("totb"),
              sym("i64"),
              [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("na"), 2n]], 7n], -8n]
            ],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("na")],
          [
            sym("if"),
            [sym(">"), sym("na"), 0n],
            [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
          ],
          [
            sym("tailcall"),
            "rt_w1d_i32_add_lanes",
            [sym("+"), sym("p"), 16n],
            [sym("+"), [sym("val->i64"), sym("a")], 11n],
            [sym("+"), [sym("val->i64"), sym("b")], 11n],
            sym("na"),
            [sym("i64->val"), [sym("or"), sym("p"), 5n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i32_vec_add",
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
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5n], 248n], 184n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wa")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5n], 248n], 184n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wb")]
        ],
        [
          sym("let"),
          [[sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3n]]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), sym("na"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3n]],
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
            ],
            [sym("tailcall"), "rt_w1d_i32_vec_add_slow", sym("a"), sym("b")]
          ],
          [
            sym("let*"),
            [
              [
                sym("totb"),
                sym("i64"),
                [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("na"), 2n]], 7n], -8n]
              ],
              [sym("cur"), sym("i64"), [sym("hp-get")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
              [sym("tailcall"), "rt_w1d_i32_vec_add_slow", sym("a"), sym("b")]
            ],
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("na")],
              [
                sym("if"),
                [sym(">"), sym("na"), 0n],
                [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
              ]
            ],
            [
              sym("tailcall"),
              "rt_w1d_i32_add_lanes",
              [sym("+"), sym("cur"), 16n],
              [sym("+"), sym("wa"), 11n],
              [sym("+"), sym("wb"), 11n],
              sym("na"),
              [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 17 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_w1d_i32_dot_lanes` .. `rt_b_i32_vec_dot` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart17(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_i32_dot_lanes",
      [[sym("pa"), sym("i64")], [sym("pb"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("x"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
          [sym("y"), sym("ptr"), [sym("i64->ptr"), sym("pb")]],
          [sym("i"), sym("i64"), 0n],
          [sym("n8"), sym("i64"), [sym("and"), sym("n"), -8n]],
          [sym("sh"), sym("i64"), 0n],
          [sym("sl"), sym("i64"), 0n],
          [sym("rsum"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n8")],
          [
            sym("let"),
            [
              [sym("q"), sym("i64"), 0n],
              [
                sym("p"),
                sym("i64"),
                [
                  sym("*"),
                  [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 0n]],
                  [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 0n]]
                ]
              ]
            ],
            [sym("set!"), sym("q"), [sym("+"), sym("q"), [sym("sar"), sym("p"), 3n]]],
            [sym("set!"), sym("rsum"), [sym("+"), sym("rsum"), [sym("and"), sym("p"), 7n]]],
            [
              sym("set!"),
              sym("p"),
              [
                sym("*"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 4n]],
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 4n]]
              ]
            ],
            [sym("set!"), sym("q"), [sym("+"), sym("q"), [sym("sar"), sym("p"), 3n]]],
            [sym("set!"), sym("rsum"), [sym("+"), sym("rsum"), [sym("and"), sym("p"), 7n]]],
            [
              sym("set!"),
              sym("p"),
              [
                sym("*"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 8n]],
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 8n]]
              ]
            ],
            [sym("set!"), sym("q"), [sym("+"), sym("q"), [sym("sar"), sym("p"), 3n]]],
            [sym("set!"), sym("rsum"), [sym("+"), sym("rsum"), [sym("and"), sym("p"), 7n]]],
            [
              sym("set!"),
              sym("p"),
              [
                sym("*"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 12n]],
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 12n]]
              ]
            ],
            [sym("set!"), sym("q"), [sym("+"), sym("q"), [sym("sar"), sym("p"), 3n]]],
            [sym("set!"), sym("rsum"), [sym("+"), sym("rsum"), [sym("and"), sym("p"), 7n]]],
            [
              sym("set!"),
              sym("p"),
              [
                sym("*"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 16n]],
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 16n]]
              ]
            ],
            [sym("set!"), sym("q"), [sym("+"), sym("q"), [sym("sar"), sym("p"), 3n]]],
            [sym("set!"), sym("rsum"), [sym("+"), sym("rsum"), [sym("and"), sym("p"), 7n]]],
            [
              sym("set!"),
              sym("p"),
              [
                sym("*"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 20n]],
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 20n]]
              ]
            ],
            [sym("set!"), sym("q"), [sym("+"), sym("q"), [sym("sar"), sym("p"), 3n]]],
            [sym("set!"), sym("rsum"), [sym("+"), sym("rsum"), [sym("and"), sym("p"), 7n]]],
            [
              sym("set!"),
              sym("p"),
              [
                sym("*"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 24n]],
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 24n]]
              ]
            ],
            [sym("set!"), sym("q"), [sym("+"), sym("q"), [sym("sar"), sym("p"), 3n]]],
            [sym("set!"), sym("rsum"), [sym("+"), sym("rsum"), [sym("and"), sym("p"), 7n]]],
            [
              sym("set!"),
              sym("p"),
              [
                sym("*"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 28n]],
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 28n]]
              ]
            ],
            [sym("set!"), sym("q"), [sym("+"), sym("q"), [sym("sar"), sym("p"), 3n]]],
            [sym("set!"), sym("rsum"), [sym("+"), sym("rsum"), [sym("and"), sym("p"), 7n]]],
            [sym("set!"), sym("sh"), [sym("+"), sym("sh"), [sym("sar"), sym("q"), 29n]]],
            [
              sym("set!"),
              sym("sl"),
              [sym("+"), sym("sl"), [sym("shl"), [sym("and"), sym("q"), 536870911n], 3n]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("let"),
          [[sym("qt"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let"),
              [
                [
                  sym("p"),
                  sym("i64"),
                  [
                    sym("*"),
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("x"), sym("i"), 4n, 0n]],
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("y"), sym("i"), 4n, 0n]]
                  ]
                ]
              ],
              [sym("set!"), sym("qt"), [sym("+"), sym("qt"), [sym("sar"), sym("p"), 3n]]],
              [sym("set!"), sym("rsum"), [sym("+"), sym("rsum"), [sym("and"), sym("p"), 7n]]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("set!"), sym("sh"), [sym("+"), sym("sh"), [sym("sar"), sym("qt"), 29n]]],
          [
            sym("set!"),
            sym("sl"),
            [
              sym("+"),
              sym("sl"),
              [sym("+"), [sym("shl"), [sym("and"), sym("qt"), 536870911n], 3n], sym("rsum")]
            ]
          ]
        ],
        [sym("ret"), sym("sh"), sym("sl")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i32_vec_dot",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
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
              184n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wa")], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 0n], 248n],
              184n
            ]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wb")], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 8n]],
            [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 8n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("na"), sym("nb")],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("na"), 1n]]
          ],
          [
            sym("let-mv"),
            [[sym("sh"), sym("i64")], [sym("sl"), sym("i64")]],
            [
              sym("call"),
              "rt_w1d_i32_dot_lanes",
              [sym("+"), [sym("val->i64"), sym("a")], 11n],
              [sym("+"), [sym("val->i64"), sym("b")], 11n],
              sym("na")
            ],
            [
              sym("let*"),
              [
                [sym("lo"), sym("i64"), [sym("+"), [sym("shl"), sym("sh"), 32n], sym("sl")]],
                [
                  sym("hi"),
                  sym("i64"),
                  [sym("+"), [sym("sar"), sym("sh"), 32n], [sym("if"), [sym("u<"), sym("lo"), sym("sl")], 1n, 0n]]
                ]
              ],
              [sym("tailcall"), "rt_w1d_i128_to_val", sym("lo"), sym("hi")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 18 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_b_u8_vecp` .. `rt_b_u8_vec_ref` (6 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart18(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_u8_vecp",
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
            sym("if"),
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              248n
            ],
            [sym("true")],
            [null]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_len",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n], 248n],
            [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("vp"), 8n], 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_u8_vec_make_slow",
      [[sym("n"), sym("i64")], [sym("init"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 3n], 1n]]
      ],
      [
        sym("let*"),
        [
          [sym("bv"), sym("i8"), [sym("trunc"), sym("i8"), [sym("call"), "rt_w1d_val_to_u8", sym("init")]]],
          [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("n")], 7n], -8n]],
          [
            sym("ap"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym(">="), sym("n"), 256n], [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]],
              1n,
              0n
            ]
          ],
          [
            sym("p0"),
            sym("i64"),
            [
              sym("call"),
              "rt_alloc",
              [sym("if"), [sym("!="), sym("ap"), 0n], [sym("+"), sym("totb"), 40n], sym("totb")]
            ]
          ],
          [
            sym("r32"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("ap"), 0n], [sym("=="), [sym("and"), sym("p0"), 7n], 0n]],
              [sym("and"), [sym("+"), sym("p0"), 16n], 31n],
              0n
            ]
          ],
          [
            sym("pad"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("r32"), 0n],
              0n,
              [sym("if"), [sym("=="), sym("r32"), 24n], 40n, [sym("-"), 32n, sym("r32")]]
            ]
          ],
          [sym("tail"), sym("i64"), [sym("if"), [sym("!="), sym("ap"), 0n], [sym("-"), 40n, sym("pad")], 0n]],
          [sym("p"), sym("i64"), [sym("+"), sym("p0"), sym("pad")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [
          sym("if"),
          [sym("!="), sym("pad"), 0n],
          [
            sym("let"),
            [[sym("fp"), sym("ptr"), [sym("i64->ptr"), sym("p0")]]],
            [sym("store"), sym("i64"), sym("fp"), 0n, [sym("or"), [sym("shl"), sym("pad"), 8n], 248n]],
            [sym("store"), sym("i64"), sym("fp"), 8n, 0n]
          ]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 248n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
        [
          sym("if"),
          [sym("!="), sym("tail"), 0n],
          [
            sym("let"),
            [[sym("tp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("totb")]]]],
            [sym("store"), sym("i64"), sym("tp"), 0n, [sym("or"), [sym("shl"), sym("tail"), 8n], 248n]],
            [sym("store"), sym("i64"), sym("tp"), 8n, 0n]
          ]
        ],
        [
          sym("if"),
          [sym(">"), sym("n"), 0n],
          [
            sym("let*"),
            [
              [sym("w64"), sym("i64"), [sym("*"), [sym("zext"), sym("i64"), sym("bv")], 72340172838076673n]],
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]]],
              [sym("nw"), sym("i64"), [sym("shr"), sym("n"), 3n]],
              [sym("rem"), sym("i64"), [sym("and"), sym("n"), 7n]]
            ],
            [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n],
            [
              sym("if"),
              [sym("!="), sym("rem"), 0n],
              [
                sym("store"),
                sym("i64"),
                sym("dp"),
                [sym("shl"), sym("nw"), 3n],
                [sym("and"), sym("w64"), [sym("-"), [sym("shl"), 1n, [sym("shl"), sym("rem"), 3n]], 1n]]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("nw"), 24n],
              [
                sym("tailcall"),
                "rt_w1x_fill64",
                sym("dp"),
                sym("nw"),
                sym("w64"),
                [sym("i64->val"), [sym("or"), sym("p"), 5n]]
              ]
            ],
            [sym("memset"), sym("dp"), sym("bv"), sym("n")]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_make",
      [[sym("n_v"), sym("val")], [sym("init"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wn"), sym("i64"), [sym("val->i64"), sym("n_v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wn"), 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3n]]],
          [sym("if"), [sym("u>"), sym("n"), 268435456n], [sym("tailcall"), "rt_w1d_err_vsz_val", 268435456n]],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("init")]]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("tailcall"), "rt_w1d_u8_vec_make_slow", sym("n"), [sym("i64->val"), sym("wi")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("wi"), 7n], 6n],
                [sym("tailcall"), "rt_w1d_err_u8_rng_val"],
                [sym("tailcall"), "rt_w1d_err_not_num_val"]
              ]
            ],
            [
              sym("let"),
              [[sym("bv"), sym("i64"), [sym("sar"), sym("wi"), 3n]]],
              [sym("if"), [sym("u>"), sym("bv"), 255n], [sym("tailcall"), "rt_w1d_err_u8_rng_val"]],
              [
                sym("let*"),
                [
                  [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("n")], 7n], -8n]],
                  [sym("cur0"), sym("i64"), [sym("hp-get")]],
                  [sym("lim"), sym("i64"), [sym("hl-get")]],
                  [
                    sym("r32"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("and"), [sym(">="), sym("n"), 256n], [sym("=="), [sym("and"), sym("cur0"), 7n], 0n]],
                      [sym("and"), [sym("+"), sym("cur0"), 16n], 31n],
                      0n
                    ]
                  ],
                  [
                    sym("pad"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), sym("r32"), 0n],
                      0n,
                      [sym("if"), [sym("=="), sym("r32"), 24n], 40n, [sym("-"), 32n, sym("r32")]]
                    ]
                  ],
                  [sym("cur"), sym("i64"), [sym("+"), sym("cur0"), sym("pad")]],
                  [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u<"), sym("cur"), sym("cur0")],
                    [sym("u<"), sym("nxt"), sym("cur")],
                    [sym("u>"), sym("nxt"), sym("lim")]
                  ],
                  [sym("tailcall"), "rt_w1d_u8_vec_make_slow", sym("n"), [sym("i64->val"), sym("wi")]]
                ],
                [sym("hp-set"), sym("nxt")],
                [
                  sym("if"),
                  [sym("!="), sym("pad"), 0n],
                  [
                    sym("let"),
                    [[sym("fp"), sym("ptr"), [sym("i64->ptr"), sym("cur0")]]],
                    [sym("store"), sym("i64"), sym("fp"), 0n, [sym("or"), [sym("shl"), sym("pad"), 8n], 248n]],
                    [sym("store"), sym("i64"), sym("fp"), 8n, 0n]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                  [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 248n]],
                  [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
                  [
                    sym("if"),
                    [sym(">"), sym("n"), 0n],
                    [
                      sym("let*"),
                      [
                        [sym("w64"), sym("i64"), [sym("*"), sym("bv"), 72340172838076673n]],
                        [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
                        [sym("nw"), sym("i64"), [sym("shr"), sym("n"), 3n]],
                        [sym("rem"), sym("i64"), [sym("and"), sym("n"), 7n]]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("rem"), 0n],
                        [
                          sym("store"),
                          sym("i64"),
                          sym("dp"),
                          [sym("shl"), sym("nw"), 3n],
                          [sym("and"), sym("w64"), [sym("-"), [sym("shl"), 1n, [sym("shl"), sym("rem"), 3n]], 1n]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym(">="), sym("nw"), 24n],
                        [
                          sym("tailcall"),
                          "rt_w1x_fill64",
                          sym("dp"),
                          sym("nw"),
                          sym("w64"),
                          [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
                        ]
                      ],
                      [
                        sym("let"),
                        [[sym("q"), sym("i64"), sym("nw")]],
                        [
                          sym("while"),
                          [sym(">="), sym("q"), 4n],
                          [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")],
                          [sym("store"), sym("i64"), sym("dp"), 8n, sym("w64")],
                          [sym("store"), sym("i64"), sym("dp"), 16n, sym("w64")],
                          [sym("store"), sym("i64"), sym("dp"), 24n, sym("w64")],
                          [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                          [sym("set!"), sym("q"), [sym("-"), sym("q"), 4n]]
                        ],
                        [
                          sym("while"),
                          [sym(">"), sym("q"), 0n],
                          [sym("store"), sym("i64"), sym("dp"), 0n, sym("w64")],
                          [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8n]],
                          [sym("set!"), sym("q"), [sym("-"), sym("q"), 1n]]
                        ]
                      ]
                    ]
                  ],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_from_list",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("lst")], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", 1n]
          ],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
          [
            sym("if"),
            [sym(">"), sym("n"), 268435456n],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("n")], 7n], -8n]],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
            [sym("c2"), sym("val"), sym("lst")],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 248n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
          [
            sym("if"),
            [sym(">"), sym("n"), 0n],
            [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]]],
                [sym("el"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
                [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
                [sym("bv"), sym("i8"), [sym("trunc"), sym("i8"), [sym("call"), "rt_w1d_val_to_u8", sym("el")]]]
              ],
              [sym("storex"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("i"), 1n, 16n, sym("bv")],
              [sym("set!"), sym("c2"), sym("tl")],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_ref",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("ptr"), [sym("i64->ptr"), sym("w")]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("ov"), -5n], 248n], 248n],
            [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
          ],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("ov"), 3n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("i"), sym("n")],
                [
                  sym("progn"),
                  [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                  [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                ]
              ],
              [
                sym("ret"),
                [
                  sym("fix-word"),
                  [sym("shl"), [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("ov"), sym("i"), 1n, 11n]], 3n]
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
 * Part 19 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_w1d_u8_vec_set_slow` .. `rt_fbip_u8_vec_copy_str` (6 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart19(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_u8_vec_set_slow",
      [[sym("v"), sym("val")], [sym("i"), sym("i64")], [sym("bv"), sym("i8")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("n"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 8n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6n], 1n]]
        ],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("n")], 7n], -8n]],
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
            [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("p"), 8n]],
            [sym("i64->ptr"), [sym("+"), sym("ov"), 8n]],
            [sym("-"), sym("totb"), 8n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("p")],
            0n,
            [sym("or"), [sym("shl"), sym("totb"), 8n], 248n]
          ],
          [sym("storex"), sym("i8"), [sym("i64->ptr"), sym("p")], sym("i"), 1n, 16n, sym("bv")],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 248n],
            [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
          ],
          [
            sym("let"),
            [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
            [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
                [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("i"), sym("n")],
                [
                  sym("progn"),
                  [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                  [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                ]
              ],
              [
                sym("let"),
                [[sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("wv"), 7n], 0n],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("wv"), 7n], 6n],
                    [sym("tailcall"), "rt_w1d_err_u8_rng_val"],
                    [sym("tailcall"), "rt_w1d_err_not_num_val"]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("bv"), sym("i64"), [sym("sar"), sym("wv"), 3n]]],
                  [sym("if"), [sym("u>"), sym("bv"), 255n], [sym("tailcall"), "rt_w1d_err_u8_rng_val"]],
                  [
                    sym("if"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                    [
                      sym("let*"),
                      [
                        [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("n")], 7n], -8n]],
                        [sym("cur"), sym("i64"), [sym("hp-get")]],
                        [sym("lim"), sym("i64"), [sym("hl-get")]],
                        [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("nxt"), sym("cur")], [sym("u<="), sym("nxt"), sym("lim")]],
                        [
                          sym("progn"),
                          [sym("hp-set"), sym("nxt")],
                          [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), sym("cur"), 8n]],
                            [sym("i64->ptr"), [sym("+"), sym("ov"), 8n]],
                            [sym("-"), sym("totb"), 8n]
                          ],
                          [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("cur")],
                            0n,
                            [sym("or"), [sym("shl"), sym("totb"), 8n], 248n]
                          ],
                          [
                            sym("storex"),
                            sym("i8"),
                            [sym("i64->ptr"), sym("cur")],
                            sym("i"),
                            1n,
                            16n,
                            [sym("trunc"), sym("i8"), sym("bv")]
                          ],
                          [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("tailcall"),
                    "rt_w1d_u8_vec_set_slow",
                    sym("v"),
                    sym("i"),
                    [sym("trunc"), sym("i8"), sym("bv")]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_u8_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_b_u8_vec_set", sym("v"), sym("idx"), sym("val_v")]
      ],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 248n],
            [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
          ],
          [
            sym("let*"),
            [
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
              [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
              [sym("lo"), sym("i64"), [sym("select"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("or"), [sym("u<"), sym("ov"), sym("lo")], [sym("u>="), sym("ov"), sym("ne")]],
                [
                  sym("or"),
                  [sym("!="), sym("ab"), 0n],
                  [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
                  [
                    sym("and"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 0n],
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 3n]
                  ],
                  [sym("u<"), sym("ov"), [sym("tc-load"), sym("old-start")]],
                  [sym("u>="), sym("ov"), [sym("tc-load"), sym("old-bump")]]
                ]
              ],
              [sym("tailcall"), "rt_b_u8_vec_set", sym("v"), sym("idx"), sym("val_v")]
            ],
            [
              sym("let"),
              [[sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]],
              [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
              [
                sym("let"),
                [
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
                  [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
                ],
                [
                  sym("if"),
                  [sym("u>="), sym("i"), sym("n")],
                  [
                    sym("progn"),
                    [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
                    [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("wv"), sym("i64"), [sym("val->i64"), sym("val_v")]]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("wv"), 7n], 0n],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("wv"), 7n], 6n],
                      [sym("tailcall"), "rt_w1d_err_u8_rng_val"],
                      [sym("tailcall"), "rt_w1d_err_not_num_val"]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("bv"), sym("i64"), [sym("sar"), sym("wv"), 3n]]],
                    [sym("if"), [sym("u>"), sym("bv"), 255n], [sym("tailcall"), "rt_w1d_err_u8_rng_val"]],
                    [
                      sym("storex"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("ov")],
                      sym("i"),
                      1n,
                      16n,
                      [sym("trunc"), sym("i8"), sym("bv")]
                    ],
                    [sym("ret"), sym("v")]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_u8_copy_str_alloc",
      [[sym("v"), sym("val")], [sym("i"), sym("i64")], [sym("s"), sym("val")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("len"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], 3n]
          ],
          [sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("len"), 23n], -8n]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("total"), 6n]]]
        ],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("call"), "rt_alloc", sym("total")]],
            [sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("obj"), 8n]],
            [sym("i64->ptr"), [sym("+"), sym("src"), 8n]],
            [sym("-"), sym("total"), 8n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("obj")],
            0n,
            [sym("or"), [sym("shl"), sym("total"), 8n], 248n]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("obj"), 16n], sym("i")]],
            [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 14n]],
            sym("n")
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_u8_copy_str",
      [
        [sym("v"), sym("val")],
        [sym("off"), sym("val")],
        [sym("s"), sym("val")],
        [sym("affine"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("wo"), sym("i64"), [sym("val->i64"), sym("off")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("vw"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vw")], -5n], 248n], 248n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("vw")]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("tailcall"), "rt_w1d_err_not_str_val"]
        ],
        [sym("if"), [sym("!="), [sym("and"), sym("wo"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("let"),
          [
            [sym("i"), sym("i64"), [sym("sar"), sym("wo"), 3n]],
            [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vw")], 3n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("i"), sym("len")],
              [sym("u>"), sym("n"), [sym("-"), sym("len"), sym("i")]]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("i64->val"), sym("vw")]]],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("affine"), 0n], [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]],
            [
              sym("tailcall"),
              "rt_w1d_u8_copy_str_alloc",
              [sym("i64->val"), sym("vw")],
              sym("i"),
              [sym("i64->val"), sym("ws")],
              sym("n")
            ]
          ],
          [
            sym("let*"),
            [
              [sym("obj"), sym("i64"), [sym("-"), sym("vw"), 5n]],
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
              [sym("lo"), sym("i64"), [sym("select"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [
                  sym("or"),
                  [sym("u<"), sym("obj"), sym("lo")],
                  [sym("u>="), sym("obj"), [sym("tc-load"), sym("nursery-end")]]
                ],
                [
                  sym("or"),
                  [sym("!="), sym("ab"), 0n],
                  [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
                  [
                    sym("and"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 0n],
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 3n]
                  ],
                  [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-start")]],
                  [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-bump")]]
                ]
              ],
              [
                sym("tailcall"),
                "rt_w1d_u8_copy_str_alloc",
                [sym("i64->val"), sym("vw")],
                sym("i"),
                [sym("i64->val"), sym("ws")],
                sym("n")
              ]
            ]
          ],
          [
            sym("impl"),
            [
              sym("x86-64"),
              [
                sym("if"),
                [sym("u<="), sym("n"), 64n],
                [
                  sym("tailcall"),
                  "rt_w1f_u8_copy_short",
                  [sym("i64->val"), sym("vw")],
                  [sym("+"), [sym("+"), sym("vw"), 11n], sym("i")],
                  [sym("+"), sym("ws"), 14n],
                  sym("n")
                ]
              ]
            ],
            [sym("portable"), [sym("progn")]]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("vw"), 11n], sym("i")]],
            [sym("i64->ptr"), [sym("+"), sym("ws"), 14n]],
            sym("n")
          ],
          [sym("ret"), [sym("i64->val"), sym("vw")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_copy_str",
      [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w1d_u8_copy_str", sym("v"), sym("off"), sym("s"), 0n]
    ],
    [
      sym("routine"),
      "rt_fbip_u8_vec_copy_str",
      [[sym("v"), sym("val")], [sym("off"), sym("val")], [sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w1d_u8_copy_str", sym("v"), sym("off"), sym("s"), 1n]
    ]
  ];
}

/**
 * Part 20 of the Group D packed vector routine bundle assembled by xa-air-rt-w1d-pvec-routines:
 * `rt_w1d_u8_sum_lanes` .. `rt_w1d_u8_vec_find_full` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPvecPart20(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_u8_sum_lanes",
      [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("c"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("m0f"), sym("i64"), [sym("or"), 71777214294589695n, [sym("and"), sym("n"), 0n]]],
          [sym("nq"), sym("i64"), [sym("shr"), sym("n"), 5n]],
          [sym("tot"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym(">"), sym("nq"), 0n],
          [
            sym("let"),
            [
              [sym("blk"), sym("i64"), [sym("if"), [sym("u<"), sym("nq"), 64n], sym("nq"), 64n]],
              [sym("ln0"), sym("i64"), 0n],
              [sym("ln1"), sym("i64"), 0n]
            ],
            [sym("set!"), sym("nq"), [sym("-"), sym("nq"), sym("blk")]],
            [
              sym("while"),
              [sym(">"), sym("blk"), 0n],
              [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 0n]]],
                [
                  sym("set!"),
                  sym("ln0"),
                  [
                    sym("+"),
                    sym("ln0"),
                    [sym("+"), [sym("and"), sym("w"), sym("m0f")], [sym("and"), [sym("shr"), sym("w"), 8n], sym("m0f")]]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 8n]]],
                [
                  sym("set!"),
                  sym("ln0"),
                  [
                    sym("+"),
                    sym("ln0"),
                    [sym("+"), [sym("and"), sym("w"), sym("m0f")], [sym("and"), [sym("shr"), sym("w"), 8n], sym("m0f")]]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 16n]]],
                [
                  sym("set!"),
                  sym("ln1"),
                  [
                    sym("+"),
                    sym("ln1"),
                    [sym("+"), [sym("and"), sym("w"), sym("m0f")], [sym("and"), [sym("shr"), sym("w"), 8n], sym("m0f")]]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 24n]]],
                [
                  sym("set!"),
                  sym("ln1"),
                  [
                    sym("+"),
                    sym("ln1"),
                    [sym("+"), [sym("and"), sym("w"), sym("m0f")], [sym("and"), [sym("shr"), sym("w"), 8n], sym("m0f")]]
                  ]
                ]
              ],
              [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 32n]],
              [sym("set!"), sym("blk"), [sym("-"), sym("blk"), 1n]]
            ],
            [
              sym("let*"),
              [
                [
                  sym("a0"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("and"), sym("ln0"), 281470681808895n],
                    [sym("and"), [sym("shr"), sym("ln0"), 16n], 281470681808895n]
                  ]
                ],
                [
                  sym("a1"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("and"), sym("ln1"), 281470681808895n],
                    [sym("and"), [sym("shr"), sym("ln1"), 16n], 281470681808895n]
                  ]
                ],
                [sym("aa"), sym("i64"), [sym("+"), sym("a0"), sym("a1")]]
              ],
              [
                sym("set!"),
                sym("tot"),
                [
                  sym("+"),
                  sym("tot"),
                  [sym("+"), [sym("and"), sym("aa"), 4294967295n], [sym("shr"), sym("aa"), 32n]]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("nw"), sym("i64"), [sym("and"), [sym("shr"), sym("n"), 3n], 3n]], [sym("ln"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym(">"), sym("nw"), 0n],
            [
              sym("let"),
              [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("c"), 0n]]],
              [
                sym("set!"),
                sym("ln"),
                [
                  sym("+"),
                  sym("ln"),
                  [sym("+"), [sym("and"), sym("w"), sym("m0f")], [sym("and"), [sym("shr"), sym("w"), 8n], sym("m0f")]]
                ]
              ]
            ],
            [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 8n]],
            [sym("set!"), sym("nw"), [sym("-"), sym("nw"), 1n]]
          ],
          [
            sym("let"),
            [
              [
                sym("l2"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("and"), sym("ln"), 281470681808895n],
                  [sym("and"), [sym("shr"), sym("ln"), 16n], 281470681808895n]
                ]
              ]
            ],
            [
              sym("set!"),
              sym("tot"),
              [
                sym("+"),
                sym("tot"),
                [sym("+"), [sym("and"), sym("l2"), 4294967295n], [sym("shr"), sym("l2"), 32n]]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("r"), sym("i64"), [sym("and"), sym("n"), 7n]]],
          [
            sym("while"),
            [sym(">"), sym("r"), 0n],
            [
              sym("set!"),
              sym("tot"),
              [sym("+"), sym("tot"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("c"), 0n]]]
            ],
            [sym("set!"), sym("c"), [sym("ptr+"), sym("c"), 1n]],
            [sym("set!"), sym("r"), [sym("-"), sym("r"), 1n]]
          ]
        ],
        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("tot"), 3n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_u8_vec_sum_sb",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("n"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], 3n]
          ]
        ],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 3n], 1n]],
        [sym("tailcall"), "rt_w1d_u8_sum_lanes", [sym("+"), [sym("val->i64"), sym("v")], 11n], sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_sum",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 248n], 248n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("w")]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("tailcall"), "rt_w1d_u8_vec_sum_sb", sym("v")]
        ],
        [
          sym("tailcall"),
          "rt_w1d_u8_sum_lanes",
          [sym("+"), sym("w"), 11n],
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_u8_vec_find",
      [[sym("v"), sym("val")], [sym("bv"), sym("val")], [sym("start"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("bv")]],
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("start")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [sym("!="), [sym("and"), sym("wb"), 7n], 0n],
            [sym("!="), [sym("and"), sym("ws"), 7n], 0n],
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
          ],
          [sym("tailcall"), "rt_w1d_u8_vec_find_full", sym("v"), sym("bv"), sym("start")]
        ],
        [
          sym("let"),
          [
            [sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]],
            [sym("target"), sym("i64"), [sym("sar"), sym("wb"), 3n]],
            [sym("si"), sym("i64"), [sym("sar"), sym("ws"), 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 248n],
              [sym("u>"), sym("target"), 255n]
            ],
            [sym("tailcall"), "rt_w1d_u8_vec_find_full", sym("v"), sym("bv"), sym("start")]
          ],
          [
            sym("let"),
            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]]],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("si"), 0n], [sym(">"), sym("si"), sym("n")]],
              [sym("tailcall"), "rt_w1d_u8_vec_find_full", sym("v"), sym("bv"), sym("start")]
            ],
            [
              sym("tailcall"),
              "rt_w1d_find_byte_words",
              [sym("i64->ptr"), [sym("+"), sym("ov"), 16n]],
              sym("si"),
              sym("n"),
              sym("target")
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_u8_vec_find_full",
      [[sym("v"), sym("val")], [sym("bv"), sym("val")], [sym("start"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_not_u8v", sym("w")], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("ov"), sym("i64"), [sym("-"), sym("w"), 5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n], 248n],
            [sym("progn"), [sym("call-void"), "rt_err_not_u8v", sym("w")], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [sym("target"), sym("i64"), [sym("call"), "rt_w1d_val_to_u8", sym("bv")]],
              [sym("ws"), sym("i64"), [sym("val->i64"), sym("start")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("ws"), 7n], 0n],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [
                [
                  sym("n"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 8n]
                ],
                [sym("si"), sym("i64"), [sym("sar"), sym("ws"), 3n]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("si"), 0n], [sym(">"), sym("si"), sym("n")]],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [
                  sym("call-void"),
                  "rt_w1d_sb_charge",
                  [sym("+"), [sym("shr"), [sym("-"), sym("n"), sym("si")], 3n], 1n]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("idx"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_w1d_find_byte_raw",
                      [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5n], 16n],
                      sym("n"),
                      sym("si"),
                      sym("target")
                    ]
                  ]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3n]]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Branchless 8-way bitmask+ctz range-filter & scatter-add/histogram kernels over packed vectors (pure, portable). */
// local
function xaAirRtW1dPvecFilter(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_i32_filter_write",
      [
        [sym("vp"), sym("ptr")],
        [sym("dst"), sym("ptr")],
        [sym("lo"), sym("i64")],
        [sym("hi"), sym("i64")],
        [sym("min_v"), sym("i64")],
        [sym("span"), sym("i64")],
        [sym("k_lim"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ],
            [
              sym("tailcall"),
              "rt_w1x_i32_filter_write_avx",
              sym("vp"),
              sym("dst"),
              sym("lo"),
              sym("hi"),
              sym("min_v"),
              [sym("+"), sym("min_v"), sym("span")],
              sym("k_lim")
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [sym("i"), sym("i64"), sym("lo")],
          [sym("lim4"), sym("i64"), [sym("-"), sym("hi"), 3n]],
          [sym("k"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("lim4")],
          [
            sym("let*"),
            [
              [
                sym("m0"),
                sym("i64"),
                [
                  sym("select"),
                  [
                    sym("u<="),
                    [
                      sym("-"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 0n]],
                      sym("min_v")
                    ],
                    sym("span")
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("m1"),
                sym("i64"),
                [
                  sym("select"),
                  [
                    sym("u<="),
                    [
                      sym("-"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 4n]],
                      sym("min_v")
                    ],
                    sym("span")
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("m2"),
                sym("i64"),
                [
                  sym("select"),
                  [
                    sym("u<="),
                    [
                      sym("-"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 8n]],
                      sym("min_v")
                    ],
                    sym("span")
                  ],
                  1n,
                  0n
                ]
              ],
              [
                sym("m3"),
                sym("i64"),
                [
                  sym("select"),
                  [
                    sym("u<="),
                    [
                      sym("-"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 12n]],
                      sym("min_v")
                    ],
                    sym("span")
                  ],
                  1n,
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("u<="), [sym("+"), sym("k"), 4n], sym("k_lim")],
              [
                sym("progn"),
                [sym("storex"), sym("i32"), sym("dst"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("i")]],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), sym("m0")]],
                [
                  sym("storex"),
                  sym("i32"),
                  sym("dst"),
                  sym("k"),
                  4n,
                  0n,
                  [sym("trunc"), sym("i32"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), sym("m1")]],
                [
                  sym("storex"),
                  sym("i32"),
                  sym("dst"),
                  sym("k"),
                  4n,
                  0n,
                  [sym("trunc"), sym("i32"), [sym("+"), sym("i"), 2n]]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), sym("m2")]],
                [
                  sym("storex"),
                  sym("i32"),
                  sym("dst"),
                  sym("k"),
                  4n,
                  0n,
                  [sym("trunc"), sym("i32"), [sym("+"), sym("i"), 3n]]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), sym("m3")]]
              ],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("m0"), 0n],
                  [
                    sym("progn"),
                    [sym("storex"), sym("i32"), sym("dst"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("i")]],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("m1"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("storex"),
                      sym("i32"),
                      sym("dst"),
                      sym("k"),
                      4n,
                      0n,
                      [sym("trunc"), sym("i32"), [sym("+"), sym("i"), 1n]]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("m2"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("storex"),
                      sym("i32"),
                      sym("dst"),
                      sym("k"),
                      4n,
                      0n,
                      [sym("trunc"), sym("i32"), [sym("+"), sym("i"), 2n]]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("m3"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("storex"),
                      sym("i32"),
                      sym("dst"),
                      sym("k"),
                      4n,
                      0n,
                      [sym("trunc"), sym("i32"), [sym("+"), sym("i"), 3n]]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 4n]]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("hi")],
          [
            sym("if"),
            [
              sym("u<="),
              [
                sym("-"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 0n]],
                sym("min_v")
              ],
              sym("span")
            ],
            [
              sym("progn"),
              [sym("storex"), sym("i32"), sym("dst"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("i")]],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("k")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_i32_filter_count",
      [
        [sym("vp"), sym("ptr")],
        [sym("lo"), sym("i64")],
        [sym("hi"), sym("i64")],
        [sym("min_v"), sym("i64")],
        [sym("span"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ],
            [
              sym("tailcall"),
              "rt_w1x_i32_filter_count_avx",
              sym("vp"),
              sym("lo"),
              sym("hi"),
              sym("min_v"),
              [sym("+"), sym("min_v"), sym("span")]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [sym("i"), sym("i64"), sym("lo")],
          [sym("lim8"), sym("i64"), [sym("-"), sym("hi"), 7n]],
          [sym("k"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("lim8")],
          [
            sym("let*"),
            [
              [
                sym("c0"),
                sym("i64"),
                [
                  sym("+"),
                  [
                    sym("select"),
                    [
                      sym("u<="),
                      [
                        sym("-"),
                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 0n]],
                        sym("min_v")
                      ],
                      sym("span")
                    ],
                    1n,
                    0n
                  ],
                  [
                    sym("select"),
                    [
                      sym("u<="),
                      [
                        sym("-"),
                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 4n]],
                        sym("min_v")
                      ],
                      sym("span")
                    ],
                    1n,
                    0n
                  ]
                ]
              ],
              [
                sym("c1"),
                sym("i64"),
                [
                  sym("+"),
                  [
                    sym("select"),
                    [
                      sym("u<="),
                      [
                        sym("-"),
                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 8n]],
                        sym("min_v")
                      ],
                      sym("span")
                    ],
                    1n,
                    0n
                  ],
                  [
                    sym("select"),
                    [
                      sym("u<="),
                      [
                        sym("-"),
                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 12n]],
                        sym("min_v")
                      ],
                      sym("span")
                    ],
                    1n,
                    0n
                  ]
                ]
              ],
              [
                sym("c2"),
                sym("i64"),
                [
                  sym("+"),
                  [
                    sym("select"),
                    [
                      sym("u<="),
                      [
                        sym("-"),
                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 16n]],
                        sym("min_v")
                      ],
                      sym("span")
                    ],
                    1n,
                    0n
                  ],
                  [
                    sym("select"),
                    [
                      sym("u<="),
                      [
                        sym("-"),
                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 20n]],
                        sym("min_v")
                      ],
                      sym("span")
                    ],
                    1n,
                    0n
                  ]
                ]
              ],
              [
                sym("c3"),
                sym("i64"),
                [
                  sym("+"),
                  [
                    sym("select"),
                    [
                      sym("u<="),
                      [
                        sym("-"),
                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 24n]],
                        sym("min_v")
                      ],
                      sym("span")
                    ],
                    1n,
                    0n
                  ],
                  [
                    sym("select"),
                    [
                      sym("u<="),
                      [
                        sym("-"),
                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 28n]],
                        sym("min_v")
                      ],
                      sym("span")
                    ],
                    1n,
                    0n
                  ]
                ]
              ]
            ],
            [
              sym("set!"),
              sym("k"),
              [sym("+"), sym("k"), [sym("+"), [sym("+"), sym("c0"), sym("c1")], [sym("+"), sym("c2"), sym("c3")]]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("hi")],
          [
            sym("let"),
            [
              [
                sym("d0"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 0n]]
              ]
            ],
            [
              sym("set!"),
              sym("k"),
              [
                sym("+"),
                sym("k"),
                [sym("select"), [sym("u<="), [sym("-"), sym("d0"), sym("min_v")], sym("span")], 1n, 0n]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), sym("k")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i32_vec_filter_range",
      [
        [sym("v"), sym("val")],
        [sym("lo_v"), sym("val")],
        [sym("hi_v"), sym("val")],
        [sym("min_val"), sym("val")],
        [sym("max_val"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wv")]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5n], 248n], 184n],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wv")]
        ],
        [
          sym("let"),
          [
            [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
            [sym("whi"), sym("i64"), [sym("val->i64"), sym("hi_v")]],
            [sym("wmn"), sym("i64"), [sym("val->i64"), sym("min_val")]],
            [sym("wmx"), sym("i64"), [sym("val->i64"), sym("max_val")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wlo"), 7n], 0n],
              [sym("!="), [sym("and"), sym("whi"), 7n], 0n],
              [sym("!="), [sym("and"), sym("wmn"), 7n], 0n],
              [sym("!="), [sym("and"), sym("wmx"), 7n], 0n]
            ],
            [sym("tailcall"), "rt_w1d_err_not_num_val"]
          ],
          [
            sym("let"),
            [
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3n]],
              [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3n]],
              [sym("hi"), sym("i64"), [sym("sar"), sym("whi"), 3n]],
              [sym("mn"), sym("i64"), [sym("sar"), sym("wmn"), 3n]],
              [sym("mx"), sym("i64"), [sym("sar"), sym("wmx"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("lo"), 0n],
                [sym("<"), sym("hi"), sym("lo")],
                [sym(">"), sym("hi"), sym("n")]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("mn"), -2147483648n],
                [sym(">"), sym("mn"), 2147483647n],
                [sym("<"), sym("mx"), -2147483648n],
                [sym(">"), sym("mx"), 2147483647n]
              ],
              [sym("tailcall"), "rt_w1d_err_i32_rng_val"]
            ],
            [
              sym("let"),
              [[sym("cnt"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]]],
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("cnt"), 5n]]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("cnt"), 0n], [sym(">"), sym("mn"), sym("mx")]],
                [
                  sym("let*"),
                  [
                    [sym("p0"), sym("i64"), [sym("call"), "rt_alloc", 16n]],
                    [sym("pp0"), sym("ptr"), [sym("i64->ptr"), sym("p0")]]
                  ],
                  [sym("store"), sym("i64"), sym("pp0"), 0n, [sym("or"), [sym("shl"), 16n, 8n], 184n]],
                  [sym("store"), sym("i64"), sym("pp0"), 8n, 0n],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("p0"), 5n]]]
                ]
              ],
              [
                sym("let"),
                [[sym("span"), sym("i64"), [sym("-"), sym("mx"), sym("mn")]]],
                [
                  sym("if"),
                  [sym("<="), sym("cnt"), 4096n],
                  [
                    sym("let*"),
                    [
                      [sym("sbuf"), sym("ptr"), [sym("alloca"), 16416n]],
                      [sym("sbuf_i"), sym("i64"), [sym("ptr->i64"), sym("sbuf")]],
                      [
                        sym("k"),
                        sym("i64"),
                        [
                          sym("call"),
                          "rt_w1d_i32_filter_write",
                          [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11n]],
                          sym("sbuf"),
                          sym("lo"),
                          sym("hi"),
                          sym("mn"),
                          sym("span"),
                          4104n
                        ]
                      ],
                      [sym("nb"), sym("i64"), [sym("shl"), sym("k"), 2n]],
                      [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("nb")], 7n], -8n]],
                      [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                      [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                    ],
                    [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]],
                    [sym("store"), sym("i64"), sym("pp"), 8n, sym("k")],
                    [
                      sym("if"),
                      [sym(">"), sym("nb"), 0n],
                      [
                        sym("progn"),
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("totb"), 8n]]],
                          0n,
                          0n
                        ],
                        [
                          sym("memcpy"),
                          [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
                          [sym("i64->ptr"), sym("sbuf_i")],
                          sym("nb")
                        ]
                      ]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("k"),
                        sym("i64"),
                        [
                          sym("call"),
                          "rt_w1d_i32_filter_count",
                          [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11n]],
                          sym("lo"),
                          sym("hi"),
                          sym("mn"),
                          sym("span")
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("k"), 0n],
                      [
                        sym("let*"),
                        [
                          [sym("p0"), sym("i64"), [sym("call"), "rt_alloc", 16n]],
                          [sym("pp0"), sym("ptr"), [sym("i64->ptr"), sym("p0")]]
                        ],
                        [sym("store"), sym("i64"), sym("pp0"), 0n, [sym("or"), [sym("shl"), 16n, 8n], 184n]],
                        [sym("store"), sym("i64"), sym("pp0"), 8n, 0n],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p0"), 5n]]]
                      ]
                    ],
                    [
                      sym("let*"),
                      [
                        [
                          sym("totb"),
                          sym("i64"),
                          [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("k"), 2n]], 7n], -8n]
                        ],
                        [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                      ],
                      [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]],
                      [sym("store"), sym("i64"), sym("pp"), 8n, sym("k")],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("totb"), 8n]]],
                        0n,
                        0n
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("_k2"),
                            sym("i64"),
                            [
                              sym("call"),
                              "rt_w1d_i32_filter_write",
                              [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11n]],
                              [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
                              sym("lo"),
                              sym("hi"),
                              sym("mn"),
                              sym("span"),
                              sym("k")
                            ]
                          ]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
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

/** Selection-vector f64 filter, dense i32 histogram, and f64 scatter-add routines (pure, portable). */
// local
function xaAirRtW1dPvecScatter(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_f64_vec_filter_sel",
      [
        [sym("v"), sym("val")],
        [sym("sel"), sym("val")],
        [sym("op_v"), sym("val")],
        [sym("lo_v"), sym("val")],
        [sym("hi_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("sel")]],
          [sym("wo"), sym("i64"), [sym("val->i64"), sym("op_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5n], 248n], 56n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wv")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5n], 248n], 184n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("ws")]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wo"), 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let*"),
          [[sym("op"), sym("i64"), [sym("sar"), sym("wo"), 3n]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("op"), 0n], [sym(">"), sym("op"), 2n]],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let*"),
            [
              [sym("lo"), sym("f64"), [sym("call"), "rt_w1d_val_to_f64", sym("lo_v")]],
              [sym("hi"), sym("f64"), [sym("call"), "rt_w1d_val_to_f64", sym("hi_v")]],
              [
                sym("vn"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("v")]], 3n]
              ],
              [
                sym("sn"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sel")]], 3n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("sn"), 5n]]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sn"), 0n],
              [
                sym("let*"),
                [
                  [sym("p0"), sym("i64"), [sym("call"), "rt_alloc", 16n]],
                  [sym("pp0"), sym("ptr"), [sym("i64->ptr"), sym("p0")]]
                ],
                [sym("store"), sym("i64"), sym("pp0"), 0n, [sym("or"), [sym("shl"), 16n, 8n], 184n]],
                [sym("store"), sym("i64"), sym("pp0"), 8n, 0n],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p0"), 5n]]]
              ]
            ],
            [
              sym("if"),
              [sym("<="), sym("sn"), 4096n],
              [
                sym("let*"),
                [
                  [sym("sbuf"), sym("ptr"), [sym("alloca"), 16388n]],
                  [sym("sbuf_i"), sym("i64"), [sym("ptr->i64"), sym("sbuf")]],
                  [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11n]]],
                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sel")], 11n]]],
                  [sym("j"), sym("i64"), 0n],
                  [sym("lim4"), sym("i64"), [sym("-"), sym("sn"), 3n]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("op"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("while"),
                      [sym("<"), sym("j"), sym("lim4")],
                      [
                        sym("let"),
                        [
                          [
                            sym("r0"),
                            sym("i64"),
                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 0n]]
                          ],
                          [
                            sym("r1"),
                            sym("i64"),
                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 4n]]
                          ],
                          [
                            sym("r2"),
                            sym("i64"),
                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 8n]]
                          ],
                          [
                            sym("r3"),
                            sym("i64"),
                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 12n]]
                          ]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("u>="), sym("r0"), sym("vn")],
                            [sym("u>="), sym("r1"), sym("vn")],
                            [sym("u>="), sym("r2"), sym("vn")],
                            [sym("u>="), sym("r3"), sym("vn")]
                          ],
                          [sym("tailcall"), "rt_prim_oob_val"]
                        ],
                        [
                          sym("let"),
                          [
                            [sym("x0"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r0"), 8n, 0n]],
                            [sym("x1"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r1"), 8n, 0n]],
                            [sym("x2"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r2"), 8n, 0n]],
                            [sym("x3"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r3"), 8n, 0n]]
                          ],
                          [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r0")]],
                          [
                            sym("set!"),
                            sym("k"),
                            [
                              sym("+"),
                              sym("k"),
                              [
                                sym("and"),
                                [sym("select"), [sym("f>="), sym("x0"), sym("lo")], 1n, 0n],
                                [sym("select"), [sym("f<="), sym("x0"), sym("hi")], 1n, 0n]
                              ]
                            ]
                          ],
                          [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r1")]],
                          [
                            sym("set!"),
                            sym("k"),
                            [
                              sym("+"),
                              sym("k"),
                              [
                                sym("and"),
                                [sym("select"), [sym("f>="), sym("x1"), sym("lo")], 1n, 0n],
                                [sym("select"), [sym("f<="), sym("x1"), sym("hi")], 1n, 0n]
                              ]
                            ]
                          ],
                          [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r2")]],
                          [
                            sym("set!"),
                            sym("k"),
                            [
                              sym("+"),
                              sym("k"),
                              [
                                sym("and"),
                                [sym("select"), [sym("f>="), sym("x2"), sym("lo")], 1n, 0n],
                                [sym("select"), [sym("f<="), sym("x2"), sym("hi")], 1n, 0n]
                              ]
                            ]
                          ],
                          [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r3")]],
                          [
                            sym("set!"),
                            sym("k"),
                            [
                              sym("+"),
                              sym("k"),
                              [
                                sym("and"),
                                [sym("select"), [sym("f>="), sym("x3"), sym("lo")], 1n, 0n],
                                [sym("select"), [sym("f<="), sym("x3"), sym("hi")], 1n, 0n]
                              ]
                            ]
                          ],
                          [sym("set!"), sym("j"), [sym("+"), sym("j"), 4n]]
                        ]
                      ]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("j"), sym("sn")],
                      [
                        sym("let"),
                        [
                          [
                            sym("r"),
                            sym("i64"),
                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 0n]]
                          ]
                        ],
                        [sym("if"), [sym("u>="), sym("r"), sym("vn")], [sym("tailcall"), "rt_prim_oob_val"]],
                        [
                          sym("let"),
                          [[sym("x"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r"), 8n, 0n]]],
                          [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r")]],
                          [
                            sym("set!"),
                            sym("k"),
                            [
                              sym("+"),
                              sym("k"),
                              [
                                sym("and"),
                                [sym("select"), [sym("f>="), sym("x"), sym("lo")], 1n, 0n],
                                [sym("select"), [sym("f<="), sym("x"), sym("hi")], 1n, 0n]
                              ]
                            ]
                          ],
                          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("op"), 1n],
                    [
                      sym("progn"),
                      [
                        sym("while"),
                        [sym("<"), sym("j"), sym("lim4")],
                        [
                          sym("let"),
                          [
                            [
                              sym("r0"),
                              sym("i64"),
                              [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 0n]]
                            ],
                            [
                              sym("r1"),
                              sym("i64"),
                              [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 4n]]
                            ],
                            [
                              sym("r2"),
                              sym("i64"),
                              [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 8n]]
                            ],
                            [
                              sym("r3"),
                              sym("i64"),
                              [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 12n]]
                            ]
                          ],
                          [
                            sym("if"),
                            [
                              sym("or"),
                              [sym("u>="), sym("r0"), sym("vn")],
                              [sym("u>="), sym("r1"), sym("vn")],
                              [sym("u>="), sym("r2"), sym("vn")],
                              [sym("u>="), sym("r3"), sym("vn")]
                            ],
                            [sym("tailcall"), "rt_prim_oob_val"]
                          ],
                          [
                            sym("let"),
                            [
                              [sym("x0"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r0"), 8n, 0n]],
                              [sym("x1"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r1"), 8n, 0n]],
                              [sym("x2"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r2"), 8n, 0n]],
                              [sym("x3"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r3"), 8n, 0n]]
                            ],
                            [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r0")]],
                            [
                              sym("set!"),
                              sym("k"),
                              [sym("+"), sym("k"), [sym("select"), [sym("f<"), sym("x0"), sym("hi")], 1n, 0n]]
                            ],
                            [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r1")]],
                            [
                              sym("set!"),
                              sym("k"),
                              [sym("+"), sym("k"), [sym("select"), [sym("f<"), sym("x1"), sym("hi")], 1n, 0n]]
                            ],
                            [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r2")]],
                            [
                              sym("set!"),
                              sym("k"),
                              [sym("+"), sym("k"), [sym("select"), [sym("f<"), sym("x2"), sym("hi")], 1n, 0n]]
                            ],
                            [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r3")]],
                            [
                              sym("set!"),
                              sym("k"),
                              [sym("+"), sym("k"), [sym("select"), [sym("f<"), sym("x3"), sym("hi")], 1n, 0n]]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 4n]]
                          ]
                        ]
                      ],
                      [
                        sym("while"),
                        [sym("<"), sym("j"), sym("sn")],
                        [
                          sym("let"),
                          [
                            [
                              sym("r"),
                              sym("i64"),
                              [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 0n]]
                            ]
                          ],
                          [sym("if"), [sym("u>="), sym("r"), sym("vn")], [sym("tailcall"), "rt_prim_oob_val"]],
                          [
                            sym("let"),
                            [[sym("x"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r"), 8n, 0n]]],
                            [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r")]],
                            [
                              sym("set!"),
                              sym("k"),
                              [sym("+"), sym("k"), [sym("select"), [sym("f<"), sym("x"), sym("hi")], 1n, 0n]]
                            ],
                            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("j"), sym("sn")],
                      [
                        sym("let"),
                        [
                          [
                            sym("r"),
                            sym("i64"),
                            [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 0n]]
                          ]
                        ],
                        [sym("if"), [sym("u>="), sym("r"), sym("vn")], [sym("tailcall"), "rt_prim_oob_val"]],
                        [
                          sym("let"),
                          [[sym("x"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r"), 8n, 0n]]],
                          [sym("storex"), sym("i32"), sym("sbuf"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r")]],
                          [
                            sym("set!"),
                            sym("k"),
                            [sym("+"), sym("k"), [sym("select"), [sym("f>"), sym("x"), sym("lo")], 1n, 0n]]
                          ],
                          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("nb"), sym("i64"), [sym("shl"), sym("k"), 2n]],
                    [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("nb")], 7n], -8n]],
                    [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
                  ],
                  [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]],
                  [sym("store"), sym("i64"), sym("pp"), 8n, sym("k")],
                  [
                    sym("if"),
                    [sym(">"), sym("nb"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("totb"), 8n]]],
                        0n,
                        0n
                      ],
                      [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
                        [sym("i64->ptr"), sym("sbuf_i")],
                        sym("nb")
                      ]
                    ]
                  ],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [sym("vp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11n]]],
                [sym("sp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sel")], 11n]]],
                [sym("j"), sym("i64"), 0n],
                [sym("k_tot"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("j"), sym("sn")],
                [
                  sym("let"),
                  [
                    [
                      sym("r"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp0"), sym("j"), 4n, 0n]]
                    ]
                  ],
                  [sym("if"), [sym("u>="), sym("r"), sym("vn")], [sym("tailcall"), "rt_prim_oob_val"]],
                  [
                    sym("let"),
                    [[sym("x"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp0"), sym("r"), 8n, 0n]]],
                    [
                      sym("set!"),
                      sym("k_tot"),
                      [
                        sym("+"),
                        sym("k_tot"),
                        [
                          sym("if"),
                          [sym("=="), sym("op"), 0n],
                          [
                            sym("and"),
                            [sym("select"), [sym("f>="), sym("x"), sym("lo")], 1n, 0n],
                            [sym("select"), [sym("f<="), sym("x"), sym("hi")], 1n, 0n]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("op"), 1n],
                            [sym("select"), [sym("f<"), sym("x"), sym("hi")], 1n, 0n],
                            [sym("select"), [sym("f>"), sym("x"), sym("lo")], 1n, 0n]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("k_tot"), 0n],
                [
                  sym("let*"),
                  [
                    [sym("p0"), sym("i64"), [sym("call"), "rt_alloc", 16n]],
                    [sym("pp0"), sym("ptr"), [sym("i64->ptr"), sym("p0")]]
                  ],
                  [sym("store"), sym("i64"), sym("pp0"), 0n, [sym("or"), [sym("shl"), 16n, 8n], 184n]],
                  [sym("store"), sym("i64"), sym("pp0"), 8n, 0n],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("p0"), 5n]]]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("totb"),
                    sym("i64"),
                    [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("k_tot"), 2n]], 7n], -8n]
                  ],
                  [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                  [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                  [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11n]]],
                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sel")], 11n]]],
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]],
                [sym("store"), sym("i64"), sym("pp"), 8n, sym("k_tot")],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("totb"), 8n]]],
                  0n,
                  0n
                ],
                [sym("set!"), sym("j"), 0n],
                [
                  sym("while"),
                  [sym("<"), sym("j"), sym("sn")],
                  [
                    sym("let*"),
                    [
                      [
                        sym("r"),
                        sym("i64"),
                        [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 0n]]
                      ],
                      [sym("x"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("r"), 8n, 0n]]
                    ],
                    [sym("storex"), sym("i32"), sym("dp"), sym("k"), 4n, 0n, [sym("trunc"), sym("i32"), sym("r")]],
                    [
                      sym("set!"),
                      sym("k"),
                      [
                        sym("+"),
                        sym("k"),
                        [
                          sym("if"),
                          [sym("=="), sym("op"), 0n],
                          [
                            sym("and"),
                            [sym("select"), [sym("f>="), sym("x"), sym("lo")], 1n, 0n],
                            [sym("select"), [sym("f<="), sym("x"), sym("hi")], 1n, 0n]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("op"), 1n],
                            [sym("select"), [sym("f<"), sym("x"), sym("hi")], 1n, 0n],
                            [sym("select"), [sym("f>"), sym("x"), sym("lo")], 1n, 0n]
                          ]
                        ]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("k"), sym("k_tot")], [sym("break")]]
                  ],
                  [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Dense i32 histogram and single-column f64 scatter-add routines (pure, portable). */
// local
function xaAirRtW1dPvecHist(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_i32_vec_hist",
      [
        [sym("idx"), sym("val")],
        [sym("lo_v"), sym("val")],
        [sym("hi_v"), sym("val")],
        [sym("nb_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]],
          [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
          [sym("whi"), sym("i64"), [sym("val->i64"), sym("hi_v")]],
          [sym("wnb"), sym("i64"), [sym("val->i64"), sym("nb_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wi"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], -5n], 248n], 184n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wi")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wlo"), 7n], 0n],
            [sym("!="), [sym("and"), sym("whi"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wnb"), 7n], 0n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], 3n]],
            [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3n]],
            [sym("hi"), sym("i64"), [sym("sar"), sym("whi"), 3n]],
            [sym("nb"), sym("i64"), [sym("sar"), sym("wnb"), 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("lo"), 0n],
              [sym("<"), sym("hi"), sym("lo")],
              [sym(">"), sym("hi"), sym("n")],
              [sym("<"), sym("nb"), 0n],
              [sym(">"), sym("nb"), 1048576n]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [
                sym("+"),
                [sym("+"), 1n, [sym("shr"), [sym("-"), sym("hi"), sym("lo")], 5n]],
                [sym("shr"), sym("nb"), 3n]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("nb"), 3n]]],
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]]]
            ],
            [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 136n]],
            [sym("store"), sym("i64"), sym("pp"), 8n, sym("nb")],
            [
              sym("if"),
              [sym(">"), sym("nb"), 0n],
              [sym("memset"), sym("dp"), [sym("trunc"), sym("i8"), 0n], [sym("shl"), sym("nb"), 3n]]
            ],
            [
              sym("let"),
              [
                [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("idx")], 11n]]],
                [sym("i"), sym("i64"), sym("lo")],
                [sym("lim4"), sym("i64"), [sym("-"), sym("hi"), 3n]]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("lim4")],
                [
                  sym("let"),
                  [
                    [
                      sym("g0"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4n, 0n]]
                    ],
                    [
                      sym("g1"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4n, 4n]]
                    ],
                    [
                      sym("g2"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4n, 8n]]
                    ],
                    [
                      sym("g3"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4n, 12n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("g0"), sym("nb")],
                    [
                      sym("storex"),
                      sym("i64"),
                      sym("dp"),
                      sym("g0"),
                      8n,
                      0n,
                      [sym("+"), [sym("loadx"), sym("i64"), sym("dp"), sym("g0"), 8n, 0n], 1n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("g1"), sym("nb")],
                    [
                      sym("storex"),
                      sym("i64"),
                      sym("dp"),
                      sym("g1"),
                      8n,
                      0n,
                      [sym("+"), [sym("loadx"), sym("i64"), sym("dp"), sym("g1"), 8n, 0n], 1n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("g2"), sym("nb")],
                    [
                      sym("storex"),
                      sym("i64"),
                      sym("dp"),
                      sym("g2"),
                      8n,
                      0n,
                      [sym("+"), [sym("loadx"), sym("i64"), sym("dp"), sym("g2"), 8n, 0n], 1n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("g3"), sym("nb")],
                    [
                      sym("storex"),
                      sym("i64"),
                      sym("dp"),
                      sym("g3"),
                      8n,
                      0n,
                      [sym("+"), [sym("loadx"), sym("i64"), sym("dp"), sym("g3"), 8n, 0n], 1n]
                    ]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 4n]]
                ]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("hi")],
                [
                  sym("let"),
                  [
                    [
                      sym("g"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4n, 0n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("g"), sym("nb")],
                    [
                      sym("storex"),
                      sym("i64"),
                      sym("dp"),
                      sym("g"),
                      8n,
                      0n,
                      [sym("+"), [sym("loadx"), sym("i64"), sym("dp"), sym("g"), 8n, 0n], 1n]
                    ]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_scatter_add",
      [
        [sym("idx"), sym("val")],
        [sym("vals"), sym("val")],
        [sym("lo_v"), sym("val")],
        [sym("hi_v"), sym("val")],
        [sym("nb_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]],
          [sym("wv"), sym("i64"), [sym("val->i64"), sym("vals")]],
          [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
          [sym("whi"), sym("i64"), [sym("val->i64"), sym("hi_v")]],
          [sym("wnb"), sym("i64"), [sym("val->i64"), sym("nb_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wi"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], -5n], 248n], 184n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wi")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5n], 248n], 56n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wv")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wlo"), 7n], 0n],
            [sym("!="), [sym("and"), sym("whi"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wnb"), 7n], 0n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("ni"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], 3n]],
            [sym("nv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3n]],
            [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3n]],
            [sym("hi"), sym("i64"), [sym("sar"), sym("whi"), 3n]],
            [sym("nb"), sym("i64"), [sym("sar"), sym("wnb"), 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("lo"), 0n],
              [sym("<"), sym("hi"), sym("lo")],
              [sym(">"), sym("hi"), sym("ni")],
              [sym(">"), sym("hi"), sym("nv")],
              [sym("<"), sym("nb"), 0n],
              [sym(">"), sym("nb"), 1048576n]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [
                sym("+"),
                [sym("+"), 1n, [sym("shr"), [sym("-"), sym("hi"), sym("lo")], 5n]],
                [sym("shr"), sym("nb"), 3n]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("nb"), 3n]]],
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]]]
            ],
            [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]],
            [sym("store"), sym("i64"), sym("pp"), 8n, sym("nb")],
            [
              sym("if"),
              [sym(">"), sym("nb"), 0n],
              [sym("memset"), sym("dp"), [sym("trunc"), sym("i8"), 0n], [sym("shl"), sym("nb"), 3n]]
            ],
            [
              sym("let"),
              [
                [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("idx")], 11n]]],
                [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("vals")], 11n]]],
                [sym("i"), sym("i64"), sym("lo")],
                [sym("lim4"), sym("i64"), [sym("-"), sym("hi"), 3n]]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("lim4")],
                [
                  sym("let"),
                  [
                    [
                      sym("g0"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4n, 0n]]
                    ],
                    [
                      sym("g1"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4n, 4n]]
                    ],
                    [
                      sym("g2"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4n, 8n]]
                    ],
                    [
                      sym("g3"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4n, 12n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("g0"), sym("nb")],
                    [
                      sym("storex"),
                      sym("f64"),
                      sym("dp"),
                      sym("g0"),
                      8n,
                      0n,
                      [
                        sym("fadd"),
                        [sym("loadx"), sym("f64"), sym("dp"), sym("g0"), 8n, 0n],
                        [sym("loadx"), sym("f64"), sym("vp"), sym("i"), 8n, 0n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("g1"), sym("nb")],
                    [
                      sym("storex"),
                      sym("f64"),
                      sym("dp"),
                      sym("g1"),
                      8n,
                      0n,
                      [
                        sym("fadd"),
                        [sym("loadx"), sym("f64"), sym("dp"), sym("g1"), 8n, 0n],
                        [sym("loadx"), sym("f64"), sym("vp"), sym("i"), 8n, 8n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("g2"), sym("nb")],
                    [
                      sym("storex"),
                      sym("f64"),
                      sym("dp"),
                      sym("g2"),
                      8n,
                      0n,
                      [
                        sym("fadd"),
                        [sym("loadx"), sym("f64"), sym("dp"), sym("g2"), 8n, 0n],
                        [sym("loadx"), sym("f64"), sym("vp"), sym("i"), 8n, 16n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("g3"), sym("nb")],
                    [
                      sym("storex"),
                      sym("f64"),
                      sym("dp"),
                      sym("g3"),
                      8n,
                      0n,
                      [
                        sym("fadd"),
                        [sym("loadx"), sym("f64"), sym("dp"), sym("g3"), 8n, 0n],
                        [sym("loadx"), sym("f64"), sym("vp"), sym("i"), 8n, 24n]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 4n]]
                ]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("hi")],
                [
                  sym("let"),
                  [
                    [
                      sym("g"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ip"), sym("i"), 4n, 0n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("g"), sym("nb")],
                    [
                      sym("storex"),
                      sym("f64"),
                      sym("dp"),
                      sym("g"),
                      8n,
                      0n,
                      [
                        sym("fadd"),
                        [sym("loadx"), sym("f64"), sym("dp"), sym("g"), 8n, 0n],
                        [sym("loadx"), sym("f64"), sym("vp"), sym("i"), 8n, 0n]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
          ]
        ]
      ]
    ]
  ];
}

/** General-purpose 8-way radix hash partitioner for i64 keys + f64 payloads (pure, GC-safe, 1-mul Fibonacci hash). */
// local
function xaAirRtW1dPvecRadix(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_i64_vec_radix_part8",
      [
        [sym("keys"), sym("val")],
        [sym("vals"), sym("val")],
        [sym("lo_v"), sym("val")],
        [sym("hi_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("keys")]],
          [sym("wv"), sym("i64"), [sym("val->i64"), sym("vals")]],
          [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
          [sym("whi"), sym("i64"), [sym("val->i64"), sym("hi_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], -5n], 248n], 136n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("wk")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5n], 248n], 56n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wv")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wlo"), 7n], 0n],
            [sym("!="), [sym("and"), sym("whi"), 7n], 0n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("nk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3n]],
            [sym("nv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3n]],
            [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3n]],
            [sym("hi"), sym("i64"), [sym("sar"), sym("whi"), 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("lo"), 0n],
              [sym("<"), sym("hi"), sym("lo")],
              [sym(">"), sym("hi"), sym("nk")],
              [sym(">"), sym("hi"), sym("nv")],
              [sym(">"), [sym("-"), sym("hi"), sym("lo")], 8388608n]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let"),
            [[sym("n"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("n"), 4n]]]
            ],
            [
              sym("let"),
              [
                [sym("cnts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]],
                [sym("cur_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 64n]]]
              ],
              [sym("memset"), [sym("i64->ptr"), sym("cnts_i")], [sym("trunc"), sym("i8"), 0n], 64n],
              [
                sym("let"),
                [
                  [sym("kp0"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("keys")], 11n]]],
                  [sym("cnts0"), sym("ptr"), [sym("i64->ptr"), sym("cnts_i")]],
                  [sym("i"), sym("i64"), sym("lo")],
                  [sym("lim2"), sym("i64"), [sym("-"), sym("hi"), 1n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("lim2")],
                  [
                    sym("let*"),
                    [
                      [sym("k0"), sym("i64"), [sym("loadx"), sym("i64"), sym("kp0"), sym("i"), 8n, 0n]],
                      [sym("k1"), sym("i64"), [sym("loadx"), sym("i64"), sym("kp0"), sym("i"), 8n, 8n]],
                      [
                        sym("b0"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [sym("*"), [sym("xor"), sym("k0"), [sym("shr"), sym("k0"), 32n]], -7046029254386353131n],
                          61n
                        ]
                      ],
                      [
                        sym("b1"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [sym("*"), [sym("xor"), sym("k1"), [sym("shr"), sym("k1"), 32n]], -7046029254386353131n],
                          61n
                        ]
                      ]
                    ],
                    [
                      sym("storex"),
                      sym("i64"),
                      sym("cnts0"),
                      sym("b0"),
                      8n,
                      0n,
                      [sym("+"), [sym("loadx"), sym("i64"), sym("cnts0"), sym("b0"), 8n, 0n], 1n]
                    ],
                    [
                      sym("storex"),
                      sym("i64"),
                      sym("cnts0"),
                      sym("b1"),
                      8n,
                      0n,
                      [sym("+"), [sym("loadx"), sym("i64"), sym("cnts0"), sym("b1"), 8n, 0n], 1n]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 2n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("i"), sym("hi")],
                  [
                    sym("let*"),
                    [
                      [sym("k"), sym("i64"), [sym("loadx"), sym("i64"), sym("kp0"), sym("i"), 8n, 0n]],
                      [
                        sym("b"),
                        sym("i64"),
                        [
                          sym("shr"),
                          [sym("*"), [sym("xor"), sym("k"), [sym("shr"), sym("k"), 32n]], -7046029254386353131n],
                          61n
                        ]
                      ]
                    ],
                    [
                      sym("storex"),
                      sym("i64"),
                      sym("cnts0"),
                      sym("b"),
                      8n,
                      0n,
                      [sym("+"), [sym("loadx"), sym("i64"), sym("cnts0"), sym("b"), 8n, 0n], 1n]
                    ]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("po"), sym("i64"), [sym("call"), "rt_alloc", 88n]],
                  [sym("ppo"), sym("ptr"), [sym("i64->ptr"), sym("po")]]
                ],
                [sym("store"), sym("i64"), sym("ppo"), 0n, [sym("or"), [sym("shl"), 88n, 8n], 136n]],
                [sym("store"), sym("i64"), sym("ppo"), 8n, 9n],
                [
                  sym("let"),
                  [
                    [sym("offs_v"), sym("val"), [sym("i64->val"), [sym("or"), sym("po"), 5n]]],
                    [sym("tot_b"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("acc"), sym("i64"), 0n],
                      [sym("cnts1"), sym("ptr"), [sym("i64->ptr"), sym("cnts_i")]],
                      [sym("cur1"), sym("ptr"), [sym("i64->ptr"), sym("cur_i")]],
                      [sym("b"), sym("i64"), 0n]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("b"), 8n],
                      [
                        sym("storex"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("po"), 16n]],
                        sym("b"),
                        8n,
                        0n,
                        sym("acc")
                      ],
                      [sym("storex"), sym("i64"), sym("cur1"), sym("b"), 8n, 0n, sym("acc")],
                      [
                        sym("set!"),
                        sym("acc"),
                        [sym("+"), sym("acc"), [sym("loadx"), sym("i64"), sym("cnts1"), sym("b"), 8n, 0n]]
                      ],
                      [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("po"), 16n]], 64n, sym("acc")]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("pk"), sym("i64"), [sym("call"), "rt_alloc", sym("tot_b")]],
                      [sym("ppk"), sym("ptr"), [sym("i64->ptr"), sym("pk")]]
                    ],
                    [sym("store"), sym("i64"), sym("ppk"), 0n, [sym("or"), [sym("shl"), sym("tot_b"), 8n], 136n]],
                    [sym("store"), sym("i64"), sym("ppk"), 8n, sym("n")],
                    [
                      sym("let"),
                      [[sym("pks_v"), sym("val"), [sym("i64->val"), [sym("or"), sym("pk"), 5n]]]],
                      [
                        sym("let*"),
                        [
                          [sym("pv"), sym("i64"), [sym("call"), "rt_alloc", sym("tot_b")]],
                          [sym("ppv"), sym("ptr"), [sym("i64->ptr"), sym("pv")]]
                        ],
                        [sym("store"), sym("i64"), sym("ppv"), 0n, [sym("or"), [sym("shl"), sym("tot_b"), 8n], 56n]],
                        [sym("store"), sym("i64"), sym("ppv"), 8n, sym("n")],
                        [
                          sym("let"),
                          [[sym("pvs_v"), sym("val"), [sym("i64->val"), [sym("or"), sym("pv"), 5n]]]],
                          [
                            sym("let"),
                            [
                              [sym("kp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("keys")], 11n]]],
                              [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("vals")], 11n]]],
                              [sym("dk"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("pks_v")], 11n]]],
                              [sym("dv"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("pvs_v")], 11n]]],
                              [sym("cur2"), sym("ptr"), [sym("i64->ptr"), sym("cur_i")]],
                              [sym("i"), sym("i64"), sym("lo")],
                              [sym("lim2"), sym("i64"), [sym("-"), sym("hi"), 1n]]
                            ],
                            [
                              sym("while"),
                              [sym("<"), sym("i"), sym("lim2")],
                              [
                                sym("let*"),
                                [
                                  [sym("k0"), sym("i64"), [sym("loadx"), sym("i64"), sym("kp"), sym("i"), 8n, 0n]],
                                  [sym("k1"), sym("i64"), [sym("loadx"), sym("i64"), sym("kp"), sym("i"), 8n, 8n]],
                                  [sym("v0"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("i"), 8n, 0n]],
                                  [sym("v1"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("i"), 8n, 8n]],
                                  [
                                    sym("b0"),
                                    sym("i64"),
                                    [
                                      sym("shr"),
                                      [sym("*"), [sym("xor"), sym("k0"), [sym("shr"), sym("k0"), 32n]], -7046029254386353131n],
                                      61n
                                    ]
                                  ],
                                  [
                                    sym("b1"),
                                    sym("i64"),
                                    [
                                      sym("shr"),
                                      [sym("*"), [sym("xor"), sym("k1"), [sym("shr"), sym("k1"), 32n]], -7046029254386353131n],
                                      61n
                                    ]
                                  ],
                                  [sym("p0"), sym("i64"), [sym("loadx"), sym("i64"), sym("cur2"), sym("b0"), 8n, 0n]]
                                ],
                                [sym("storex"), sym("i64"), sym("cur2"), sym("b0"), 8n, 0n, [sym("+"), sym("p0"), 1n]],
                                [sym("storex"), sym("i64"), sym("dk"), sym("p0"), 8n, 0n, sym("k0")],
                                [sym("storex"), sym("f64"), sym("dv"), sym("p0"), 8n, 0n, sym("v0")],
                                [
                                  sym("let"),
                                  [[sym("p1"), sym("i64"), [sym("loadx"), sym("i64"), sym("cur2"), sym("b1"), 8n, 0n]]],
                                  [sym("storex"), sym("i64"), sym("cur2"), sym("b1"), 8n, 0n, [sym("+"), sym("p1"), 1n]],
                                  [sym("storex"), sym("i64"), sym("dk"), sym("p1"), 8n, 0n, sym("k1")],
                                  [sym("storex"), sym("f64"), sym("dv"), sym("p1"), 8n, 0n, sym("v1")]
                                ],
                                [sym("set!"), sym("i"), [sym("+"), sym("i"), 2n]]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("<"), sym("i"), sym("hi")],
                              [
                                sym("let*"),
                                [
                                  [sym("k"), sym("i64"), [sym("loadx"), sym("i64"), sym("kp"), sym("i"), 8n, 0n]],
                                  [
                                    sym("b"),
                                    sym("i64"),
                                    [
                                      sym("shr"),
                                      [sym("*"), [sym("xor"), sym("k"), [sym("shr"), sym("k"), 32n]], -7046029254386353131n],
                                      61n
                                    ]
                                  ],
                                  [sym("pos"), sym("i64"), [sym("loadx"), sym("i64"), sym("cur2"), sym("b"), 8n, 0n]]
                                ],
                                [sym("storex"), sym("i64"), sym("cur2"), sym("b"), 8n, 0n, [sym("+"), sym("pos"), 1n]],
                                [sym("storex"), sym("i64"), sym("dk"), sym("pos"), 8n, 0n, sym("k")],
                                [
                                  sym("storex"),
                                  sym("f64"),
                                  sym("dv"),
                                  sym("pos"),
                                  8n,
                                  0n,
                                  [sym("loadx"), sym("f64"), sym("vp"), sym("i"), 8n, 0n]
                                ]
                              ]
                            ]
                          ],
                          [
                            sym("let"),
                            [[sym("tail_v"), sym("val"), [sym("call"), "rt_b_cons", sym("pks_v"), sym("pvs_v")]]],
                            [sym("ret"), [sym("call"), "rt_b_cons", sym("offs_v"), sym("tail_v")]]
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
  ];
}

/** General-purpose conditional 2-column dense key packer, open-addressing hash-sum, and count-distinct-sel. */
// local
function xaAirRtW1dPvecHash(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_i32_vec_pack_cond",
      [
        [sym("a"), sym("val")],
        [sym("b"), sym("val")],
        [sym("sh_v"), sym("val")],
        [sym("cv"), sym("val")],
        [sym("lo_v"), sym("val")],
        [sym("hi_v"), sym("val")],
        [sym("disc_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("cv")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wa"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5n], 248n], 184n],
            [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], -5n], 248n], 184n],
            [sym("!="), [sym("and"), sym("wc"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wc")], -5n], 248n], 184n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("wa")]
        ],
        [
          sym("let"),
          [
            [sym("wsh"), sym("i64"), [sym("val->i64"), sym("sh_v")]],
            [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
            [sym("whi"), sym("i64"), [sym("val->i64"), sym("hi_v")]],
            [sym("wds"), sym("i64"), [sym("val->i64"), sym("disc_v")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wsh"), 7n], 0n],
              [sym("!="), [sym("and"), sym("wlo"), 7n], 0n],
              [sym("!="), [sym("and"), sym("whi"), 7n], 0n],
              [sym("!="), [sym("and"), sym("wds"), 7n], 0n]
            ],
            [sym("tailcall"), "rt_w1d_err_not_num_val"]
          ],
          [
            sym("let"),
            [
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 3n]],
              [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 3n]],
              [sym("nc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wc")], 3n]],
              [sym("sh"), sym("i64"), [sym("sar"), sym("wsh"), 3n]],
              [sym("mn"), sym("i64"), [sym("sar"), sym("wlo"), 3n]],
              [sym("mx"), sym("i64"), [sym("sar"), sym("whi"), 3n]],
              [sym("disc"), sym("i64"), [sym("sar"), sym("wds"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), sym("n"), sym("nb")],
                [sym("!="), sym("n"), sym("nc")],
                [sym("<"), sym("sh"), 0n],
                [sym(">"), sym("sh"), 30n],
                [sym(">"), sym("mn"), sym("mx")],
                [sym("<"), sym("disc"), -2147483648n],
                [sym(">"), sym("disc"), 2147483647n]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("n"), 5n]]]
            ],
            [
              sym("let*"),
              [
                [
                  sym("totb"),
                  sym("i64"),
                  [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), 2n]], 7n], -8n]
                ],
                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                [sym("ap"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("a")], 11n]]],
                [sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("b")], 11n]]],
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("cv")], 11n]]],
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]]],
                [sym("span"), sym("i64"), [sym("-"), sym("mx"), sym("mn")]],
                [sym("bmask"), sym("i64"), [sym("-"), [sym("shl"), 1n, sym("sh")], 1n]],
                [sym("alim"), sym("i64"), [sym("shl"), 1n, [sym("-"), 31n, sym("sh")]]],
                [sym("i"), sym("i64"), 0n]
              ],
              [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 184n]],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
              [
                sym("if"),
                [sym(">"), sym("n"), 0n],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("totb"), 8n]]],
                  0n,
                  0n
                ]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("n")],
                [
                  sym("let*"),
                  [
                    [
                      sym("c"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("cp"), sym("i"), 4n, 0n]]
                    ],
                    [
                      sym("av"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ap"), sym("i"), 4n, 0n]]
                    ],
                    [
                      sym("bv"),
                      sym("i64"),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bp"), sym("i"), 4n, 0n]]
                    ],
                    [
                      sym("in_r"),
                      sym("i64"),
                      [sym("select"), [sym("u<="), [sym("-"), sym("c"), sym("mn")], sym("span")], 1n, 0n]
                    ]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("in_r"), 0n],
                      [sym("or"), [sym("u>="), sym("av"), sym("alim")], [sym("u>"), sym("bv"), sym("bmask")]]
                    ],
                    [sym("tailcall"), "rt_prim_oob_val"]
                  ],
                  [
                    sym("let*"),
                    [
                      [
                        sym("pk"),
                        sym("i64"),
                        [sym("or"), [sym("shl"), sym("av"), sym("sh")], [sym("and"), sym("bv"), sym("bmask")]]
                      ],
                      [sym("outv"), sym("i64"), [sym("select"), [sym("!="), sym("in_r"), 0n], sym("pk"), sym("disc")]]
                    ],
                    [sym("storex"), sym("i32"), sym("dp"), sym("i"), 4n, 0n, [sym("trunc"), sym("i32"), sym("outv")]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ]
                ]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_cdist_run",
      [
        [sym("kp"), sym("ptr")],
        [sym("sp"), sym("ptr")],
        [sym("hkp"), sym("ptr")],
        [sym("j_in"), sym("i64")],
        [sym("ctx"), sym("ptr")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("j"), sym("i64"), sym("j_in")],
          [sym("nk"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 0n]],
          [sym("ns"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 8n]],
          [sym("mask"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 16n]],
          [sym("salt"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 24n]],
          [sym("used"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 32n]],
          [
            sym("lim"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("mask"), 33554431n],
              [sym("+"), sym("mask"), 2n],
              [sym("+"), [sym("shr"), sym("mask"), 1n], 1n]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("ns")],
          [
            sym("let"),
            [
              [
                sym("r"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("j"), 4n, 0n]]
              ]
            ],
            [sym("if"), [sym("u>="), sym("r"), sym("nk")], [sym("ret"), -1n]],
            [
              sym("let"),
              [[sym("k"), sym("i64"), [sym("loadx"), sym("i64"), sym("kp"), sym("r"), 8n, 0n]]],
              [
                sym("if"),
                [sym("=="), sym("k"), 0n],
                [sym("store"), sym("i64"), sym("ctx"), 40n, 1n],
                [
                  sym("let*"),
                  [
                    [sym("x0"), sym("i64"), [sym("xor"), sym("k"), sym("salt")]],
                    [
                      sym("h"),
                      sym("i64"),
                      [sym("*"), [sym("xor"), sym("x0"), [sym("shr"), sym("x0"), 32n]], -7046029254386353131n]
                    ],
                    [sym("s"), sym("i64"), [sym("and"), [sym("shr"), sym("h"), 32n], sym("mask")]]
                  ],
                  [
                    sym("while"),
                    [sym("=="), 0n, 0n],
                    [
                      sym("let"),
                      [[sym("ek"), sym("i64"), [sym("loadx"), sym("i64"), sym("hkp"), sym("s"), 8n, 0n]]],
                      [sym("if"), [sym("=="), sym("ek"), sym("k")], [sym("break")]],
                      [
                        sym("if"),
                        [sym("=="), sym("ek"), 0n],
                        [
                          sym("progn"),
                          [sym("storex"), sym("i64"), sym("hkp"), sym("s"), 8n, 0n, sym("k")],
                          [sym("set!"), sym("used"), [sym("+"), sym("used"), 1n]],
                          [
                            sym("if"),
                            [sym(">="), sym("used"), sym("lim")],
                            [
                              sym("progn"),
                              [sym("store"), sym("i64"), sym("ctx"), 32n, sym("used")],
                              [sym("ret"), [sym("+"), sym("j"), 1n]]
                            ]
                          ],
                          [sym("break")]
                        ]
                      ],
                      [sym("set!"), sym("s"), [sym("and"), [sym("+"), sym("s"), 1n], sym("mask")]]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [sym("store"), sym("i64"), sym("ctx"), 32n, sym("used")],
        [sym("ret"), sym("j")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_count_distinct_sel",
      [[sym("keys"), sym("val")], [sym("sel"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("keys")]],
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("sel")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], -5n], 248n], 136n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("wk")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -5n], 248n], 184n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i32v_val", sym("ws")]
        ],
        [
          sym("let"),
          [
            [sym("nk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3n]],
            [sym("ns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 3n]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("ns"), 4n]]]
          ],
          [sym("if"), [sym("=="), sym("ns"), 0n], [sym("ret"), [sym("fix-word"), 0n]]],
          [
            sym("let"),
            [
              [sym("cap"), sym("i64"), 1024n],
              [sym("cmax"), sym("i64"), [sym("if"), [sym(">"), sym("ns"), 262144n], 1048576n, 8192n]]
            ],
            [
              sym("while"),
              [
                sym("and"),
                [sym("<"), sym("cap"), sym("cmax")],
                [sym("<"), sym("cap"), [sym("+"), sym("ns"), sym("ns")]]
              ],
              [sym("set!"), sym("cap"), [sym("shl"), sym("cap"), 1n]]
            ],
            [
              sym("let*"),
              [
                [
                  sym("hk"),
                  sym("val"),
                  [
                    sym("call"),
                    "rt_b_i64_vec_make",
                    [sym("fix-word"), [sym("shl"), sym("cap"), 3n]],
                    [sym("fix-word"), 0n]
                  ]
                ],
                [sym("ctx_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
                [sym("salt"), sym("i64"), sym("ctx_i")],
                [sym("used"), sym("i64"), 0n],
                [sym("j"), sym("i64"), 0n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 0n, sym("nk")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 8n, sym("ns")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 24n, sym("salt")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 32n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 40n, 0n],
              [
                sym("while"),
                [sym("<"), sym("j"), sym("ns")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 16n, [sym("-"), sym("cap"), 1n]],
                [
                  sym("set!"),
                  sym("j"),
                  [
                    sym("call"),
                    "rt_w1d_cdist_run",
                    [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("keys")], 11n]],
                    [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sel")], 11n]],
                    [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hk")], 11n]],
                    sym("j"),
                    [sym("i64->ptr"), sym("ctx_i")]
                  ]
                ],
                [sym("if"), [sym("<"), sym("j"), 0n], [sym("tailcall"), "rt_prim_oob_val"]],
                [sym("set!"), sym("used"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 32n]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("<"), sym("j"), sym("ns")],
                    [sym("<"), sym("cap"), 33554432n],
                    [sym(">="), [sym("shl"), sym("used"), 1n], sym("cap")]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("ncap"),
                        sym("i64"),
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("<"), sym("cap"), 16777216n],
                            [sym(">"), [sym("udiv"), [sym("*"), sym("used"), sym("ns")], sym("j")], sym("cap")]
                          ],
                          [sym("shl"), sym("cap"), 2n],
                          [sym("shl"), sym("cap"), 1n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                      [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("ncap"), 3n]]]
                    ],
                    [
                      sym("let*"),
                      [
                        [sym("nmask"), sym("i64"), [sym("-"), sym("ncap"), 1n]],
                        [
                          sym("nhk"),
                          sym("val"),
                          [
                            sym("call"),
                            "rt_b_i64_vec_make",
                            [sym("fix-word"), [sym("shl"), sym("ncap"), 3n]],
                            [sym("fix-word"), 0n]
                          ]
                        ],
                        [sym("nhkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("nhk")], 11n]]],
                        [sym("ohkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hk")], 11n]]],
                        [sym("p"), sym("i64"), 0n]
                      ],
                      [
                        sym("while"),
                        [sym("<"), sym("p"), sym("cap")],
                        [
                          sym("let"),
                          [[sym("ek"), sym("i64"), [sym("loadx"), sym("i64"), sym("ohkp"), sym("p"), 8n, 0n]]],
                          [
                            sym("if"),
                            [sym("!="), sym("ek"), 0n],
                            [
                              sym("let*"),
                              [
                                [sym("ex0"), sym("i64"), [sym("xor"), sym("ek"), sym("salt")]],
                                [
                                  sym("eh"),
                                  sym("i64"),
                                  [sym("*"), [sym("xor"), sym("ex0"), [sym("shr"), sym("ex0"), 32n]], -7046029254386353131n]
                                ],
                                [sym("es"), sym("i64"), [sym("and"), [sym("shr"), sym("eh"), 32n], sym("nmask")]]
                              ],
                              [
                                sym("while"),
                                [sym("!="), [sym("loadx"), sym("i64"), sym("nhkp"), sym("es"), 8n, 0n], 0n],
                                [sym("set!"), sym("es"), [sym("and"), [sym("+"), sym("es"), 1n], sym("nmask")]]
                              ],
                              [sym("storex"), sym("i64"), sym("nhkp"), sym("es"), 8n, 0n, sym("ek")]
                            ]
                          ]
                        ],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]
                      ],
                      [sym("set!"), sym("hk"), sym("nhk")],
                      [sym("set!"), sym("cap"), sym("ncap")]
                    ]
                  ]
                ]
              ],
              [
                sym("ret"),
                [
                  sym("fix-word"),
                  [
                    sym("shl"),
                    [sym("+"), sym("used"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 40n]],
                    3n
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

/** General-purpose dynamic open-addressing i64-key -> f64-sum hash aggregate (pure, GC-safe). */
// local
function xaAirRtW1dPvecHashSum(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hash_sum_run",
      [
        [sym("kp"), sym("ptr")],
        [sym("vp"), sym("ptr")],
        [sym("hkp"), sym("ptr")],
        [sym("hsp"), sym("ptr")],
        [sym("i_in"), sym("i64")],
        [sym("ctx"), sym("ptr")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("i"), sym("i64"), sym("i_in")],
          [sym("hi"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 0n]],
          [sym("mask"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 8n]],
          [sym("salt"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 16n]],
          [sym("used"), sym("i64"), [sym("load"), sym("i64"), sym("ctx"), 24n]],
          [
            sym("lim"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("mask"), 33554431n],
              [sym("+"), sym("mask"), 2n],
              [sym("+"), [sym("shr"), sym("mask"), 1n], 1n]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("hi")],
          [
            sym("let"),
            [
              [sym("k"), sym("i64"), [sym("loadx"), sym("i64"), sym("kp"), sym("i"), 8n, 0n]],
              [sym("xv"), sym("f64"), [sym("loadx"), sym("f64"), sym("vp"), sym("i"), 8n, 0n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("k"), 0n],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), sym("ctx"), 32n], 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("ctx"), 32n, 1n],
                  [sym("store"), sym("f64"), sym("ctx"), 40n, sym("xv")]
                ],
                [
                  sym("store"),
                  sym("f64"),
                  sym("ctx"),
                  40n,
                  [sym("fadd"), [sym("load"), sym("f64"), sym("ctx"), 40n], sym("xv")]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("x0"), sym("i64"), [sym("xor"), sym("k"), sym("salt")]],
                  [
                    sym("h"),
                    sym("i64"),
                    [sym("*"), [sym("xor"), sym("x0"), [sym("shr"), sym("x0"), 32n]], -7046029254386353131n]
                  ],
                  [sym("s"), sym("i64"), [sym("and"), [sym("shr"), sym("h"), 32n], sym("mask")]]
                ],
                [
                  sym("while"),
                  [sym("=="), 0n, 0n],
                  [
                    sym("let"),
                    [[sym("ek"), sym("i64"), [sym("loadx"), sym("i64"), sym("hkp"), sym("s"), 8n, 0n]]],
                    [
                      sym("if"),
                      [sym("=="), sym("ek"), sym("k")],
                      [
                        sym("progn"),
                        [
                          sym("storex"),
                          sym("f64"),
                          sym("hsp"),
                          sym("s"),
                          8n,
                          0n,
                          [sym("fadd"), [sym("loadx"), sym("f64"), sym("hsp"), sym("s"), 8n, 0n], sym("xv")]
                        ],
                        [sym("break")]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("ek"), 0n],
                      [
                        sym("progn"),
                        [sym("storex"), sym("i64"), sym("hkp"), sym("s"), 8n, 0n, sym("k")],
                        [sym("storex"), sym("f64"), sym("hsp"), sym("s"), 8n, 0n, sym("xv")],
                        [sym("set!"), sym("used"), [sym("+"), sym("used"), 1n]],
                        [
                          sym("if"),
                          [sym(">="), sym("used"), sym("lim")],
                          [
                            sym("progn"),
                            [sym("store"), sym("i64"), sym("ctx"), 24n, sym("used")],
                            [sym("ret"), [sym("+"), sym("i"), 1n]]
                          ]
                        ],
                        [sym("break")]
                      ]
                    ],
                    [sym("set!"), sym("s"), [sym("and"), [sym("+"), sym("s"), 1n], sym("mask")]]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("store"), sym("i64"), sym("ctx"), 24n, sym("used")],
        [sym("ret"), sym("i")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_i64_vec_hash_sum",
      [
        [sym("keys"), sym("val")],
        [sym("vals"), sym("val")],
        [sym("lo_v"), sym("val")],
        [sym("hi_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("keys")]],
          [sym("wv"), sym("i64"), [sym("val->i64"), sym("vals")]],
          [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
          [sym("whi"), sym("i64"), [sym("val->i64"), sym("hi_v")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], -5n], 248n], 136n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_i64v_val", sym("wk")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5n], 248n], 56n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_f64v_val", sym("wv")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wlo"), 7n], 0n],
            [sym("!="), [sym("and"), sym("whi"), 7n], 0n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("nk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3n]],
            [sym("nv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3n]],
            [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3n]],
            [sym("hi"), sym("i64"), [sym("sar"), sym("whi"), 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("lo"), 0n],
              [sym("<"), sym("hi"), sym("lo")],
              [sym(">"), sym("hi"), sym("nk")],
              [sym(">"), sym("hi"), sym("nv")]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let"),
            [[sym("n"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("n"), 4n]]]
            ],
            [
              sym("let"),
              [
                [sym("cap"), sym("i64"), 1024n],
                [sym("cmax"), sym("i64"), [sym("if"), [sym(">"), sym("n"), 262144n], 524288n, 8192n]]
              ],
              [
                sym("while"),
                [sym("and"), [sym("<"), sym("cap"), sym("cmax")], [sym("<"), sym("cap"), sym("n")]],
                [sym("set!"), sym("cap"), [sym("shl"), sym("cap"), 1n]]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("hk"),
                    sym("val"),
                    [
                      sym("call"),
                      "rt_b_i64_vec_make",
                      [sym("fix-word"), [sym("shl"), sym("cap"), 3n]],
                      [sym("fix-word"), 0n]
                    ]
                  ],
                  [sym("htot"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("cap"), 3n]]],
                  [sym("hsp0"), sym("i64"), [sym("call"), "rt_alloc", sym("htot")]]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("hsp0")],
                  0n,
                  [sym("or"), [sym("shl"), sym("htot"), 8n], 56n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hsp0")], 8n, sym("cap")],
                [
                  sym("let*"),
                  [
                    [sym("hs"), sym("val"), [sym("i64->val"), [sym("or"), sym("hsp0"), 5n]]],
                    [sym("ctx_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 48n]]],
                    [sym("salt"), sym("i64"), sym("ctx_i")],
                    [sym("used"), sym("i64"), 0n],
                    [sym("i"), sym("i64"), sym("lo")]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 0n, sym("hi")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 16n, sym("salt")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 24n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 32n, 0n],
                  [sym("store"), sym("f64"), [sym("i64->ptr"), sym("ctx_i")], 40n, [sym("bits->f64"), 0n]],
                  [
                    sym("while"),
                    [sym("<"), sym("i"), sym("hi")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 8n, [sym("-"), sym("cap"), 1n]],
                    [
                      sym("set!"),
                      sym("i"),
                      [
                        sym("call"),
                        "rt_w1d_hash_sum_run",
                        [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("keys")], 11n]],
                        [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("vals")], 11n]],
                        [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hk")], 11n]],
                        [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hs")], 11n]],
                        sym("i"),
                        [sym("i64->ptr"), sym("ctx_i")]
                      ]
                    ],
                    [sym("set!"), sym("used"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 24n]],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("<"), sym("i"), sym("hi")],
                        [sym("<"), sym("cap"), 33554432n],
                        [sym(">="), [sym("shl"), sym("used"), 1n], sym("cap")]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("ncap"),
                            sym("i64"),
                            [
                              sym("if"),
                              [
                                sym("and"),
                                [sym("<"), sym("cap"), 16777216n],
                                [
                                  sym(">"),
                                  [sym("udiv"), [sym("*"), sym("used"), sym("n")], [sym("-"), sym("i"), sym("lo")]],
                                  sym("cap")
                                ]
                              ],
                              [sym("shl"), sym("cap"), 2n],
                              [sym("shl"), sym("cap"), 1n]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("ncap"), 3n]]]
                        ],
                        [
                          sym("let*"),
                          [
                            [sym("nmask"), sym("i64"), [sym("-"), sym("ncap"), 1n]],
                            [
                              sym("nhk"),
                              sym("val"),
                              [
                                sym("call"),
                                "rt_b_i64_vec_make",
                                [sym("fix-word"), [sym("shl"), sym("ncap"), 3n]],
                                [sym("fix-word"), 0n]
                              ]
                            ],
                            [sym("ntot"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("ncap"), 3n]]],
                            [sym("np0"), sym("i64"), [sym("call"), "rt_alloc", sym("ntot")]]
                          ],
                          [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("np0")],
                            0n,
                            [sym("or"), [sym("shl"), sym("ntot"), 8n], 56n]
                          ],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("np0")], 8n, sym("ncap")],
                          [
                            sym("let*"),
                            [
                              [sym("nhs"), sym("val"), [sym("i64->val"), [sym("or"), sym("np0"), 5n]]],
                              [sym("nhkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("nhk")], 11n]]],
                              [sym("nhsp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("nhs")], 11n]]],
                              [sym("ohkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hk")], 11n]]],
                              [sym("ohsp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hs")], 11n]]],
                              [sym("p"), sym("i64"), 0n]
                            ],
                            [
                              sym("while"),
                              [sym("<"), sym("p"), sym("cap")],
                              [
                                sym("let"),
                                [[sym("ek"), sym("i64"), [sym("loadx"), sym("i64"), sym("ohkp"), sym("p"), 8n, 0n]]],
                                [
                                  sym("if"),
                                  [sym("!="), sym("ek"), 0n],
                                  [
                                    sym("let*"),
                                    [
                                      [sym("ev"), sym("f64"), [sym("loadx"), sym("f64"), sym("ohsp"), sym("p"), 8n, 0n]],
                                      [sym("ex0"), sym("i64"), [sym("xor"), sym("ek"), sym("salt")]],
                                      [
                                        sym("eh"),
                                        sym("i64"),
                                        [sym("*"), [sym("xor"), sym("ex0"), [sym("shr"), sym("ex0"), 32n]], -7046029254386353131n]
                                      ],
                                      [sym("es"), sym("i64"), [sym("and"), [sym("shr"), sym("eh"), 32n], sym("nmask")]]
                                    ],
                                    [
                                      sym("while"),
                                      [sym("!="), [sym("loadx"), sym("i64"), sym("nhkp"), sym("es"), 8n, 0n], 0n],
                                      [sym("set!"), sym("es"), [sym("and"), [sym("+"), sym("es"), 1n], sym("nmask")]]
                                    ],
                                    [sym("storex"), sym("i64"), sym("nhkp"), sym("es"), 8n, 0n, sym("ek")],
                                    [sym("storex"), sym("f64"), sym("nhsp"), sym("es"), 8n, 0n, sym("ev")]
                                  ]
                                ]
                              ],
                              [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]
                            ],
                            [sym("set!"), sym("hk"), sym("nhk")],
                            [sym("set!"), sym("hs"), sym("nhs")],
                            [sym("set!"), sym("cap"), sym("ncap")]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("hz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ctx_i")], 32n]],
                      [sym("total"), sym("i64"), [sym("+"), sym("used"), sym("hz")]],
                      [sym("otot"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("total"), 3n]]],
                      [sym("okp0"), sym("i64"), [sym("call"), "rt_alloc", sym("otot")]]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("okp0")],
                      0n,
                      [sym("or"), [sym("shl"), sym("otot"), 8n], 136n]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("okp0")], 8n, sym("total")],
                    [
                      sym("let*"),
                      [
                        [sym("ok"), sym("val"), [sym("i64->val"), [sym("or"), sym("okp0"), 5n]]],
                        [sym("osp0"), sym("i64"), [sym("call"), "rt_alloc", sym("otot")]]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("osp0")],
                        0n,
                        [sym("or"), [sym("shl"), sym("otot"), 8n], 56n]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("osp0")], 8n, sym("total")],
                      [
                        sym("let*"),
                        [
                          [sym("os"), sym("val"), [sym("i64->val"), [sym("or"), sym("osp0"), 5n]]],
                          [sym("okp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("ok")], 11n]]],
                          [sym("osp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("os")], 11n]]],
                          [sym("fhkp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hk")], 11n]]],
                          [sym("fhsp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hs")], 11n]]],
                          [sym("p"), sym("i64"), 0n],
                          [sym("dst"), sym("i64"), 0n]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("hz"), 0n],
                          [
                            sym("progn"),
                            [sym("storex"), sym("i64"), sym("okp"), 0n, 8n, 0n, 0n],
                            [
                              sym("storex"),
                              sym("f64"),
                              sym("osp"),
                              0n,
                              8n,
                              0n,
                              [sym("load"), sym("f64"), [sym("i64->ptr"), sym("ctx_i")], 40n]
                            ],
                            [sym("set!"), sym("dst"), 1n]
                          ]
                        ],
                        [
                          sym("while"),
                          [sym("<"), sym("p"), sym("cap")],
                          [
                            sym("let"),
                            [[sym("ek"), sym("i64"), [sym("loadx"), sym("i64"), sym("fhkp"), sym("p"), 8n, 0n]]],
                            [
                              sym("if"),
                              [sym("!="), sym("ek"), 0n],
                              [
                                sym("progn"),
                                [sym("storex"), sym("i64"), sym("okp"), sym("dst"), 8n, 0n, sym("ek")],
                                [
                                  sym("storex"),
                                  sym("f64"),
                                  sym("osp"),
                                  sym("dst"),
                                  8n,
                                  0n,
                                  [sym("loadx"), sym("f64"), sym("fhsp"), sym("p"), 8n, 0n]
                                ],
                                [sym("set!"), sym("dst"), [sym("+"), sym("dst"), 1n]]
                              ]
                            ]
                          ],
                          [sym("set!"), sym("p"), [sym("+"), sym("p"), 1n]]
                        ],
                        [sym("ret"), [sym("call"), "rt_b_cons", sym("ok"), sym("os")]]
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

/** f64-vec-make, the f64 twin of f32-vec-make: a fast bump-allocated fill and an exact slow path. */
// local
function xaAirRtW1dPvecF64Make(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_f64_vec_make_slow",
      [[sym("n"), sym("i64")], [sym("init"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), [sym("shr"), sym("n"), 6n], 1n]]
      ],
      [
        sym("let*"),
        [
          [sym("bits"), sym("i64"), [sym("f64->bits"), [sym("call"), "rt_w1d_val_to_f64", sym("init")]]],
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
        [
          sym("if"),
          [sym("=="), sym("bits"), 0n],
          [
            sym("progn"),
            [sym("memset"), sym("dp"), [sym("trunc"), sym("i8"), 0n], [sym("shl"), sym("n"), 3n]],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
          ]
        ],
        [
          sym("tailcall"),
          "rt_w1x_fill64",
          sym("dp"),
          sym("n"),
          sym("bits"),
          [sym("i64->val"), [sym("or"), sym("p"), 5n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f64_vec_make",
      [[sym("n_v"), sym("val")], [sym("init"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("wn"), sym("i64"), [sym("val->i64"), sym("n_v")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wn"), 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("sar"), sym("wn"), 3n]]],
          [sym("if"), [sym("u>"), sym("n"), 33554432n], [sym("tailcall"), "rt_w1d_err_vsz_val", 33554432n]],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("tailcall"), "rt_w1d_f64_vec_make_slow", sym("n"), sym("init")]
          ],
          [
            sym("let*"),
            [
              [sym("wi"), sym("i64"), [sym("val->i64"), sym("init")]],
              [sym("tg"), sym("i64"), [sym("and"), sym("wi"), 7n]],
              [sym("bits"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("tg"), 5n],
                [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], -5n], 248n], 216n]
              ],
              [sym("set!"), sym("bits"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wi")], 3n]],
              [
                sym("if"),
                [sym("=="), sym("tg"), 0n],
                [sym("set!"), sym("bits"), [sym("f64->bits"), [sym("i64->f64"), [sym("sar"), sym("wi"), 3n]]]],
                [sym("tailcall"), "rt_w1d_f64_vec_make_slow", sym("n"), [sym("i64->val"), sym("wi")]]
              ]
            ],
            [
              sym("let*"),
              [[sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("u>="), sym("totb"), 1048576n],
                  [sym("=="), [sym("tc-load"), sym("non-main")], 2n]
                ],
                [
                  sym("let"),
                  [[sym("sp"), sym("i64"), [sym("call"), "rt_w1s_worker_slab_alloc", sym("totb"), 56n, sym("n")]]],
                  [
                    sym("if"),
                    [sym("!="), sym("sp"), 0n],
                    [
                      sym("tailcall"),
                      "rt_w1x_fill64",
                      [sym("i64->ptr"), [sym("+"), sym("sp"), 16n]],
                      sym("n"),
                      sym("bits"),
                      [sym("i64->val"), [sym("or"), sym("sp"), 5n]]
                    ]
                  ]
                ]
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
                  [sym("tailcall"), "rt_w1d_f64_vec_make_slow", sym("n"), [sym("i64->val"), sym("wi")]]
                ],
                [sym("hp-set"), sym("nxt")],
                [
                  sym("let"),
                  [
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]]
                  ],
                  [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 56n]],
                  [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
                  [
                    sym("if"),
                    [sym(">="), sym("n"), 24n],
                    [
                      sym("tailcall"),
                      "rt_w1x_fill64",
                      sym("dp"),
                      sym("n"),
                      sym("bits"),
                      [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("k"), sym("i64"), sym("n")]],
                    [
                      sym("while"),
                      [sym(">="), sym("k"), 8n],
                      [sym("store"), sym("i64"), sym("dp"), 0n, sym("bits")],
                      [sym("store"), sym("i64"), sym("dp"), 8n, sym("bits")],
                      [sym("store"), sym("i64"), sym("dp"), 16n, sym("bits")],
                      [sym("store"), sym("i64"), sym("dp"), 24n, sym("bits")],
                      [sym("store"), sym("i64"), sym("dp"), 32n, sym("bits")],
                      [sym("store"), sym("i64"), sym("dp"), 40n, sym("bits")],
                      [sym("store"), sym("i64"), sym("dp"), 48n, sym("bits")],
                      [sym("store"), sym("i64"), sym("dp"), 56n, sym("bits")],
                      [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64n]],
                      [sym("set!"), sym("k"), [sym("-"), sym("k"), 8n]]
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("k"), 4n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("dp"), 0n, sym("bits")],
                        [sym("store"), sym("i64"), sym("dp"), 8n, sym("bits")],
                        [sym("store"), sym("i64"), sym("dp"), 16n, sym("bits")],
                        [sym("store"), sym("i64"), sym("dp"), 24n, sym("bits")],
                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                        [sym("set!"), sym("k"), [sym("-"), sym("k"), 4n]]
                      ]
                    ],
                    [
                      sym("while"),
                      [sym(">"), sym("k"), 0n],
                      [sym("store"), sym("i64"), sym("dp"), 0n, sym("bits")],
                      [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8n]],
                      [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
                    ]
                  ],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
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
 * Returns Wave 1 Data packed typed vector routines (i64, f64, f32, i32, u8),
 * FBIP in-place mutators, and chunked arithmetic/reduction/dot/axpy kernels.
 */
export function xaAirRtW1dPvecRoutines(): unknown {
  return cons(
    xaAirRtW1dFindByteRawRoutine(),
    xaAirRtW1dConcat(
      [
        xaAirRtW1dPvecPart01(),
        xaAirRtW1dPvecPart02(),
        xaAirRtW1dPvecPart03(),
        xaAirRtW1dPvecPart04(),
        xaAirRtW1dPvecPart05(),
        xaAirRtW1dPvecPart06(),
        xaAirRtW1dPvecPart07(),
        xaAirRtW1dPvecPart08(),
        xaAirRtW1dPvecPart09(),
        xaAirRtW1dPvecF64Make(),
        xaAirRtW1dPvecPart10(),
        xaAirRtW1dPvecPart11(),
        xaAirRtW1dPvecPart12(),
        xaAirRtW1dPvecPart13(),
        xaAirRtW1dPvecPart14(),
        xaAirRtW1dPvecPart15(),
        xaAirRtW1dPvecPart16(),
        xaAirRtW1dPvecPart17(),
        xaAirRtW1dPvecPart18(),
        xaAirRtW1dPvecPart19(),
        xaAirRtW1dPvecPart20(),
        xaAirRtW1dPvecFilter(),
        xaAirRtW1dPvecScatter(),
        xaAirRtW1dPvecHist(),
        xaAirRtW1dPvecRadix(),
        xaAirRtW1dPvecHash(),
        xaAirRtW1dPvecHashSum()
      ]
    )
  );
}

