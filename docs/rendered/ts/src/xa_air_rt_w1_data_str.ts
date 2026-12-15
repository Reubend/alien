// [Alien pure view (ts) | 51 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name
const al_truthy = (x: any) => x !== null && x !== undefined && x !== false; // only nil is false (0, "", [] are true)

/** Emits a string-or-slice decode form assigning byte pointer `bvar` and length `lvar` from word `wvar`/`tvar`. */
// local
function xaAirRtW1dStrOrSlice(wvar: unknown, tvar: unknown, bvar: unknown, lvar: unknown, spvar: unknown, bsvar: unknown, err: unknown): unknown {
  return xaAirRtPalFfiSub(
    [
      sym("if"),
      [sym("=="), sym("__t__"), 2n],
      [
        sym("progn"),
        [
          sym("set!"),
          sym("__l__"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("__w__"), 2n]], 8n]
        ],
        [sym("set!"), sym("__b__"), [sym("+"), [sym("-"), sym("__w__"), 2n], 16n]]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), sym("__t__"), 5n],
          [
            sym("=="),
            [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("__w__"), 5n]], 0n], 248n],
            200n
          ]
        ],
        [
          sym("let*"),
          [
            [sym("__sp__"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("__w__"), 5n]]],
            [sym("__bs__"), sym("val"), [sym("load"), sym("val"), sym("__sp__"), 8n]]
          ],
          [sym("set!"), sym("__l__"), [sym("load"), sym("i64"), sym("__sp__"), 24n]],
          [
            sym("set!"),
            sym("__b__"),
            [
              sym("+"),
              [sym("+"), [sym("-"), [sym("val->i64"), sym("__bs__")], 2n], 16n],
              [sym("load"), sym("i64"), sym("__sp__"), 16n]
            ]
          ]
        ],
        sym("__err__")
      ]
    ],
    [
      cons(sym("__w__"), wvar),
      cons(sym("__t__"), tvar),
      cons(sym("__b__"), bvar),
      cons(sym("__l__"), lvar),
      cons(sym("__sp__"), spvar),
      cons(sym("__bs__"), bsvar),
      cons(sym("__err__"), err)
    ]
  );
}

/** Part 1 of the Group C slice/string routine bundle (`rt_slice_chk` .. `rt_b_slice_ref`). */
// local
function xaAirRtW1dSlicePart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_slice_chk",
      [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
          [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wj"), 7n], 0n]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
            [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3n]],
            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
            [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7n]],
            [sym("slen"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("ts"), 2n],
            [
              sym("set!"),
              sym("slen"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("ts"), 5n],
                [
                  sym("=="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 0n], 248n],
                  200n
                ]
              ],
              [
                sym("set!"),
                sym("slen"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 24n]
              ],
              [sym("tailcall"), "rt_w1d_err_not_str_val"]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("si"), 0n],
              [sym(">"), sym("si"), sym("sj")],
              [sym(">"), sym("sj"), sym("slen")]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [sym("ret"), [null]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_slice_alloc_slow",
      [[sym("bstr"), sym("val")], [sym("off"), sym("i64")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32n]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, 8392n],
        [sym("store"), sym("val"), sym("pp"), 8n, sym("bstr")],
        [sym("store"), sym("i64"), sym("pp"), 16n, sym("off")],
        [sym("store"), sym("i64"), sym("pp"), 24n, sym("slen")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_slice",
      [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("w1"), sym("i64"), [sym("val->i64"), sym("start")]],
          [sym("w2"), sym("i64"), [sym("val->i64"), sym("end")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w1"), 7n], 0n],
            [sym("!="), [sym("and"), sym("w2"), 7n], 0n]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
            [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7n]],
            [sym("bstr"), sym("val"), sym("s")],
            [sym("off0"), sym("i64"), 0n],
            [sym("len0"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("ts"), 2n],
            [
              sym("set!"),
              sym("len0"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("ts"), 5n],
                [
                  sym("=="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 0n], 248n],
                  200n
                ]
              ],
              [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]]]],
                [sym("set!"), sym("bstr"), [sym("load"), sym("val"), sym("sp"), 8n]],
                [sym("set!"), sym("off0"), [sym("load"), sym("i64"), sym("sp"), 16n]],
                [sym("set!"), sym("len0"), [sym("load"), sym("i64"), sym("sp"), 24n]]
              ],
              [sym("tailcall"), "rt_w1d_err_not_str_val"]
            ]
          ],
          [
            sym("let"),
            [
              [sym("si"), sym("i64"), [sym("sar"), sym("w1"), 3n]],
              [sym("ei"), sym("i64"), [sym("sar"), sym("w2"), 3n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("si"), 0n],
                [sym(">"), sym("si"), sym("ei")],
                [sym(">"), sym("ei"), sym("len0")]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("let*"),
              [
                [sym("cur"), sym("i64"), [sym("hp-get")]],
                [sym("lim"), sym("i64"), [sym("hl-get")]],
                [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 32n]]
              ],
              [
                sym("if"),
                [sym("and"), [sym("u>="), sym("nxt"), sym("cur")], [sym("u<="), sym("nxt"), sym("lim")]],
                [
                  sym("progn"),
                  [sym("hp-set"), sym("nxt")],
                  [
                    sym("let"),
                    [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                    [sym("store"), sym("i64"), sym("pp"), 0n, 8392n],
                    [sym("store"), sym("val"), sym("pp"), 8n, sym("bstr")],
                    [sym("store"), sym("i64"), sym("pp"), 16n, [sym("+"), sym("off0"), sym("si")]],
                    [sym("store"), sym("i64"), sym("pp"), 24n, [sym("-"), sym("ei"), sym("si")]],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
                  ]
                ]
              ],
              [
                sym("tailcall"),
                "rt_w1d_slice_alloc_slow",
                sym("bstr"),
                [sym("+"), sym("off0"), sym("si")],
                [sym("-"), sym("ei"), sym("si")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_slicep",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("x")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 5n], [sym("ret"), [null]]],
        [
          sym("let"),
          [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n]]],
          [sym("ret"), [sym("if"), [sym("=="), [sym("and"), sym("hdr"), 248n], 200n], [sym("true")], [null]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_slice_len",
      [[sym("sl"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("sl")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_slice_val"]
        ],
        [
          sym("let"),
          [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("sp"), 0n], 248n], 200n],
            [sym("tailcall"), "rt_w1d_err_not_slice_val"]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("sp"), 24n], 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_slice_ref",
      [[sym("sl"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("sl")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("tailcall"), "rt_w1d_err_not_slice_val"]
        ],
        [
          sym("let"),
          [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("sp"), 0n], 248n], 200n],
            [sym("tailcall"), "rt_w1d_err_not_slice_val"]
          ],
          [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
          [
            sym("let*"),
            [
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24n]],
              [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
            ],
            [
              sym("if"),
              [sym("u>="), sym("i"), sym("slen")],
              [
                sym("progn"),
                [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("slen")]]],
                [sym("if"), [sym("u>="), sym("i"), sym("slen")], [sym("tailcall"), "rt_prim_oob_val"]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]],
                [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]],
                [
                  sym("b"),
                  sym("i8"),
                  [
                    sym("load"),
                    sym("i8"),
                    [sym("i64->ptr"), [sym("val->i64"), sym("bstr")]],
                    [sym("+"), [sym("+"), 14n, sym("off")], sym("i")]
                  ]
                ]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("zext"), sym("i64"), sym("b")], 3n]]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 2 of the Group C slice/string routine bundle (`rt_b_slice_eq` .. `rt_b_slice_to_symbol`). */
// local
function xaAirRtW1dSlicePart02(): unknown {
  return xaAirRtPalFfiSub(
    [
      [
        sym("routine"),
        "rt_b_slice_eq",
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
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("wa"), 7n], 2n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("wb"), 7n], 2n],
                [
                  sym("tailcall"),
                  "rt_w1d_eq_bytes_val",
                  [sym("+"), sym("wa"), 14n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n],
                  [sym("+"), sym("wb"), 14n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2n]], 8n]
                ]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
                  [
                    sym("!="),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 0n], 248n],
                    200n
                  ]
                ],
                [sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
              ],
              [
                sym("let"),
                [[sym("spb"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]]]],
                [
                  sym("tailcall"),
                  "rt_w1d_eq_bytes_val",
                  [sym("+"), sym("wa"), 14n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n],
                  [
                    sym("+"),
                    [sym("+"), [sym("val->i64"), [sym("load"), sym("val"), sym("spb"), 8n]], 14n],
                    [sym("load"), sym("i64"), sym("spb"), 16n]
                  ],
                  [sym("load"), sym("i64"), sym("spb"), 24n]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wa"), 7n], 5n],
              [
                sym("!="),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 0n], 248n],
                200n
              ]
            ],
            [sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
          ],
          [
            sym("let*"),
            [
              [sym("spa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]]],
              [
                sym("pa"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("val->i64"), [sym("load"), sym("val"), sym("spa"), 8n]], 14n],
                  [sym("load"), sym("i64"), sym("spa"), 16n]
                ]
              ],
              [sym("la"), sym("i64"), [sym("load"), sym("i64"), sym("spa"), 24n]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("wb"), 7n], 2n],
              [
                sym("tailcall"),
                "rt_w1d_eq_bytes_val",
                sym("pa"),
                sym("la"),
                [sym("+"), sym("wb"), 14n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2n]], 8n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
                [
                  sym("!="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 0n], 248n],
                  200n
                ]
              ],
              [sym("tailcall"), "rt_w1d_slice_eq_full", sym("a"), sym("b")]
            ],
            [
              sym("let"),
              [[sym("spb"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]]]],
              [
                sym("tailcall"),
                "rt_w1d_eq_bytes_val",
                sym("pa"),
                sym("la"),
                [
                  sym("+"),
                  [sym("+"), [sym("val->i64"), [sym("load"), sym("val"), sym("spb"), 8n]], 14n],
                  [sym("load"), sym("i64"), sym("spb"), 16n]
                ],
                [sym("load"), sym("i64"), sym("spb"), 24n]
              ]
            ]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1d_slice_eq_full",
        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let*"),
          [
            [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
            [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
            [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7n]],
            [sym("tb"), sym("i64"), [sym("and"), sym("wb"), 7n]],
            [sym("ba"), sym("i64"), 0n],
            [sym("la"), sym("i64"), 0n],
            [sym("bb"), sym("i64"), 0n],
            [sym("lb"), sym("i64"), 0n]
          ],
          sym("__dec_a__"),
          sym("__dec_b__"),
          [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), [null]]],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("la"), 6n]]]
          ],
          [sym("if"), [sym("=="), sym("ba"), sym("bb")], [sym("ret"), [sym("true")]]],
          [
            sym("ret"),
            [
              sym("if"),
              [sym("!="), [sym("call"), "rt_w1d_eq_bytes_raw", sym("ba"), sym("la"), sym("bb"), sym("lb")], 0n],
              [sym("true")],
              [null]
            ]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_b_slice_to_string",
        [[sym("sl"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
          sym("let"),
          [[sym("w"), sym("i64"), [sym("val->i64"), sym("sl")]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [sym("progn"), [sym("call-void"), "rt_err_not_slice"], [sym("ret"), [null]]]
          ],
          [
            sym("if"),
            [
              sym("!="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n],
              200n
            ],
            [sym("progn"), [sym("call-void"), "rt_err_not_slice"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [
              [
                sym("slen"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 24n]
              ]
            ],
            [sym("if"), [sym("<="), sym("slen"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
            [
              sym("if"),
              [sym("=="), sym("slen"), 1n],
              [
                sym("let*"),
                [
                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]],
                  [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]],
                  [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [
                        sym("load"),
                        sym("i8"),
                        [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], 16n]],
                        sym("off")
                      ]
                    ]
                  ],
                  [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24n]], 2n]]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("slen")]],
                [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("sl")], 5n]]],
                [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]],
                [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]],
                [
                  sym("src"),
                  sym("i64"),
                  [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], 16n], sym("off")]
                ]
              ],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                [sym("i64->ptr"), sym("src")],
                sym("slen")
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1d_slice_to_symbol_long",
        [[sym("sl"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
          sym("let"),
          [[sym("s"), sym("val"), [sym("call"), "rt_b_slice_to_string", sym("sl")]]],
          [sym("tailcall"), "rt_b_string_to_symbol", sym("s")]
        ]
      ],
      [
        sym("routine"),
        "rt_b_slice_to_symbol",
        [[sym("sl"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [[sym("w"), sym("i64"), [sym("val->i64"), sym("sl")]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [sym("tailcall"), "rt_w1d_err_not_slice_val"]
          ],
          [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("sp"), 0n], 248n], 200n],
              [sym("tailcall"), "rt_w1d_err_not_slice_val"]
            ],
            [
              sym("let"),
              [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24n]]],
              [
                sym("if"),
                [sym("<="), sym("slen"), 512n],
                [
                  sym("let*"),
                  [
                    [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]],
                    [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]],
                    [
                      sym("src"),
                      sym("i64"),
                      [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], 16n], sym("off")]
                    ]
                  ],
                  [sym("tailcall"), "rt_intern_buf_ptr", sym("src"), sym("slen")]
                ],
                [sym("tailcall"), "rt_w1d_slice_to_symbol_long", sym("sl")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      cons(
        sym("__dec_a__"),
        xaAirRtW1dStrOrSlice(sym("wa"), sym("ta"), sym("ba"), sym("la"), sym("sp"), sym("bs"), [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]])
      ),
      cons(
        sym("__dec_b__"),
        xaAirRtW1dStrOrSlice(sym("wb"), sym("tb"), sym("bb"), sym("lb"), sym("sp"), sym("bs"), [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]])
      )
    ]
  );
}

/** Short-span (< 16 B) overlapping word/byte equality checks for pointers `a`/`b` and length symbol `n`. */
// local
function xaAirRtW1dShortEq(n: unknown): unknown {
  return xaAirRtPalFfiSub(
    [
      [
        sym("if"),
        [sym(">="), sym("__n__"), 8n],
        [
          sym("ret"),
          [
            sym("select"),
            [
              sym("=="),
              [
                sym("or"),
                [sym("xor"), [sym("load"), sym("i64"), sym("a"), 0n], [sym("load"), sym("i64"), sym("b"), 0n]],
                [
                  sym("xor"),
                  [sym("load"), sym("i64"), sym("a"), [sym("-"), sym("__n__"), 8n]],
                  [sym("load"), sym("i64"), sym("b"), [sym("-"), sym("__n__"), 8n]]
                ]
              ],
              0n
            ],
            [sym("true")],
            [null]
          ]
        ]
      ],
      [
        sym("if"),
        [sym(">="), sym("__n__"), 4n],
        [
          sym("ret"),
          [
            sym("select"),
            [
              sym("=="),
              [
                sym("or"),
                [
                  sym("xor"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("a"), 0n]],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("b"), 0n]]
                ],
                [
                  sym("xor"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("a"), [sym("-"), sym("__n__"), 4n]]],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("b"), [sym("-"), sym("__n__"), 4n]]]
                ]
              ],
              0n
            ],
            [sym("true")],
            [null]
          ]
        ]
      ],
      [
        sym("if"),
        [sym(">="), sym("__n__"), 2n],
        [
          sym("ret"),
          [
            sym("select"),
            [
              sym("=="),
              [
                sym("or"),
                [
                  sym("xor"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("a"), 0n]],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("b"), 0n]]
                ],
                [
                  sym("xor"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("a"), [sym("-"), sym("__n__"), 2n]]],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("b"), [sym("-"), sym("__n__"), 2n]]]
                ]
              ],
              0n
            ],
            [sym("true")],
            [null]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("__n__"), 1n],
        [
          sym("ret"),
          [
            sym("select"),
            [
              sym("=="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("a"), 0n]],
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b"), 0n]]
            ],
            [sym("true")],
            [null]
          ]
        ]
      ],
      [sym("ret"), [sym("true")]]
    ],
    [cons(sym("__n__"), n)]
  );
}

/** x86-64 >= 16 B equality forms (16..32B SSE2, >= 64B AVX2 tailcall, prefix-first 32B SSE2 loop). */
// local
function xaAirRtW1dEqX6416(): unknown {
  return [
    [
      sym("if"),
      [sym("<="), sym("n"), 32n],
      [
        sym("ret"),
        [
          sym("select"),
          [
            sym("=="),
            [
              sym("and"),
              [
                sym("vmask"),
                [
                  sym("veq"),
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), 0n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), 0n]
                ]
              ],
              [
                sym("vmask"),
                [
                  sym("veq"),
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), [sym("-"), sym("n"), 16n]],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), [sym("-"), sym("n"), 16n]]
                ]
              ]
            ],
            65535n
          ],
          [sym("true")],
          [null]
        ]
      ]
    ],
    [
      sym("if"),
      [
        sym("and"),
        [sym(">="), sym("n"), 64n],
        [
          sym("!="),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
          0n
        ]
      ],
      [sym("tailcall"), "rt_w1x_eq_bytes_avx_val", sym("a"), sym("b"), sym("n")]
    ],
    [
      sym("let"),
      [
        [sym("a0"), sym("ptr"), sym("a")],
        [sym("b0"), sym("ptr"), sym("b")],
        [sym("k"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), 1n], 5n]]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("and"),
            [
              sym("vmask"),
              [
                sym("veq"),
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), [sym("-"), sym("n"), 32n]],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), [sym("-"), sym("n"), 32n]]
              ]
            ],
            [
              sym("vmask"),
              [
                sym("veq"),
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), [sym("-"), sym("n"), 16n]],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), [sym("-"), sym("n"), 16n]]
              ]
            ]
          ],
          65535n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("while"),
        [sym(">"), sym("k"), 0n],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("vmask"),
                [
                  sym("veq"),
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), 0n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), 0n]
                ]
              ],
              [
                sym("vmask"),
                [
                  sym("veq"),
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), 16n]
                ]
              ]
            ],
            65535n
          ],
          [sym("ret"), [null]]
        ],
        [sym("set!"), sym("a"), [sym("ptr+"), sym("a"), 32n]],
        [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), 32n]],
        [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
      ],
      [sym("ret"), [sym("true")]]
    ]
  ];
}

/** AArch64 NEON 16..32B return form and 32B/iter loop form for `a`/`b` and length `n`. */
// local
function xaAirRtW1dEqA64Parts(): unknown {
  return cons(
    [
      sym("ret"),
      [
        sym("select"),
        [
          sym("=="),
          [
            sym("vred"),
            sym("max"),
            [
              sym("vadd"),
              [
                sym("veq"),
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), 0n],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), 0n]
              ],
              [
                sym("veq"),
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), [sym("-"), sym("n"), 16n]],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), [sym("-"), sym("n"), 16n]]
              ]
            ]
          ],
          -2n
        ],
        [sym("true")],
        [null]
      ]
    ],
    [
      sym("let"),
      [
        [sym("a0"), sym("ptr"), sym("a")],
        [sym("b0"), sym("ptr"), sym("b")],
        [sym("k"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), 1n], 5n]]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [
            sym("vred"),
            sym("max"),
            [
              sym("vadd"),
              [
                sym("veq"),
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), [sym("-"), sym("n"), 32n]],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), [sym("-"), sym("n"), 32n]]
              ],
              [
                sym("veq"),
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), [sym("-"), sym("n"), 16n]],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), [sym("-"), sym("n"), 16n]]
              ]
            ]
          ],
          -2n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("while"),
        [sym(">"), sym("k"), 0n],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("vred"),
              sym("max"),
              [
                sym("vadd"),
                [
                  sym("veq"),
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), 0n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), 0n]
                ],
                [
                  sym("veq"),
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), 16n]
                ]
              ]
            ],
            -2n
          ],
          [sym("ret"), [null]]
        ],
        [sym("set!"), sym("a"), [sym("ptr+"), sym("a"), 32n]],
        [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), 32n]],
        [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
      ],
      [sym("ret"), [sym("true")]]
    ]
  );
}

/** Part 3 of the Group C slice/string routine bundle (`rt_str_range_eq` .. `rt_str_range_to_sym`). */
// local
function xaAirRtW1dSlicePart03(): unknown {
  return xaAirRtPalFfiSub(
    [
      [
        sym("routine"),
        "rt_str_range_eq",
        [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")], [sym("other"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [
            [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
            [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
              [sym("!="), [sym("and"), sym("wj"), 7n], 0n]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let*"),
            [
              [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
              [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3n]],
              [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
              [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7n]],
              [sym("ba"), sym("i64"), 0n],
              [sym("slen"), sym("i64"), 0n]
            ],
            sym("__dec_s__"),
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("si"), 0n],
                [sym(">"), sym("si"), sym("sj")],
                [sym(">"), sym("sj"), sym("slen")]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("let*"),
              [
                [sym("wo"), sym("i64"), [sym("val->i64"), sym("other")]],
                [sym("to"), sym("i64"), [sym("and"), sym("wo"), 7n]],
                [sym("bb"), sym("i64"), 0n],
                [sym("lb"), sym("i64"), 0n]
              ],
              sym("__dec_o__"),
              [
                sym("let"),
                [[sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]]],
                [sym("if"), [sym("!="), sym("rlen"), sym("lb")], [sym("ret"), [null]]],
                [
                  sym("if"),
                  [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                  [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("rlen"), 6n]]]
                ],
                [
                  sym("let"),
                  [[sym("pa"), sym("i64"), [sym("+"), sym("ba"), sym("si")]]],
                  [sym("if"), [sym("=="), sym("pa"), sym("bb")], [sym("ret"), [sym("true")]]],
                  [sym("if"), [sym("<"), sym("rlen"), 16n], sym("__short_eq__")],
                  [
                    sym("ret"),
                    [
                      sym("if"),
                      [sym("!="), [sym("call"), "rt_w1d_eq_bytes_raw", sym("pa"), sym("rlen"), sym("bb"), sym("lb")], 0n],
                      [sym("true")],
                      [null]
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
        "rt_str_range_to_str",
        [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
          sym("let"),
          [
            [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
            [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
              [sym("!="), [sym("and"), sym("wj"), 7n], 0n]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
              [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3n]],
              [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
              [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7n]],
              [sym("slen"), sym("i64"), 0n],
              [sym("is_slice"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("ts"), 2n],
              [
                sym("set!"),
                sym("slen"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("ts"), 5n],
                  [
                    sym("=="),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 0n], 248n],
                    200n
                  ]
                ],
                [
                  sym("progn"),
                  [
                    sym("set!"),
                    sym("slen"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 24n]
                  ],
                  [sym("set!"), sym("is_slice"), 1n]
                ],
                [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("si"), 0n],
                [sym(">"), sym("si"), sym("sj")],
                [sym(">"), sym("sj"), sym("slen")]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [[sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]]],
              [sym("if"), [sym("=="), sym("rlen"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
              [
                sym("let*"),
                [
                  [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("rlen")]],
                  [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
                  [sym("src"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("is_slice"), 0n],
                  [
                    sym("set!"),
                    sym("src"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], [sym("+"), 16n, sym("si")]]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 5n]]],
                      [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]],
                      [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]]
                    ],
                    [
                      sym("set!"),
                      sym("src"),
                      [
                        sym("+"),
                        [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], [sym("+"), 16n, sym("off")]],
                        sym("si")
                      ]
                    ]
                  ]
                ],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                  [sym("i64->ptr"), sym("src")],
                  sym("rlen")
                ],
                [sym("ret"), sym("out")]
              ]
            ]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1d_str_range_to_sym_long",
        [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
          sym("let"),
          [[sym("tmp"), sym("val"), [sym("call"), "rt_str_range_to_str", sym("s"), sym("i"), sym("j")]]],
          [sym("tailcall"), "rt_b_string_to_symbol", sym("tmp")]
        ]
      ],
      [
        sym("routine"),
        "rt_str_range_to_sym",
        [[sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [
            [sym("wi"), sym("i64"), [sym("val->i64"), sym("i")]],
            [sym("wj"), sym("i64"), [sym("val->i64"), sym("j")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
              [sym("!="), [sym("and"), sym("wj"), 7n], 0n]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let*"),
            [
              [sym("si"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
              [sym("sj"), sym("i64"), [sym("sar"), sym("wj"), 3n]],
              [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
              [sym("ts"), sym("i64"), [sym("and"), sym("ws"), 7n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("ts"), 2n],
              [
                sym("let"),
                [
                  [
                    sym("slen"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), sym("si"), 0n],
                    [sym(">"), sym("si"), sym("sj")],
                    [sym(">"), sym("sj"), sym("slen")]
                  ],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                  sym("let"),
                  [[sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]]],
                  [
                    sym("if"),
                    [sym("<="), sym("rlen"), 512n],
                    [
                      sym("tailcall"),
                      "rt_intern_buf_ptr",
                      [sym("+"), [sym("+"), sym("ws"), 14n], sym("si")],
                      sym("rlen")
                    ],
                    [sym("tailcall"), "rt_w1d_str_range_to_sym_long", sym("s"), sym("i"), sym("j")]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("ts"), 5n],
                [
                  sym("=="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]], 0n], 248n],
                  200n
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("ws"), 5n]]],
                  [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 24n]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), sym("si"), 0n],
                    [sym(">"), sym("si"), sym("sj")],
                    [sym(">"), sym("sj"), sym("slen")]
                  ],
                  [sym("tailcall"), "rt_prim_oob_val"]
                ],
                [
                  sym("let"),
                  [[sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]]],
                  [
                    sym("if"),
                    [sym("<="), sym("rlen"), 512n],
                    [
                      sym("let*"),
                      [
                        [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]],
                        [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]]
                      ],
                      [
                        sym("tailcall"),
                        "rt_intern_buf_ptr",
                        [
                          sym("+"),
                          [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], [sym("+"), 16n, sym("off")]],
                          sym("si")
                        ],
                        sym("rlen")
                      ]
                    ],
                    [sym("tailcall"), "rt_w1d_str_range_to_sym_long", sym("s"), sym("i"), sym("j")]
                  ]
                ]
              ]
            ],
            [sym("tailcall"), "rt_w1d_err_not_str_val"]
          ]
        ]
      ]
    ],
    [
      cons(
        sym("__dec_s__"),
        xaAirRtW1dStrOrSlice(sym("ws"), sym("ts"), sym("ba"), sym("slen"), sym("sp"), sym("bstr"), [sym("tailcall"), "rt_w1d_err_not_str_val"])
      ),
      cons(
        sym("__dec_o__"),
        xaAirRtW1dStrOrSlice(sym("wo"), sym("to"), sym("bb"), sym("lb"), sym("sp2"), sym("bstr2"), [sym("tailcall"), "rt_w1d_err_not_str_val"])
      ),
      cons(
        sym("__short_eq__"),
        cons(
          sym("let"),
          cons(
            [
              [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
              [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bb")]]
            ],
            xaAirRtW1dShortEq(sym("rlen"))
          )
        )
      )
    ]
  );
}

/**
 * Part 4a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
 * `rt_b_string_eq_at`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
 */
// local
function xaAirRtW1dSlicePart04a(): unknown {
  const a64 = xaAirRtW1dEqA64Parts();
  return xaAirRtPalFfiSub(
    [
      [
        sym("routine"),
        "rt_b_string_eq_at",
        [[sym("s"), sym("val")], [sym("idx"), sym("val")], [sym("sub"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [
            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
            [sym("wsub"), sym("i64"), [sym("val->i64"), sym("sub")]],
            [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [
                sym("!="),
                [
                  sym("and"),
                  [sym("or"), [sym("or"), [sym("xor"), sym("ws"), 2n], [sym("xor"), sym("wsub"), 2n]], sym("wi")],
                  7n
                ],
                0n
              ],
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
            ],
            [sym("tailcall"), "rt_w1d_string_eq_at_full", sym("s"), sym("idx"), sym("sub")]
          ],
          [
            sym("let*"),
            [
              [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]],
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsub")], 6n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("slen"), sym("n")],
                [sym("u>"), sym("i"), [sym("-"), sym("slen"), sym("n")]]
              ],
              [sym("ret"), [null]]
            ],
            [
              sym("let"),
              [
                [sym("a"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), [sym("+"), sym("i"), 14n]]]],
                [sym("b"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wsub"), 14n]]]
              ],
              [sym("if"), [sym("<"), sym("n"), 16n], sym("__short_eq__")],
              [sym("impl"), sym("__x64__"), sym("__a64__")],
              [
                sym("tailcall"),
                "rt_w1d_eq_bytes_val",
                [sym("+"), sym("ws"), [sym("+"), sym("i"), 14n]],
                sym("n"),
                [sym("+"), sym("wsub"), 14n],
                sym("n")
              ]
            ]
          ]
        ]
      ]
    ],
    [
      cons(sym("__short_eq__"), cons(sym("progn"), xaAirRtW1dShortEq(sym("n")))),
      cons(sym("__x64__"), cons(sym("x86-64"), xaAirRtW1dEqX6416())),
      cons(
        sym("__a64__"),
        [sym("aarch64"), [sym("if"), [sym("<="), sym("n"), 32n], head(a64)], tail(a64)]
      )
    ]
  );
}

/**
 * Part 4b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
 * `rt_w1d_eq_bytes_val`, with straight-line 16..32B and prefix-first 32B SSE2/NEON matching.
 */
// local
function xaAirRtW1dSlicePart04b(): unknown {
  const a64 = xaAirRtW1dEqA64Parts();
  const short = cons(
    sym("let"),
    cons(
      [
        [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
        [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("pb")]]
      ],
      xaAirRtW1dShortEq(sym("n"))
    )
  );
  return xaAirRtPalFfiSub(
    [
      [
        sym("routine"),
        "rt_w1d_eq_bytes_val",
        [[sym("pa"), sym("i64")], [sym("n"), sym("i64")], [sym("pb"), sym("i64")], [sym("lb"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("impl"),
          [
            sym("x86-64"),
            [sym("if"), [sym("!="), sym("n"), sym("lb")], [sym("ret"), [null]]],
            [sym("if"), [sym("=="), sym("pa"), sym("pb")], [sym("ret"), [sym("true")]]],
            [sym("if"), [sym(">="), sym("n"), 16n], sym("__x64_let__")],
            sym("__short_eq__")
          ],
          [
            sym("aarch64"),
            [sym("if"), [sym("!="), sym("n"), sym("lb")], [sym("ret"), [null]]],
            [sym("if"), [sym("=="), sym("pa"), sym("pb")], [sym("ret"), [sym("true")]]],
            [
              sym("if"),
              [sym(">="), sym("n"), 16n],
              [
                sym("let"),
                [
                  [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
                  [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("pb")]]
                ],
                [sym("if"), [sym(">="), sym("n"), 32n], sym("__a64_32__")],
                sym("__a64_16__")
              ]
            ],
            sym("__short_eq__")
          ],
          [
            sym("portable"),
            [
              sym("ret"),
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_w1d_eq_bytes_raw", sym("pa"), sym("n"), sym("pb"), sym("lb")], 0n],
                [sym("true")],
                [null]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      cons(sym("__short_eq__"), short),
      cons(
        sym("__x64_let__"),
        cons(
          sym("let"),
          cons(
            [
              [sym("a"), sym("ptr"), [sym("i64->ptr"), sym("pa")]],
              [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("pb")]]
            ],
            xaAirRtW1dEqX6416()
          )
        )
      ),
      cons(sym("__a64_32__"), tail(a64)),
      cons(sym("__a64_16__"), head(a64))
    ]
  );
}

/**
 * Part 5 of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
 * `rt_w1d_string_eq_at_full` .. `rt_w1d_sfind_verify_resume` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dSlicePart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_string_eq_at_full",
      [[sym("s"), sym("val")], [sym("idx"), sym("val")], [sym("sub"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("wsub"), sym("i64"), [sym("val->i64"), sym("sub")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wsub"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("ti"), sym("i64"), [sym("and"), sym("wi"), 7n]]],
          [sym("if"), [sym("=="), sym("ti"), 6n], [sym("ret"), [null]]],
          [
            sym("if"),
            [sym("!="), sym("ti"), 0n],
            [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
            ],
            [
              sym("sublen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wsub"), 2n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("i"), 0n], [sym(">"), [sym("+"), sym("i"), sym("sublen")], sym("slen")]],
            [sym("ret"), [null]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("sublen"), 6n]]]
          ],
          [
            sym("ret"),
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("call"),
                  "rt_w1d_eq_bytes_raw",
                  [sym("+"), [sym("+"), [sym("-"), sym("ws"), 2n], 16n], sym("i")],
                  sym("sublen"),
                  [sym("+"), [sym("-"), sym("wsub"), 2n], 16n],
                  sym("sublen")
                ],
                0n
              ],
              [sym("true")],
              [null]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_string_find_sb",
      [[sym("hay"), sym("val")], [sym("needle"), sym("val")], [sym("start"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hay")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("needle")]],
          [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 6n]],
          [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wn")], 6n]],
          [sym("si"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("start")], 3n]]
        ],
        [sym("if"), [sym("<"), sym("si"), 0n], [sym("set!"), sym("si"), 0n]],
        [
          sym("if"),
          [sym("=="), sym("nlen"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_w1d_sb_charge", 1n],
            [
              sym("ret"),
              [
                sym("if"),
                [sym(">"), sym("si"), sym("hlen")],
                [sym("i64->val"), -8n],
                [sym("fix-word"), [sym("shl"), sym("si"), 3n]]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("lim"), sym("i64"), [sym("-"), sym("hlen"), sym("nlen")]]],
          [
            sym("if"),
            [sym(">"), sym("si"), sym("lim")],
            [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1n], [sym("ret"), [sym("i64->val"), -8n]]]
          ],
          [
            sym("let"),
            [
              [
                sym("c0"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wn")], 14n]]
              ],
              [sym("pos"), sym("i64"), sym("si")]
            ],
            [sym("call-void"), "rt_w1d_sb_charge", 1n],
            [
              sym("while"),
              [sym("<="), sym("pos"), sym("lim")],
              [
                sym("let"),
                [[sym("hp1"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hay")], 14n]]]],
                [
                  sym("if"),
                  [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp1"), sym("pos")]], sym("c0")],
                  [
                    sym("progn"),
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("pos"), 63n], 0n],
                      [sym("call-void"), "rt_w1d_sb_charge", 1n]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("k"), sym("i64"), 1n], [sym("ok"), sym("i64"), 1n]],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), sym("nlen")],
                      [
                        sym("if"),
                        [sym("=="), [sym("and"), sym("k"), 63n], 0n],
                        [sym("call-void"), "rt_w1d_sb_charge", 1n]
                      ],
                      [
                        sym("let"),
                        [
                          [sym("hp2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("hay")], 14n]]],
                          [sym("np2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("needle")], 14n]]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("!="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp2"), [sym("+"), sym("pos"), sym("k")]]],
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np2"), sym("k")]]
                          ],
                          [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                        ]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("ok"), 0n],
                      [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3n]]]
                    ],
                    [sym("call-void"), "rt_w1d_sb_charge", 1n],
                    [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
                  ]
                ]
              ]
            ],
            [sym("ret"), [sym("i64->val"), -8n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sfind_tail",
      [
        [sym("hp"), sym("ptr")],
        [sym("np"), sym("ptr")],
        [sym("si"), sym("i64")],
        [sym("lim"), sym("i64")],
        [sym("nlen"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("li"), sym("i64"), [sym("-"), sym("nlen"), 1n]],
          [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0n]]],
          [
            sym("clast"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), sym("li")]]
          ],
          [sym("pos"), sym("i64"), sym("si")]
        ],
        [
          sym("while"),
          [sym("<="), sym("pos"), sym("lim")],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), sym("pos")]], sym("c0")],
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("pos"), sym("li")]]],
                sym("clast")
              ]
            ],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("=="), sym("li"), 1n],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3n]]]
              ],
              [
                sym("tailcall"),
                "rt_w1d_sfind_verify_resume",
                sym("hp"),
                sym("np"),
                sym("pos"),
                sym("lim"),
                [sym("+"), sym("li"), 1n],
                1n,
                1n
              ]
            ]
          ],
          [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
        ],
        [sym("ret"), [sym("i64->val"), -8n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sfind_verify_resume",
      [
        [sym("hp"), sym("ptr")],
        [sym("np"), sym("ptr")],
        [sym("pos"), sym("i64")],
        [sym("lim"), sym("i64")],
        [sym("nlen"), sym("i64")],
        [sym("m_in"), sym("i64")],
        [sym("step"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("last_idx"), sym("i64"), [sym("-"), sym("nlen"), 1n]], [sym("mm"), sym("i64"), sym("m_in")]],
        [
          sym("while"),
          [sym("!="), sym("mm"), 0n],
          [
            sym("let"),
            [
              [sym("cand"), sym("ptr"), [sym("ptr+"), sym("hp"), [sym("+"), sym("pos"), [sym("ctz"), sym("mm")]]]],
              [sym("j"), sym("i64"), 1n]
            ],
            [
              sym("while"),
              [
                sym("and"),
                [sym("<="), [sym("+"), sym("j"), 8n], sym("last_idx")],
                [
                  sym("=="),
                  [sym("load"), sym("i64"), sym("cand"), sym("j")],
                  [sym("load"), sym("i64"), sym("np"), sym("j")]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("<="), [sym("+"), sym("j"), 4n], sym("last_idx")],
                [
                  sym("=="),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("cand"), sym("j")]],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("np"), sym("j")]]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 4n]]
            ],
            [
              sym("while"),
              [
                sym("and"),
                [sym("<"), sym("j"), sym("last_idx")],
                [
                  sym("=="),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("cand"), sym("j")]],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), sym("j")]]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("j"), sym("last_idx")],
              [
                sym("ret"),
                [
                  sym("fix-word"),
                  [sym("shl"), [sym("-"), [sym("ptr->i64"), sym("cand")], [sym("ptr->i64"), sym("hp")]], 3n]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("mm"), [sym("and"), sym("mm"), [sym("-"), sym("mm"), 1n]]]
        ],
        [
          sym("let"),
          [[sym("nxt"), sym("i64"), [sym("+"), sym("pos"), sym("step")]]],
          [sym("if"), [sym(">"), sym("nxt"), sym("lim")], [sym("ret"), [sym("i64->val"), -8n]]],
          [
            sym("let"),
            [[sym("span"), sym("i64"), [sym("-"), sym("lim"), sym("nxt")]]],
            [
              sym("impl"),
              [
                sym("x86-64"),
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym(">="), sym("span"), 31n],
                    [
                      sym("!="),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                      0n
                    ]
                  ],
                  [sym("tailcall"), "rt_w1d_sfind_avx2", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("span"), 15n],
                  [sym("tailcall"), "rt_w1d_sfind_sse2", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("span"), 7n],
                  [sym("tailcall"), "rt_w1d_sfind_tail8", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                ],
                [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
              ],
              [
                sym("aarch64"),
                [
                  sym("if"),
                  [sym(">="), sym("span"), 15n],
                  [sym("tailcall"), "rt_w1d_sfind_neon", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("span"), 7n],
                  [sym("tailcall"), "rt_w1d_sfind_tail8", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
                ],
                [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
              ],
              [
                sym("portable"),
                [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("nxt"), sym("lim"), sym("nlen")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 6a of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
 * `rt_w1d_sfind_sse2` (moved `rt_w1d_sfind_tail8` to xa-air-rt-w1d-poly-part-20 to keep shard LOC < 3000).
 */
// local
function xaAirRtW1dSlicePart06a(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sfind_sse2",
      [
        [sym("hp"), sym("ptr")],
        [sym("np"), sym("ptr")],
        [sym("si"), sym("i64")],
        [sym("lim"), sym("i64")],
        [sym("nlen"), sym("i64")]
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
            [sym("<"), [sym("-"), sym("lim"), sym("si")], 15n],
            [
              sym("if"),
              [sym(">="), [sym("-"), sym("lim"), sym("si")], 7n],
              [sym("tailcall"), "rt_w1d_sfind_tail8", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")],
              [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("cur0"), sym("ptr"), [sym("ptr+"), sym("hp"), sym("si")]],
              [sym("cur1"), sym("ptr"), [sym("ptr+"), sym("cur0"), [sym("-"), sym("nlen"), 1n]]],
              [sym("end16"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("hp")], [sym("-"), sym("lim"), 15n]]],
              [
                sym("vc0"),
                [sym("vec"), sym("i8"), 16n],
                [
                  sym("vbcast"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0n]]
                ]
              ],
              [
                sym("vcl"),
                [sym("vec"), sym("i8"), 16n],
                [
                  sym("vbcast"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), [sym("-"), sym("nlen"), 1n]]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("u<="), [sym("+"), [sym("ptr->i64"), sym("cur0")], 16n], sym("end16")],
              [
                sym("let"),
                [[sym("end32"), sym("i64"), [sym("-"), sym("end16"), 16n]]],
                [
                  sym("while"),
                  [sym("u<="), [sym("ptr->i64"), sym("cur0")], sym("end32")],
                  [
                    sym("let*"),
                    [
                      [
                        sym("m0"),
                        sym("i64"),
                        [
                          sym("and"),
                          [
                            sym("vmask"),
                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cur0"), 0n], sym("vc0")]
                          ],
                          [
                            sym("vmask"),
                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cur1"), 0n], sym("vcl")]
                          ]
                        ]
                      ],
                      [
                        sym("m1"),
                        sym("i64"),
                        [
                          sym("and"),
                          [
                            sym("vmask"),
                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cur0"), 16n], sym("vc0")]
                          ],
                          [
                            sym("vmask"),
                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cur1"), 16n], sym("vcl")]
                          ]
                        ]
                      ],
                      [sym("m"), sym("i64"), [sym("or"), sym("m0"), [sym("shl"), sym("m1"), 16n]]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("m"), 0n],
                      [
                        sym("let"),
                        [
                          [sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]],
                          [
                            sym("nl"),
                            sym("i64"),
                            [sym("+"), [sym("-"), [sym("ptr->i64"), sym("cur1")], [sym("ptr->i64"), sym("cur0")]], 1n]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("nl"), 2n],
                          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3n]]]
                        ],
                        [
                          sym("tailcall"),
                          "rt_w1d_sfind_verify_resume",
                          sym("hp"),
                          sym("np"),
                          sym("pos"),
                          [sym("+"), [sym("-"), sym("end32"), [sym("ptr->i64"), sym("hp")]], 31n],
                          sym("nl"),
                          sym("m"),
                          32n
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("cur0"), [sym("ptr+"), sym("cur0"), 32n]],
                  [sym("set!"), sym("cur1"), [sym("ptr+"), sym("cur1"), 32n]]
                ],
                [sym("set!"), sym("end16"), [sym("+"), sym("end32"), 16n]]
              ]
            ],
            [
              sym("if"),
              [sym("u<="), [sym("ptr->i64"), sym("cur0")], sym("end16")],
              [
                sym("let"),
                [
                  [
                    sym("m"),
                    sym("i64"),
                    [
                      sym("and"),
                      [
                        sym("vmask"),
                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cur0"), 0n], sym("vc0")]
                      ],
                      [
                        sym("vmask"),
                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cur1"), 0n], sym("vcl")]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("m"), 0n],
                  [
                    sym("let"),
                    [
                      [sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]],
                      [
                        sym("nl"),
                        sym("i64"),
                        [sym("+"), [sym("-"), [sym("ptr->i64"), sym("cur1")], [sym("ptr->i64"), sym("cur0")]], 1n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("nl"), 2n],
                      [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3n]]]
                    ],
                    [
                      sym("tailcall"),
                      "rt_w1d_sfind_verify_resume",
                      sym("hp"),
                      sym("np"),
                      sym("pos"),
                      [sym("+"), [sym("-"), sym("end16"), [sym("ptr->i64"), sym("hp")]], 15n],
                      sym("nl"),
                      sym("m"),
                      16n
                    ]
                  ]
                ],
                [sym("set!"), sym("cur0"), [sym("ptr+"), sym("cur0"), 16n]],
                [sym("set!"), sym("cur1"), [sym("ptr+"), sym("cur1"), 16n]]
              ]
            ],
            [
              sym("let"),
              [
                [sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]],
                [sym("last"), sym("i64"), [sym("-"), sym("end16"), [sym("ptr->i64"), sym("hp")]]]
              ],
              [
                sym("if"),
                [sym("<="), sym("pos"), [sym("+"), sym("last"), 15n]],
                [
                  sym("let*"),
                  [
                    [
                      sym("nl"),
                      sym("i64"),
                      [sym("+"), [sym("-"), [sym("ptr->i64"), sym("cur1")], [sym("ptr->i64"), sym("cur0")]], 1n]
                    ],
                    [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                    [
                      sym("m"),
                      sym("i64"),
                      [
                        sym("and"),
                        [
                          sym("and"),
                          [
                            sym("vmask"),
                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("hp"), sym("last")], sym("vc0")]
                          ],
                          [
                            sym("vmask"),
                            [
                              sym("veq"),
                              [
                                sym("vload"),
                                [sym("vec"), sym("i8"), 16n],
                                sym("hp"),
                                [sym("+"), sym("last"), [sym("-"), sym("nl"), 1n]]
                              ],
                              sym("vcl")
                            ]
                          ]
                        ],
                        [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3n]]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("m"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("=="), sym("nl"), 2n],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3n]]]
                      ],
                      [
                        sym("tailcall"),
                        "rt_w1d_sfind_verify_resume",
                        sym("hp"),
                        sym("np"),
                        sym("last"),
                        [sym("+"), sym("last"), 15n],
                        sym("nl"),
                        sym("m"),
                        16n
                      ]
                    ]
                  ]
                ]
              ],
              [sym("ret"), [sym("i64->val"), -8n]]
            ]
          ]
        ],
        [
          sym("portable"),
          [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
        ]
      ]
    ]
  ];
}

/**
 * Part 6b of the Group C slice/string routine bundle assembled by xa-air-rt-w1d-slice-routines:
 * `rt_w1d_sfind_avx2` .. `rt_w1d_sfind_swar` (3 routines), verbatim in template order.
 */
// local
function xaAirRtW1dSlicePart06b(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sfind_avx2",
      [
        [sym("hp"), sym("ptr")],
        [sym("np"), sym("ptr")],
        [sym("si"), sym("i64")],
        [sym("lim"), sym("i64")],
        [sym("nlen"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("let*"),
            [
              [sym("cur0"), sym("ptr"), [sym("ptr+"), sym("hp"), sym("si")]],
              [sym("cur1"), sym("ptr"), [sym("ptr+"), sym("cur0"), [sym("-"), sym("nlen"), 1n]]],
              [sym("end32"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("hp")], [sym("-"), sym("lim"), 31n]]],
              [
                sym("vc0"),
                [sym("vec"), sym("i8"), 32n],
                [
                  sym("vbcast"),
                  [sym("vec"), sym("i8"), 32n],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0n]]
                ]
              ],
              [
                sym("vcl"),
                [sym("vec"), sym("i8"), 32n],
                [
                  sym("vbcast"),
                  [sym("vec"), sym("i8"), 32n],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), [sym("-"), sym("nlen"), 1n]]]
                ]
              ]
            ],
            [
              sym("while"),
              [sym("u<="), [sym("ptr->i64"), sym("cur0")], sym("end32")],
              [
                sym("let"),
                [
                  [
                    sym("m"),
                    sym("i64"),
                    [
                      sym("and"),
                      [
                        sym("vmask"),
                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("cur0"), 0n], sym("vc0")]
                      ],
                      [
                        sym("vmask"),
                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("cur1"), 0n], sym("vcl")]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("m"), 0n],
                  [
                    sym("progn"),
                    [sym("vzeroupper")],
                    [
                      sym("let"),
                      [
                        [sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]],
                        [
                          sym("nl"),
                          sym("i64"),
                          [sym("+"), [sym("-"), [sym("ptr->i64"), sym("cur1")], [sym("ptr->i64"), sym("cur0")]], 1n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("nl"), 2n],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3n]]]
                      ],
                      [
                        sym("tailcall"),
                        "rt_w1d_sfind_verify_resume",
                        sym("hp"),
                        sym("np"),
                        sym("pos"),
                        [sym("+"), [sym("-"), sym("end32"), [sym("ptr->i64"), sym("hp")]], 31n],
                        sym("nl"),
                        sym("m"),
                        32n
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("cur0"), [sym("ptr+"), sym("cur0"), 32n]],
              [sym("set!"), sym("cur1"), [sym("ptr+"), sym("cur1"), 32n]]
            ],
            [
              sym("let"),
              [
                [sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]],
                [sym("last"), sym("i64"), [sym("-"), sym("end32"), [sym("ptr->i64"), sym("hp")]]]
              ],
              [
                sym("if"),
                [sym("<="), sym("pos"), [sym("+"), sym("last"), 31n]],
                [
                  sym("let*"),
                  [
                    [
                      sym("nl"),
                      sym("i64"),
                      [sym("+"), [sym("-"), [sym("ptr->i64"), sym("cur1")], [sym("ptr->i64"), sym("cur0")]], 1n]
                    ],
                    [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                    [
                      sym("m"),
                      sym("i64"),
                      [
                        sym("and"),
                        [
                          sym("and"),
                          [
                            sym("vmask"),
                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 32n], sym("hp"), sym("last")], sym("vc0")]
                          ],
                          [
                            sym("vmask"),
                            [
                              sym("veq"),
                              [
                                sym("vload"),
                                [sym("vec"), sym("i8"), 32n],
                                sym("hp"),
                                [sym("+"), sym("last"), [sym("-"), sym("nl"), 1n]]
                              ],
                              sym("vcl")
                            ]
                          ]
                        ],
                        [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3n]]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("m"), 0n],
                    [
                      sym("progn"),
                      [sym("vzeroupper")],
                      [
                        sym("if"),
                        [sym("=="), sym("nl"), 2n],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3n]]]
                      ],
                      [
                        sym("tailcall"),
                        "rt_w1d_sfind_verify_resume",
                        sym("hp"),
                        sym("np"),
                        sym("last"),
                        [sym("+"), sym("last"), 31n],
                        sym("nl"),
                        sym("m"),
                        32n
                      ]
                    ]
                  ]
                ]
              ],
              [sym("vzeroupper")],
              [sym("ret"), [sym("i64->val"), -8n]]
            ]
          ]
        ],
        [
          sym("portable"),
          [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sfind_neon",
      [
        [sym("hp"), sym("ptr")],
        [sym("np"), sym("ptr")],
        [sym("si"), sym("i64")],
        [sym("lim"), sym("i64")],
        [sym("nlen"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("aarch64"),
          [
            sym("if"),
            [sym("<"), [sym("-"), sym("lim"), sym("si")], 15n],
            [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
          ],
          [
            sym("let*"),
            [
              [sym("cur0"), sym("ptr"), [sym("ptr+"), sym("hp"), sym("si")]],
              [sym("cur1"), sym("ptr"), [sym("ptr+"), sym("cur0"), [sym("-"), sym("nlen"), 1n]]],
              [sym("end0"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("hp")], [sym("-"), sym("lim"), 15n]]],
              [
                sym("vc0"),
                [sym("vec"), sym("i8"), 16n],
                [
                  sym("vbcast"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0n]]
                ]
              ],
              [
                sym("vcl"),
                [sym("vec"), sym("i8"), 16n],
                [
                  sym("vbcast"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), [sym("-"), sym("nlen"), 1n]]]
                ]
              ]
            ],
            [
              sym("while"),
              [sym("u<="), [sym("ptr->i64"), sym("cur0")], sym("end0")],
              [
                sym("let"),
                [
                  [
                    sym("e0"),
                    [sym("vec"), sym("i8"), 16n],
                    [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cur0"), 0n], sym("vc0")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("vred"), sym("min"), sym("e0")], 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("m"),
                        sym("i64"),
                        [
                          sym("and"),
                          [sym("vmask"), sym("e0")],
                          [
                            sym("vmask"),
                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cur1"), 0n], sym("vcl")]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("m"), 0n],
                      [
                        sym("let"),
                        [[sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]]],
                        [
                          sym("if"),
                          [sym("=="), sym("nlen"), 2n],
                          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3n]]]
                        ],
                        [
                          sym("tailcall"),
                          "rt_w1d_sfind_verify_resume",
                          sym("hp"),
                          sym("np"),
                          sym("pos"),
                          sym("lim"),
                          sym("nlen"),
                          sym("m"),
                          16n
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("cur0"), [sym("ptr+"), sym("cur0"), 16n]],
              [sym("set!"), sym("cur1"), [sym("ptr+"), sym("cur1"), 16n]]
            ],
            [
              sym("let"),
              [[sym("pos"), sym("i64"), [sym("-"), [sym("ptr->i64"), sym("cur0")], [sym("ptr->i64"), sym("hp")]]]],
              [sym("if"), [sym(">"), sym("pos"), sym("lim")], [sym("ret"), [sym("i64->val"), -8n]]],
              [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("pos"), sym("lim"), sym("nlen")]
            ]
          ]
        ],
        [
          sym("portable"),
          [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sfind_swar",
      [
        [sym("hp"), sym("ptr")],
        [sym("np"), sym("ptr")],
        [sym("si"), sym("i64")],
        [sym("lim"), sym("i64")],
        [sym("nlen"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("last_idx"), sym("i64"), [sym("-"), sym("nlen"), 1n]],
          [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0n]]],
          [
            sym("clast"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), sym("last_idx")]]
          ],
          [sym("ones"), sym("i64"), 72340172838076673n],
          [sym("highs"), sym("i64"), -9187201950435737472n],
          [sym("pat0"), sym("i64"), [sym("*"), sym("c0"), sym("ones")]],
          [sym("patl"), sym("i64"), [sym("*"), sym("clast"), sym("ones")]],
          [sym("swar_lim"), sym("i64"), [sym("-"), sym("lim"), 7n]],
          [sym("pos"), sym("i64"), sym("si")]
        ],
        [
          sym("while"),
          [sym("<="), sym("pos"), sym("swar_lim")],
          [
            sym("let*"),
            [
              [sym("x0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("hp"), sym("pos")], sym("pat0")]],
              [
                sym("hz0"),
                sym("i64"),
                [
                  sym("and"),
                  [sym("and"), [sym("-"), sym("x0"), sym("ones")], [sym("xor"), sym("x0"), -1n]],
                  sym("highs")
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("hz0"), 0n],
              [
                sym("let*"),
                [
                  [
                    sym("x1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("load"), sym("i64"), sym("hp"), [sym("+"), sym("pos"), sym("last_idx")]],
                      sym("patl")
                    ]
                  ],
                  [
                    sym("hz"),
                    sym("i64"),
                    [
                      sym("and"),
                      sym("hz0"),
                      [
                        sym("and"),
                        [sym("and"), [sym("-"), sym("x1"), sym("ones")], [sym("xor"), sym("x1"), -1n]],
                        sym("highs")
                      ]
                    ]
                  ]
                ],
                [
                  sym("while"),
                  [sym("!="), sym("hz"), 0n],
                  [
                    sym("let*"),
                    [
                      [sym("off"), sym("i64"), [sym("shr"), [sym("ctz"), sym("hz")], 3n]],
                      [sym("cand"), sym("i64"), [sym("+"), sym("pos"), sym("off")]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), sym("cand")]], sym("c0")],
                        [
                          sym("=="),
                          [
                            sym("zext"),
                            sym("i64"),
                            [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("cand"), sym("last_idx")]]
                          ],
                          sym("clast")
                        ]
                      ],
                      [
                        sym("let"),
                        [[sym("ok"), sym("i64"), 1n], [sym("k"), sym("i64"), 1n]],
                        [
                          sym("if"),
                          [sym("=="), sym("nlen"), 2n],
                          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cand"), 3n]]]
                        ],
                        [
                          sym("while"),
                          [sym("<="), [sym("+"), sym("k"), 8n], sym("last_idx")],
                          [
                            sym("if"),
                            [
                              sym("!="),
                              [sym("load"), sym("i64"), sym("hp"), [sym("+"), sym("cand"), sym("k")]],
                              [sym("load"), sym("i64"), sym("np"), sym("k")]
                            ],
                            [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                          ],
                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("ok"), 0n],
                          [
                            sym("while"),
                            [sym("<"), sym("k"), sym("last_idx")],
                            [
                              sym("if"),
                              [
                                sym("!="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("cand"), sym("k")]]],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), sym("k")]]
                              ],
                              [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("ok"), 0n],
                          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cand"), 3n]]]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("hz"), [sym("and"), sym("hz"), [sym("-"), sym("hz"), 1n]]]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 8n]]
        ],
        [sym("if"), [sym(">"), sym("pos"), sym("lim")], [sym("ret"), [sym("i64->val"), -8n]]],
        [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("pos"), sym("lim"), sym("nlen")]
      ]
    ]
  ];
}

/** Part 7a of the Group C slice/string routine bundle: `rt_w1d_string_find_dispatch`. */
// local
function xaAirRtW1dSlicePart07a(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_string_find_dispatch",
      [
        [sym("wh"), sym("i64")],
        [sym("wn"), sym("i64")],
        [sym("si"), sym("i64")],
        [sym("nlen"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 6n]],
          [sym("lim"), sym("i64"), [sym("-"), sym("hlen"), sym("nlen")]]
        ],
        [sym("if"), [sym(">"), sym("si"), sym("lim")], [sym("ret"), [sym("i64->val"), -8n]]],
        [
          sym("let"),
          [
            [sym("hp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wh"), 14n]]],
            [sym("np"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wn"), 14n]]],
            [sym("span"), sym("i64"), [sym("-"), sym("lim"), sym("si")]]
          ],
          [
            sym("impl"),
            [
              sym("x86-64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">="), sym("span"), 31n],
                  [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                    0n
                  ]
                ],
                [sym("tailcall"), "rt_w1d_sfind_avx2", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
              ],
              [
                sym("if"),
                [sym(">="), sym("span"), 15n],
                [sym("tailcall"), "rt_w1d_sfind_sse2", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
              ],
              [
                sym("if"),
                [sym(">="), sym("lim"), 15n],
                [
                  sym("let*"),
                  [
                    [sym("last0"), sym("i64"), [sym("-"), sym("lim"), 15n]],
                    [
                      sym("vc0"),
                      [sym("vec"), sym("i8"), 16n],
                      [
                        sym("vbcast"),
                        [sym("vec"), sym("i8"), 16n],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0n]]
                      ]
                    ],
                    [
                      sym("vcl"),
                      [sym("vec"), sym("i8"), 16n],
                      [
                        sym("vbcast"),
                        [sym("vec"), sym("i8"), 16n],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), [sym("-"), sym("nlen"), 1n]]]
                      ]
                    ],
                    [
                      sym("m"),
                      sym("i64"),
                      [
                        sym("shr"),
                        [
                          sym("and"),
                          [
                            sym("vmask"),
                            [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("hp"), sym("last0")], sym("vc0")]
                          ],
                          [
                            sym("vmask"),
                            [
                              sym("veq"),
                              [
                                sym("vload"),
                                [sym("vec"), sym("i8"), 16n],
                                sym("hp"),
                                [sym("+"), sym("last0"), [sym("-"), sym("nlen"), 1n]]
                              ],
                              sym("vcl")
                            ]
                          ]
                        ],
                        [sym("-"), sym("si"), sym("last0")]
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret"), [sym("i64->val"), -8n]]],
                  [
                    sym("if"),
                    [sym("=="), sym("nlen"), 2n],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("si"), [sym("ctz"), sym("m")]], 3n]]]
                  ],
                  [
                    sym("if"),
                    [sym("<="), sym("nlen"), 16n],
                    [
                      sym("progn"),
                      [
                        sym("while"),
                        [sym("!="), sym("m"), 0n],
                        [
                          sym("let"),
                          [[sym("cand"), sym("ptr"), [sym("ptr+"), sym("hp"), [sym("+"), sym("si"), [sym("ctz"), sym("m")]]]]],
                          [
                            sym("if"),
                            [
                              sym("if"),
                              [sym("=="), sym("nlen"), 3n],
                              [
                                sym("=="),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("cand"), 1n]],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 1n]]
                              ],
                              [
                                sym("if"),
                                [sym("<="), sym("nlen"), 7n],
                                [
                                  sym("and"),
                                  [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("cand"), 0n]],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("np"), 0n]]
                                  ],
                                  [
                                    sym("=="),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("cand"), [sym("-"), sym("nlen"), 4n]]],
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("np"), [sym("-"), sym("nlen"), 4n]]]
                                  ]
                                ],
                                [
                                  sym("and"),
                                  [sym("=="), [sym("load"), sym("i64"), sym("cand"), 0n], [sym("load"), sym("i64"), sym("np"), 0n]],
                                  [
                                    sym("=="),
                                    [sym("load"), sym("i64"), sym("cand"), [sym("-"), sym("nlen"), 8n]],
                                    [sym("load"), sym("i64"), sym("np"), [sym("-"), sym("nlen"), 8n]]
                                  ]
                                ]
                              ]
                            ],
                            [
                              sym("ret"),
                              [
                                sym("fix-word"),
                                [sym("shl"), [sym("-"), [sym("ptr->i64"), sym("cand")], [sym("ptr->i64"), sym("hp")]], 3n]
                              ]
                            ]
                          ]
                        ],
                        [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1n]]]
                      ],
                      [sym("ret"), [sym("i64->val"), -8n]]
                    ]
                  ],
                  [
                    sym("tailcall"),
                    "rt_w1d_sfind_verify_resume",
                    sym("hp"),
                    sym("np"),
                    sym("si"),
                    sym("lim"),
                    sym("nlen"),
                    sym("m"),
                    16n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym(">="), sym("span"), 7n],
                [sym("tailcall"), "rt_w1d_sfind_tail8", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
              ],
              [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
            ],
            [
              sym("aarch64"),
              [
                sym("if"),
                [sym(">="), sym("span"), 15n],
                [sym("tailcall"), "rt_w1d_sfind_neon", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
              ],
              [
                sym("if"),
                [sym(">="), sym("span"), 7n],
                [sym("tailcall"), "rt_w1d_sfind_tail8", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
              ],
              [sym("tailcall"), "rt_w1d_sfind_tail", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
            ],
            [
              sym("portable"),
              [sym("tailcall"), "rt_w1d_sfind_swar", sym("hp"), sym("np"), sym("si"), sym("lim"), sym("nlen")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 7b of the Group C slice/string routine bundle: `rt_b_string_find`. */
// local
function xaAirRtW1dSlicePart07b(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_string_find",
      [[sym("hay"), sym("val")], [sym("needle"), sym("val")], [sym("start"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("hay")]],
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("needle")]],
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("start")]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [sym("or"), [sym("or"), [sym("xor"), sym("wh"), 2n], [sym("xor"), sym("wn"), 2n]], sym("ws")],
              7n
            ],
            0n
          ],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("and"), sym("wh"), 7n], 2n],
                [sym("!="), [sym("and"), sym("wn"), 7n], 2n]
              ],
              [sym("tailcall"), "rt_w1d_err_not_str_val"]
            ],
            [sym("tailcall"), "rt_w1d_err_not_num_val"]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("tailcall"),
            "rt_w1d_string_find_sb",
            [sym("i64->val"), sym("wh")],
            [sym("i64->val"), sym("wn")],
            [sym("i64->val"), sym("ws")]
          ]
        ],
        [
          sym("let"),
          [
            [sym("si"), sym("i64"), [sym("sar"), sym("ws"), 3n]],
            [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wn")], 6n]]
          ],
          [sym("if"), [sym("<"), sym("si"), 0n], [sym("set!"), sym("si"), 0n]],
          [
            sym("if"),
            [sym("=="), sym("nlen"), 1n],
            [
              sym("let"),
              [[sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 6n]]],
              [sym("if"), [sym(">="), sym("si"), sym("hlen")], [sym("ret"), [sym("i64->val"), -8n]]],
              [
                sym("let"),
                [
                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wh"), 14n]]],
                  [
                    sym("target"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wn")], 14n]]
                  ]
                ],
                [
                  sym("impl"),
                  [
                    sym("x86-64"),
                    [
                      sym("if"),
                      [sym(">="), sym("hlen"), 16n],
                      [
                        sym("let"),
                        [
                          [
                            sym("vt"),
                            [sym("vec"), sym("i8"), 16n],
                            [sym("vbcast"), [sym("vec"), sym("i8"), 16n], sym("target")]
                          ]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym(">="), [sym("-"), sym("hlen"), sym("si")], 64n],
                            [
                              sym("!="),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                              0n
                            ]
                          ],
                          [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("si"), sym("hlen"), sym("target")]
                        ],
                        [
                          sym("if"),
                          [sym("<="), [sym("+"), sym("si"), 16n], sym("hlen")],
                          [
                            sym("let"),
                            [
                              [
                                sym("m0"),
                                sym("i64"),
                                [
                                  sym("vmask"),
                                  [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("si")], sym("vt")]
                                ]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("!="), sym("m0"), 0n],
                              [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("si"), [sym("ctz"), sym("m0")]], 3n]]]
                            ],
                            [
                              sym("let"),
                              [
                                [sym("p"), sym("i64"), [sym("+"), sym("si"), 16n]],
                                [sym("cap"), sym("i64"), [sym("+"), sym("si"), 272n]]
                              ],
                              [sym("if"), [sym(">"), sym("cap"), sym("hlen")], [sym("set!"), sym("cap"), sym("hlen")]],
                              [
                                sym("while"),
                                [sym("<="), [sym("+"), sym("p"), 32n], sym("cap")],
                                [
                                  sym("let"),
                                  [
                                    [
                                      sym("v0"),
                                      [sym("vec"), sym("i8"), 16n],
                                      [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("p")], sym("vt")]
                                    ],
                                    [
                                      sym("v1"),
                                      [sym("vec"), sym("i8"), 16n],
                                      [
                                        sym("veq"),
                                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("+"), sym("p"), 16n]],
                                        sym("vt")
                                      ]
                                    ]
                                  ],
                                  [
                                    sym("if"),
                                    [sym("!="), [sym("vmask"), [sym("vor"), sym("v0"), sym("v1")]], 0n],
                                    [
                                      sym("let"),
                                      [[sym("ma"), sym("i64"), [sym("vmask"), sym("v0")]]],
                                      [
                                        sym("if"),
                                        [sym("!="), sym("ma"), 0n],
                                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), [sym("ctz"), sym("ma")]], 3n]]],
                                        [
                                          sym("ret"),
                                          [
                                            sym("fix-word"),
                                            [sym("shl"), [sym("+"), [sym("+"), sym("p"), 16n], [sym("ctz"), [sym("vmask"), sym("v1")]]], 3n]
                                          ]
                                        ]
                                      ]
                                    ]
                                  ]
                                ],
                                [sym("set!"), sym("p"), [sym("+"), sym("p"), 32n]]
                              ],
                              [
                                sym("if"),
                                [sym("<="), [sym("+"), sym("p"), 16n], sym("cap")],
                                [
                                  sym("let"),
                                  [
                                    [
                                      sym("m1"),
                                      sym("i64"),
                                      [
                                        sym("vmask"),
                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("p")], sym("vt")]
                                      ]
                                    ]
                                  ],
                                  [
                                    sym("if"),
                                    [sym("!="), sym("m1"), 0n],
                                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), [sym("ctz"), sym("m1")]], 3n]]]
                                  ],
                                  [sym("set!"), sym("p"), [sym("+"), sym("p"), 16n]]
                                ]
                              ],
                              [sym("if"), [sym("=="), sym("p"), sym("hlen")], [sym("ret"), [sym("i64->val"), -8n]]],
                              [
                                sym("if"),
                                [sym("<"), [sym("-"), sym("hlen"), sym("p")], 16n],
                                [
                                  sym("let*"),
                                  [
                                    [sym("last"), sym("i64"), [sym("-"), sym("hlen"), 16n]],
                                    [
                                      sym("mt"),
                                      sym("i64"),
                                      [
                                        sym("shr"),
                                        [
                                          sym("vmask"),
                                          [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("last")], sym("vt")]
                                        ],
                                        [sym("-"), sym("p"), sym("last")]
                                      ]
                                    ]
                                  ],
                                  [
                                    sym("ret"),
                                    [
                                      sym("if"),
                                      [sym("!="), sym("mt"), 0n],
                                      [sym("fix-word"), [sym("shl"), [sym("+"), sym("p"), [sym("ctz"), sym("mt")]], 3n]],
                                      [sym("i64->val"), -8n]
                                    ]
                                  ]
                                ]
                              ],
                              [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p"), sym("hlen"), sym("target")]
                            ]
                          ]
                        ],
                        [
                          sym("let*"),
                          [
                            [sym("last"), sym("i64"), [sym("-"), sym("hlen"), 16n]],
                            [
                              sym("mt"),
                              sym("i64"),
                              [
                                sym("shr"),
                                [
                                  sym("vmask"),
                                  [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("last")], sym("vt")]
                                ],
                                [sym("-"), sym("si"), sym("last")]
                              ]
                            ]
                          ],
                          [
                            sym("ret"),
                            [
                              sym("if"),
                              [sym("!="), sym("mt"), 0n],
                              [sym("fix-word"), [sym("shl"), [sym("+"), sym("si"), [sym("ctz"), sym("mt")]], 3n]],
                              [sym("i64->val"), -8n]
                            ]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">="), [sym("-"), sym("hlen"), sym("si")], 8n],
                      [sym("tailcall"), "rt_w1x_find_byte_sse", sym("sp"), sym("si"), sym("hlen"), sym("target")]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("si"), sym("hlen")],
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("si")]],
                          sym("target")
                        ],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("si"), 3n]]]
                      ],
                      [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
                    ],
                    [sym("ret"), [sym("i64->val"), -8n]]
                  ],
                  [
                    sym("portable"),
                    [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("si"), sym("hlen"), sym("target")]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("nlen"), 0n],
            [
              sym("ret"),
              [
                sym("if"),
                [sym(">"), sym("si"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 6n]],
                [sym("i64->val"), -8n],
                [sym("fix-word"), [sym("shl"), sym("si"), 3n]]
              ]
            ]
          ],
          [sym("tailcall"), "rt_w1d_string_find_dispatch", sym("wh"), sym("wn"), sym("si"), sym("nlen")]
        ]
      ]
    ]
  ];
}

/**
 * Returns Wave 1 Data zero-copy string slice routines (slice, ref, eq, conversions)
 * along with range-based string equality, search, and join utilities.
 */
export function xaAirRtW1dSliceRoutines(): unknown {
  return xaAirRtW1dConcat(
    [
      xaAirRtW1dSlicePart01(),
      xaAirRtW1dSlicePart02(),
      xaAirRtW1dSlicePart03(),
      xaAirRtW1dSlicePart04a(),
      xaAirRtW1dSlicePart04b(),
      xaAirRtW1dSlicePart05(),
      xaAirRtW1dSlicePart06a(),
      xaAirRtW1dSlicePart06b(),
      xaAirRtW1dSlicePart07a(),
      xaAirRtW1dSlicePart07b()
    ]
  );
}

/**
 * Part 1 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
 * `rt_w1d_sha256_block` .. `rt_w1d_sha_final` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dCryptoPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_sha256_block",
      [[sym("st"), sym("ptr")], [sym("blk"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0n],
          0n
        ],
        [sym("tailcall"), "rt_sha256_blocks_shani", sym("st"), sym("blk"), 1n],
        [sym("tailcall"), "rt_w1d_sha256_blocks_scalar", sym("st"), sym("blk"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sha_init",
      [[sym("st"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("memcpy"), sym("st"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]]], 32n],
      [sym("store"), sym("i64"), sym("st"), 32n, 0n]
    ],
    [
      sym("routine"),
      "rt_w1d_sha_update",
      [[sym("st"), sym("ptr")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tot0"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32n]],
          [sym("fill"), sym("i64"), [sym("and"), sym("tot0"), 63n]],
          [sym("pos"), sym("i64"), 0n],
          [sym("sbuf"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("st")], 40n]]
        ],
        [sym("store"), sym("i64"), sym("st"), 32n, [sym("+"), sym("tot0"), sym("n")]],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("fill"), 0n], [sym(">="), [sym("+"), sym("fill"), sym("n")], 64n]],
          [
            sym("let"),
            [[sym("need"), sym("i64"), [sym("-"), 64n, sym("fill")]]],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("sbuf"), sym("fill")]],
              [sym("i64->ptr"), sym("buf")],
              sym("need")
            ],
            [sym("call-void"), "rt_w1d_sha256_block", sym("st"), sym("sbuf")],
            [sym("set!"), sym("pos"), sym("need")],
            [sym("set!"), sym("fill"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym(">"), sym("n"), sym("pos")],
          [
            sym("let"),
            [[sym("rem_b"), sym("i64"), [sym("shr"), [sym("-"), sym("n"), sym("pos")], 6n]]],
            [
              sym("if"),
              [sym(">"), sym("rem_b"), 0n],
              [
                sym("let"),
                [[sym("end_p"), sym("i64"), [sym("+"), sym("pos"), [sym("shl"), sym("rem_b"), 6n]]]],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0n],
                    0n
                  ],
                  [
                    sym("call-void"),
                    "rt_sha256_blocks_shani",
                    sym("st"),
                    [sym("+"), sym("buf"), sym("pos")],
                    sym("rem_b")
                  ],
                  [
                    sym("call-void"),
                    "rt_w1d_sha256_blocks_scalar",
                    sym("st"),
                    [sym("+"), sym("buf"), sym("pos")],
                    sym("rem_b")
                  ]
                ],
                [sym("set!"), sym("pos"), sym("end_p")]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("rem"), sym("i64"), [sym("-"), sym("n"), sym("pos")]]],
          [
            sym("if"),
            [sym(">"), sym("rem"), 0n],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("sbuf"), sym("fill")]],
              [sym("i64->ptr"), [sym("+"), sym("buf"), sym("pos")]],
              sym("rem")
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sha_final",
      [[sym("st"), sym("ptr")], [sym("out32"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tot"), sym("i64"), [sym("load"), sym("i64"), sym("st"), 32n]],
          [sym("fill"), sym("i64"), [sym("and"), sym("tot"), 63n]],
          [sym("sbuf"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("st")], 40n]],
          [sym("sptr"), sym("ptr"), [sym("i64->ptr"), sym("sbuf")]]
        ],
        [sym("store"), sym("i8"), sym("sptr"), sym("fill"), [sym("trunc"), sym("i8"), 128n]],
        [sym("set!"), sym("fill"), [sym("+"), sym("fill"), 1n]],
        [
          sym("if"),
          [sym(">"), sym("fill"), 56n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("<"), sym("fill"), 64n],
              [
                sym("memset"),
                [sym("i64->ptr"), [sym("+"), sym("sbuf"), sym("fill")]],
                [sym("trunc"), sym("i8"), 0n],
                [sym("-"), 64n, sym("fill")]
              ]
            ],
            [sym("call-void"), "rt_w1d_sha256_block", sym("st"), sym("sbuf")],
            [sym("set!"), sym("fill"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("fill"), 56n],
          [
            sym("memset"),
            [sym("i64->ptr"), [sym("+"), sym("sbuf"), sym("fill")]],
            [sym("trunc"), sym("i8"), 0n],
            [sym("-"), 56n, sym("fill")]
          ]
        ],
        [sym("store"), sym("i64"), sym("sptr"), 56n, [sym("bswap64"), [sym("shl"), sym("tot"), 3n]]],
        [sym("call-void"), "rt_w1d_sha256_block", sym("st"), sym("sbuf")],
        [
          sym("let"),
          [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out32")]]],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            0n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 0n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            4n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 4n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            8n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 8n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            12n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 12n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            16n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 16n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            20n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 20n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            24n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 24n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            28n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 28n]]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 2 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
 * `rt_sha256_raw` .. `rt_b_sha256` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dCryptoPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_sha256_raw",
      [[sym("msg_ptr"), sym("i64")], [sym("mlen"), sym("i64")], [sym("out32_ptr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("scratch"), sym("ptr"), [sym("alloca"), 96n]],
          [sym("st"), sym("ptr"), sym("scratch")],
          [sym("blk"), sym("ptr"), [sym("ptr+"), sym("scratch"), 32n]],
          [sym("h0p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]]]],
          [
            sym("shani"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0n]
          ],
          [sym("pos"), sym("i64"), 0n]
        ],
        [
          sym("vstore"),
          [sym("vec"), sym("i8"), 16n],
          sym("st"),
          0n,
          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("h0p"), 0n]
        ],
        [
          sym("vstore"),
          [sym("vec"), sym("i8"), 16n],
          sym("st"),
          16n,
          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("h0p"), 16n]
        ],
        [
          sym("if"),
          [sym(">="), sym("mlen"), 64n],
          [
            sym("let"),
            [[sym("nblks"), sym("i64"), [sym("shr"), sym("mlen"), 6n]]],
            [
              sym("if"),
              [sym("!="), sym("shani"), 0n],
              [sym("call-void"), "rt_sha256_blocks_shani", sym("st"), sym("msg_ptr"), sym("nblks")],
              [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("st"), sym("msg_ptr"), sym("nblks")]
            ],
            [sym("set!"), sym("pos"), [sym("shl"), sym("nblks"), 6n]]
          ]
        ],
        [
          sym("let"),
          [
            [sym("rem"), sym("i64"), [sym("-"), sym("mlen"), sym("pos")]],
            [sym("mptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("msg_ptr"), sym("pos")]]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<="), [sym("+"), sym("i"), 8n], sym("rem")],
            [sym("store"), sym("i64"), sym("blk"), sym("i"), [sym("load"), sym("i64"), sym("mptr"), sym("i")]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
          ],
          [
            sym("if"),
            [sym(">="), sym("rem"), 56n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("blk"), 56n, 0n],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("rem")],
                [sym("store"), sym("i8"), sym("blk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("store"), sym("i8"), sym("blk"), sym("rem"), [sym("trunc"), sym("i8"), 128n]],
              [
                sym("if"),
                [sym("!="), sym("shani"), 0n],
                [sym("call-void"), "rt_sha256_blocks_shani", sym("st"), [sym("ptr->i64"), sym("blk")], 1n],
                [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("st"), [sym("ptr->i64"), sym("blk")], 1n]
              ],
              [sym("store"), sym("i64"), sym("blk"), 0n, 0n],
              [sym("store"), sym("i64"), sym("blk"), 8n, 0n],
              [sym("store"), sym("i64"), sym("blk"), 16n, 0n],
              [sym("store"), sym("i64"), sym("blk"), 24n, 0n],
              [sym("store"), sym("i64"), sym("blk"), 32n, 0n],
              [sym("store"), sym("i64"), sym("blk"), 40n, 0n],
              [sym("store"), sym("i64"), sym("blk"), 48n, 0n]
            ],
            [
              sym("progn"),
              [
                sym("let"),
                [[sym("z"), sym("i64"), sym("i")]],
                [
                  sym("while"),
                  [sym("<"), sym("z"), 56n],
                  [sym("store"), sym("i64"), sym("blk"), sym("z"), 0n],
                  [sym("set!"), sym("z"), [sym("+"), sym("z"), 8n]]
                ]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("rem")],
                [sym("store"), sym("i8"), sym("blk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("store"), sym("i8"), sym("blk"), sym("rem"), [sym("trunc"), sym("i8"), 128n]]
            ]
          ],
          [sym("store"), sym("i64"), sym("blk"), 56n, [sym("bswap64"), [sym("shl"), sym("mlen"), 3n]]],
          [
            sym("if"),
            [sym("!="), sym("shani"), 0n],
            [sym("call-void"), "rt_sha256_blocks_shani", sym("st"), [sym("ptr->i64"), sym("blk")], 1n],
            [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("st"), [sym("ptr->i64"), sym("blk")], 1n]
          ]
        ],
        [
          sym("let"),
          [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("out32_ptr")]]],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            0n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 0n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            4n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 4n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            8n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 8n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            12n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 12n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            16n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 16n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            20n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 20n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            24n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 24n]]
          ],
          [
            sym("store"),
            sym("i32"),
            sym("op"),
            28n,
            [sym("bswap32"), [sym("load"), sym("i32"), sym("st"), 28n]]
          ]
        ],
        [
          sym("let"),
          [[sym("base"), sym("i64"), [sym("ptr->i64"), sym("scratch")]], [sym("wi"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("wi"), 96n],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("wi")]], 0n, 0n],
            [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 8n]]
          ]
        ],
        [sym("fence")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sha256",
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
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("let"),
            [
              [
                sym("slen0"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
              ]
            ],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("slen0"), 6n]]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("hp0"), sym("i64"), [sym("hp-get")]],
            [sym("lim"), sym("i64"), [sym("hl-get")]],
            [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 56n]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
              [sym("u>="), sym("nxt"), sym("hp0")],
              [sym("u<="), sym("nxt"), sym("lim")]
            ],
            [
              sym("progn"),
              [sym("hp-set"), sym("nxt")],
              [
                sym("let*"),
                [
                  [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]],
                  [sym("os"), sym("i64"), [sym("-"), sym("ws"), 2n]],
                  [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]]
                ],
                [sym("store"), sym("i64"), sym("op"), 0n, 14352n],
                [sym("store"), sym("i64"), sym("op"), 8n, 32n],
                [sym("store"), sym("i64"), sym("op"), 48n, 0n],
                [
                  sym("call-void"),
                  "rt_sha256_raw",
                  [sym("+"), sym("os"), 16n],
                  sym("slen"),
                  [sym("+"), sym("hp0"), 16n]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp0"), 2n]]]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 32n]],
              [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]],
              [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
            ],
            [
              sym("call-void"),
              "rt_sha256_raw",
              [sym("+"), sym("os"), 16n],
              sym("slen"),
              [sym("+"), sym("oo"), 16n]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Piece 1 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
 */
// local
function xaAirRtW1dHmacSha256RawPiece1(): unknown {
  return [
    sym("let*"),
    [
      [sym("scratch"), sym("ptr"), [sym("alloca"), 288n]],
      [
        sym("shani"),
        sym("i64"),
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_sha_ni"]], 0n]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("klen"), 32n],
      [
        sym("let*"),
        [
          [sym("kptr"), sym("ptr"), [sym("i64->ptr"), sym("kp")]],
          [sym("k0"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 0n]],
          [sym("k1"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 8n]],
          [sym("k2"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 16n]],
          [sym("k3"), sym("i64"), [sym("load"), sym("i64"), sym("kptr"), 24n]],
          [sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]],
          [
            sym("ip16"),
            [sym("vec"), sym("i8"), 16n],
            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("hcp"), 0n]
          ],
          [
            sym("op16"),
            [sym("vec"), sym("i8"), 16n],
            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("hcp"), 16n]
          ]
        ],
        [sym("store"), sym("i64"), sym("scratch"), 32n, [sym("xor"), sym("k0"), 3906369333256140342n]],
        [sym("store"), sym("i64"), sym("scratch"), 40n, [sym("xor"), sym("k1"), 3906369333256140342n]],
        [sym("store"), sym("i64"), sym("scratch"), 48n, [sym("xor"), sym("k2"), 3906369333256140342n]],
        [sym("store"), sym("i64"), sym("scratch"), 56n, [sym("xor"), sym("k3"), 3906369333256140342n]],
        [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("scratch"), 64n, sym("ip16")],
        [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("scratch"), 80n, sym("ip16")],
        [sym("store"), sym("i64"), sym("scratch"), 160n, [sym("xor"), sym("k0"), 6655295901103053916n]],
        [sym("store"), sym("i64"), sym("scratch"), 168n, [sym("xor"), sym("k1"), 6655295901103053916n]],
        [sym("store"), sym("i64"), sym("scratch"), 176n, [sym("xor"), sym("k2"), 6655295901103053916n]],
        [sym("store"), sym("i64"), sym("scratch"), 184n, [sym("xor"), sym("k3"), 6655295901103053916n]],
        [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("scratch"), 192n, sym("op16")],
        [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("scratch"), 208n, sym("op16")]
      ],
      [
        sym("if"),
        [sym(">"), sym("klen"), 64n],
        [
          sym("progn"),
          [
            sym("call-void"),
            "rt_sha256_raw",
            sym("kp"),
            sym("klen"),
            [sym("+"), [sym("ptr->i64"), sym("scratch")], 32n]
          ],
          [
            sym("let"),
            [
              [sym("k0"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 32n]],
              [sym("k1"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 40n]],
              [sym("k2"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 48n]],
              [sym("k3"), sym("i64"), [sym("load"), sym("i64"), sym("scratch"), 56n]],
              [sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]]
            ],
            [sym("store"), sym("i64"), sym("scratch"), 32n, [sym("xor"), sym("k0"), 3906369333256140342n]],
            [sym("store"), sym("i64"), sym("scratch"), 40n, [sym("xor"), sym("k1"), 3906369333256140342n]],
            [sym("store"), sym("i64"), sym("scratch"), 48n, [sym("xor"), sym("k2"), 3906369333256140342n]],
            [sym("store"), sym("i64"), sym("scratch"), 56n, [sym("xor"), sym("k3"), 3906369333256140342n]],
            [
              sym("let"),
              [
                [
                  sym("ip16"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("hcp"), 0n]
                ],
                [
                  sym("op16"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("hcp"), 16n]
                ]
              ],
              [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("scratch"), 64n, sym("ip16")],
              [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("scratch"), 80n, sym("ip16")],
              [sym("store"), sym("i64"), sym("scratch"), 160n, [sym("xor"), sym("k0"), 6655295901103053916n]],
              [sym("store"), sym("i64"), sym("scratch"), 168n, [sym("xor"), sym("k1"), 6655295901103053916n]],
              [sym("store"), sym("i64"), sym("scratch"), 176n, [sym("xor"), sym("k2"), 6655295901103053916n]],
              [sym("store"), sym("i64"), sym("scratch"), 184n, [sym("xor"), sym("k3"), 6655295901103053916n]],
              [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("scratch"), 192n, sym("op16")],
              [sym("vstore"), [sym("vec"), sym("i8"), 16n], sym("scratch"), 208n, sym("op16")]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("kptr"), sym("ptr"), [sym("i64->ptr"), sym("kp")]],
            [sym("ipad"), sym("ptr"), [sym("ptr+"), sym("scratch"), 32n]],
            [sym("opad"), sym("ptr"), [sym("ptr+"), sym("scratch"), 160n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<="), [sym("+"), sym("i"), 8n], sym("klen")],
            [sym("store"), sym("i64"), sym("ipad"), sym("i"), [sym("load"), sym("i64"), sym("kptr"), sym("i")]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
          ],
          [
            sym("let"),
            [[sym("z"), sym("i64"), sym("i")]],
            [
              sym("while"),
              [sym("<"), sym("z"), 64n],
              [sym("store"), sym("i64"), sym("ipad"), sym("z"), 0n],
              [sym("set!"), sym("z"), [sym("+"), sym("z"), 8n]]
            ]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("klen")],
            [sym("store"), sym("i8"), sym("ipad"), sym("i"), [sym("load"), sym("i8"), sym("kptr"), sym("i")]],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("let"),
            [[sym("j"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("j"), 8n],
              [
                sym("let"),
                [[sym("kw"), sym("i64"), [sym("loadx"), sym("i64"), sym("ipad"), sym("j"), 8n, 0n]]],
                [
                  sym("storex"),
                  sym("i64"),
                  sym("ipad"),
                  sym("j"),
                  8n,
                  0n,
                  [sym("xor"), sym("kw"), 3906369333256140342n]
                ],
                [
                  sym("storex"),
                  sym("i64"),
                  sym("opad"),
                  sym("j"),
                  8n,
                  0n,
                  [sym("xor"), sym("kw"), 6655295901103053916n]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("let"),
      [[sym("h0p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]]]]],
      [
        sym("vstore"),
        [sym("vec"), sym("i8"), 16n],
        sym("scratch"),
        0n,
        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("h0p"), 0n]
      ],
      [
        sym("vstore"),
        [sym("vec"), sym("i8"), 16n],
        sym("scratch"),
        16n,
        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("h0p"), 16n]
      ]
    ]
  ];
}

/**
 * Piece 2 of the oversized `rt_hmac_sha256_raw` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-hmac-sha256-raw-form.
 */
// local
function xaAirRtW1dHmacSha256RawPiece2(): unknown {
  return [
    [
      sym("if"),
      [sym("<"), sym("mlen"), 56n],
      [
        sym("let"),
        [
          [sym("mptr"), sym("ptr"), [sym("i64->ptr"), sym("mp")]],
          [sym("mblk"), sym("ptr"), [sym("ptr+"), sym("scratch"), 96n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<="), [sym("+"), sym("i"), 8n], sym("mlen")],
          [sym("store"), sym("i64"), sym("mblk"), sym("i"), [sym("load"), sym("i64"), sym("mptr"), sym("i")]],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
        ],
        [
          sym("let"),
          [[sym("z"), sym("i64"), sym("i")]],
          [
            sym("while"),
            [sym("<"), sym("z"), 56n],
            [sym("store"), sym("i64"), sym("mblk"), sym("z"), 0n],
            [sym("set!"), sym("z"), [sym("+"), sym("z"), 8n]]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("mlen")],
          [sym("store"), sym("i8"), sym("mblk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("store"), sym("i8"), sym("mblk"), sym("mlen"), [sym("trunc"), sym("i8"), 128n]],
        [
          sym("store"),
          sym("i64"),
          sym("scratch"),
          152n,
          [sym("bswap64"), [sym("shl"), [sym("+"), 64n, sym("mlen")], 3n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("shani"), 0n],
          [
            sym("call-void"),
            "rt_sha256_blocks_shani",
            sym("scratch"),
            [sym("+"), [sym("ptr->i64"), sym("scratch")], 32n],
            2n
          ],
          [
            sym("call-void"),
            "rt_w1d_sha256_blocks_scalar",
            sym("scratch"),
            [sym("+"), [sym("ptr->i64"), sym("scratch")], 32n],
            2n
          ]
        ]
      ],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("!="), sym("shani"), 0n],
          [
            sym("call-void"),
            "rt_sha256_blocks_shani",
            sym("scratch"),
            [sym("+"), [sym("ptr->i64"), sym("scratch")], 32n],
            1n
          ],
          [
            sym("call-void"),
            "rt_w1d_sha256_blocks_scalar",
            sym("scratch"),
            [sym("+"), [sym("ptr->i64"), sym("scratch")], 32n],
            1n
          ]
        ],
        [
          sym("let"),
          [[sym("pos"), sym("i64"), 0n]],
          [
            sym("if"),
            [sym(">="), sym("mlen"), 64n],
            [
              sym("let"),
              [[sym("nblks"), sym("i64"), [sym("shr"), sym("mlen"), 6n]]],
              [
                sym("if"),
                [sym("!="), sym("shani"), 0n],
                [sym("call-void"), "rt_sha256_blocks_shani", sym("scratch"), sym("mp"), sym("nblks")],
                [sym("call-void"), "rt_w1d_sha256_blocks_scalar", sym("scratch"), sym("mp"), sym("nblks")]
              ],
              [sym("set!"), sym("pos"), [sym("shl"), sym("nblks"), 6n]]
            ]
          ],
          [
            sym("let"),
            [
              [sym("rem"), sym("i64"), [sym("-"), sym("mlen"), sym("pos")]],
              [sym("mptr"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("mp"), sym("pos")]]],
              [sym("mblk"), sym("ptr"), [sym("ptr+"), sym("scratch"), 96n]],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<="), [sym("+"), sym("i"), 8n], sym("rem")],
              [sym("store"), sym("i64"), sym("mblk"), sym("i"), [sym("load"), sym("i64"), sym("mptr"), sym("i")]],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
            ],
            [
              sym("if"),
              [sym(">="), sym("rem"), 56n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), sym("mblk"), 56n, 0n],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("rem")],
                  [sym("store"), sym("i8"), sym("mblk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("store"), sym("i8"), sym("mblk"), sym("rem"), [sym("trunc"), sym("i8"), 128n]],
                [
                  sym("if"),
                  [sym("!="), sym("shani"), 0n],
                  [
                    sym("call-void"),
                    "rt_sha256_blocks_shani",
                    sym("scratch"),
                    [sym("+"), [sym("ptr->i64"), sym("scratch")], 96n],
                    1n
                  ],
                  [
                    sym("call-void"),
                    "rt_w1d_sha256_blocks_scalar",
                    sym("scratch"),
                    [sym("+"), [sym("ptr->i64"), sym("scratch")], 96n],
                    1n
                  ]
                ],
                [sym("store"), sym("i64"), sym("mblk"), 0n, 0n],
                [sym("store"), sym("i64"), sym("mblk"), 8n, 0n],
                [sym("store"), sym("i64"), sym("mblk"), 16n, 0n],
                [sym("store"), sym("i64"), sym("mblk"), 24n, 0n],
                [sym("store"), sym("i64"), sym("mblk"), 32n, 0n],
                [sym("store"), sym("i64"), sym("mblk"), 40n, 0n],
                [sym("store"), sym("i64"), sym("mblk"), 48n, 0n]
              ],
              [
                sym("progn"),
                [
                  sym("let"),
                  [[sym("z"), sym("i64"), sym("i")]],
                  [
                    sym("while"),
                    [sym("<"), sym("z"), 56n],
                    [sym("store"), sym("i64"), sym("mblk"), sym("z"), 0n],
                    [sym("set!"), sym("z"), [sym("+"), sym("z"), 8n]]
                  ]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("rem")],
                  [sym("store"), sym("i8"), sym("mblk"), sym("i"), [sym("load"), sym("i8"), sym("mptr"), sym("i")]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("store"), sym("i8"), sym("mblk"), sym("rem"), [sym("trunc"), sym("i8"), 128n]]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("mblk"),
              56n,
              [sym("bswap64"), [sym("shl"), [sym("+"), 64n, sym("mlen")], 3n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("shani"), 0n],
              [
                sym("call-void"),
                "rt_sha256_blocks_shani",
                sym("scratch"),
                [sym("+"), [sym("ptr->i64"), sym("scratch")], 96n],
                1n
              ],
              [
                sym("call-void"),
                "rt_w1d_sha256_blocks_scalar",
                sym("scratch"),
                [sym("+"), [sym("ptr->i64"), sym("scratch")], 96n],
                1n
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("store"),
      sym("i32"),
      sym("scratch"),
      224n,
      [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 0n]]
    ],
    [
      sym("store"),
      sym("i32"),
      sym("scratch"),
      228n,
      [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 4n]]
    ],
    [
      sym("store"),
      sym("i32"),
      sym("scratch"),
      232n,
      [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 8n]]
    ],
    [
      sym("store"),
      sym("i32"),
      sym("scratch"),
      236n,
      [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 12n]]
    ],
    [
      sym("store"),
      sym("i32"),
      sym("scratch"),
      240n,
      [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 16n]]
    ],
    [
      sym("store"),
      sym("i32"),
      sym("scratch"),
      244n,
      [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 20n]]
    ],
    [
      sym("store"),
      sym("i32"),
      sym("scratch"),
      248n,
      [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 24n]]
    ],
    [
      sym("store"),
      sym("i32"),
      sym("scratch"),
      252n,
      [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 28n]]
    ],
    [
      sym("let"),
      [
        [sym("hcp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_hmac_consts"]]]],
        [sym("h0p"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_sha_h0"]]]]
      ],
      [
        sym("vstore"),
        [sym("vec"), sym("i8"), 16n],
        sym("scratch"),
        256n,
        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("hcp"), 32n]
      ],
      [
        sym("vstore"),
        [sym("vec"), sym("i8"), 16n],
        sym("scratch"),
        272n,
        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("hcp"), 48n]
      ],
      [
        sym("vstore"),
        [sym("vec"), sym("i8"), 16n],
        sym("scratch"),
        0n,
        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("h0p"), 0n]
      ],
      [
        sym("vstore"),
        [sym("vec"), sym("i8"), 16n],
        sym("scratch"),
        16n,
        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("h0p"), 16n]
      ]
    ],
    [
      sym("if"),
      [sym("!="), sym("shani"), 0n],
      [
        sym("call-void"),
        "rt_sha256_blocks_shani",
        sym("scratch"),
        [sym("+"), [sym("ptr->i64"), sym("scratch")], 160n],
        2n
      ],
      [
        sym("call-void"),
        "rt_w1d_sha256_blocks_scalar",
        sym("scratch"),
        [sym("+"), [sym("ptr->i64"), sym("scratch")], 160n],
        2n
      ]
    ],
    [
      sym("let"),
      [[sym("op"), sym("ptr"), [sym("i64->ptr"), sym("outp")]]],
      [
        sym("store"),
        sym("i32"),
        sym("op"),
        0n,
        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 0n]]
      ],
      [
        sym("store"),
        sym("i32"),
        sym("op"),
        4n,
        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 4n]]
      ],
      [
        sym("store"),
        sym("i32"),
        sym("op"),
        8n,
        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 8n]]
      ],
      [
        sym("store"),
        sym("i32"),
        sym("op"),
        12n,
        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 12n]]
      ],
      [
        sym("store"),
        sym("i32"),
        sym("op"),
        16n,
        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 16n]]
      ],
      [
        sym("store"),
        sym("i32"),
        sym("op"),
        20n,
        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 20n]]
      ],
      [
        sym("store"),
        sym("i32"),
        sym("op"),
        24n,
        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 24n]]
      ],
      [
        sym("store"),
        sym("i32"),
        sym("op"),
        28n,
        [sym("bswap32"), [sym("load"), sym("i32"), sym("scratch"), 28n]]
      ]
    ],
    [
      sym("let"),
      [[sym("base"), sym("i64"), [sym("ptr->i64"), sym("scratch")]], [sym("wi"), sym("i64"), 0n]],
      [
        sym("while"),
        [sym("<"), sym("wi"), 288n],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("base"), sym("wi")]], 0n, 0n],
        [sym("set!"), sym("wi"), [sym("+"), sym("wi"), 8n]]
      ]
    ],
    [sym("fence")]
  ];
}

/**
 * Rebuilds the oversized `rt_hmac_sha256_raw` routine form from inline quoted heads and same-shard
 * pieces so no helper exceeds the function size cap; the result is `equal` to the original.
 */
// local
function xaAirRtW1dHmacSha256RawForm(): unknown {
  return xaAirRtW1dConcat(
    [
      [
        sym("routine"),
        "rt_hmac_sha256_raw",
        [
          [sym("kp"), sym("i64")],
          [sym("klen"), sym("i64")],
          [sym("mp"), sym("i64")],
          [sym("mlen"), sym("i64")],
          [sym("outp"), sym("i64")]
        ],
        sym("->"),
        null,
        [sym("attrs"), sym("noguard")]
      ],
      [xaAirRtW1dConcat([xaAirRtW1dHmacSha256RawPiece1(), xaAirRtW1dHmacSha256RawPiece2()])]
    ]
  );
}

/**
 * Part 3 of the Group F SHA-256/HMAC routine bundle assembled by xa-air-rt-w1d-crypto-routines:
 * `rt_b_hmac_sha256`, verbatim in template order.
 */
// local
function xaAirRtW1dCryptoPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_hmac_sha256",
      [[sym("key"), sym("val")], [sym("msg"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("key")]],
          [sym("wm"), sym("i64"), [sym("val->i64"), sym("msg")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wm"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("let*"),
            [
              [
                sym("klen0"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wk"), 2n]], 8n]
              ],
              [
                sym("mlen0"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 2n]], 8n]
              ],
              [sym("kcost"), sym("i64"), [sym("if"), [sym(">"), sym("klen0"), 64n], sym("klen0"), 0n]]
            ],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [sym("+"), 2n, [sym("shr"), [sym("+"), sym("kcost"), sym("mlen0")], 6n]]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("hp0"), sym("i64"), [sym("hp-get")]],
            [sym("lim"), sym("i64"), [sym("hl-get")]],
            [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 56n]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
              [sym("u>="), sym("nxt"), sym("hp0")],
              [sym("u<="), sym("nxt"), sym("lim")]
            ],
            [
              sym("progn"),
              [sym("hp-set"), sym("nxt")],
              [
                sym("let*"),
                [
                  [sym("op"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]],
                  [sym("ok"), sym("i64"), [sym("-"), sym("wk"), 2n]],
                  [sym("klen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ok")], 8n]],
                  [sym("om"), sym("i64"), [sym("-"), sym("wm"), 2n]],
                  [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om")], 8n]]
                ],
                [sym("store"), sym("i64"), sym("op"), 0n, 14352n],
                [sym("store"), sym("i64"), sym("op"), 8n, 32n],
                [sym("store"), sym("i64"), sym("op"), 48n, 0n],
                [
                  sym("call-void"),
                  "rt_hmac_sha256_raw",
                  [sym("+"), sym("ok"), 16n],
                  sym("klen"),
                  [sym("+"), sym("om"), 16n],
                  sym("mlen"),
                  [sym("+"), sym("hp0"), 16n]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp0"), 2n]]]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 32n]],
              [sym("ok"), sym("i64"), [sym("-"), [sym("val->i64"), sym("key")], 2n]],
              [sym("klen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ok")], 8n]],
              [sym("om"), sym("i64"), [sym("-"), [sym("val->i64"), sym("msg")], 2n]],
              [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("om")], 8n]],
              [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
            ],
            [
              sym("call-void"),
              "rt_hmac_sha256_raw",
              [sym("+"), sym("ok"), 16n],
              sym("klen"),
              [sym("+"), sym("om"), 16n],
              sym("mlen"),
              [sym("+"), sym("oo"), 16n]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Returns Wave 1 Data streaming SHA-256 (init, block compression, update, final) and HMAC-SHA256 routines. */
export function xaAirRtW1dCryptoRoutines(): unknown {
  return cons(
    xaAirRtW1dSha256BlockRoutine(),
    xaAirRtW1dConcat(
      [
        xaAirRtW1dCryptoPart01(),
        xaAirRtW1dCryptoPart02(),
        [xaAirRtW1dHmacSha256RawForm()],
        xaAirRtW1dCryptoPart03()
      ]
    )
  );
}

/**
 * Boxed `vec-make`, `list-to-vec`, and family-polymorphic `vecx` routines: inline nursery bump fills and
 * checked GC-safe paths keeping old-to-young and cross-arena write barriers for boxed vectors.
 */
export function xaAirRtW1dVecMakeRoutines(): unknown {
  return xaAppendFast(
    xaAirRtW1dVecxRoutines(),
    xaAppendFast(
      xaAirRtW1dListToVecRoutines(),
      [
        [
          sym("routine"),
          "rt_w1d_vec_make_slow",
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
              [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
              [sym("wi"), sym("i64"), [sym("val->i64"), sym("init")]],
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]]],
              [sym("k"), sym("i64"), sym("n")]
            ],
            [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
            [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
            [
              sym("let"),
              [
                [
                  sym("res"),
                  sym("val"),
                  [
                    sym("call"),
                    "rt_w1x_fill64",
                    sym("dp"),
                    sym("n"),
                    sym("wi"),
                    [sym("i64->val"), [sym("or"), sym("p"), 5n]]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym(">"), sym("n"), 0n],
                  [sym("u<"), [sym("-"), [sym("and"), sym("wi"), 7n], 1n], 6n],
                  [
                    sym("or"),
                    [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
                    [sym("u>="), [sym("-"), sym("p"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
                  ]
                ],
                [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), 16n], sym("wi")]
              ],
              [sym("ret"), sym("res")]
            ]
          ]
        ],
        [
          sym("routine"),
          "rt_b_vec_make",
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
                [
                  sym("or"),
                  [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                  [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n]
                ],
                [sym("tailcall"), "rt_w1d_vec_make_slow", sym("n"), sym("init")]
              ],
              [
                sym("let*"),
                [
                  [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
                  [sym("cur"), sym("i64"), [sym("hp-get")]],
                  [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]],
                  [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u<"), sym("nxt"), sym("cur")],
                    [sym("u>"), sym("nxt"), [sym("hl-get")]],
                    [
                      sym("u>="),
                      [sym("-"), sym("cur"), sym("ns")],
                      [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
                    ]
                  ],
                  [sym("tailcall"), "rt_w1d_vec_make_slow", sym("n"), sym("init")]
                ],
                [sym("hp-set"), sym("nxt")],
                [
                  sym("let"),
                  [
                    [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
                    [sym("wi"), sym("i64"), [sym("val->i64"), sym("init")]]
                  ],
                  [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
                  [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
                  [
                    sym("if"),
                    [sym(">="), sym("n"), 24n],
                    [
                      sym("tailcall"),
                      "rt_w1x_fill64",
                      sym("dp"),
                      sym("n"),
                      sym("wi"),
                      [sym("i64->val"), [sym("or"), sym("cur"), 5n]]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("k"), sym("i64"), sym("n")]],
                    [
                      sym("while"),
                      [sym(">="), sym("k"), 8n],
                      [sym("store"), sym("i64"), sym("dp"), 0n, sym("wi")],
                      [sym("store"), sym("i64"), sym("dp"), 8n, sym("wi")],
                      [sym("store"), sym("i64"), sym("dp"), 16n, sym("wi")],
                      [sym("store"), sym("i64"), sym("dp"), 24n, sym("wi")],
                      [sym("store"), sym("i64"), sym("dp"), 32n, sym("wi")],
                      [sym("store"), sym("i64"), sym("dp"), 40n, sym("wi")],
                      [sym("store"), sym("i64"), sym("dp"), 48n, sym("wi")],
                      [sym("store"), sym("i64"), sym("dp"), 56n, sym("wi")],
                      [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 64n]],
                      [sym("set!"), sym("k"), [sym("-"), sym("k"), 8n]]
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("k"), 4n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("dp"), 0n, sym("wi")],
                        [sym("store"), sym("i64"), sym("dp"), 8n, sym("wi")],
                        [sym("store"), sym("i64"), sym("dp"), 16n, sym("wi")],
                        [sym("store"), sym("i64"), sym("dp"), 24n, sym("wi")],
                        [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                        [sym("set!"), sym("k"), [sym("-"), sym("k"), 4n]]
                      ]
                    ],
                    [
                      sym("while"),
                      [sym(">"), sym("k"), 0n],
                      [sym("store"), sym("i64"), sym("dp"), 0n, sym("wi")],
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
    )
  );
}

/**
 * Windows x64 one-row gather-dot loop of rt_w1d_f32_dots (src/xa_air_rt_w1_data_bytes.aln, kept here for that file's
 * size cap): Win64 allocates only xmm0..xmm5, so the x86-64 arm's eight 8-lane accumulators spill and a spilled
 * 256-bit value has no lowering. Each row keeps its own two accumulators (the same 16 canonical lanes, f64 reduction
 * xa-air-rt-w1d-f32-red-x64 and unfused tail), so every result is bit-identical to the x86-64 arm.
 */
export function xaAirRtW1dF32DotsWin(): unknown {
  return [
    sym("windows"),
    [
      sym("let"),
      [
        [
          sym("has"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n]
        ],
        [sym("rb4"), sym("i64"), [sym("shl"), sym("rs"), 2n]],
        [sym("lim16"), sym("i64"), [sym("and"), sym("dim"), -16n]],
        [sym("i"), sym("i64"), 0n]
      ],
      [
        sym("if"),
        [sym("=="), sym("has"), 0n],
        [
          sym("progn"),
          [
            sym("while"),
            [sym("<"), sym("i"), sym("cnt")],
            [
              sym("let"),
              [
                [
                  sym("r"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("idp"), 0n],
                    [sym("+"), sym("start"), sym("i")],
                    [
                      sym("sext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4n, 0n]
                    ]
                  ]
                ]
              ],
              [
                sym("storex"),
                sym("f64"),
                [sym("i64->ptr"), sym("op")],
                sym("i"),
                8n,
                0n,
                [
                  sym("call"),
                  "rt_w1d_f32_dot32_sc",
                  sym("qp"),
                  [sym("+"), sym("fp"), [sym("*"), sym("r"), sym("rb4")]],
                  sym("dim")
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret")]
        ]
      ],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("cnt")],
        [
          sym("let*"),
          [
            [
              sym("r0"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("idp"), 0n],
                [sym("+"), sym("start"), sym("i")],
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4n, 0n]
                ]
              ]
            ],
            [sym("pa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fp"), [sym("*"), sym("r0"), sym("rb4")]]]],
            [sym("pq"), sym("ptr"), [sym("i64->ptr"), sym("qp")]],
            [sym("a0"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
            [sym("a1"), [sym("vec"), sym("f32"), 8n], [sym("vzero"), [sym("vec"), sym("f32"), 8n]]],
            [sym("k"), sym("i64"), 0n],
            [sym("da"), sym("f64"), [sym("f"), 0.0]]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("lim16")],
            [
              sym("set!"),
              sym("a0"),
              [
                sym("vfma"),
                [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pq"), 0n],
                sym("a0")
              ]
            ],
            [
              sym("set!"),
              sym("a1"),
              [
                sym("vfma"),
                [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 32n],
                [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pq"), 32n],
                sym("a1")
              ]
            ],
            [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 64n]],
            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 64n]],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
          ],
          [
            sym("if"),
            [sym("<="), [sym("+"), sym("k"), 8n], sym("dim")],
            [
              sym("progn"),
              [
                sym("set!"),
                sym("a0"),
                [
                  sym("vfma"),
                  [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pa"), 0n],
                  [sym("vload"), [sym("vec"), sym("f32"), 8n], sym("pq"), 0n],
                  sym("a0")
                ]
              ],
              [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 32n]],
              [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 32n]],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
            ]
          ],
          xaAirRtW1dF32RedX64(sym("a0"), sym("a1"), sym("da")),
          [sym("vzeroupper")],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("dim")],
            [
              sym("set!"),
              sym("da"),
              [
                sym("fadd"),
                sym("da"),
                [
                  sym("fmul"),
                  [sym("f32->f64"), [sym("load"), sym("f32"), sym("pq"), 0n]],
                  [sym("f32->f64"), [sym("load"), sym("f32"), sym("pa"), 0n]]
                ]
              ]
            ],
            [sym("set!"), sym("pq"), [sym("ptr+"), sym("pq"), 4n]],
            [sym("set!"), sym("pa"), [sym("ptr+"), sym("pa"), 4n]],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("op")], sym("i"), 8n, 0n, sym("da")],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ],
      [sym("ret")]
    ]
  ];
}

/** Argument checks and the stepwise heap walk of f32-beam-search. */
// local
function xaAirRtW1dBeamSearchA(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_beam_search_chk",
      [
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("g"), sym("val")],
        [sym("gb_v"), sym("val")],
        [sym("gs_v"), sym("val")],
        [sym("skip"), sym("val")],
        [sym("sl_v"), sym("val")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("b_v")], 0n],
        [sym("ret"), -1n]
      ],
      [
        sym("let"),
        [
          [sym("wq"), sym("i64"), [sym("val->i64"), sym("q")]],
          [sym("wf"), sym("i64"), [sym("val->i64"), sym("fl")]],
          [sym("wg"), sym("i64"), [sym("val->i64"), sym("g")]],
          [sym("wk"), sym("i64"), [sym("val->i64"), sym("skip")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wq"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], -5n], 248n], 88n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wq")], [sym("ret"), -1n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wf"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], -5n], 248n], 88n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wf")], [sym("ret"), -1n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wg"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], -5n], 248n], 184n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wg")], [sym("ret"), -1n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wk"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], -5n], 248n], 248n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_u8v", sym("wk")], [sym("ret"), -1n]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("val->i64"), sym("rs_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("gb_v")],
                  [sym("or"), [sym("val->i64"), sym("gs_v")], [sym("val->i64"), sym("sl_v")]]
                ]
              ],
              7n
            ],
            0n
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), -1n]]
        ],
        [
          sym("let*"),
          [
            [sym("b"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("b_v")], 3n]],
            [sym("rs"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n]],
            [sym("gb"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("gb_v")], 3n]],
            [sym("gs"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("gs_v")], 3n]],
            [sym("sl"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sl_v")], 3n]],
            [
              sym("ns"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 3n]
            ],
            [sym("nf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], 3n]],
            [sym("ng"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], 3n]],
            [sym("nk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3n]],
            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 11n]]],
            [
              sym("bend"),
              sym("i64"),
              [
                sym("+"),
                [sym("+"), sym("b"), 4n],
                [
                  sym("shl"),
                  [
                    sym("+"),
                    [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8n, 0n]],
                    [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8n, 16n]]
                  ],
                  1n
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("b"), 1n],
              [sym("<"), sym("rs"), 1n],
              [sym(">"), sym("rs"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], 3n]],
              [sym(">"), sym("rs"), sym("nf")],
              [sym("<"), sym("gb"), 0n],
              [sym(">"), sym("gb"), sym("ng")],
              [sym("<"), sym("gs"), 1n],
              [sym(">"), sym("gs"), sym("ng")],
              [sym("<="), sym("sl"), sym("bend")],
              [sym(">"), sym("sl"), sym("ns")]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), -1n]]
          ],
          [
            sym("let*"),
            [
              [sym("nrow"), sym("i64"), [sym("udiv"), sym("nf"), sym("rs")]],
              [sym("xs"), sym("i64"), [sym("shl"), [sym("-"), sym("ns"), sym("sl")], 1n]],
              [sym("x1"), sym("i64"), [sym("select"), [sym("<"), sym("xs"), sym("nrow")], sym("xs"), sym("nrow")]]
            ],
            [
              sym("ret"),
              [
                sym("select"),
                [sym("and"), [sym(">"), sym("nk"), 0n], [sym("<"), sym("nk"), sym("x1")]],
                sym("nk"),
                sym("x1")
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_beam_search_run",
      [
        [sym("ws"), sym("i64")],
        [sym("b"), sym("i64")],
        [sym("wq"), sym("i64")],
        [sym("wf"), sym("i64")],
        [sym("rs"), sym("i64")],
        [sym("wg"), sym("i64")],
        [sym("gb"), sym("i64")],
        [sym("gs"), sym("i64")],
        [sym("wk"), sym("i64")],
        [sym("sl"), sym("i64")],
        [sym("xmax"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("let*"),
        [
          [sym("sa"), sym("i64"), [sym("+"), sym("ws"), 11n]],
          [sym("ga"), sym("i64"), [sym("+"), sym("wg"), 11n]],
          [sym("ng"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], 3n]],
          [
            sym("umax"),
            sym("i64"),
            [
              sym("if"),
              [sym(">"), sym("ng"), sym("gb")],
              [sym("udiv"), [sym("-"), [sym("-"), sym("ng"), sym("gb")], 1n], sym("gs")],
              -1n
            ]
          ],
          [
            sym("k"),
            sym("i64"),
            [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8n, 0n]]
          ],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("go"), sym("i64"), 1n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3n], 0n],
            [
              sym("=="),
              [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8n, 8n]],
              0n
            ],
            [sym(">="), sym("k"), 1n],
            [
              sym(">="),
              [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8n, 16n]],
              sym("k")
            ],
            [sym("<"), sym("k"), 2147483648n]
          ],
          [
            sym("tailcall"),
            "rt_w1d_beam_pool_run",
            sym("ws"),
            sym("b"),
            sym("wq"),
            sym("wf"),
            sym("rs"),
            sym("wg"),
            sym("gb"),
            sym("gs"),
            sym("umax"),
            sym("sl"),
            sym("xmax")
          ]
        ],
        [
          sym("while"),
          [sym("!="), sym("go"), 0n],
          [
            sym("let*"),
            [
              [
                sym("uf"),
                sym("f64"),
                [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], [sym("-"), sym("b"), 1n], 8n, 0n]
              ],
              [sym("u"), sym("i64"), [sym("f64->i64"), sym("uf")]]
            ],
            [
              sym("if"),
              [sym("f<"), sym("uf"), [sym("f"), 0.0]],
              [sym("set!"), sym("go"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("!="), [sym("f64->bits"), [sym("i64->f64"), sym("u")]], [sym("f64->bits"), sym("uf")]],
                    [sym(">"), sym("u"), sym("umax")]
                  ],
                  [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
                ],
                [
                  sym("let*"),
                  [
                    [sym("base"), sym("i64"), [sym("+"), sym("gb"), [sym("*"), sym("u"), sym("gs")]]],
                    [
                      sym("cnt"),
                      sym("i64"),
                      [
                        sym("sext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("ga")], sym("base"), 4n, 0n]
                      ]
                    ],
                    [sym("i"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("<"), sym("cnt"), 0n],
                      [sym(">"), sym("cnt"), 512n],
                      [sym(">"), [sym("+"), [sym("+"), sym("base"), 1n], sym("cnt")], sym("ng")]
                    ],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("i"), sym("cnt")],
                    [
                      sym("let"),
                      [
                        [
                          sym("x"),
                          sym("i64"),
                          [
                            sym("sext"),
                            sym("i64"),
                            [
                              sym("loadx"),
                              sym("i32"),
                              [sym("i64->ptr"), sym("ga")],
                              [sym("+"), [sym("+"), sym("base"), 1n], sym("i")],
                              4n,
                              0n
                            ]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("or"), [sym("<"), sym("x"), 0n], [sym(">="), sym("x"), sym("xmax")]],
                        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
                      ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("sb"), 2n],
                    [
                      sym("call-void"),
                      "rt_w1d_sb_charge",
                      [sym("+"), 1n, [sym("*"), sym("cnt"), [sym("+"), sym("rs"), 1n]]]
                    ]
                  ],
                  [
                    sym("call-void"),
                    "rt_w1d_beam_step_run",
                    sym("ws"),
                    sym("b"),
                    sym("wq"),
                    sym("wf"),
                    sym("rs"),
                    sym("wg"),
                    [sym("+"), sym("base"), 1n],
                    sym("cnt"),
                    sym("wk"),
                    sym("sl")
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("ret"), 1n]
      ]
    ]
  ];
}

/** The pool walk of f32-beam-search and its builtin forms. */
// local
function xaAirRtW1dBeamSearchB(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_pool_stamp",
      [
        [sym("vp"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("st"), sym("i64")],
        [sym("g32"), sym("i64")],
        [sym("idp"), sym("i64")],
        [sym("xmax"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("v"), sym("ptr"), [sym("i64->ptr"), sym("vp")]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
          [sym("ip"), sym("ptr"), [sym("i64->ptr"), sym("idp")]],
          [sym("w"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [
            sym("let"),
            [
              [
                sym("x"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("v"), sym("i"), 4n, 0n]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("x"), 0n], [sym(">="), sym("x"), sym("xmax")]],
              [sym("ret"), -1n]
            ],
            [
              sym("let"),
              [
                [
                  sym("nw"),
                  sym("i64"),
                  [
                    sym("select"),
                    [
                      sym("!="),
                      [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("sp"), sym("x"), 4n, 0n]],
                      sym("g32")
                    ],
                    1n,
                    0n
                  ]
                ]
              ],
              [sym("storex"), sym("i32"), sym("sp"), sym("x"), 4n, 0n, [sym("trunc"), sym("i32"), sym("g32")]],
              [sym("storex"), sym("i32"), sym("ip"), sym("w"), 4n, 0n, [sym("trunc"), sym("i32"), sym("x")]],
              [sym("set!"), sym("w"), [sym("+"), sym("w"), sym("nw")]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("w")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_pool_merge",
      [
        [sym("h"), sym("i64")],
        [sym("k"), sym("i64")],
        [sym("rn"), sym("i64")],
        [sym("cur"), sym("i64")],
        [sym("bp"), sym("i64")],
        [sym("idp"), sym("i64")],
        [sym("w"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("h")]],
          [sym("n"), sym("i64"), sym("rn")],
          [sym("c"), sym("i64"), sym("cur")],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("w")],
          [
            sym("let"),
            [[sym("key"), sym("f64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("bp")], sym("i"), 8n, 0n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("n"), sym("k")],
                [sym("f<"), sym("key"), [sym("loadx"), sym("f64"), sym("hp"), [sym("-"), sym("n"), 1n], 16n, 0n]]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("j"),
                    sym("i64"),
                    [sym("select"), [sym("<"), sym("n"), sym("k")], sym("n"), [sym("-"), sym("n"), 1n]]
                  ],
                  [sym("q"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("h"), [sym("shl"), sym("j"), 4n]]]],
                  [sym("go"), sym("i64"), 1n]
                ],
                [
                  sym("while"),
                  [sym("and"), [sym("!="), sym("go"), 0n], [sym(">"), sym("j"), 0n]],
                  [
                    sym("let"),
                    [[sym("pk"), sym("f64"), [sym("load"), sym("f64"), sym("q"), -16n]]],
                    [
                      sym("if"),
                      [sym("f>"), sym("pk"), sym("key")],
                      [
                        sym("progn"),
                        [sym("store"), sym("f64"), sym("q"), 0n, sym("pk")],
                        [sym("store"), sym("i64"), sym("q"), 8n, [sym("load"), sym("i64"), sym("q"), -8n]],
                        [sym("set!"), sym("q"), [sym("ptr+"), sym("q"), -16n]],
                        [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]]
                      ],
                      [sym("set!"), sym("go"), 0n]
                    ]
                  ]
                ],
                [sym("store"), sym("f64"), sym("q"), 0n, sym("key")],
                [
                  sym("store"),
                  sym("f64"),
                  sym("q"),
                  8n,
                  [
                    sym("i64->f64"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("idp")], sym("i"), 4n, 0n]
                    ]
                  ]
                ],
                [sym("if"), [sym("<"), sym("n"), sym("k")], [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]],
                [sym("if"), [sym("<"), sym("j"), sym("c")], [sym("set!"), sym("c"), sym("j")]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), [sym("or"), [sym("shl"), sym("n"), 32n], sym("c")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_beam_pool_run",
      [
        [sym("ws"), sym("i64")],
        [sym("b"), sym("i64")],
        [sym("wq"), sym("i64")],
        [sym("wf"), sym("i64")],
        [sym("rs"), sym("i64")],
        [sym("wg"), sym("i64")],
        [sym("gb"), sym("i64")],
        [sym("gs"), sym("i64")],
        [sym("umax"), sym("i64")],
        [sym("sl"), sym("i64")],
        [sym("xmax"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("let*"),
        [
          [sym("buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
          [sym("ids"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 2048n]]],
          [sym("sa"), sym("i64"), [sym("+"), sym("ws"), 11n]],
          [sym("ga"), sym("i64"), [sym("+"), sym("wg"), 11n]],
          [sym("st"), sym("i64"), [sym("+"), sym("sa"), [sym("shl"), sym("sl"), 3n]]],
          [
            sym("g32"),
            sym("i64"),
            [
              sym("sext"),
              sym("i64"),
              [
                sym("trunc"),
                sym("i32"),
                [
                  sym("f64->i64"),
                  [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], [sym("-"), sym("sl"), 1n], 8n, 0n]
                ]
              ]
            ]
          ],
          [
            sym("k"),
            sym("i64"),
            [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8n, 0n]]
          ],
          [sym("ra"), sym("i64"), [sym("+"), sym("sa"), [sym("shl"), [sym("+"), sym("b"), 4n], 3n]]],
          [sym("ng"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], 3n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("rn"), sym("i64"), 0n],
          [sym("cur"), sym("i64"), 0n],
          [sym("j"), sym("i64"), 0n],
          [
            sym("uf"),
            sym("f64"),
            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], [sym("-"), sym("b"), 1n], 8n, 0n]
          ],
          [sym("go"), sym("i64"), 1n]
        ],
        [sym("call-void"), "rt_w1d_beam_sort_run", sym("ws"), sym("b"), sym("k")],
        [
          sym("set!"),
          sym("rn"),
          [sym("f64->i64"), [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8n, 24n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<"), sym("rn"), 0n], [sym(">"), sym("rn"), sym("k")]],
          [sym("set!"), sym("rn"), sym("k")]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("rn")],
          [
            sym("storex"),
            sym("f64"),
            [sym("i64->ptr"), sym("ra")],
            sym("j"),
            16n,
            8n,
            [
              sym("fsub"),
              [sym("f"), -1.0],
              [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("ra")], sym("j"), 16n, 8n]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [sym("set!"), sym("cur"), sym("rn")],
        [sym("if"), [sym("f<"), sym("uf"), [sym("f"), 0.0]], [sym("set!"), sym("go"), 0n]],
        [
          sym("while"),
          [sym("!="), sym("go"), 0n],
          [
            sym("let"),
            [[sym("u"), sym("i64"), [sym("f64->i64"), sym("uf")]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("f64->bits"), [sym("i64->f64"), sym("u")]], [sym("f64->bits"), sym("uf")]],
                [sym(">"), sym("u"), sym("umax")]
              ],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
            ],
            [
              sym("let*"),
              [
                [sym("base"), sym("i64"), [sym("+"), sym("gb"), [sym("*"), sym("u"), sym("gs")]]],
                [
                  sym("cnt"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("ga")], sym("base"), 4n, 0n]
                  ]
                ],
                [sym("w"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<"), sym("cnt"), 0n],
                  [sym(">"), sym("cnt"), 512n],
                  [sym(">"), [sym("+"), [sym("+"), sym("base"), 1n], sym("cnt")], sym("ng")]
                ],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("sb"), 2n],
                [
                  sym("call-void"),
                  "rt_w1d_sb_charge",
                  [sym("+"), 1n, [sym("*"), sym("cnt"), [sym("+"), sym("rs"), 1n]]]
                ]
              ],
              [
                sym("set!"),
                sym("w"),
                [
                  sym("call"),
                  "rt_w1d_pool_stamp",
                  [sym("+"), sym("ga"), [sym("shl"), [sym("+"), sym("base"), 1n], 2n]],
                  sym("cnt"),
                  sym("st"),
                  sym("g32"),
                  sym("ids"),
                  sym("xmax")
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("w"), 0n],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
              ],
              [
                sym("if"),
                [sym(">"), sym("w"), 0n],
                [
                  sym("let"),
                  [[sym("r"), sym("i64"), 0n]],
                  [
                    sym("call-void"),
                    "rt_w1d_f32_dots",
                    [sym("+"), sym("wq"), 11n],
                    [sym("+"), sym("wf"), 11n],
                    sym("rs"),
                    sym("rs"),
                    sym("ids"),
                    0n,
                    sym("w"),
                    sym("buf")
                  ],
                  [
                    sym("set!"),
                    sym("r"),
                    [
                      sym("call"),
                      "rt_w1d_pool_merge",
                      sym("ra"),
                      sym("k"),
                      sym("rn"),
                      sym("cur"),
                      sym("buf"),
                      sym("ids"),
                      sym("w")
                    ]
                  ],
                  [sym("set!"), sym("rn"), [sym("shr"), sym("r"), 32n]],
                  [sym("set!"), sym("cur"), [sym("and"), sym("r"), 4294967295n]]
                ]
              ],
              [
                sym("while"),
                [
                  sym("and"),
                  [sym("<"), sym("cur"), sym("rn")],
                  [
                    sym("f<"),
                    [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("ra")], sym("cur"), 16n, 8n],
                    [sym("f"), 0.0]
                  ]
                ],
                [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1n]]
              ],
              [
                sym("if"),
                [sym(">="), sym("cur"), sym("rn")],
                [sym("set!"), sym("go"), 0n],
                [
                  sym("progn"),
                  [
                    sym("set!"),
                    sym("uf"),
                    [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("ra")], sym("cur"), 16n, 8n]
                  ],
                  [
                    sym("storex"),
                    sym("f64"),
                    [sym("i64->ptr"), sym("ra")],
                    sym("cur"),
                    16n,
                    8n,
                    [sym("fsub"), [sym("f"), -1.0], sym("uf")]
                  ],
                  [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1n]]
                ]
              ]
            ]
          ]
        ],
        [sym("set!"), sym("j"), 0n],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("rn")],
          [
            sym("storex"),
            sym("f64"),
            [sym("i64->ptr"), sym("ra")],
            sym("j"),
            16n,
            8n,
            [
              sym("fsub"),
              [sym("f"), -1.0],
              [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("ra")], sym("j"), 16n, 8n]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [sym("call-void"), "rt_w1d_pairs_reverse", sym("ra"), sym("rn")],
        [sym("storex"), sym("f64"), [sym("i64->ptr"), sym("sa")], sym("b"), 8n, 8n, [sym("f"), 0.0]],
        [
          sym("storex"),
          sym("f64"),
          [sym("i64->ptr"), sym("sa")],
          sym("b"),
          8n,
          24n,
          [sym("i64->f64"), sym("rn")]
        ],
        [
          sym("storex"),
          sym("f64"),
          [sym("i64->ptr"), sym("sa")],
          [sym("-"), sym("b"), 1n],
          8n,
          0n,
          [sym("f"), -1.0]
        ],
        [sym("ret"), 1n]
      ]
    ],
    sym("__beam_b__"),
    sym("__beam_fbip__")
  ];
}

/** Builds the copying and in-place FBIP entry routines for `f32-beam-search`. */
// local
function xaAirRtW1dBeamEntries(): unknown {
  const params = [
    [sym("s"), sym("val")],
    [sym("b_v"), sym("val")],
    [sym("q"), sym("val")],
    [sym("fl"), sym("val")],
    [sym("rs_v"), sym("val")],
    [sym("g"), sym("val")],
    [sym("gb_v"), sym("val")],
    [sym("gs_v"), sym("val")],
    [sym("skip"), sym("val")],
    [sym("sl_v"), sym("val")]
  ];
  const runCall = [
    sym("call"),
    "rt_w1d_beam_search_run",
    [sym("val->i64"), sym("__target__")],
    [sym("sar"), [sym("val->i64"), sym("b_v")], 3n],
    [sym("val->i64"), sym("q")],
    [sym("val->i64"), sym("fl")],
    [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n],
    [sym("val->i64"), sym("g")],
    [sym("sar"), [sym("val->i64"), sym("gb_v")], 3n],
    [sym("sar"), [sym("val->i64"), sym("gs_v")], 3n],
    [sym("val->i64"), sym("skip")],
    [sym("sar"), [sym("val->i64"), sym("sl_v")], 3n],
    sym("lim")
  ];
  return cons(
    xaAirRtPalFfiSub(
      [
        sym("routine"),
        "rt_b_f32_beam_search",
        sym("__params__"),
        sym("->"),
        [sym("val")],
        [
          sym("let"),
          [
            [
              sym("lim"),
              sym("i64"),
              [
                sym("call"),
                "rt_w1d_beam_search_chk",
                sym("s"),
                sym("b_v"),
                sym("q"),
                sym("fl"),
                sym("rs_v"),
                sym("g"),
                sym("gb_v"),
                sym("gs_v"),
                sym("skip"),
                sym("sl_v")
              ]
            ]
          ],
          [sym("if"), [sym("<"), sym("lim"), 0n], [sym("ret"), [null]]],
          [
            sym("let"),
            [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
            [sym("if"), [sym("=="), sym("__run__"), 0n], [sym("ret"), [null]]],
            [sym("ret"), sym("c")]
          ]
        ]
      ],
      [
        cons(sym("__params__"), params),
        cons(sym("__run__"), xaAirRtPalFfiSub(runCall, [cons(sym("__target__"), sym("c"))]))
      ]
    ),
    xaAirRtPalFfiSub(
      [
        sym("routine"),
        "rt_fbip_f32_beam_search",
        sym("__params__"),
        sym("->"),
        [sym("val")],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
          [
            sym("tailcall"),
            "rt_b_f32_beam_search",
            sym("s"),
            sym("b_v"),
            sym("q"),
            sym("fl"),
            sym("rs_v"),
            sym("g"),
            sym("gb_v"),
            sym("gs_v"),
            sym("skip"),
            sym("sl_v")
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("lim"),
              sym("i64"),
              [
                sym("call"),
                "rt_w1d_beam_search_chk",
                sym("s"),
                sym("b_v"),
                sym("q"),
                sym("fl"),
                sym("rs_v"),
                sym("g"),
                sym("gb_v"),
                sym("gs_v"),
                sym("skip"),
                sym("sl_v")
              ]
            ]
          ],
          [sym("if"), [sym("<"), sym("lim"), 0n], [sym("ret"), [null]]],
          [sym("if"), [sym("=="), sym("__run__"), 0n], [sym("ret"), [null]]],
          [sym("ret"), sym("s")]
        ]
      ],
      [
        cons(sym("__params__"), params),
        cons(sym("__run__"), xaAirRtPalFfiSub(runCall, [cons(sym("__target__"), sym("s"))]))
      ]
    )
  );
}

/** Returns the f32-beam-search routines (argument checks, heap and pool walks, builtin forms). */
export function xaAirRtW1dBeamSearchRoutines(): unknown {
  const ents = xaAirRtW1dBeamEntries();
  return xaAirRtW1dConcat(
    [
      xaAirRtW1dBeamSearchA(),
      xaAirRtPalFfiSub(
        xaAirRtW1dBeamSearchB(),
        [cons(sym("__beam_b__"), head(ents)), cons(sym("__beam_fbip__"), tail(ents))]
      )
    ]
  );
}

/** Argument checks and kernels of the code row scans. */
// local
function xaAirRtW1dCodeScanA(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_code_rows_chk",
      [
        [sym("c"), sym("val")],
        [sym("w_v"), sym("val")],
        [sym("st_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("out"), sym("val")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [
          [sym("wc"), sym("i64"), [sym("val->i64"), sym("c")]],
          [sym("wo"), sym("i64"), [sym("val->i64"), sym("out")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wc"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wc")], -5n], 248n], 248n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_u8v", sym("wc")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wo"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], -5n], 248n], 56n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("wo")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("val->i64"), sym("w_v")],
                [sym("or"), [sym("val->i64"), sym("st_v")], [sym("val->i64"), sym("cnt_v")]]
              ],
              7n
            ],
            0n
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0n]]
        ],
        [
          sym("let"),
          [
            [sym("w"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("w_v")], 3n]],
            [sym("st"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("st_v")], 3n]],
            [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
            [sym("nc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wc")], 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("w"), 0n],
              [sym("<"), sym("st"), 0n],
              [sym("<"), sym("cnt"), 0n],
              [sym(">"), sym("cnt"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wo")], 3n]],
              [
                sym("and"),
                [sym(">"), sym("w"), 0n],
                [
                  sym("or"),
                  [sym(">"), sym("st"), sym("nc")],
                  [sym(">"), [sym("+"), sym("st"), sym("cnt")], [sym("udiv"), sym("nc"), sym("w")]]
                ]
              ]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [sym("+"), 1n, [sym("+"), sym("cnt"), [sym("shr"), [sym("*"), sym("cnt"), sym("w")], 3n]]]
            ]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ham_chk",
      [
        [sym("q"), sym("val")],
        [sym("c"), sym("val")],
        [sym("nb_v"), sym("val")],
        [sym("st_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("out"), sym("val")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [[sym("wq"), sym("i64"), [sym("val->i64"), sym("q")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wq"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], -5n], 248n], 248n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_u8v", sym("wq")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [sym("call"), "rt_w1d_code_rows_chk", sym("c"), sym("nb_v"), sym("st_v"), sym("cnt_v"), sym("out")],
            0n
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [
            sym(">"),
            [sym("sar"), [sym("val->i64"), sym("nb_v")], 3n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], 3n]
          ],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_adc_chk",
      [
        [sym("c"), sym("val")],
        [sym("m_v"), sym("val")],
        [sym("lut"), sym("val")],
        [sym("st_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("out"), sym("val")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [[sym("wl"), sym("i64"), [sym("val->i64"), sym("lut")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wl"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wl")], -5n], 248n], 56n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f64v", sym("wl")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [sym("call"), "rt_w1d_code_rows_chk", sym("c"), sym("m_v"), sym("st_v"), sym("cnt_v"), sym("out")],
            0n
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [
            sym(">"),
            [sym("sar"), [sym("val->i64"), sym("m_v")], 3n],
            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wl")], 3n], 8n]
          ],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_ham_run",
      [
        [sym("qp"), sym("i64")],
        [sym("cp"), sym("i64")],
        [sym("nb"), sym("i64")],
        [sym("st"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("op"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]],
          [sym("lim"), sym("i64"), [sym("and"), sym("nb"), -8n]],
          [sym("rp"), sym("i64"), [sym("+"), sym("cp"), [sym("*"), sym("st"), sym("nb")]]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [
            sym("let"),
            [[sym("j"), sym("i64"), 0n], [sym("d"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("j"), sym("lim")],
              [
                sym("set!"),
                sym("d"),
                [
                  sym("+"),
                  sym("d"),
                  [
                    sym("popcnt"),
                    [
                      sym("xor"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("qp"), sym("j")]], 0n],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("rp"), sym("j")]], 0n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
            ],
            [
              sym("while"),
              [sym("<"), sym("j"), sym("nb")],
              [
                sym("set!"),
                sym("d"),
                [
                  sym("+"),
                  sym("d"),
                  [
                    sym("popcnt"),
                    [
                      sym("xor"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("qp"), sym("j")]], 0n]
                      ],
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("rp"), sym("j")]], 0n]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [sym("storex"), sym("f64"), sym("o"), sym("i"), 8n, 0n, [sym("i64->f64"), sym("d")]]
          ],
          [sym("set!"), sym("rp"), [sym("+"), sym("rp"), sym("nb")]],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_adc_run",
      [
        [sym("cp"), sym("i64")],
        [sym("m"), sym("i64")],
        [sym("lp"), sym("i64")],
        [sym("st"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("op"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("o"), sym("ptr"), [sym("i64->ptr"), sym("op")]],
          [sym("l"), sym("ptr"), [sym("i64->ptr"), sym("lp")]],
          [sym("rp"), sym("i64"), [sym("+"), sym("cp"), [sym("*"), sym("st"), sym("m")]]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [
            sym("let"),
            [
              [sym("r"), sym("ptr"), [sym("i64->ptr"), sym("rp")]],
              [sym("j"), sym("i64"), 0n],
              [sym("s0"), sym("f64"), [sym("f"), 0.0]],
              [sym("s1"), sym("f64"), [sym("f"), 0.0]],
              [sym("s2"), sym("f64"), [sym("f"), 0.0]],
              [sym("s3"), sym("f64"), [sym("f"), 0.0]]
            ],
            [
              sym("while"),
              [sym("<="), [sym("+"), sym("j"), 4n], sym("m")],
              [
                sym("set!"),
                sym("s0"),
                [
                  sym("fadd"),
                  sym("s0"),
                  [
                    sym("loadx"),
                    sym("f64"),
                    sym("l"),
                    [
                      sym("+"),
                      [sym("shl"), sym("j"), 8n],
                      [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), sym("j"), 1n, 0n]]
                    ],
                    8n,
                    0n
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s1"),
                [
                  sym("fadd"),
                  sym("s1"),
                  [
                    sym("loadx"),
                    sym("f64"),
                    sym("l"),
                    [
                      sym("+"),
                      [sym("shl"), [sym("+"), sym("j"), 1n], 8n],
                      [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), [sym("+"), sym("j"), 1n], 1n, 0n]]
                    ],
                    8n,
                    0n
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s2"),
                [
                  sym("fadd"),
                  sym("s2"),
                  [
                    sym("loadx"),
                    sym("f64"),
                    sym("l"),
                    [
                      sym("+"),
                      [sym("shl"), [sym("+"), sym("j"), 2n], 8n],
                      [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), [sym("+"), sym("j"), 2n], 1n, 0n]]
                    ],
                    8n,
                    0n
                  ]
                ]
              ],
              [
                sym("set!"),
                sym("s3"),
                [
                  sym("fadd"),
                  sym("s3"),
                  [
                    sym("loadx"),
                    sym("f64"),
                    sym("l"),
                    [
                      sym("+"),
                      [sym("shl"), [sym("+"), sym("j"), 3n], 8n],
                      [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), [sym("+"), sym("j"), 3n], 1n, 0n]]
                    ],
                    8n,
                    0n
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 4n]]
            ],
            [
              sym("if"),
              [sym("<"), sym("j"), sym("m")],
              [
                sym("set!"),
                sym("s0"),
                [
                  sym("fadd"),
                  sym("s0"),
                  [
                    sym("loadx"),
                    sym("f64"),
                    sym("l"),
                    [
                      sym("+"),
                      [sym("shl"), sym("j"), 8n],
                      [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), sym("j"), 1n, 0n]]
                    ],
                    8n,
                    0n
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), [sym("+"), sym("j"), 1n], sym("m")],
              [
                sym("set!"),
                sym("s1"),
                [
                  sym("fadd"),
                  sym("s1"),
                  [
                    sym("loadx"),
                    sym("f64"),
                    sym("l"),
                    [
                      sym("+"),
                      [sym("shl"), [sym("+"), sym("j"), 1n], 8n],
                      [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), [sym("+"), sym("j"), 1n], 1n, 0n]]
                    ],
                    8n,
                    0n
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), [sym("+"), sym("j"), 2n], sym("m")],
              [
                sym("set!"),
                sym("s2"),
                [
                  sym("fadd"),
                  sym("s2"),
                  [
                    sym("loadx"),
                    sym("f64"),
                    sym("l"),
                    [
                      sym("+"),
                      [sym("shl"), [sym("+"), sym("j"), 2n], 8n],
                      [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("r"), [sym("+"), sym("j"), 2n], 1n, 0n]]
                    ],
                    8n,
                    0n
                  ]
                ]
              ]
            ],
            [
              sym("storex"),
              sym("f64"),
              sym("o"),
              sym("i"),
              8n,
              0n,
              [sym("fadd"), [sym("fadd"), sym("s0"), sym("s1")], [sym("fadd"), sym("s2"), sym("s3")]]
            ]
          ],
          [sym("set!"), sym("rp"), [sym("+"), sym("rp"), sym("m")]],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/** Public code row scan builtins: copying (rt_b_*) and in-place FBIP (rt_fbip_*, unique out) forms. */
// local
function xaAirRtW1dCodeScanB(): unknown {
  return xaAirRtW1dConcat(
    xaAirRtSubRows(
      [
        [
          sym("routine"),
          sym("__bnm__"),
          [
            [sym("__a1__"), sym("val")],
            [sym("__a2__"), sym("val")],
            [sym("__a3__"), sym("val")],
            [sym("st_v"), sym("val")],
            [sym("cnt_v"), sym("val")],
            [sym("out"), sym("val")]
          ],
          sym("->"),
          [sym("val")],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                sym("__chk__"),
                sym("__a1__"),
                sym("__a2__"),
                sym("__a3__"),
                sym("st_v"),
                sym("cnt_v"),
                sym("out")
              ],
              0n
            ],
            [sym("ret"), [null]]
          ],
          [
            sym("let"),
            [[sym("o"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("out")]]],
            [
              sym("call-void"),
              sym("__run__"),
              sym("__r1__"),
              sym("__r2__"),
              sym("__r3__"),
              [sym("sar"), [sym("val->i64"), sym("st_v")], 3n],
              [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n],
              [sym("+"), [sym("val->i64"), sym("o")], 11n]
            ],
            [sym("ret"), sym("o")]
          ]
        ],
        [
          sym("routine"),
          sym("__fnm__"),
          [
            [sym("__a1__"), sym("val")],
            [sym("__a2__"), sym("val")],
            [sym("__a3__"), sym("val")],
            [sym("st_v"), sym("val")],
            [sym("cnt_v"), sym("val")],
            [sym("out"), sym("val")]
          ],
          sym("->"),
          [sym("val")],
          [
            sym("if"),
            sym("__guard__"),
            [
              sym("tailcall"),
              sym("__bnm__"),
              sym("__a1__"),
              sym("__a2__"),
              sym("__a3__"),
              sym("st_v"),
              sym("cnt_v"),
              sym("out")
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                sym("__chk__"),
                sym("__a1__"),
                sym("__a2__"),
                sym("__a3__"),
                sym("st_v"),
                sym("cnt_v"),
                sym("out")
              ],
              0n
            ],
            [sym("ret"), [null]]
          ],
          [
            sym("call-void"),
            sym("__run__"),
            sym("__r1__"),
            sym("__r2__"),
            sym("__r3__"),
            [sym("sar"), [sym("val->i64"), sym("st_v")], 3n],
            [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n],
            [sym("+"), [sym("val->i64"), sym("out")], 11n]
          ],
          [sym("ret"), sym("out")]
        ]
      ],
      [
        sym("__bnm__"),
        sym("__fnm__"),
        sym("__a1__"),
        sym("__a2__"),
        sym("__a3__"),
        sym("__chk__"),
        sym("__run__"),
        sym("__r1__"),
        sym("__r2__"),
        sym("__r3__"),
        sym("__guard__")
      ],
      [
        [
          sym("routine"),
          "rt_b_u8_vec_hamming_rows",
          "rt_fbip_u8_vec_hamming_rows",
          sym("q"),
          sym("c"),
          sym("nb_v"),
          "rt_w1d_ham_chk",
          "rt_w1d_ham_run",
          [sym("+"), [sym("val->i64"), sym("q")], 11n],
          [sym("+"), [sym("val->i64"), sym("c")], 11n],
          [sym("sar"), [sym("val->i64"), sym("nb_v")], 3n],
          [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0n]
        ],
        [
          sym("routine"),
          "rt_b_u8_vec_adc_rows",
          "rt_fbip_u8_vec_adc_rows",
          sym("c"),
          sym("m_v"),
          sym("lut"),
          "rt_w1d_adc_chk",
          "rt_w1d_adc_run",
          [sym("+"), [sym("val->i64"), sym("c")], 11n],
          [sym("sar"), [sym("val->i64"), sym("m_v")], 3n],
          [sym("+"), [sym("val->i64"), sym("lut")], 11n],
          [
            sym("or"),
            [sym("=="), [sym("val->i64"), sym("out")], [sym("val->i64"), sym("lut")]],
            [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("out")], 0n]
          ]
        ]
      ],
      null
    )
  );
}

/** Returns the compact-code row scan routines (u8-vec-hamming-rows, u8-vec-adc-rows). */
export function xaAirRtW1dCodeScanRoutines(): unknown {
  return xaAirRtW1dConcat([xaAirRtW1dCodeScanA(), xaAirRtW1dCodeScanB()]);
}

/** Rectangle geometry, overlap-safe move and row-copy kernels shared by the 2D byte copies. */
// local
function xaAirRtW1dU82dA(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_span2d_ok",
      [
        [sym("len"), sym("i64")],
        [sym("off"), sym("i64")],
        [sym("st"), sym("i64")],
        [sym("w"), sym("i64")],
        [sym("rows"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("rem"), sym("i64"), [sym("-"), sym("len"), sym("off")]]],
        [sym("if"), [sym("u>"), sym("w"), sym("rem")], [sym("ret"), 0n]],
        [sym("if"), [sym("or"), [sym("=="), sym("rows"), 1n], [sym("=="), sym("st"), 0n]], [sym("ret"), 1n]],
        [
          sym("ret"),
          [
            sym("if"),
            [
              sym("u<="),
              [sym("-"), sym("rows"), 1n],
              [sym("udiv"), [sym("-"), sym("rem"), sym("w")], sym("st")]
            ],
            1n,
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_mul_sat62",
      [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("or"), [sym("=="), sym("a"), 0n], [sym("=="), sym("b"), 0n]], [sym("ret"), 0n]],
      [
        sym("if"),
        [sym("u>"), sym("a"), [sym("udiv"), 4611686018427387904n, sym("b")]],
        [sym("ret"), 4611686018427387904n]
      ],
      [sym("ret"), [sym("*"), sym("a"), sym("b")]]
    ],
    [
      sym("routine"),
      "rt_w1d_u8_move",
      [[sym("d"), sym("i64")], [sym("s"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("or"), [sym("=="), sym("d"), sym("s")], [sym("=="), sym("n"), 0n]], [sym("ret")]],
      [
        sym("if"),
        [
          sym("or"),
          [sym("u<="), [sym("+"), sym("s"), sym("n")], sym("d")],
          [sym("u<="), [sym("+"), sym("d"), sym("n")], sym("s")]
        ],
        [
          sym("progn"),
          [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("n")],
          [sym("ret")]
        ]
      ],
      [
        sym("if"),
        [sym("u<"), sym("d"), sym("s")],
        [
          sym("let"),
          [[sym("gap"), sym("i64"), [sym("-"), sym("s"), sym("d")]], [sym("i"), sym("i64"), 0n]],
          [
            sym("if"),
            [sym("u>="), sym("gap"), 64n],
            [
              sym("while"),
              [sym("u<"), sym("i"), sym("n")],
              [
                sym("let"),
                [
                  [
                    sym("k"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("u<"), sym("gap"), [sym("-"), sym("n"), sym("i")]],
                      sym("gap"),
                      [sym("-"), sym("n"), sym("i")]
                    ]
                  ]
                ],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), sym("d"), sym("i")]],
                  [sym("i64->ptr"), [sym("+"), sym("s"), sym("i")]],
                  sym("k")
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("k")]]
              ]
            ],
            [
              sym("progn"),
              [
                sym("while"),
                [sym("u<="), [sym("+"), sym("i"), 8n], sym("n")],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("d"), sym("i")]],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("i")]], 0n]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
              ],
              [
                sym("while"),
                [sym("u<"), sym("i"), sym("n")],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), [sym("+"), sym("d"), sym("i")]],
                  0n,
                  [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("i")]], 0n]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("gap"), sym("i64"), [sym("-"), sym("d"), sym("s")]], [sym("j"), sym("i64"), sym("n")]],
          [
            sym("if"),
            [sym("u>="), sym("gap"), 64n],
            [
              sym("while"),
              [sym("u>"), sym("j"), 0n],
              [
                sym("let"),
                [[sym("k"), sym("i64"), [sym("if"), [sym("u<"), sym("gap"), sym("j")], sym("gap"), sym("j")]]],
                [sym("set!"), sym("j"), [sym("-"), sym("j"), sym("k")]],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), sym("d"), sym("j")]],
                  [sym("i64->ptr"), [sym("+"), sym("s"), sym("j")]],
                  sym("k")
                ]
              ]
            ],
            [
              sym("progn"),
              [
                sym("while"),
                [sym("u>="), sym("j"), 8n],
                [sym("set!"), sym("j"), [sym("-"), sym("j"), 8n]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("d"), sym("j")]],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("j")]], 0n]
                ]
              ],
              [
                sym("while"),
                [sym("u>"), sym("j"), 0n],
                [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), [sym("+"), sym("d"), sym("j")]],
                  0n,
                  [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("s"), sym("j")]], 0n]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1d_blit2d_rows",
      [
        [sym("dp"), sym("i64")],
        [sym("dst"), sym("i64")],
        [sym("sp"), sym("i64")],
        [sym("sst"), sym("i64")],
        [sym("w"), sym("i64")],
        [sym("rows"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), sym("dst"), 0n],
        [
          sym("let"),
          [[sym("s1"), sym("i64"), [sym("+"), sym("sp"), [sym("*"), [sym("-"), sym("rows"), 1n], sym("sst")]]]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("u>="), sym("w"), 32n],
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                0n
              ]
            ],
            [sym("tailcall"), "rt_w1f_u8_copy_avx", sym("dp"), sym("s1"), sym("w")]
          ],
          [sym("memcpy"), [sym("i64->ptr"), sym("dp")], [sym("i64->ptr"), sym("s1")], sym("w")],
          [sym("ret")]
        ]
      ],
      [
        sym("let"),
        [[sym("k"), sym("i64"), [sym("if"), [sym("u<"), sym("dst"), sym("w")], sym("dst"), sym("w")]]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("u>="), sym("k"), 32n],
            [
              sym("!="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
              0n
            ]
          ],
          [
            sym("tailcall"),
            "rt_w1f_blit2d_rows_avx",
            sym("dp"),
            sym("dst"),
            sym("sp"),
            sym("sst"),
            sym("w"),
            sym("rows")
          ]
        ],
        [
          sym("let"),
          [
            [sym("r"), sym("i64"), sym("rows")],
            [sym("d"), sym("i64"), sym("dp")],
            [sym("s"), sym("i64"), sym("sp")]
          ],
          [
            sym("while"),
            [sym(">"), sym("r"), 1n],
            [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("k")],
            [sym("set!"), sym("d"), [sym("+"), sym("d"), sym("dst")]],
            [sym("set!"), sym("s"), [sym("+"), sym("s"), sym("sst")]],
            [sym("set!"), sym("r"), [sym("-"), sym("r"), 1n]]
          ],
          [sym("memcpy"), [sym("i64->ptr"), sym("d")], [sym("i64->ptr"), sym("s")], sym("w")]
        ]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_w1d_blit2d_self",
      [
        [sym("d"), sym("val")],
        [sym("doff"), sym("i64")],
        [sym("soff"), sym("i64")],
        [sym("st"), sym("i64")],
        [sym("w"), sym("i64")],
        [sym("rows"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u<="), sym("st"), sym("w")],
        [
          sym("call-void"),
          "rt_w1d_u8_move",
          [sym("+"), [sym("val->i64"), sym("d")], [sym("+"), 11n, sym("doff")]],
          [sym("+"), [sym("val->i64"), sym("d")], [sym("+"), 11n, sym("soff")]],
          [sym("+"), [sym("*"), [sym("-"), sym("rows"), 1n], sym("st")], sym("w")]
        ],
        [
          sym("if"),
          [sym("u<"), sym("doff"), sym("soff")],
          [
            sym("let"),
            [[sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("rows")],
              [
                sym("call-void"),
                "rt_w1d_u8_move",
                [
                  sym("+"),
                  [sym("val->i64"), sym("d")],
                  [sym("+"), 11n, [sym("+"), sym("doff"), [sym("*"), sym("i"), sym("st")]]]
                ],
                [
                  sym("+"),
                  [sym("val->i64"), sym("d")],
                  [sym("+"), 11n, [sym("+"), sym("soff"), [sym("*"), sym("i"), sym("st")]]]
                ],
                sym("w")
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [
            sym("let"),
            [[sym("i"), sym("i64"), sym("rows")]],
            [
              sym("while"),
              [sym(">"), sym("i"), 0n],
              [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]],
              [
                sym("call-void"),
                "rt_w1d_u8_move",
                [
                  sym("+"),
                  [sym("val->i64"), sym("d")],
                  [sym("+"), 11n, [sym("+"), sym("doff"), [sym("*"), sym("i"), sym("st")]]]
                ],
                [
                  sym("+"),
                  [sym("val->i64"), sym("d")],
                  [sym("+"), 11n, [sym("+"), sym("soff"), [sym("*"), sym("i"), sym("st")]]]
                ],
                sym("w")
              ]
            ]
          ]
        ]
      ],
      [sym("ret"), sym("d")]
    ]
  ];
}

/** Checked entries of the 2D byte copies: copying (rt_b_*) and in-place FBIP (rt_fbip_*, affine destination) forms. */
// local
function xaAirRtW1dU82dB(): unknown {
  const cpTmpl = [
    sym("let"),
    [[sym("total"), sym("i64"), [sym("and"), [sym("+"), sym("__len__"), 23n], -8n]]],
    [
      sym("if"),
      [sym("=="), sym("sb"), 2n],
      [
        sym("call-void"),
        "rt_w1d_sb_charge",
        [
          sym("+"),
          1n,
          [
            sym("shr"),
            [sym("+"), sym("total"), [sym("call"), "rt_w1d_mul_sat62", sym("r"), sym("__wid__")]],
            6n
          ]
        ]
      ]
    ],
    [sym("set!"), sym("obj"), [sym("call"), "rt_alloc", sym("total")]],
    [
      sym("let"),
      [[sym("src"), sym("i64"), [sym("-"), [sym("val->i64"), sym("__vec__")], 5n]]],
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
      ]
    ]
  ];
  const copyWrap = xaAirRtSubRows(
    [
      sym("routine"),
      sym("__nm__"),
      [
        [sym("v"), sym("val")],
        [sym("off"), sym("val")],
        [sym("st"), sym("val")],
        [sym("rows"), sym("val")],
        [sym("s"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1d_u8_copy_str_2d",
        sym("v"),
        sym("off"),
        sym("st"),
        sym("rows"),
        sym("s"),
        sym("__af__")
      ]
    ],
    [sym("__nm__"), sym("__af__")],
    [
      [sym("routine"), "rt_b_u8_vec_copy_str_2d", 0n],
      [sym("routine"), "rt_fbip_u8_vec_copy_str_2d", 1n]
    ],
    null
  );
  const blitWrap = xaAirRtSubRows(
    [
      sym("routine"),
      sym("__nm__"),
      [
        [sym("d"), sym("val")],
        [sym("doff"), sym("val")],
        [sym("dst"), sym("val")],
        [sym("s"), sym("val")],
        [sym("soff"), sym("val")],
        [sym("sst"), sym("val")],
        [sym("w"), sym("val")],
        [sym("rows"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_w1d_u8_blit_2d",
        sym("__af__"),
        sym("d"),
        sym("doff"),
        sym("dst"),
        sym("s"),
        sym("soff"),
        sym("sst"),
        sym("w"),
        sym("rows")
      ]
    ],
    [sym("__nm__"), sym("__af__")],
    [[sym("routine"), "rt_b_u8_vec_blit_2d", 0n], [sym("routine"), "rt_fbip_u8_vec_blit_2d", 1n]],
    null
  );
  const core = xaAirRtPalFfiSub(
    [
      [
        sym("routine"),
        "rt_w1d_u8_copy_str_2d",
        [
          [sym("v"), sym("val")],
          [sym("off"), sym("val")],
          [sym("st_v"), sym("val")],
          [sym("rows_v"), sym("val")],
          [sym("s"), sym("val")],
          [sym("affine"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
          sym("let"),
          [[sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("vw"), 7n], 5n],
            [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("vw")]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vw")], -5n], 248n], 248n],
            [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("vw")]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("val->i64"), sym("s")], 7n], 2n],
            [sym("tailcall"), "rt_w1d_err_not_str_val"]
          ],
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("and"),
                [
                  sym("or"),
                  [sym("val->i64"), sym("off")],
                  [sym("or"), [sym("val->i64"), sym("st_v")], [sym("val->i64"), sym("rows_v")]]
                ],
                7n
              ],
              0n
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let"),
            [
              [sym("i"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off")], 3n]],
              [sym("st"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("st_v")], 3n]],
              [sym("r"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rows_v")], 3n]],
              [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vw")], 3n]],
              [
                sym("n"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 6n]
              ],
              [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
              [sym("obj"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("st"), 0n], [sym("<"), sym("r"), 0n], [sym("u>"), sym("i"), sym("len")]],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("r"), 0n], [sym("=="), sym("n"), 0n]],
              [sym("ret"), sym("v")]
            ],
            [
              sym("if"),
              [
                sym("=="),
                [sym("call"), "rt_w1d_span2d_ok", sym("len"), sym("i"), sym("st"), sym("n"), sym("r")],
                0n
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("affine"), 0n],
                [sym("!="), sym("sb"), 2n],
                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("v")], 5n]], 1n]
              ],
              [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
              sym("__cp_str__")
            ],
            [
              sym("let"),
              [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]]],
              [
                sym("call-void"),
                "rt_w1d_blit2d_rows",
                [sym("+"), [sym("val->i64"), sym("res")], [sym("+"), 11n, sym("i")]],
                sym("st"),
                [sym("+"), [sym("val->i64"), sym("s")], 14n],
                0n,
                sym("n"),
                sym("r")
              ],
              [sym("ret"), sym("res")]
            ]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1d_u8_blit_2d",
        [
          [sym("affine"), sym("i64")],
          [sym("d"), sym("val")],
          [sym("doff_v"), sym("val")],
          [sym("dst_v"), sym("val")],
          [sym("s"), sym("val")],
          [sym("soff_v"), sym("val")],
          [sym("sst_v"), sym("val")],
          [sym("w_v"), sym("val")],
          [sym("rows_v"), sym("val")]
        ],
        sym("->"),
        [sym("val")],
        [
          sym("let"),
          [
            [sym("dw"), sym("i64"), [sym("val->i64"), sym("d")]],
            [sym("sw"), sym("i64"), [sym("val->i64"), sym("s")]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("dw"), 7n], 5n],
            [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], -5n], 248n], 248n],
            [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("dw")]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("sw"), 7n], 5n],
            [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], -5n], 248n], 248n],
            [sym("tailcall"), "rt_w1d_err_not_u8v_val", sym("sw")]
          ],
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("and"),
                [
                  sym("or"),
                  [sym("or"), [sym("val->i64"), sym("doff_v")], [sym("val->i64"), sym("dst_v")]],
                  [
                    sym("or"),
                    [sym("or"), [sym("val->i64"), sym("soff_v")], [sym("val->i64"), sym("sst_v")]],
                    [sym("or"), [sym("val->i64"), sym("w_v")], [sym("val->i64"), sym("rows_v")]]
                  ]
                ],
                7n
              ],
              0n
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ],
          [
            sym("let"),
            [
              [sym("doff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("doff_v")], 3n]],
              [sym("dst"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("dst_v")], 3n]],
              [sym("soff"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("soff_v")], 3n]],
              [sym("sst"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sst_v")], 3n]],
              [sym("w"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("w_v")], 3n]],
              [sym("r"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rows_v")], 3n]],
              [sym("dlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("dw")], 3n]],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sw")], 3n]],
              [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
              [sym("same"), sym("i64"), [sym("if"), [sym("=="), sym("dw"), sym("sw")], 1n, 0n]],
              [sym("reuse"), sym("i64"), 0n],
              [sym("obj"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<"), sym("dst"), 0n],
                [sym("<"), sym("sst"), 0n],
                [sym("<"), sym("w"), 0n],
                [sym("<"), sym("r"), 0n],
                [sym("u>"), sym("doff"), sym("dlen")],
                [sym("u>"), sym("soff"), sym("slen")]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("r"), 0n], [sym("=="), sym("w"), 0n]],
              [sym("ret"), sym("d")]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [
                  sym("=="),
                  [sym("call"), "rt_w1d_span2d_ok", sym("dlen"), sym("doff"), sym("dst"), sym("w"), sym("r")],
                  0n
                ],
                [
                  sym("=="),
                  [sym("call"), "rt_w1d_span2d_ok", sym("slen"), sym("soff"), sym("sst"), sym("w"), sym("r")],
                  0n
                ]
              ],
              [sym("tailcall"), "rt_prim_oob_val"]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("same"), 1n],
                [sym("=="), sym("doff"), sym("soff")],
                [sym("=="), sym("dst"), sym("sst")]
              ],
              [sym("ret"), sym("d")]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("affine"), 0n],
                [sym("!="), sym("sb"), 2n],
                [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), [sym("val->i64"), sym("d")], 5n]], 1n]
              ],
              [sym("set!"), sym("reuse"), 1n]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("reuse"), 1n], [sym("=="), sym("same"), 1n]],
              [
                sym("if"),
                [sym("=="), sym("dst"), sym("sst")],
                [
                  sym("tailcall"),
                  "rt_w1d_blit2d_self",
                  sym("d"),
                  sym("doff"),
                  sym("soff"),
                  sym("dst"),
                  sym("w"),
                  sym("r")
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [
                      sym("u<"),
                      sym("soff"),
                      [sym("+"), [sym("+"), sym("doff"), [sym("*"), [sym("-"), sym("r"), 1n], sym("dst")]], sym("w")]
                    ],
                    [
                      sym("u<"),
                      sym("doff"),
                      [sym("+"), [sym("+"), sym("soff"), [sym("*"), [sym("-"), sym("r"), 1n], sym("sst")]], sym("w")]
                    ]
                  ],
                  [sym("set!"), sym("reuse"), 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("reuse"), 1n],
              [sym("set!"), sym("obj"), [sym("-"), [sym("val->i64"), sym("d")], 5n]],
              sym("__cp_blit__")
            ],
            [
              sym("let"),
              [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("obj"), 5n]]]],
              [
                sym("call-void"),
                "rt_w1d_blit2d_rows",
                [sym("+"), [sym("val->i64"), sym("res")], [sym("+"), 11n, sym("doff")]],
                sym("dst"),
                [sym("+"), [sym("val->i64"), sym("s")], [sym("+"), 11n, sym("soff")]],
                sym("sst"),
                sym("w"),
                sym("r")
              ],
              [sym("ret"), sym("res")]
            ]
          ]
        ]
      ]
    ],
    [
      cons(
        sym("__cp_str__"),
        xaAirRtPalFfiSub(
          cpTmpl,
          [cons(sym("__len__"), sym("len")), cons(sym("__wid__"), sym("n")), cons(sym("__vec__"), sym("v"))]
        )
      ),
      cons(
        sym("__cp_blit__"),
        xaAirRtPalFfiSub(
          cpTmpl,
          [cons(sym("__len__"), sym("dlen")), cons(sym("__wid__"), sym("w")), cons(sym("__vec__"), sym("d"))]
        )
      )
    ]
  );
  return xaAirRtW1dConcat([[head(core)], copyWrap, tail(core), blitWrap]);
}

/** Returns the 2D byte copy routines (u8-vec-copy-str-2d, u8-vec-blit-2d). */
export function xaAirRtW1dU82dRoutines(): unknown {
  return xaAirRtW1dConcat([xaAirRtW1dU82dA(), xaAirRtW1dU82dB()]);
}

/** Diversity-pruning neighbor selection (the HNSW/NSG/Vamana heuristic) and its builtin forms. */
export function xaAirRtW1dRng(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_rng_chk",
      [
        [sym("g"), sym("val")],
        [sym("ob_v"), sym("val")],
        [sym("mt_v"), sym("val")],
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("qadd"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("dim_v"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("mc_v"), sym("val")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("let"),
        [
          [sym("wg"), sym("i64"), [sym("val->i64"), sym("g")]],
          [sym("wq"), sym("i64"), [sym("val->i64"), sym("qadd")]],
          [sym("wf"), sym("i64"), [sym("val->i64"), sym("fl")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wg"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], -5n], 248n], 184n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wg")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("b_v")], 0n],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wq"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wq")], -5n], 248n], 216n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f64", sym("wq")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wf"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], -5n], 248n], 88n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_f32v", sym("wf")], [sym("ret"), 0n]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("val->i64"), sym("ob_v")],
                [
                  sym("or"),
                  [sym("val->i64"), sym("mt_v")],
                  [
                    sym("or"),
                    [sym("val->i64"), sym("dim_v")],
                    [sym("or"), [sym("val->i64"), sym("rs_v")], [sym("val->i64"), sym("mc_v")]]
                  ]
                ]
              ],
              7n
            ],
            0n
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), 0n]]
        ],
        [
          sym("let"),
          [
            [sym("ob"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("ob_v")], 3n]],
            [sym("mt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("mt_v")], 3n]],
            [sym("dim"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("dim_v")], 3n]],
            [sym("rs"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n]],
            [sym("mc"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("mc_v")], 3n]],
            [sym("ng"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], 3n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("ob"), 0n],
              [sym("<"), sym("mt"), 0n],
              [sym(">"), sym("mt"), 512n],
              [sym(">"), sym("ob"), sym("ng")],
              [sym(">="), [sym("+"), sym("ob"), sym("mt")], sym("ng")],
              [sym("<"), sym("dim"), 0n],
              [sym("<="), sym("rs"), sym("dim")],
              [sym(">"), sym("rs"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], 3n]],
              [sym("<"), sym("mc"), 0n],
              [sym(">"), sym("mc"), 2n]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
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
                [
                  sym("*"),
                  [
                    sym("f64->i64"),
                    [
                      sym("load"),
                      sym("f64"),
                      [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 11n]],
                      [sym("shl"), [sym("sar"), [sym("val->i64"), sym("b_v")], 3n], 3n]
                    ]
                  ],
                  [sym("*"), [sym("+"), sym("mt"), 1n], [sym("+"), sym("dim"), 1n]]
                ]
              ]
            ]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_rng_keep",
      [
        [sym("bp"), sym("i64")],
        [sym("np"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("cx"), sym("f64")],
        [sym("wgt"), sym("f64")],
        [sym("dq"), sym("f64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("b"), sym("ptr"), [sym("i64->ptr"), sym("bp")]],
          [sym("nb"), sym("ptr"), [sym("i64->ptr"), sym("np")]],
          [sym("j"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("n")],
          [
            sym("let*"),
            [
              [sym("nv"), sym("f64"), [sym("load"), sym("f64"), sym("nb"), 0n]],
              [sym("dv"), sym("f64"), [sym("load"), sym("f64"), sym("b"), 0n]],
              [sym("t1"), sym("f64"), [sym("fadd"), sym("cx"), sym("nv")]],
              [sym("t2"), sym("f64"), [sym("fmul"), sym("wgt"), sym("dv")]],
              [sym("d"), sym("f64"), [sym("fsub"), sym("t1"), sym("t2")]]
            ],
            [sym("if"), [sym("f<"), sym("d"), sym("dq")], [sym("ret"), 0n]]
          ],
          [sym("set!"), sym("b"), [sym("ptr+"), sym("b"), 8n]],
          [sym("set!"), sym("nb"), [sym("ptr+"), sym("nb"), 8n]],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_rng_run",
      [
        [sym("wg"), sym("i64")],
        [sym("ob"), sym("i64")],
        [sym("mt"), sym("i64")],
        [sym("ws"), sym("i64")],
        [sym("b"), sym("i64")],
        [sym("qadd"), sym("f64")],
        [sym("wf"), sym("i64")],
        [sym("dim"), sym("i64")],
        [sym("rs"), sym("i64")],
        [sym("mc"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [
        sym("let*"),
        [
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11n]]],
          [sym("k"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8n, 0n]]],
          [
            sym("rp"),
            sym("ptr"),
            [
              sym("i64->ptr"),
              [sym("+"), [sym("+"), sym("ws"), 11n], [sym("shl"), [sym("+"), sym("b"), 4n], 3n]]
            ]
          ],
          [sym("gp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wg"), 11n]]],
          [sym("fp"), sym("i64"), [sym("+"), sym("wf"), 11n]],
          [sym("nf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], 3n]],
          [
            sym("mx0"),
            sym("i64"),
            [sym("udiv"), [sym("-"), sym("nf"), [sym("+"), sym("dim"), 1n]], sym("rs")]
          ],
          [sym("maxx"), sym("i64"), [sym("if"), [sym(">"), sym("mx0"), 2147483647n], 2147483647n, sym("mx0")]],
          [sym("rb4"), sym("i64"), [sym("shl"), sym("rs"), 2n]],
          [sym("wgt"), sym("f64"), [sym("if"), [sym("=="), sym("mc"), 0n], [sym("f"), 2.0], [sym("f"), 1.0]]],
          [sym("buf"), sym("ptr"), [sym("alloca"), 4096n]],
          [sym("nbuf"), sym("ptr"), [sym("alloca"), 4096n]],
          [sym("nsel"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("and"), [sym("<"), sym("i"), sym("k")], [sym("<"), sym("nsel"), sym("mt")]],
          [
            sym("let"),
            [[sym("key"), sym("f64"), [sym("loadx"), sym("f64"), sym("rp"), sym("i"), 16n, 0n]]],
            [
              sym("if"),
              [sym("f<"), sym("key"), [sym("f"), 1.0e+299]],
              [
                sym("let*"),
                [
                  [sym("xf"), sym("f64"), [sym("loadx"), sym("f64"), sym("rp"), sym("i"), 16n, 8n]],
                  [sym("x"), sym("i64"), [sym("f64->i64"), sym("xf")]],
                  [sym("dq"), sym("f64"), [sym("fadd"), sym("key"), sym("qadd")]],
                  [sym("keep"), sym("i64"), 1n]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("!="), [sym("f64->bits"), [sym("i64->f64"), sym("x")]], [sym("f64->bits"), sym("xf")]],
                    [sym("<"), sym("x"), 0n],
                    [sym(">"), sym("x"), sym("maxx")]
                  ],
                  [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("nx"),
                      sym("f64"),
                      [
                        sym("f32->f64"),
                        [
                          sym("load"),
                          sym("f32"),
                          [
                            sym("i64->ptr"),
                            [sym("+"), sym("fp"), [sym("+"), [sym("*"), sym("x"), sym("rb4")], [sym("shl"), sym("dim"), 2n]]]
                          ],
                          0n
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("nsel"), 0n],
                    [
                      sym("let"),
                      [
                        [
                          sym("cx"),
                          sym("f64"),
                          [
                            sym("if"),
                            [sym("=="), sym("mc"), 0n],
                            sym("nx"),
                            [sym("if"), [sym("=="), sym("mc"), 1n], [sym("f"), 1.0], [sym("f"), 0.0]]
                          ]
                        ]
                      ],
                      [
                        sym("call-void"),
                        "rt_w1d_f32_dots",
                        [sym("+"), sym("fp"), [sym("*"), sym("x"), sym("rb4")]],
                        sym("fp"),
                        sym("dim"),
                        sym("rs"),
                        [sym("+"), [sym("ptr->i64"), sym("gp")], [sym("shl"), [sym("+"), sym("ob"), 1n], 2n]],
                        0n,
                        sym("nsel"),
                        [sym("ptr->i64"), sym("buf")]
                      ],
                      [
                        sym("set!"),
                        sym("keep"),
                        [
                          sym("call"),
                          "rt_w1d_rng_keep",
                          [sym("ptr->i64"), sym("buf")],
                          [sym("ptr->i64"), sym("nbuf")],
                          sym("nsel"),
                          sym("cx"),
                          sym("wgt"),
                          sym("dq")
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("keep"), 0n],
                    [sym("storex"), sym("f64"), sym("nbuf"), sym("nsel"), 8n, 0n, sym("nx")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("keep"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("storex"),
                      sym("i32"),
                      sym("gp"),
                      [sym("+"), [sym("+"), sym("ob"), 1n], sym("nsel")],
                      4n,
                      0n,
                      [sym("trunc"), sym("i32"), sym("x")]
                    ],
                    [sym("set!"), sym("nsel"), [sym("+"), sym("nsel"), 1n]]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("set!"), sym("i"), sym("k")]
            ]
          ]
        ],
        [sym("storex"), sym("i32"), sym("gp"), sym("ob"), 4n, 0n, [sym("trunc"), sym("i32"), sym("nsel")]],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f32_vec_rng_select",
      [
        [sym("g"), sym("val")],
        [sym("ob_v"), sym("val")],
        [sym("mt_v"), sym("val")],
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("qadd"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("dim_v"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("mc_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("=="),
          [
            sym("call"),
            "rt_w1d_rng_chk",
            sym("g"),
            sym("ob_v"),
            sym("mt_v"),
            sym("s"),
            sym("b_v"),
            sym("qadd"),
            sym("fl"),
            sym("dim_v"),
            sym("rs_v"),
            sym("mc_v")
          ],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("let*"),
        [
          [
            sym("totb"),
            sym("i64"),
            [
              sym("shr"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("g")], 5n]], 0n],
              8n
            ]
          ],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("c"), sym("i64"), [sym("or"), sym("p"), 5n]]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), sym("p")],
          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("g")], 5n]],
          sym("totb")
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("p")],
          0n,
          [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n], -5n]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [
              sym("call"),
              "rt_w1d_rng_run",
              sym("c"),
              [sym("sar"), [sym("val->i64"), sym("ob_v")], 3n],
              [sym("sar"), [sym("val->i64"), sym("mt_v")], 3n],
              [sym("val->i64"), sym("s")],
              [sym("sar"), [sym("val->i64"), sym("b_v")], 3n],
              [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("val->i64"), sym("qadd")]], 3n],
              [sym("val->i64"), sym("fl")],
              [sym("sar"), [sym("val->i64"), sym("dim_v")], 3n],
              [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n],
              [sym("sar"), [sym("val->i64"), sym("mc_v")], 3n]
            ],
            0n
          ],
          [sym("ret"), [null]]
        ],
        [sym("ret"), [sym("i64->val"), sym("c")]]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f32_vec_rng_select",
      [
        [sym("g"), sym("val")],
        [sym("ob_v"), sym("val")],
        [sym("mt_v"), sym("val")],
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("qadd"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("dim_v"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("mc_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("wg"), sym("i64"), [sym("val->i64"), sym("g")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("!="), [sym("and"), sym("wg"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wg")], -5n], 248n], 184n],
            [sym("=="), [sym("call"), "rt_w1d_vec_writable", [sym("-"), sym("wg"), 5n]], 0n]
          ],
          [
            sym("tailcall"),
            "rt_b_f32_vec_rng_select",
            sym("g"),
            sym("ob_v"),
            sym("mt_v"),
            sym("s"),
            sym("b_v"),
            sym("qadd"),
            sym("fl"),
            sym("dim_v"),
            sym("rs_v"),
            sym("mc_v")
          ]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [
              sym("call"),
              "rt_w1d_rng_chk",
              sym("g"),
              sym("ob_v"),
              sym("mt_v"),
              sym("s"),
              sym("b_v"),
              sym("qadd"),
              sym("fl"),
              sym("dim_v"),
              sym("rs_v"),
              sym("mc_v")
            ],
            0n
          ],
          [sym("ret"), [null]]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [
              sym("call"),
              "rt_w1d_rng_run",
              sym("wg"),
              [sym("sar"), [sym("val->i64"), sym("ob_v")], 3n],
              [sym("sar"), [sym("val->i64"), sym("mt_v")], 3n],
              [sym("val->i64"), sym("s")],
              [sym("sar"), [sym("val->i64"), sym("b_v")], 3n],
              [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("val->i64"), sym("qadd")]], 3n],
              [sym("val->i64"), sym("fl")],
              [sym("sar"), [sym("val->i64"), sym("dim_v")], 3n],
              [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n],
              [sym("sar"), [sym("val->i64"), sym("mc_v")], 3n]
            ],
            0n
          ],
          [sym("ret"), [null]]
        ],
        [sym("ret"), sym("g")]
      ]
    ]
  ];
}

/**
 * `rt_fbip_strbuf_to_str`, which AIR lowering selects for the `strbuf-to-str` of a uniquely owned builder that is dead
 * after the call (xa-air-sbf-fn turns every other site back into the copying `rt_b_strbuf_to_str`).
 */
export function xaAirRtW1dStrbufFreezeRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_fbip_strbuf_to_str_old",
      [[sym("sb"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]],
          [sym("mode"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("w")]],
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("p"), -5n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 3n]],
          [sym("wa"), sym("i64"), [sym("and"), sym("n"), -8n]],
          [sym("obj"), sym("i64"), [sym("-"), sym("w"), 5n]],
          [sym("end"), sym("i64"), [sym("+"), sym("obj"), [sym("shr"), sym("hdr"), 8n]]],
          [sym("send"), sym("i64"), [sym("+"), sym("obj"), [sym("+"), sym("wa"), 32n]]],
          [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("or"), [sym("=="), sym("mode"), 0n], [sym("=="), sym("mode"), 3n]],
            [sym("u>="), sym("obj"), [sym("tc-load"), sym("old-start")]],
            [sym("u<"), sym("obj"), [sym("tc-load"), sym("old-bump")]]
          ],
          [
            sym("let"),
            [[sym("old_ok"), sym("i64"), 0n]],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("ab"), 0n], [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n]],
              [sym("set!"), sym("old_ok"), 1n],
              [
                sym("let"),
                [[sym("ep"), sym("i64"), [sym("tc-load"), sym("arena-epoch")]]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("ep"), 0n],
                    [
                      sym("u>="),
                      [sym("-"), sym("end"), sym("obj")],
                      [sym("+"), [sym("load"), sym("i64"), sym("p"), 11n], 33n]
                    ],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("end"), 8n]], 0n], sym("ep")]
                  ],
                  [sym("set!"), sym("old_ok"), 1n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("old_ok"), 0n],
              [
                sym("let"),
                [
                  [sym("tail"), sym("i64"), [sym("-"), sym("end"), sym("send")]],
                  [
                    sym("at_ob"),
                    sym("i64"),
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("=="), sym("end"), [sym("tc-load"), sym("old-bump")]],
                        [
                          sym("or"),
                          [sym("!="), [sym("and"), [sym("tc-load"), sym("old-alt-start")], 1n], 0n],
                          [sym("=="), [sym("tc-load"), sym("non-main")], 2n]
                        ]
                      ],
                      1n,
                      0n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), sym("at_ob"), 0n],
                    [sym("u>"), sym("tail"), 4096n],
                    [sym("u<"), sym("n"), sym("tail")]
                  ],
                  [sym("tailcall"), "rt_b_strbuf_to_str", sym("sb")]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("p"),
                  [sym("+"), sym("wa"), 19n],
                  [
                    sym("and"),
                    [sym("load"), sym("i64"), sym("p"), [sym("+"), sym("wa"), 19n]],
                    [sym("-"), [sym("shl"), 1n, [sym("shl"), [sym("and"), sym("n"), 7n], 3n]], 1n]
                  ]
                ],
                [sym("store"), sym("i64"), sym("p"), 11n, sym("n")],
                [
                  sym("store"),
                  sym("i64"),
                  sym("p"),
                  3n,
                  [sym("or"), [sym("shl"), [sym("+"), sym("wa"), 24n], 8n], 16n]
                ],
                [sym("store"), sym("i64"), sym("p"), -5n, 2064n],
                [
                  sym("if"),
                  [sym("!="), sym("at_ob"), 0n],
                  [sym("tc-store"), sym("old-bump"), sym("send")],
                  [
                    sym("if"),
                    [sym("!="), sym("tail"), 0n],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("send")],
                      0n,
                      [sym("or"), [sym("shl"), sym("tail"), 8n], 16n]
                    ]
                  ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("+"), sym("w"), 5n]]]
              ]
            ]
          ]
        ],
        [sym("tailcall"), "rt_b_strbuf_to_str", sym("sb")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_strbuf_to_str",
      [[sym("sb"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("sb")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
          ],
          [sym("tailcall"), "rt_b_strbuf_to_str", [sym("i64->val"), sym("w")]]
        ],
        [
          sym("let"),
          [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("hdr"), 248n], 208n],
            [sym("tailcall"), "rt_b_strbuf_to_str", [sym("i64->val"), sym("w")]]
          ],
          [
            sym("let*"),
            [
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n]],
              [sym("wa"), sym("i64"), [sym("and"), sym("n"), -8n]],
              [sym("end"), sym("i64"), [sym("+"), [sym("-"), sym("w"), 5n], [sym("shr"), sym("hdr"), 8n]]],
              [sym("send"), sym("i64"), [sym("+"), [sym("+"), sym("w"), 27n], sym("wa")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("n"), 0n], [sym("u>"), sym("send"), sym("end")]],
              [sym("tailcall"), "rt_b_strbuf_to_str", [sym("i64->val"), sym("w")]]
            ],
            [
              sym("let*"),
              [
                [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                [sym("ab"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                [sym("lo"), sym("i64"), [sym("select"), [sym("u<"), sym("ns"), sym("ab")], sym("ab"), sym("ns")]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("u<"), [sym("-"), sym("w"), 5n], sym("lo")],
                  [sym("u>="), [sym("-"), sym("w"), 5n], [sym("tc-load"), sym("nursery-end")]]
                ],
                [sym("tailcall"), "rt_w1d_fbip_strbuf_to_str_old", [sym("i64->val"), sym("w")]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("end"), [sym("hp-get")]],
              [sym("hp-set"), sym("send")],
              [
                sym("let"),
                [[sym("tail"), sym("i64"), [sym("-"), sym("end"), sym("send")]]],
                [
                  sym("if"),
                  [sym("and"), [sym("u>"), sym("tail"), 4096n], [sym("u<"), sym("n"), sym("tail")]],
                  [sym("tailcall"), "rt_b_strbuf_to_str", [sym("i64->val"), sym("w")]]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("tail"), 0n],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("send")],
                    0n,
                    [sym("or"), [sym("shl"), sym("tail"), 8n], 16n]
                  ]
                ]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("w")],
              3n,
              [sym("or"), [sym("shl"), [sym("+"), sym("wa"), 24n], 8n], 16n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 11n, sym("n")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n, 2064n],
            [
              sym("let"),
              [
                [sym("rem"), sym("i64"), [sym("and"), sym("n"), 7n]],
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("send")]]
              ],
              [
                sym("if"),
                [sym("=="), sym("rem"), 0n],
                [sym("store"), sym("i64"), sym("sp"), -8n, 0n],
                [
                  sym("if"),
                  [sym("<="), sym("rem"), 4n],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i32"),
                      [sym("ptr+"), sym("sp"), [sym("-"), sym("rem"), 8n]],
                      0n,
                      [sym("trunc"), sym("i32"), 0n]
                    ],
                    [sym("store"), sym("i32"), sym("sp"), -4n, [sym("trunc"), sym("i32"), 0n]]
                  ],
                  [
                    sym("if"),
                    [sym("<="), sym("rem"), 6n],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i16"),
                        [sym("ptr+"), sym("sp"), [sym("-"), sym("rem"), 8n]],
                        0n,
                        [sym("trunc"), sym("i16"), 0n]
                      ],
                      [sym("store"), sym("i16"), sym("sp"), -2n, [sym("trunc"), sym("i16"), 0n]]
                    ],
                    [sym("store"), sym("i8"), sym("sp"), -1n, [sym("trunc"), sym("i8"), 0n]]
                  ]
                ]
              ]
            ],
            [sym("ret"), [sym("i64->val"), [sym("+"), sym("w"), 5n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_strbuf_alloc_slow",
      [[sym("cap"), sym("i64")], [sym("n"), sym("i64")], [sym("size"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("call"), "rt_w1s_pfree_large_alloc", sym("size")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("size"), 8n], 208n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
        [sym("store"), sym("i64"), sym("pp"), 16n, sym("cap")],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("memset"),
            [sym("ptr+"), sym("pp"), 24n],
            [sym("trunc"), sym("i8"), 0n],
            [sym("-"), sym("size"), 24n]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_strbuf_alloc_arena",
      [[sym("cap"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("tailcall"),
          "rt_w1d_strbuf_alloc_slow",
          sym("cap"),
          sym("n"),
          [sym("and"), [sym("+"), sym("cap"), 32n], -8n]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("size"), sym("i64"), [sym("and"), [sym("+"), sym("cap"), 40n], -8n]],
          [sym("ep"), sym("i64"), [sym("tc-load"), sym("arena-epoch")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("ep"), 0n],
          [
            sym("let"),
            [[sym("gen"), sym("i64"), [sym("tc-load"), sym("arena-epoch-gen")]]],
            [
              sym("if"),
              [sym("<="), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("gen")]], 0n],
              [sym("tailcall"), "rt_w1d_strbuf_alloc_arena_slow", sym("cap"), sym("n"), sym("size")]
            ],
            [sym("set!"), sym("ep"), [sym("+"), sym("gen"), 1n]],
            [sym("tc-store"), sym("arena-epoch-gen"), sym("ep")],
            [sym("tc-store"), sym("arena-epoch"), sym("ep")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("cur"), sym("i64"), [sym("hp-get")]],
            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("size")]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("u>="), sym("nxt"), sym("cur")], [sym("u<="), sym("nxt"), [sym("hl-get")]]],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("hp-set"), sym("nxt")],
              [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("size"), 8n], 208n]],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
              [sym("store"), sym("i64"), sym("pp"), 16n, sym("cap")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("nxt"), 8n]], 0n, sym("ep")],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
            ]
          ],
          [sym("tailcall"), "rt_w1d_strbuf_alloc_arena_slow", sym("cap"), sym("n"), sym("size")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_strbuf_alloc_arena_slow",
      [[sym("cap"), sym("i64")], [sym("n"), sym("i64")], [sym("size"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ep"), sym("i64"), [sym("tc-load"), sym("arena-epoch")]]],
        [
          sym("if"),
          [sym("=="), sym("ep"), 0n],
          [
            sym("let"),
            [[sym("gen"), sym("i64"), [sym("tc-load"), sym("arena-epoch-gen")]]],
            [
              sym("if"),
              [sym("<="), [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), sym("gen")]], 0n],
              [
                sym("set!"),
                sym("gen"),
                [
                  sym("+"),
                  [
                    sym("xadd"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "rt_arena_epoch_gen"]],
                    0n,
                    4294967296n
                  ],
                  4294967296n
                ]
              ]
            ],
            [sym("set!"), sym("ep"), [sym("+"), sym("gen"), 1n]],
            [sym("tc-store"), sym("arena-epoch-gen"), sym("ep")],
            [sym("tc-store"), sym("arena-epoch"), sym("ep")]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("size")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("size"), 8n], 208n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
        [sym("store"), sym("i64"), sym("pp"), 16n, sym("cap")],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("p"), [sym("-"), sym("size"), 8n]]],
          0n,
          [sym("tc-load"), sym("arena-epoch")]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ]
  ];
}

/**
 * Single-pass proper-list to fresh boxed vector routines backing direct `(apply vec xs)` lowering: frameless nursery
 * bump fast path plus checked slow path for sandbox-2, arenas, and full-nursery/old-space allocations.
 */
// local
function xaAirRtW1dListToVecRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_list_to_vec_slow_n",
      [[sym("xs"), sym("val")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
          [sym("vec"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]],
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n],
            [sym("u<"), [sym("-"), sym("p"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
          ],
          [
            sym("let"),
            [
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("p"), 16n]]],
              [sym("c"), sym("i64"), [sym("val->i64"), sym("xs")]],
              [sym("k"), sym("i64"), sym("n")]
            ],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("i64"),
                sym("dp"),
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 7n]
              ],
              [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 15n]],
              [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ]
          ],
          [
            sym("let"),
            [[sym("cur"), sym("val"), sym("xs")], [sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("n")],
              [
                sym("call-void"),
                "rt_rem_slot",
                [sym("+"), [sym("+"), sym("p"), 16n], [sym("shl"), sym("i"), 3n]],
                [
                  sym("val->i64"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                ]
              ],
              [
                sym("set!"),
                sym("cur"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ]
        ],
        [sym("ret"), sym("vec")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_list_to_vec_slow",
      [[sym("xs"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("cur"), sym("val"), sym("xs")],
          [sym("n"), sym("i64"), 0n],
          [sym("sb2"), sym("b1"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [sym("if"), sym("sb2"), [sym("call-void"), "rt_w1d_sb_charge", 1n]],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), sym("sb2"), [sym("=="), sym("n"), 0n]],
          [sym("call-void"), "rt_w1d_sb_charge", 1n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [
            sym("progn"),
            [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_aplist"], [sym("val->i64"), sym("cur")]],
            [sym("ret"), [null]]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), sym("n"), 33554432n],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [sym("tailcall"), "rt_w1d_list_to_vec_slow_n", sym("xs"), sym("n")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_list_to_vec",
      [[sym("xs"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n]
        ],
        [sym("tailcall"), "rt_w1d_list_to_vec_slow", sym("xs")]
      ],
      [
        sym("let"),
        [[sym("c"), sym("i64"), [sym("val->i64"), sym("xs")]], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), sym("c"), 7n], 1n],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
          [sym("set!"), sym("c"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 15n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("c"), 7n],
          [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_aplist"], sym("c")]
        ],
        [sym("if"), [sym("u>"), sym("n"), 33554432n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
            [sym("cur"), sym("i64"), [sym("hp-get")]],
            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]],
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u<"), sym("nxt"), sym("cur")],
              [sym("u>"), sym("nxt"), [sym("hl-get")]],
              [
                sym("u>="),
                [sym("-"), sym("cur"), sym("ns")],
                [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
              ]
            ],
            [sym("tailcall"), "rt_w1d_list_to_vec_slow_n", sym("xs"), sym("n")]
          ],
          [sym("hp-set"), sym("nxt")],
          [
            sym("let"),
            [
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
              [sym("src"), sym("i64"), [sym("val->i64"), sym("xs")]],
              [sym("k"), sym("i64"), [sym("shr"), sym("n"), 2n]]
            ],
            [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
            [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("let*"),
                [
                  [sym("s1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 15n]],
                  [sym("s2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s1")], 15n]],
                  [sym("s3"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s2")], 15n]]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("dp"),
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 7n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("dp"),
                  8n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s1")], 7n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("dp"),
                  16n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s2")], 7n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("dp"),
                  24n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s3")], 7n]
                ],
                [sym("set!"), sym("src"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("s3")], 15n]],
                [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
              ]
            ],
            [sym("set!"), sym("k"), [sym("and"), sym("n"), 3n]],
            [
              sym("while"),
              [sym(">"), sym("k"), 0n],
              [
                sym("store"),
                sym("i64"),
                sym("dp"),
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 7n]
              ],
              [sym("set!"), sym("src"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src")], 15n]],
              [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8n]],
              [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
          ]
        ]
      ]
    ]
  ];
}

/** Emits the boxed write-barrier check and return tail shared by `vecx` append, push, and sub. */
// local
function xaAirRtW1dVecxWbRet(cnd: unknown): unknown {
  return xaAirRtPalFfiSub(
    [
      sym("let"),
      [[sym("res"), sym("val"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]],
      [
        sym("if"),
        sym("__cnd__"),
        [
          sym("let"),
          [
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
              [sym("u>="), [sym("-"), sym("p"), sym("ns")], [sym("-"), sym("ne"), sym("ns")]]
            ],
            [sym("call-void"), "rt_w1d_vecx_wb_slots", sym("res"), sym("n")]
          ]
        ]
      ],
      [sym("ret"), sym("res")]
    ],
    [cons(sym("__cnd__"), cnd)]
  );
}

/** Emits the single-segment 3-way memcpy / `rt_w1d_vecx_fin` copy dispatch for `vec-push` and `vec-sub`. */
// local
function xaAirRtW1dVecxCopy1(src: unknown, nb: unknown): unknown {
  return xaAirRtPalFfiSub(
    [
      sym("if"),
      [sym("u<"), [sym("-"), sym("__nb__"), 1n], 255n],
      [
        sym("memcpy"),
        [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
        [sym("i64->ptr"), sym("__src__")],
        sym("__nb__")
      ],
      [
        sym("if"),
        [sym("u<"), [sym("-"), sym("__nb__"), 256n], 192n],
        [
          sym("tailcall"),
          "rt_w1d_vecx_fin",
          [sym("i64->val"), [sym("or"), sym("p"), 5n]],
          sym("__src__"),
          sym("__nb__"),
          0n,
          0n
        ],
        [
          sym("if"),
          [sym(">"), sym("__nb__"), 0n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
            [sym("i64->ptr"), sym("__src__")],
            sym("__nb__")
          ]
        ]
      ]
    ],
    [cons(sym("__src__"), src), cons(sym("__nb__"), nb)]
  );
}

/** Part 1 of the family-polymorphic vector bundle: family classification, boxed write-barrier sweep, and `vec-append`. */
// local
function xaAirRtW1dVecxPart01(): unknown {
  return xaAirRtPalFfiSub(
    [
      [
        sym("routine"),
        "rt_w1d_vecx_fam",
        [[sym("v"), sym("val")]],
        sym("->"),
        [sym("i64"), sym("i64"), sym("i64")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [[sym("w"), sym("i64"), [sym("val->i64"), sym("v")]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("w"), 7n], 5n],
            [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), 0n, 0n, 0n]]
          ],
          [
            sym("let"),
            [
              [
                sym("sub"),
                sym("i64"),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("sub"), 104n],
                [sym("=="), sym("sub"), 136n],
                [sym("=="), sym("sub"), 56n]
              ],
              [sym("ret"), sym("sub"), 3n, 33554432n]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("sub"), 88n], [sym("=="), sym("sub"), 184n]],
              [sym("ret"), sym("sub"), 2n, 134217724n]
            ],
            [sym("if"), [sym("=="), sym("sub"), 248n], [sym("ret"), sym("sub"), 0n, 268435456n]],
            [sym("call-void"), "rt_err_type"],
            [sym("ret"), 0n, 0n, 0n]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1d_vecx_wb_slots",
        [[sym("res"), sym("val")], [sym("n"), sym("i64")]],
        sym("->"),
        null,
        [
          sym("let*"),
          [
            [sym("p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("res")], 5n]],
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
          ],
          [sym("if"), [sym("=="), [sym("tc-load"), sym("arena-depth")], 0n], [sym("ret")]],
          [
            sym("if"),
            [
              sym("and"),
              [
                sym("u<"),
                [sym("-"), sym("p"), sym("ns")],
                [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
              ],
              [sym("u>="), sym("p"), [sym("tc-load"), sym("arena-base")]],
              [sym("u<="), [sym("+"), [sym("+"), sym("p"), 16n], [sym("shl"), sym("n"), 3n]], [sym("hp-get")]]
            ],
            [sym("ret")]
          ]
        ],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [
                [
                  sym("slot"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("+"), [sym("-"), [sym("val->i64"), sym("res")], 5n], 16n],
                    [sym("shl"), sym("i"), 3n]
                  ]
                ],
                [sym("vw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]]
              ],
              [
                sym("if"),
                [sym("u<"), [sym("-"), [sym("and"), sym("vw"), 7n], 1n], 6n],
                [sym("call-void"), "rt_rem_slot", sym("slot"), sym("vw")]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1d_vecx_fin",
        [
          [sym("res"), sym("val")],
          [sym("s1"), sym("i64")],
          [sym("n1"), sym("i64")],
          [sym("s2"), sym("i64")],
          [sym("n2"), sym("i64")]
        ],
        sym("->"),
        [sym("val")],
        [
          sym("let"),
          [
            [sym("dd"), sym("i64"), [sym("+"), [sym("val->i64"), sym("res")], 11n]],
            [sym("ss"), sym("i64"), sym("s1")],
            [sym("nb"), sym("i64"), sym("n1")],
            [sym("seg"), sym("i64"), 2n]
          ],
          [
            sym("while"),
            [sym(">"), sym("seg"), 0n],
            [
              sym("if"),
              [sym("u<"), [sym("-"), sym("nb"), 256n], 192n],
              [
                sym("let"),
                [
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dd")]],
                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("ss")]],
                  [sym("k"), sym("i64"), [sym("shr"), sym("nb"), 5n]]
                ],
                [
                  sym("while"),
                  [sym(">"), sym("k"), 0n],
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
                  [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                  [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 32n]],
                  [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("nb"), 16n], 0n],
                  [
                    sym("progn"),
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dp"),
                      0n,
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), 0n]
                    ],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 16n]],
                    [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 16n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("nb"), 8n], 0n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), sym("dp"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 8n]],
                    [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 8n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("nb"), 4n], 0n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i32"), sym("dp"), 0n, [sym("load"), sym("i32"), sym("sp"), 0n]],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 4n]],
                    [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 4n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("nb"), 2n], 0n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i16"), sym("dp"), 0n, [sym("load"), sym("i16"), sym("sp"), 0n]],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 2n]],
                    [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 2n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("nb"), 1n], 0n],
                  [sym("store"), sym("i8"), sym("dp"), 0n, [sym("load"), sym("i8"), sym("sp"), 0n]]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("nb"), 0n],
                [sym("memcpy"), [sym("i64->ptr"), sym("dd")], [sym("i64->ptr"), sym("ss")], sym("nb")]
              ]
            ],
            [sym("set!"), sym("dd"), [sym("+"), sym("dd"), sym("nb")]],
            [sym("set!"), sym("ss"), sym("s2")],
            [sym("set!"), sym("nb"), sym("n2")],
            [sym("set!"), sym("seg"), [sym("-"), sym("seg"), 1n]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("res")], 5n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n]],
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n], 248n], 104n],
              [sym(">"), sym("n"), 0n],
              [
                sym("or"),
                [sym("!="), [sym("tc-load"), sym("arena-depth")], 0n],
                [
                  sym("u>="),
                  [sym("-"), sym("p"), sym("ns")],
                  [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]
                ]
              ]
            ],
            [sym("call-void"), "rt_w1d_vecx_wb_slots", sym("res"), sym("n")]
          ]
        ],
        [sym("ret"), sym("res")]
      ],
      [
        sym("routine"),
        "rt_b_vecx_append",
        [[sym("a"), sym("val")], [sym("b"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
          sym("let-mv"),
          [[sym("sub"), sym("i64")], [sym("sh"), sym("i64")], [sym("mx"), sym("i64")]],
          [sym("call"), "rt_w1d_vecx_fam", sym("a")],
          [
            sym("let"),
            [[sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("wb"), 7n], 5n],
              [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [
                [
                  sym("sub_b"),
                  sym("i64"),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 0n], 248n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("sub_b"), sym("sub")],
                [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("na"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]], 8n]
                ],
                [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 8n]],
                [sym("n"), sym("i64"), [sym("+"), sym("na"), sym("nb")]]
              ],
              [
                sym("if"),
                [sym("u>"), sym("n"), sym("mx")],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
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
                    [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), sym("sh")]], 7n], -8n]
                  ],
                  [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                  [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                  [sym("oa"), sym("i64"), [sym("-"), [sym("val->i64"), sym("a")], 5n]],
                  [sym("ob"), sym("i64"), [sym("-"), [sym("val->i64"), sym("b")], 5n]],
                  [sym("ba"), sym("i64"), [sym("shl"), sym("na"), sym("sh")]],
                  [sym("bb"), sym("i64"), [sym("shl"), sym("nb"), sym("sh")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], sym("sub")]],
                [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("sub"), 104n], [sym(">"), sym("n"), 0n]],
                  [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u<"), [sym("-"), sym("ba"), 256n], 192n],
                    [sym("u<"), [sym("-"), sym("bb"), 256n], 192n]
                  ],
                  [
                    sym("tailcall"),
                    "rt_w1d_vecx_fin",
                    [sym("i64->val"), [sym("or"), sym("p"), 5n]],
                    [sym("+"), sym("oa"), 16n],
                    sym("ba"),
                    [sym("+"), sym("ob"), 16n],
                    sym("bb")
                  ],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym(">"), sym("ba"), 0n],
                      [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
                        [sym("i64->ptr"), [sym("+"), sym("oa"), 16n]],
                        sym("ba")
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">"), sym("bb"), 0n],
                      [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("p"), 16n], sym("ba")]],
                        [sym("i64->ptr"), [sym("+"), sym("ob"), 16n]],
                        sym("bb")
                      ]
                    ]
                  ]
                ],
                sym("__wb_ret__")
              ]
            ]
          ]
        ]
      ]
    ],
    [
      cons(
        sym("__wb_ret__"),
        xaAirRtW1dVecxWbRet([sym("and"), [sym("=="), sym("sub"), 104n], [sym(">"), sym("n"), 0n]])
      )
    ]
  );
}

/** Part 2 of the family-polymorphic vector bundle: `vec-push` with exact family element conversion and barriers. */
// local
function xaAirRtW1dVecxPart02(): unknown {
  return xaAirRtPalFfiSub(
    [
      [
        sym("routine"),
        "rt_b_vecx_push",
        [[sym("v"), sym("val")], [sym("x"), sym("val")]],
        sym("->"),
        [sym("val")],
        [
          sym("let-mv"),
          [[sym("sub"), sym("i64")], [sym("sh"), sym("i64")], [sym("mx"), sym("i64")]],
          [sym("call"), "rt_w1d_vecx_fam", sym("v")],
          [
            sym("let"),
            [[sym("lane"), sym("i64"), 0n]],
            [
              sym("if"),
              [sym("=="), sym("sub"), 136n],
              [sym("set!"), sym("lane"), [sym("call"), "rt_w1d_val_to_i64", sym("x")]],
              [
                sym("if"),
                [sym("=="), sym("sub"), 56n],
                [sym("set!"), sym("lane"), [sym("f64->bits"), [sym("call"), "rt_w1d_val_to_f64", sym("x")]]],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 88n],
                  [
                    sym("set!"),
                    sym("lane"),
                    [sym("zext"), sym("i64"), [sym("call"), "rt_w1d_val_to_f32_bits", sym("x")]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 184n],
                    [sym("set!"), sym("lane"), [sym("call"), "rt_w1d_val_to_i32", sym("x")]],
                    [
                      sym("if"),
                      [sym("=="), sym("sub"), 248n],
                      [sym("set!"), sym("lane"), [sym("call"), "rt_w1d_val_to_u8", sym("x")]]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [
                  sym("nv"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 8n]
                ],
                [sym("n"), sym("i64"), [sym("+"), sym("nv"), 1n]]
              ],
              [
                sym("if"),
                [sym("u>"), sym("n"), sym("mx")],
                [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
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
                    [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), sym("sh")]], 7n], -8n]
                  ],
                  [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                  [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                  [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                  [sym("bv"), sym("i64"), [sym("shl"), sym("nv"), sym("sh")]]
                ],
                [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], sym("sub")]],
                [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
                [
                  sym("if"),
                  [sym("!="), sym("sub"), 104n],
                  [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 104n],
                  [sym("storex"), sym("val"), sym("pp"), sym("nv"), 8n, 16n, sym("x")],
                  [
                    sym("if"),
                    [sym("=="), sym("sh"), 3n],
                    [sym("storex"), sym("i64"), sym("pp"), sym("nv"), 8n, 16n, sym("lane")],
                    [
                      sym("if"),
                      [sym("=="), sym("sh"), 2n],
                      [sym("storex"), sym("i32"), sym("pp"), sym("nv"), 4n, 16n, [sym("trunc"), sym("i32"), sym("lane")]],
                      [sym("storex"), sym("i8"), sym("pp"), sym("nv"), 1n, 16n, [sym("trunc"), sym("i8"), sym("lane")]]
                    ]
                  ]
                ],
                sym("__cp1__"),
                sym("__wb_ret__")
              ]
            ]
          ]
        ]
      ]
    ],
    [
      cons(sym("__cp1__"), xaAirRtW1dVecxCopy1([sym("+"), sym("ov"), 16n], sym("bv"))),
      cons(sym("__wb_ret__"), xaAirRtW1dVecxWbRet([sym("=="), sym("sub"), 104n]))
    ]
  );
}

/** Part 3 of the family-polymorphic vector bundle: `vec-sub` and thin tail-calling `vec-take`, `vec-drop`, `vec-tail`. */
// local
function xaAirRtW1dVecxPart03(): unknown {
  return xaAppendFast(
    xaAirRtPalFfiSub(
      [
        [
          sym("routine"),
          "rt_b_vecx_sub",
          [[sym("v"), sym("val")], [sym("lo_v"), sym("val")], [sym("hi_v"), sym("val")]],
          sym("->"),
          [sym("val")],
          [
            sym("let-mv"),
            [[sym("sub"), sym("i64")], [sym("sh"), sym("i64")], [sym("mx"), sym("i64")]],
            [sym("call"), "rt_w1d_vecx_fam", sym("v")],
            [
              sym("let"),
              [
                [sym("wlo"), sym("i64"), [sym("val->i64"), sym("lo_v")]],
                [sym("whi"), sym("i64"), [sym("val->i64"), sym("hi_v")]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), [sym("and"), sym("wlo"), 7n], 0n],
                  [sym("!="), [sym("and"), sym("whi"), 7n], 0n]
                ],
                [sym("progn"), [sym("call-void"), "rt_err_type"], [sym("ret"), [null]]]
              ],
              [
                sym("let*"),
                [
                  [sym("lo"), sym("i64"), [sym("sar"), sym("wlo"), 3n]],
                  [sym("hi"), sym("i64"), [sym("sar"), sym("whi"), 3n]],
                  [
                    sym("nv"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 8n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), sym("lo"), 0n],
                    [sym(">"), sym("lo"), sym("hi")],
                    [sym(">"), sym("hi"), sym("nv")]
                  ],
                  [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
                ],
                [
                  sym("let"),
                  [[sym("n"), sym("i64"), [sym("-"), sym("hi"), sym("lo")]]],
                  [
                    sym("if"),
                    [sym("u>"), sym("n"), sym("mx")],
                    [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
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
                        [sym("and"), [sym("+"), [sym("+"), 16n, [sym("shl"), sym("n"), sym("sh")]], 7n], -8n]
                      ],
                      [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
                      [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                      [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                      [sym("nb"), sym("i64"), [sym("shl"), sym("n"), sym("sh")]]
                    ],
                    [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], sym("sub")]],
                    [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("sub"), 104n], [sym(">"), sym("n"), 0n]],
                      [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n]
                    ],
                    sym("__cp1__"),
                    sym("__wb_ret__")
                  ]
                ]
              ]
            ]
          ]
        ],
        [
          sym("routine"),
          "rt_b_vecx_take",
          [[sym("v"), sym("val")], [sym("k"), sym("val")]],
          sym("->"),
          [sym("val")],
          [sym("attrs"), sym("noguard")],
          [sym("tailcall"), "rt_b_vecx_sub", sym("v"), [sym("fix-word"), 0n], sym("k")]
        ]
      ],
      [
        cons(
          sym("__cp1__"),
          xaAirRtW1dVecxCopy1([sym("+"), [sym("+"), sym("ov"), 16n], [sym("shl"), sym("lo"), sym("sh")]], sym("nb"))
        ),
        cons(
          sym("__wb_ret__"),
          xaAirRtW1dVecxWbRet([sym("and"), [sym("=="), sym("sub"), 104n], [sym(">"), sym("n"), 0n]])
        )
      ]
    ),
    xaAirRtSubRows(
      [
        sym("routine"),
        sym("__nm__"),
        sym("__params__"),
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [[sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]]],
          [sym("if"), [sym("!="), [sym("and"), sym("wv"), 7n], 5n], [sym("tailcall"), "rt_err_type_val"]],
          [
            sym("let"),
            [
              [
                sym("sub"),
                sym("i64"),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 0n], 248n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("sub"), 104n],
                [sym("=="), sym("sub"), 136n],
                [sym("=="), sym("sub"), 56n],
                [sym("=="), sym("sub"), 88n],
                [sym("=="), sym("sub"), 184n],
                [sym("=="), sym("sub"), 248n]
              ],
              [
                sym("tailcall"),
                "rt_b_vecx_sub",
                sym("v"),
                sym("__lo__"),
                [
                  sym("fix-word"),
                  [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 8n], 3n]
                ]
              ],
              [sym("tailcall"), "rt_err_type_val"]
            ]
          ]
        ]
      ],
      [sym("__nm__"), sym("__params__"), sym("__lo__")],
      [
        ["rt_b_vecx_drop", [[sym("v"), sym("val")], [sym("k"), sym("val")]], sym("k")],
        ["rt_b_vecx_tail", [[sym("v"), sym("val")]], [sym("fix-word"), 8n]]
      ],
      null
    )
  );
}

/** Assembles the Wave-T21 Pillar C family-polymorphic vector routines merged via xa-air-rt-w1d-vec-make-routines. */
// local
function xaAirRtW1dVecxRoutines(): unknown {
  const __th_1 = xaAirRtW1dVecxPart03();
  const __th_2 = xaAppendFast(xaAirRtW1dVecxPart02(), __th_1);
  return xaAppendFast(xaAirRtW1dVecxPart01(), __th_2);
}

/**
 * Splat rows of the vector classifier (34, 1, 39, 2 and 62 at 32-byte strides): the SSE2 and NEON kernels read the
 * first 16 bytes of a row and the AVX2 kernel all 32.
 */
export function xaAirRtW1dHtmlData(): unknown {
  return [[sym("data"), "rt_d_simd_html", "raw", xaAirRtW1dSplats32Rev([62n, 2n, 39n, 1n, 34n], null)]];
}

/** Emits the vector HTML special-byte classifier expression for vector variable `v`. */
// local
function xaAirRtW1dHtmlCls(v: unknown): unknown {
  return xaAirRtPalFfiSub(
    [
      sym("vor"),
      [sym("veq"), sym("__v__"), sym("k34")],
      [
        sym("vor"),
        [sym("veq"), [sym("vor"), sym("__v__"), sym("k1")], sym("k39")],
        [sym("veq"), [sym("vor"), sym("__v__"), sym("k2")], sym("k62")]
      ]
    ],
    [cons(sym("__v__"), v)]
  );
}

/** Emits the 6 `let*` bindings loading the HTML splat table rows at vector width `w` (16 or 32). */
// local
function xaAirRtW1dHtmlSplats(w: unknown): unknown {
  return xaAirRtPalFfiSub(
    [
      [sym("tb"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_html"]]]],
      [
        sym("k34"),
        [sym("vec"), sym("i8"), sym("__w__")],
        [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 0n]
      ],
      [
        sym("k1"),
        [sym("vec"), sym("i8"), sym("__w__")],
        [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 32n]
      ],
      [
        sym("k39"),
        [sym("vec"), sym("i8"), sym("__w__")],
        [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 64n]
      ],
      [
        sym("k2"),
        [sym("vec"), sym("i8"), sym("__w__")],
        [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 96n]
      ],
      [
        sym("k62"),
        [sym("vec"), sym("i8"), sym("__w__")],
        [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("tb"), 128n]
      ]
    ],
    [cons(sym("__w__"), w)]
  );
}

/** Emits the 8-byte SWAR HTML special-byte test `let*` block for word expression `wexpr` and trailing forms `tail`. */
// local
function xaAirRtW1dHtmlSwar(wexpr: unknown, tail_2: unknown): unknown {
  return cons(
    sym("let*"),
    cons(
      xaAirRtPalFfiSub(
        [
          [sym("w"), sym("i64"), sym("__wexpr__")],
          [sym("x1"), sym("i64"), [sym("xor"), sym("w"), 2459565876494606882n]],
          [sym("x2"), sym("i64"), [sym("xor"), [sym("or"), sym("w"), sym("ones")], 2821266740684990247n]],
          [
            sym("x3"),
            sym("i64"),
            [sym("xor"), [sym("or"), sym("w"), 144680345676153346n], 4485090715960753726n]
          ],
          [
            sym("hz"),
            sym("i64"),
            [
              sym("and"),
              [
                sym("or"),
                [sym("and"), [sym("-"), sym("x1"), sym("ones")], [sym("xor"), sym("x1"), -1n]],
                [
                  sym("or"),
                  [sym("and"), [sym("-"), sym("x2"), sym("ones")], [sym("xor"), sym("x2"), -1n]],
                  [sym("and"), [sym("-"), sym("x3"), sym("ones")], [sym("xor"), sym("x3"), -1n]]
                ]
              ],
              sym("highs")
            ]
          ]
        ],
        [cons(sym("__wexpr__"), wexpr)]
      ),
      cons(
        [
          sym("if"),
          [sym("!="), sym("hz"), 0n],
          [
            sym("ret"),
            [
              sym("fix-word"),
              [sym("shl"), [sym("+"), sym("pos"), [sym("shr"), [sym("ctz"), sym("hz")], 3n]], 3n]
            ]
          ]
        ],
        tail_2
      )
    )
  );
}

/** Entry, full checks and the SWAR word scan of bytes-find-html-special. */
// local
function xaAirRtW1dHtmlScanA(): unknown {
  return xaAirRtPalFfiSub(
    [
      [
        sym("routine"),
        "rt_b_bytes_find_html_special",
        [[sym("s"), sym("val")], [sym("start"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [
            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
            [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), [sym("or"), [sym("+"), sym("ws"), 6n], sym("wstart")], 7n], 0n],
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
            ],
            [
              sym("tailcall"),
              "rt_w1d_html_special_full",
              [sym("i64->val"), sym("ws")],
              [sym("i64->val"), sym("wstart")]
            ]
          ],
          [
            sym("let"),
            [
              [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3n]],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]
            ],
            [
              sym("if"),
              [sym("u>="), sym("pos"), sym("slen")],
              [
                sym("if"),
                [sym("<"), sym("pos"), 0n],
                [
                  sym("tailcall"),
                  "rt_w1d_html_special_full",
                  [sym("i64->val"), sym("ws")],
                  [sym("i64->val"), sym("wstart")]
                ],
                [sym("ret"), [sym("i64->val"), -8n]]
              ]
            ],
            [
              sym("let"),
              [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14n]]]],
              [
                sym("if"),
                [sym(">"), [sym("+"), sym("pos"), 16n], sym("slen")],
                [sym("tailcall"), "rt_w1d_html_special_words", sym("sp"), sym("pos"), sym("slen")]
              ],
              [
                sym("impl"),
                [
                  sym("x86-64"),
                  [
                    sym("let*"),
                    sym("__splats16_entry__"),
                    [
                      sym("if"),
                      [sym("!="), sym("m"), 0n],
                      [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3n]]]
                    ],
                    [
                      sym("if"),
                      [sym(">"), [sym("+"), sym("p2"), 16n], sym("slen")],
                      [
                        sym("progn"),
                        [sym("if"), [sym(">="), sym("p2"), sym("slen")], [sym("ret"), [sym("i64->val"), -8n]]],
                        [
                          sym("let*"),
                          [
                            [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16n]],
                            [
                              sym("w"),
                              [sym("vec"), sym("i8"), 16n],
                              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("last")]
                            ],
                            [sym("m2"), sym("i64"), [sym("vmask"), sym("__clsw__")]]
                          ],
                          [
                            sym("if"),
                            [sym("!="), sym("m2"), 0n],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m2")]], 3n]]]
                          ],
                          [sym("ret"), [sym("i64->val"), -8n]]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym(">="), [sym("-"), sym("slen"), sym("p2")], 64n],
                        [
                          sym("!="),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                          0n
                        ]
                      ],
                      [sym("tailcall"), "rt_w1x_html_special_avx", sym("sp"), sym("p2"), sym("slen")]
                    ],
                    [sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("p2"), sym("slen")]
                  ]
                ],
                [sym("aarch64"), [sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("pos"), sym("slen")]],
                [
                  sym("portable"),
                  [sym("tailcall"), "rt_w1d_html_special_words", sym("sp"), sym("pos"), sym("slen")]
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1d_html_special_full",
        [[sym("s"), sym("val")], [sym("start"), sym("val")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [
            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
            [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
            [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("wstart"), 7n], 0n],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [
              [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3n]],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]
            ],
            [sym("if"), [sym("<"), sym("pos"), 0n], [sym("set!"), sym("pos"), 0n]],
            [
              sym("if"),
              [sym(">="), sym("pos"), sym("slen")],
              [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1n], [sym("ret"), [sym("i64->val"), -8n]]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
              [
                sym("tailcall"),
                "rt_b_bytes_find_html_special",
                [sym("i64->val"), sym("ws")],
                [sym("i64->val"), [sym("shl"), sym("pos"), 3n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14n]]],
                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                [
                  sym("f"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n]
                ],
                [sym("p0"), sym("i64"), sym("pos")],
                [sym("lim"), sym("i64"), sym("slen")]
              ],
              [
                sym("if"),
                [sym("<="), sym("f"), 0n],
                [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1n], [sym("ret"), [sym("i64->val"), -8n]]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("<="), sym("f"), 1048576n],
                  [sym("<"), [sym("+"), sym("p0"), [sym("shl"), sym("f"), 6n]], sym("slen")]
                ],
                [sym("set!"), sym("lim"), [sym("+"), sym("p0"), [sym("shl"), sym("f"), 6n]]]
              ],
              [
                sym("while"),
                [sym("<"), sym("pos"), sym("lim")],
                [
                  sym("let"),
                  [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("u<"), sym("b"), 64n],
                      [sym("!="), [sym("and"), [sym("shr"), 5764608364847824896n, sym("b")], 1n], 0n]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("call-void"),
                        "rt_w1d_sb_charge",
                        [sym("+"), 1n, [sym("shr"), [sym("-"), sym("pos"), sym("p0")], 6n]]
                      ],
                      [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3n]]]
                    ]
                  ]
                ],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
              ],
              [
                sym("if"),
                [sym("<"), sym("lim"), sym("slen")],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("f"), 1n]],
                [
                  sym("call-void"),
                  "rt_w1d_sb_charge",
                  [sym("+"), 1n, [sym("shr"), [sym("-"), sym("slen"), sym("p0")], 6n]]
                ]
              ],
              [sym("ret"), [sym("i64->val"), -8n]]
            ]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1d_html_special_words",
        [[sym("sp"), sym("ptr")], [sym("pos"), sym("i64")], [sym("slen"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [[sym("ones"), sym("i64"), 72340172838076673n], [sym("highs"), sym("i64"), -9187201950435737472n]],
          [
            sym("while"),
            [sym("<="), [sym("+"), sym("pos"), 8n], sym("slen")],
            sym("__swar1__"),
            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 8n]]
          ],
          [sym("if"), [sym(">="), sym("pos"), sym("slen")], [sym("ret"), [sym("i64->val"), -8n]]],
          [sym("if"), [sym(">="), sym("slen"), 8n], sym("__swar2__")],
          [
            sym("while"),
            [sym("<"), sym("pos"), sym("slen")],
            [
              sym("let"),
              [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("u<"), sym("b"), 64n],
                  [sym("!="), [sym("and"), [sym("shr"), 5764608364847824896n, sym("b")], 1n], 0n]
                ],
                [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3n]]]
              ]
            ],
            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
          ],
          [sym("ret"), [sym("i64->val"), -8n]]
        ]
      ]
    ],
    [
      cons(
        sym("__splats16_entry__"),
        xaAppendFast(
          xaAirRtW1dHtmlSplats(16n),
          [
            [
              sym("v"),
              [sym("vec"), sym("i8"), 16n],
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pos")]
            ],
            [sym("m"), sym("i64"), [sym("vmask"), xaAirRtW1dHtmlCls(sym("v"))]],
            [sym("p2"), sym("i64"), [sym("+"), sym("pos"), 16n]]
          ]
        )
      ),
      cons(sym("__clsw__"), xaAirRtW1dHtmlCls(sym("w"))),
      cons(sym("__swar1__"), xaAirRtW1dHtmlSwar([sym("load"), sym("i64"), sym("sp"), sym("pos")], null)),
      cons(
        sym("__swar2__"),
        xaAirRtW1dHtmlSwar([
          sym("shr"),
          [sym("load"), sym("i64"), sym("sp"), [sym("-"), sym("slen"), 8n]],
          [sym("shl"), [sym("-"), [sym("+"), sym("pos"), 8n], sym("slen")], 3n]
        ], [[sym("ret"), [sym("i64->val"), -8n]]])
      )
    ]
  );
}

/** Emits the x86-64 vector scan `let*` body for `rt_w1x_html_special_sse` (w=16) and `rt_w1x_html_special_avx` (w=32). */
// local
function xaAirRtW1dHtmlX64Body(w: unknown, w2: unknown, vz: unknown): unknown {
  const hitPos = (
    al_truthy(vz)
      ? [
        sym("progn"),
        [sym("vzeroupper")],
        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3n]]]
      ]
      : [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3n]]]
  );
  const hitLast = (
    al_truthy(vz)
      ? [
        sym("progn"),
        [sym("vzeroupper")],
        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3n]]]
      ]
      : [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3n]]]
  );
  return cons(
    sym("let*"),
    cons(
      xaAirRtW1dHtmlSplats(w),
      xaAppendFast(
        xaAirRtPalFfiSub(
          [
            [
              sym("while"),
              [sym("<="), [sym("+"), sym("pos"), sym("__w2__")], sym("slen")],
              [
                sym("let*"),
                [
                  [
                    sym("v0"),
                    [sym("vec"), sym("i8"), sym("__w__")],
                    [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("sp"), sym("pos")]
                  ],
                  [
                    sym("v1"),
                    [sym("vec"), sym("i8"), sym("__w__")],
                    [
                      sym("vload"),
                      [sym("vec"), sym("i8"), sym("__w__")],
                      sym("sp"),
                      [sym("+"), sym("pos"), sym("__w__")]
                    ]
                  ],
                  [
                    sym("m"),
                    sym("i64"),
                    [
                      sym("or"),
                      [sym("vmask"), sym("__c0__")],
                      [sym("shl"), [sym("vmask"), sym("__c1__")], sym("__w__")]
                    ]
                  ]
                ],
                [sym("if"), [sym("!="), sym("m"), 0n], sym("__hpos__")]
              ],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("__w2__")]]
            ],
            [
              sym("if"),
              [sym("<="), [sym("+"), sym("pos"), sym("__w__")], sym("slen")],
              [
                sym("let*"),
                [
                  [
                    sym("v"),
                    [sym("vec"), sym("i8"), sym("__w__")],
                    [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("sp"), sym("pos")]
                  ],
                  [sym("m"), sym("i64"), [sym("vmask"), sym("__cv__")]]
                ],
                [sym("if"), [sym("!="), sym("m"), 0n], sym("__hpos__")],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), sym("__w__")]]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("pos"), sym("slen")],
              [
                sym("let*"),
                [
                  [sym("last"), sym("i64"), [sym("-"), sym("slen"), sym("__w__")]],
                  [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                  [
                    sym("v"),
                    [sym("vec"), sym("i8"), sym("__w__")],
                    [sym("vload"), [sym("vec"), sym("i8"), sym("__w__")], sym("sp"), sym("last")]
                  ],
                  [
                    sym("m"),
                    sym("i64"),
                    [
                      sym("and"),
                      [sym("vmask"), sym("__cv__")],
                      [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3n]]
                    ]
                  ]
                ],
                [sym("if"), [sym("!="), sym("m"), 0n], sym("__hlast__")]
              ]
            ]
          ],
          [
            cons(sym("__w__"), w),
            cons(sym("__w2__"), w2),
            cons(sym("__c0__"), xaAirRtW1dHtmlCls(sym("v0"))),
            cons(sym("__c1__"), xaAirRtW1dHtmlCls(sym("v1"))),
            cons(sym("__cv__"), xaAirRtW1dHtmlCls(sym("v"))),
            cons(sym("__hpos__"), hitPos),
            cons(sym("__hlast__"), hitLast)
          ]
        ),
        (
          al_truthy(vz)
            ? [[sym("vzeroupper")], [sym("ret"), [sym("i64->val"), -8n]]]
            : [[sym("ret"), [sym("i64->val"), -8n]]]
        )
      )
    )
  );
}

/** The 16-byte and AVX2 vector kernels of bytes-find-html-special. */
// local
function xaAirRtW1dHtmlScanB(): unknown {
  return xaAirRtPalFfiSub(
    [
      [
        sym("routine"),
        "rt_w1x_html_special_sse",
        [[sym("sp"), sym("ptr")], [sym("pos"), sym("i64")], [sym("slen"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("impl"),
          [sym("x86-64"), sym("__sse_x64__")],
          [
            sym("aarch64"),
            [
              sym("let*"),
              sym("__splats16__"),
              [
                sym("while"),
                [sym("<="), [sym("+"), sym("pos"), 32n], sym("slen")],
                [
                  sym("let*"),
                  [
                    [
                      sym("v0"),
                      [sym("vec"), sym("i8"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pos")]
                    ],
                    [
                      sym("v1"),
                      [sym("vec"), sym("i8"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("+"), sym("pos"), 16n]]
                    ],
                    [sym("e0"), [sym("vec"), sym("i8"), 16n], sym("__c0__")],
                    [sym("e1"), [sym("vec"), sym("i8"), 16n], sym("__c1__")]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("vred"), sym("min"), [sym("vor"), sym("e0"), sym("e1")]], 0n],
                    [
                      sym("let"),
                      [[sym("m0"), sym("i64"), [sym("vmask"), sym("e0")]]],
                      [
                        sym("if"),
                        [sym("!="), sym("m0"), 0n],
                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m0")]], 3n]]]
                      ],
                      [
                        sym("ret"),
                        [
                          sym("fix-word"),
                          [sym("shl"), [sym("+"), [sym("+"), sym("pos"), 16n], [sym("ctz"), [sym("vmask"), sym("e1")]]], 3n]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 32n]]
              ],
              [
                sym("if"),
                [sym("<="), [sym("+"), sym("pos"), 16n], sym("slen")],
                [
                  sym("let*"),
                  [
                    [
                      sym("v"),
                      [sym("vec"), sym("i8"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pos")]
                    ],
                    [sym("e"), [sym("vec"), sym("i8"), 16n], sym("__cv__")]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("vred"), sym("min"), sym("e")], 0n],
                    [
                      sym("ret"),
                      [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), [sym("vmask"), sym("e")]]], 3n]]
                    ]
                  ],
                  [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16n]]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("pos"), sym("slen")],
                [
                  sym("let*"),
                  [
                    [sym("last"), sym("i64"), [sym("-"), sym("slen"), 16n]],
                    [sym("hm"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_simd_hmask"]]]],
                    [
                      sym("v"),
                      [sym("vec"), sym("i8"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("last")]
                    ],
                    [
                      sym("m"),
                      sym("i64"),
                      [
                        sym("and"),
                        [sym("vmask"), sym("__cv__")],
                        [sym("load"), sym("i64"), sym("hm"), [sym("shl"), [sym("-"), sym("pos"), sym("last")], 3n]]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("m"), 0n],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("last"), [sym("ctz"), sym("m")]], 3n]]]
                  ]
                ]
              ],
              [sym("ret"), [sym("i64->val"), -8n]]
            ]
          ],
          [
            sym("portable"),
            [sym("tailcall"), "rt_w1d_html_special_words", sym("sp"), sym("pos"), sym("slen")]
          ]
        ]
      ],
      [
        sym("routine"),
        "rt_w1x_html_special_avx",
        [[sym("sp"), sym("ptr")], [sym("pos"), sym("i64")], [sym("slen"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [sym("attrs"), sym("noguard")],
        [
          sym("impl"),
          [sym("x86-64"), sym("__avx_x64__")],
          [sym("windows"), [sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("pos"), sym("slen")]],
          [sym("portable"), [sym("tailcall"), "rt_w1x_html_special_sse", sym("sp"), sym("pos"), sym("slen")]]
        ]
      ]
    ],
    [
      cons(sym("__sse_x64__"), xaAirRtW1dHtmlX64Body(16n, 32n, null)),
      cons(sym("__avx_x64__"), xaAirRtW1dHtmlX64Body(32n, 64n, 1n)),
      cons(sym("__splats16__"), xaAirRtW1dHtmlSplats(16n)),
      cons(sym("__c0__"), xaAirRtW1dHtmlCls(sym("v0"))),
      cons(sym("__c1__"), xaAirRtW1dHtmlCls(sym("v1"))),
      cons(sym("__cv__"), xaAirRtW1dHtmlCls(sym("v")))
    ]
  );
}

/** Returns the bytes-find-html-special routines (entry, full checks, SWAR word scan, 16-byte and AVX2 kernels). */
export function xaAirRtW1dHtmlScanRoutines(): unknown {
  return xaAirRtW1dConcat([xaAirRtW1dHtmlScanA(), xaAirRtW1dHtmlScanB()]);
}

