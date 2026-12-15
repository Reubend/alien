// [Alien pure view (ts) | 16 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Core string and symbol routines rt_str_alloc_slow through rt_b_char_code_at (part 1 of 9 of xa-air-rt-core-str-routines). */
// local
function xaAirRtCoreStrPart1(): unknown {
  return [
    [
      sym("routine"),
      "rt_str_alloc_slow",
      [[sym("nbytes"), sym("i64")], [sym("totb"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("nbytes")],
        [sym("store"), sym("i64"), sym("pp"), [sym("-"), sym("totb"), 8n], 0n],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 2n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_str_alloc",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), [sym("-"), sym("nbytes"), 1n], 67108863n],
        [
          sym("if"),
          [sym("=="), sym("nbytes"), 0n],
          [sym("ret"), [sym("data"), "rt_d_empty"]],
          [
            sym("if"),
            [sym("<"), sym("nbytes"), 0n],
            [sym("tailcall"), "rt_prim_oob_val"],
            [sym("tailcall"), "rt_err_str_big_val"]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("nbytes"), 24n], -8n]],
          [sym("cur"), sym("i64"), [sym("hp-get")]],
          [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("nxt"), [sym("hl-get")]],
          [sym("tailcall"), "rt_str_alloc_slow", sym("nbytes"), sym("totb")]
        ],
        [sym("hp-set"), sym("nxt")],
        [
          sym("let"),
          [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("nbytes")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8n, 0n],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_str_alloc_any",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u<="), sym("nbytes"), 67108864n],
        [sym("tailcall"), "rt_str_alloc", sym("nbytes")]
      ],
      [sym("if"), [sym("u>"), sym("nbytes"), 536870888n], [sym("tailcall"), "rt_prim_oob_val"]],
      [
        sym("tailcall"),
        "rt_str_alloc_slow",
        sym("nbytes"),
        [sym("and"), [sym("+"), sym("nbytes"), 24n], -8n]
      ]
    ],
    [
      sym("routine"),
      "rt_b_string_length",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 2n], [sym("tailcall"), "rt_err_not_str_val"]],
        [
          sym("ret"),
          [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 6n], 3n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_char_code_at",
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
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
            ],
            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
          ],
          [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("slen")]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("i"), 0n], [sym(">="), sym("i"), sym("slen")]],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [
              [
                sym("b"),
                sym("i8"),
                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], [sym("+"), 16n, sym("i")]]
              ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("zext"), sym("i64"), sym("b")], 3n]]]
          ]
        ]
      ]
    ]
  ];
}

/** Core string and symbol routines rt_str_append2 through rt_str_fill2 (part 2 of 9 of xa-air-rt-core-str-routines). */
// local
function xaAirRtCoreStrPart2(): unknown {
  return [[sym("routine"), "rt_str_append2", [[sym("a"), sym("val")], [sym("b"), sym("val")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [
    sym("if"),
    [
      sym("or"),
      [
        sym("!="),
        [
          sym("and"),
          [
            sym("or"),
            [sym("xor"), [sym("val->i64"), sym("a")], 2n],
            [sym("xor"), [sym("val->i64"), sym("b")], 2n]
          ],
          7n
        ],
        0n
      ],
      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
    ],
    [sym("tailcall"), "rt_str_append2_slow", sym("a"), sym("b")]
  ], [sym("let"), [
    [
      sym("la"),
      sym("i64"),
      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 6n]
    ],
    [
      sym("lb"),
      sym("i64"),
      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 6n]
    ]
  ], [sym("if"), [sym("=="), sym("la"), 0n], [sym("ret"), sym("b")]], [sym("if"), [sym("=="), sym("lb"), 0n], [sym("ret"), sym("a")]], [
    sym("let*"),
    [
      [sym("n"), sym("i64"), [sym("+"), sym("la"), sym("lb")]],
      [sym("cur"), sym("i64"), [sym("hp-get")]],
      [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), [sym("and"), [sym("+"), sym("n"), 24n], -8n]]]
    ],
    [
      sym("if"),
      [sym("or"), [sym("u>"), sym("n"), 67108864n], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
      [sym("tailcall"), "rt_str_append2_slow", sym("a"), sym("b")]
    ],
    [sym("hp-set"), sym("nxt")],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8n, 0n],
    [
      sym("store"),
      sym("i64"),
      [sym("i64->ptr"), sym("cur")],
      0n,
      [sym("or"), [sym("shl"), [sym("-"), sym("nxt"), sym("cur")], 8n], 16n]
    ],
    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("n")],
    [
      sym("if"),
      [sym("u<="), sym("la"), 16n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u<"), sym("la"), 8n],
          [
            sym("if"),
            [sym("u<"), sym("la"), 4n],
            [
              sym("if"),
              [sym("u<"), sym("la"), 2n],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("cur")],
                16n,
                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 14n]
              ],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i16"),
                  [sym("i64->ptr"), sym("cur")],
                  16n,
                  [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 14n]
                ],
                [
                  sym("store"),
                  sym("i16"),
                  [sym("i64->ptr"), [sym("+"), sym("cur"), sym("la")]],
                  14n,
                  [
                    sym("load"),
                    sym("i16"),
                    [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("a")], sym("la")]],
                    12n
                  ]
                ]
              ]
            ],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("cur")],
                16n,
                [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 14n]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), [sym("+"), sym("cur"), sym("la")]],
                12n,
                [
                  sym("load"),
                  sym("i32"),
                  [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("a")], sym("la")]],
                  10n
                ]
              ]
            ]
          ],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("cur")],
              16n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 14n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("cur"), sym("la")]],
              8n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("a")], sym("la")]], 6n]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("db"), sym("i64"), [sym("+"), sym("cur"), sym("la")]]],
          [
            sym("if"),
            [sym("u<="), sym("lb"), 16n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("u<"), sym("lb"), 8n],
                [
                  sym("if"),
                  [sym("u<"), sym("lb"), 4n],
                  [
                    sym("if"),
                    [sym("u<"), sym("lb"), 2n],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("db")],
                      16n,
                      [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 14n]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i16"),
                        [sym("i64->ptr"), sym("db")],
                        16n,
                        [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 14n]
                      ],
                      [
                        sym("store"),
                        sym("i16"),
                        [sym("i64->ptr"), [sym("+"), sym("db"), sym("lb")]],
                        14n,
                        [
                          sym("load"),
                          sym("i16"),
                          [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("b")], sym("lb")]],
                          12n
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i32"),
                      [sym("i64->ptr"), sym("db")],
                      16n,
                      [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 14n]
                    ],
                    [
                      sym("store"),
                      sym("i32"),
                      [sym("i64->ptr"), [sym("+"), sym("db"), sym("lb")]],
                      12n,
                      [
                        sym("load"),
                        sym("i32"),
                        [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("b")], sym("lb")]],
                        10n
                      ]
                    ]
                  ]
                ],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("db")],
                    16n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 14n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("db"), sym("lb")]],
                    8n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("b")], sym("lb")]], 6n]
                  ]
                ]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
            ]
          ],
          [sym("tailcall"), "rt_str_fill_at", sym("cur"), sym("db"), [sym("val->i64"), sym("b")], sym("lb")]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("u<="), sym("lb"), 16n],
      [
        sym("let"),
        [[sym("db"), sym("i64"), [sym("+"), sym("cur"), sym("la")]]],
        [
          sym("if"),
          [sym("u<"), sym("lb"), 8n],
          [
            sym("if"),
            [sym("u<"), sym("lb"), 4n],
            [
              sym("if"),
              [sym("u<"), sym("lb"), 2n],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("db")],
                16n,
                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 14n]
              ],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i16"),
                  [sym("i64->ptr"), sym("db")],
                  16n,
                  [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 14n]
                ],
                [
                  sym("store"),
                  sym("i16"),
                  [sym("i64->ptr"), [sym("+"), sym("db"), sym("lb")]],
                  14n,
                  [
                    sym("load"),
                    sym("i16"),
                    [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("b")], sym("lb")]],
                    12n
                  ]
                ]
              ]
            ],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("db")],
                16n,
                [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 14n]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), [sym("+"), sym("db"), sym("lb")]],
                12n,
                [
                  sym("load"),
                  sym("i32"),
                  [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("b")], sym("lb")]],
                  10n
                ]
              ]
            ]
          ],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("db")],
              16n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 14n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("db"), sym("lb")]],
              8n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("b")], sym("lb")]], 6n]
            ]
          ]
        ],
        [sym("tailcall"), "rt_str_fill_at", sym("cur"), sym("cur"), [sym("val->i64"), sym("a")], sym("la")]
      ]
    ],
    [
      sym("tailcall"),
      "rt_str_fill2",
      sym("cur"),
      [sym("val->i64"), sym("a")],
      sym("la"),
      [sym("val->i64"), sym("b")],
      sym("lb")
    ]
  ]]], [
    sym("routine"),
    "rt_str_fill2",
    [
      [sym("dst"), sym("i64")],
      [sym("wa"), sym("i64")],
      [sym("la"), sym("i64")],
      [sym("wb"), sym("i64")],
      [sym("lb"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("u>="), sym("la"), 64n],
      [
        sym("memcpy"),
        [sym("i64->ptr"), [sym("+"), sym("dst"), 16n]],
        [sym("i64->ptr"), [sym("+"), sym("wa"), 14n]],
        sym("la")
      ],
      [
        sym("let"),
        [[sym("off"), sym("i64"), 8n], [sym("lim"), sym("i64"), [sym("-"), sym("la"), 8n]]],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("dst")],
          16n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 14n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("dst"), sym("la")]],
          8n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 6n]
        ],
        [
          sym("while"),
          [sym("u<"), sym("off"), sym("lim")],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("dst"), sym("off")]],
            16n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("off")]], 14n]
          ],
          [sym("set!"), sym("off"), [sym("+"), sym("off"), 8n]]
        ]
      ]
    ],
    [
      sym("tailcall"),
      "rt_str_fill_at",
      sym("dst"),
      [sym("+"), sym("dst"), sym("la")],
      sym("wb"),
      sym("lb")
    ]
  ]];
}

/** Core string and symbol routines rt_str_append2_slow through rt_str_append_fill (part 3 of 9 of xa-air-rt-core-str-routines). */
// local
function xaAirRtCoreStrPart3(): unknown {
  return [
    [
      sym("routine"),
      "rt_str_append2_slow",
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
            [sym("!="), [sym("and"), sym("wa"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wb"), 7n], 2n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 2n]], 8n]],
            [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 2n]], 8n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("la"), 0n],
            [sym("progn"), [sym("call-void"), "rt_sb_charge", 1n], [sym("ret"), sym("b")]]
          ],
          [
            sym("if"),
            [sym("=="), sym("lb"), 0n],
            [sym("progn"), [sym("call-void"), "rt_sb_charge", 1n], [sym("ret"), sym("a")]]
          ],
          [
            sym("call-void"),
            "rt_sb_charge",
            [sym("+"), 1n, [sym("shr"), [sym("+"), sym("la"), sym("lb")], 6n]]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("la"), sym("lb")]]],
              [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
              [sym("oa"), sym("i64"), [sym("-"), [sym("val->i64"), sym("a")], 2n]],
              [sym("ob"), sym("i64"), [sym("-"), [sym("val->i64"), sym("b")], 2n]]
            ],
            [
              sym("if"),
              [sym("<"), sym("la"), 64n],
              [
                sym("let"),
                [
                  [sym("da"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]]],
                  [sym("sa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("oa"), 16n]]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("k"), 8n], sym("la")],
                  [sym("store"), sym("i64"), sym("da"), sym("k"), [sym("load"), sym("i64"), sym("sa"), sym("k")]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("la")],
                  [sym("store"), sym("i8"), sym("da"), sym("k"), [sym("load"), sym("i8"), sym("sa"), sym("k")]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                [sym("i64->ptr"), [sym("+"), sym("oa"), 16n]],
                sym("la")
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("lb"), 64n],
              [
                sym("let"),
                [
                  [sym("db"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16n], sym("la")]]],
                  [sym("sb"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ob"), 16n]]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("k"), 8n], sym("lb")],
                  [sym("store"), sym("i64"), sym("db"), sym("k"), [sym("load"), sym("i64"), sym("sb"), sym("k")]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("lb")],
                  [sym("store"), sym("i8"), sym("db"), sym("k"), [sym("load"), sym("i8"), sym("sb"), sym("k")]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16n], sym("la")]],
                [sym("i64->ptr"), [sym("+"), sym("ob"), 16n]],
                sym("lb")
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_string_append",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_variadic_string_append", [null], sym("argc"), [sym("ptr->i64"), sym("argv")]]
      ],
      [
        sym("let"),
        [[sym("tot"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("let"),
            [
              [
                sym("ws"),
                sym("i64"),
                [sym("val->i64"), [sym("loadx"), sym("val"), sym("argv"), sym("i"), 8n, 0n]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
              [sym("tailcall"), "rt_variadic_string_append", [null], sym("argc"), [sym("ptr->i64"), sym("argv")]]
            ],
            [
              sym("set!"),
              sym("tot"),
              [sym("+"), sym("tot"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("if"), [sym("=="), sym("tot"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [
          sym("let*"),
          [
            [sym("cur"), sym("i64"), [sym("hp-get")]],
            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), [sym("and"), [sym("+"), sym("tot"), 24n], -8n]]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("u>"), sym("tot"), 67108864n], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
            [sym("tailcall"), "rt_variadic_string_append", [null], sym("argc"), [sym("ptr->i64"), sym("argv")]]
          ],
          [sym("hp-set"), sym("nxt")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8n, 0n],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("cur")],
            0n,
            [sym("or"), [sym("shl"), [sym("-"), sym("nxt"), sym("cur")], 8n], 16n]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("tot")],
          [sym("tailcall"), "rt_str_append_fill", sym("cur"), sym("argc"), [sym("ptr->i64"), sym("argv")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_str_append_fill",
      [[sym("dst"), sym("i64")], [sym("argc"), sym("i64")], [sym("argv"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("dw"), sym("i64"), sym("dst")], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("let*"),
            [
              [
                sym("ws"),
                sym("i64"),
                [sym("val->i64"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("argv")], sym("i"), 8n, 0n]]
              ],
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("n"), 0n],
              [
                sym("if"),
                [sym("u<="), sym("n"), 16n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("u<"), sym("n"), 8n],
                    [
                      sym("if"),
                      [sym("u<"), sym("n"), 4n],
                      [
                        sym("if"),
                        [sym("u<"), sym("n"), 2n],
                        [
                          sym("store"),
                          sym("i8"),
                          [sym("i64->ptr"), sym("dw")],
                          16n,
                          [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], 14n]
                        ],
                        [
                          sym("progn"),
                          [
                            sym("store"),
                            sym("i16"),
                            [sym("i64->ptr"), sym("dw")],
                            16n,
                            [sym("load"), sym("i16"), [sym("i64->ptr"), sym("ws")], 14n]
                          ],
                          [
                            sym("store"),
                            sym("i16"),
                            [sym("i64->ptr"), [sym("+"), sym("dw"), sym("n")]],
                            14n,
                            [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("n")]], 12n]
                          ]
                        ]
                      ],
                      [
                        sym("progn"),
                        [
                          sym("store"),
                          sym("i32"),
                          [sym("i64->ptr"), sym("dw")],
                          16n,
                          [sym("load"), sym("i32"), [sym("i64->ptr"), sym("ws")], 14n]
                        ],
                        [
                          sym("store"),
                          sym("i32"),
                          [sym("i64->ptr"), [sym("+"), sym("dw"), sym("n")]],
                          12n,
                          [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("n")]], 10n]
                        ]
                      ]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("dw")],
                        16n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14n]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("dw"), sym("n")]],
                        8n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("n")]], 6n]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("dw"), [sym("+"), sym("dw"), sym("n")]]
                ],
                [
                  sym("let"),
                  [[sym("off"), sym("i64"), 8n], [sym("lim"), sym("i64"), [sym("-"), sym("n"), 8n]]],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("dw")],
                    16n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("dw"), sym("n")]],
                    8n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("n")]], 6n]
                  ],
                  [
                    sym("while"),
                    [sym("u<"), sym("off"), sym("lim")],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("dw"), sym("off")]],
                      16n,
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ws"), sym("off")]], 14n]
                    ],
                    [sym("set!"), sym("off"), [sym("+"), sym("off"), 8n]]
                  ],
                  [sym("set!"), sym("dw"), [sym("+"), sym("dw"), [sym("+"), sym("lim"), 8n]]]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("dst"), 2n]]]
      ]
    ]
  ];
}

/** Core string and symbol routines rt_variadic_string_append through rt_str_join_fill0 (part 4 of 9 of xa-air-rt-core-str-routines). */
// local
function xaAirRtCoreStrPart4(): unknown {
  return [
    [
      sym("routine"),
      "rt_variadic_string_append",
      [[sym("args"), sym("val")], [sym("argc"), sym("i64")], [sym("argv"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_sb_charge", [sym("+"), 1n, sym("argc")]],
      [
        sym("let"),
        [[sym("av"), sym("i64"), sym("argv")], [sym("tot"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("let*"),
            [
              [sym("s"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("i")]],
              [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym(">"), sym("argc"), 1030n],
                  [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_efs_sapp"], sym("ws")],
                  [sym("call-void"), "rt_err_not_str"]
                ],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("set!"),
              sym("tot"),
              [sym("+"), sym("tot"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("if"), [sym("=="), sym("tot"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [
          sym("call-void"),
          "rt_sb_charge",
          [sym("shr"), [sym("if"), [sym("u>"), sym("tot"), 67108864n], 67108864n, sym("tot")], 6n]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot")]],
            [sym("dst_off"), sym("i64"), 0n],
            [sym("j"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("j"), sym("argc")],
            [
              sym("let*"),
              [
                [sym("s"), sym("val"), [sym("call"), "rt_variadic_arg", sym("args"), sym("av"), sym("j")]],
                [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
                [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]],
                [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
              ],
              [
                sym("if"),
                [sym(">"), sym("slen"), 0n],
                [
                  sym("if"),
                  [sym("<"), sym("slen"), 64n],
                  [
                    sym("let"),
                    [
                      [sym("da"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16n], sym("dst_off")]]],
                      [sym("sa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]]],
                      [sym("k"), sym("i64"), 0n]
                    ],
                    [
                      sym("while"),
                      [sym("<="), [sym("+"), sym("k"), 8n], sym("slen")],
                      [sym("store"), sym("i64"), sym("da"), sym("k"), [sym("load"), sym("i64"), sym("sa"), sym("k")]],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), sym("slen")],
                      [sym("store"), sym("i8"), sym("da"), sym("k"), [sym("load"), sym("i8"), sym("sa"), sym("k")]],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ]
                  ],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16n], sym("dst_off")]],
                    [sym("i64->ptr"), [sym("+"), sym("os"), 16n]],
                    sym("slen")
                  ]
                ]
              ],
              [sym("set!"), sym("dst_off"), [sym("+"), sym("dst_off"), sym("slen")]],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_string_join",
      [[sym("lst"), sym("val")], [sym("sep"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("sep")], 7n], 2n],
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
        ],
        [sym("tailcall"), "rt_string_join_slow", sym("lst"), sym("sep")]
      ],
      [
        sym("let"),
        [
          [sym("c"), sym("i64"), [sym("val->i64"), sym("lst")]],
          [sym("cnt"), sym("i64"), 0n],
          [sym("sum"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), sym("c"), 7n], 1n],
          [
            sym("let"),
            [
              [
                sym("we"),
                sym("i64"),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7n]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("we"), 7n], 2n],
              [sym("tailcall"), "rt_string_join_slow", sym("lst"), sym("sep")]
            ],
            [
              sym("set!"),
              sym("sum"),
              [sym("+"), sym("sum"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]
            ],
            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
            [
              sym("set!"),
              sym("c"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("c"), 7n],
          [sym("tailcall"), "rt_string_join_slow", sym("lst"), sym("sep")]
        ],
        [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [
          sym("if"),
          [sym("=="), sym("cnt"), 1n],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("lst")]], 7n]]
        ],
        [
          sym("let"),
          [
            [
              sym("tot"),
              sym("i64"),
              [
                sym("+"),
                sym("sum"),
                [
                  sym("*"),
                  [sym("-"), sym("cnt"), 1n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sep")]], 6n]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("tot"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
          [
            sym("let*"),
            [
              [sym("cur"), sym("i64"), [sym("hp-get")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), [sym("and"), [sym("+"), sym("tot"), 24n], -8n]]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u>"), sym("tot"), 67108864n], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
              [sym("tailcall"), "rt_string_join_slow", sym("lst"), sym("sep")]
            ],
            [sym("hp-set"), sym("nxt")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8n, 0n],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("cur")],
              0n,
              [sym("or"), [sym("shl"), [sym("-"), sym("nxt"), sym("cur")], 8n], 16n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("tot")],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sep")]], 6n], 0n],
              [sym("tailcall"), "rt_str_join_fill0", sym("cur"), [sym("val->i64"), sym("lst")]]
            ],
            [
              sym("tailcall"),
              "rt_str_join_fill",
              sym("cur"),
              [sym("val->i64"), sym("lst")],
              [sym("val->i64"), sym("sep")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_str_join_fill0",
      [[sym("dst"), sym("i64")], [sym("c"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
          [sym("cv"), sym("val"), [sym("i64->val"), sym("c")]]
        ],
        [
          sym("while"),
          [sym("!="), [sym("val->i64"), sym("cv")], 7n],
          [
            sym("let"),
            [[sym("wv"), sym("val"), [sym("load"), sym("val"), sym("cv"), 7n]]],
            [
              sym("if"),
              [sym("u<="), [sym("load"), sym("i64"), sym("wv"), 6n], 16n],
              [
                sym("let"),
                [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("wv"), 6n]]],
                [
                  sym("if"),
                  [sym("!="), sym("n"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("u<"), sym("n"), 8n],
                      [
                        sym("if"),
                        [sym("u<"), sym("n"), 4n],
                        [
                          sym("if"),
                          [sym("u<"), sym("n"), 2n],
                          [sym("store"), sym("i8"), sym("dp"), 16n, [sym("load"), sym("i8"), sym("wv"), 14n]],
                          [
                            sym("progn"),
                            [sym("store"), sym("i16"), sym("dp"), 16n, [sym("load"), sym("i16"), sym("wv"), 14n]],
                            [
                              sym("store"),
                              sym("i16"),
                              [sym("ptr+"), sym("dp"), sym("n")],
                              14n,
                              [
                                sym("load"),
                                sym("i16"),
                                [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("wv")], sym("n")]],
                                12n
                              ]
                            ]
                          ]
                        ],
                        [
                          sym("progn"),
                          [sym("store"), sym("i32"), sym("dp"), 16n, [sym("load"), sym("i32"), sym("wv"), 14n]],
                          [
                            sym("store"),
                            sym("i32"),
                            [sym("ptr+"), sym("dp"), sym("n")],
                            12n,
                            [
                              sym("load"),
                              sym("i32"),
                              [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("wv")], sym("n")]],
                              10n
                            ]
                          ]
                        ]
                      ],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("wv"), 14n]],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("ptr+"), sym("dp"), sym("n")],
                          8n,
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("wv")], sym("n")]], 6n]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), sym("n")]]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("wv"), 6n]],
                  [sym("off"), sym("i64"), 8n],
                  [sym("lim"), sym("i64"), [sym("-"), sym("n"), 8n]]
                ],
                [sym("store"), sym("i64"), sym("dp"), 16n, [sym("load"), sym("i64"), sym("wv"), 14n]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("ptr+"), sym("dp"), sym("n")],
                  8n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("wv")], sym("n")]], 6n]
                ],
                [
                  sym("while"),
                  [sym("u<"), sym("off"), sym("lim")],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("ptr+"), sym("dp"), sym("off")],
                    16n,
                    [
                      sym("load"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("wv")], sym("off")]],
                      14n
                    ]
                  ],
                  [sym("set!"), sym("off"), [sym("+"), sym("off"), 8n]]
                ],
                [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), [sym("+"), sym("lim"), 8n]]]
              ]
            ]
          ],
          [sym("set!"), sym("cv"), [sym("load"), sym("val"), sym("cv"), 15n]]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("dst"), 2n]]]
      ]
    ]
  ];
}

/** Core string and symbol routines rt_str_join_fill through rt_string_join_slow (part 5 of 9 of xa-air-rt-core-str-routines). */
// local
function xaAirRtCoreStrPart5(): unknown {
  return [[sym("routine"), "rt_str_join_fill", [[sym("dst"), sym("i64")], [sym("c"), sym("i64")], [sym("wsep"), sym("i64")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [
    sym("let"),
    [[sym("dw"), sym("i64"), sym("dst")]],
    [
      sym("while"),
      [sym("=="), 1n, 1n],
      [
        sym("let*"),
        [
          [
            sym("we"),
            sym("i64"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7n]]
          ],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("n"), 0n],
          [
            sym("if"),
            [sym("u<="), sym("n"), 16n],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("u<"), sym("n"), 8n],
                [
                  sym("if"),
                  [sym("u<"), sym("n"), 4n],
                  [
                    sym("if"),
                    [sym("u<"), sym("n"), 2n],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("dw")],
                      16n,
                      [sym("load"), sym("i8"), [sym("i64->ptr"), sym("we")], 14n]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i16"),
                        [sym("i64->ptr"), sym("dw")],
                        16n,
                        [sym("load"), sym("i16"), [sym("i64->ptr"), sym("we")], 14n]
                      ],
                      [
                        sym("store"),
                        sym("i16"),
                        [sym("i64->ptr"), [sym("+"), sym("dw"), sym("n")]],
                        14n,
                        [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("we"), sym("n")]], 12n]
                      ]
                    ]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i32"),
                      [sym("i64->ptr"), sym("dw")],
                      16n,
                      [sym("load"), sym("i32"), [sym("i64->ptr"), sym("we")], 14n]
                    ],
                    [
                      sym("store"),
                      sym("i32"),
                      [sym("i64->ptr"), [sym("+"), sym("dw"), sym("n")]],
                      12n,
                      [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("we"), sym("n")]], 10n]
                    ]
                  ]
                ],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("dw")],
                    16n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 14n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("dw"), sym("n")]],
                    8n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("we"), sym("n")]], 6n]
                  ]
                ]
              ],
              [sym("set!"), sym("dw"), [sym("+"), sym("dw"), sym("n")]]
            ],
            [
              sym("let"),
              [[sym("off"), sym("i64"), 8n], [sym("lim"), sym("i64"), [sym("-"), sym("n"), 8n]]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("dw")],
                16n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 14n]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("dw"), sym("n")]],
                8n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("we"), sym("n")]], 6n]
              ],
              [
                sym("while"),
                [sym("u<"), sym("off"), sym("lim")],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("dw"), sym("off")]],
                  16n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("we"), sym("off")]], 14n]
                ],
                [sym("set!"), sym("off"), [sym("+"), sym("off"), 8n]]
              ],
              [sym("set!"), sym("dw"), [sym("+"), sym("dw"), [sym("+"), sym("lim"), 8n]]]
            ]
          ]
        ]
      ],
      [
        sym("set!"),
        sym("c"),
        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15n]]
      ],
      [sym("if"), [sym("=="), sym("c"), 7n], [sym("break")]],
      [
        sym("let"),
        [[sym("sl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsep")], 6n]]],
        [
          sym("if"),
          [sym("u<="), sym("sl"), 16n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("u<"), sym("sl"), 8n],
              [
                sym("if"),
                [sym("u<"), sym("sl"), 4n],
                [
                  sym("if"),
                  [sym("u<"), sym("sl"), 2n],
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), sym("dw")],
                    16n,
                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wsep")], 14n]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i16"),
                      [sym("i64->ptr"), sym("dw")],
                      16n,
                      [sym("load"), sym("i16"), [sym("i64->ptr"), sym("wsep")], 14n]
                    ],
                    [
                      sym("store"),
                      sym("i16"),
                      [sym("i64->ptr"), [sym("+"), sym("dw"), sym("sl")]],
                      14n,
                      [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("wsep"), sym("sl")]], 12n]
                    ]
                  ]
                ],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("dw")],
                    16n,
                    [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wsep")], 14n]
                  ],
                  [
                    sym("store"),
                    sym("i32"),
                    [sym("i64->ptr"), [sym("+"), sym("dw"), sym("sl")]],
                    12n,
                    [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wsep"), sym("sl")]], 10n]
                  ]
                ]
              ],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("dw")],
                  16n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsep")], 14n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("dw"), sym("sl")]],
                  8n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wsep"), sym("sl")]], 6n]
                ]
              ]
            ],
            [sym("set!"), sym("dw"), [sym("+"), sym("dw"), sym("sl")]]
          ],
          [
            sym("let"),
            [[sym("off"), sym("i64"), 8n], [sym("lim"), sym("i64"), [sym("-"), sym("sl"), 8n]]],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("dw")],
              16n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsep")], 14n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("dw"), sym("sl")]],
              8n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wsep"), sym("sl")]], 6n]
            ],
            [
              sym("while"),
              [sym("u<"), sym("off"), sym("lim")],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("dw"), sym("off")]],
                16n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wsep"), sym("off")]], 14n]
              ],
              [sym("set!"), sym("off"), [sym("+"), sym("off"), 8n]]
            ],
            [sym("set!"), sym("dw"), [sym("+"), sym("dw"), [sym("+"), sym("lim"), 8n]]]
          ]
        ]
      ]
    ],
    [sym("ret"), [sym("i64->val"), [sym("or"), sym("dst"), 2n]]]
  ]], [
    sym("routine"),
    "rt_string_join_slow",
    [[sym("lst"), sym("val")], [sym("sep"), sym("val")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("wsep"), sym("i64"), [sym("val->i64"), sym("sep")]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("wsep"), 7n], 2n],
        [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
      ],
      [sym("call-void"), "rt_sb_charge", 1n],
      [
        sym("let"),
        [
          [sym("cur"), sym("val"), sym("lst")],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("cnt"), sym("i64"), 0n],
          [sym("sum"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [sym("if"), [sym("=="), sym("sb"), 2n], [sym("call-void"), "rt_sb_charge", 1n]],
          [
            sym("let*"),
            [
              [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]]],
              [sym("el"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
              [sym("we"), sym("i64"), [sym("val->i64"), sym("el")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("we"), 7n], 2n],
              [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [
                [
                  sym("elen"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("we"), 2n]], 8n]
                ]
              ],
              [sym("set!"), sym("sum"), [sym("+"), sym("sum"), sym("elen")]],
              [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
              [sym("set!"), sym("cur"), [sym("load"), sym("val"), sym("cp"), 16n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("val->i64"), sym("cur")], 7n],
          [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
        ],
        [sym("if"), [sym("=="), sym("cnt"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [
          sym("if"),
          [sym("=="), sym("cnt"), 1n],
          [
            sym("ret"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("lst")], 1n]], 8n]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("seplen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("sep")], 2n]], 8n]
            ],
            [
              sym("tot"),
              sym("i64"),
              [sym("+"), sym("sum"), [sym("*"), [sym("-"), sym("cnt"), 1n], sym("seplen")]]
            ]
          ],
          [sym("if"), [sym("=="), sym("tot"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
          [
            sym("if"),
            [sym("=="), sym("sb"), 2n],
            [
              sym("call-void"),
              "rt_sb_charge",
              [sym("shr"), [sym("if"), [sym("u>"), sym("tot"), 67108864n], 67108864n, sym("tot")], 6n]
            ]
          ],
          [
            sym("let"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot")]],
              [sym("dst_off"), sym("i64"), 0n],
              [sym("c2"), sym("val"), sym("lst")],
              [sym("fst"), sym("i64"), 1n]
            ],
            [
              sym("while"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("c2")], 7n], 1n],
              [
                sym("if"),
                [sym("=="), sym("fst"), 0n],
                [
                  sym("let*"),
                  [
                    [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("sep")], 2n]],
                    [sym("sl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]],
                    [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("sl"), 0n],
                    [
                      sym("memcpy"),
                      [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16n], sym("dst_off")]],
                      [sym("i64->ptr"), [sym("+"), sym("os"), 16n]],
                      sym("sl")
                    ]
                  ],
                  [sym("set!"), sym("dst_off"), [sym("+"), sym("dst_off"), sym("sl")]]
                ]
              ],
              [sym("set!"), sym("fst"), 0n],
              [
                sym("let*"),
                [
                  [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]]],
                  [sym("el"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
                  [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
                  [sym("oe"), sym("i64"), [sym("-"), [sym("val->i64"), sym("el")], 2n]],
                  [sym("el_len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oe")], 8n]],
                  [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("el_len"), 0n],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16n], sym("dst_off")]],
                    [sym("i64->ptr"), [sym("+"), sym("oe"), 16n]],
                    sym("el_len")
                  ]
                ],
                [sym("set!"), sym("dst_off"), [sym("+"), sym("dst_off"), sym("el_len")]],
                [sym("set!"), sym("c2"), sym("tl")]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ]];
}

/** Core string and symbol routines rt_b_substring through rt_str_fill_at (part 6 of 9 of xa-air-rt-core-str-routines). */
// local
function xaAirRtCoreStrPart6(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_substring",
      [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [
            sym("!="),
            [
              sym("and"),
              [
                sym("or"),
                [sym("xor"), [sym("val->i64"), sym("s")], 2n],
                [sym("or"), [sym("val->i64"), sym("start")], [sym("val->i64"), sym("end")]]
              ],
              7n
            ],
            0n
          ],
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]
        ],
        [sym("tailcall"), "rt_substring_slow", sym("s"), sym("start"), sym("end")]
      ],
      [
        sym("let*"),
        [
          [
            sym("slen"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 6n]
          ],
          [sym("si"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("start")], 3n]],
          [sym("ei"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("end")], 3n]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("si"), sym("slen")],
          [
            sym("if"),
            [sym("<"), sym("si"), 0n],
            [
              sym("progn"),
              [sym("set!"), sym("si"), [sym("+"), sym("si"), sym("slen")]],
              [sym("if"), [sym("<"), sym("si"), 0n], [sym("set!"), sym("si"), 0n]]
            ],
            [sym("set!"), sym("si"), sym("slen")]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), sym("ei"), sym("slen")],
          [
            sym("if"),
            [sym("<"), sym("ei"), 0n],
            [
              sym("progn"),
              [sym("set!"), sym("ei"), [sym("+"), sym("ei"), sym("slen")]],
              [sym("if"), [sym("<"), sym("ei"), 0n], [sym("set!"), sym("ei"), 0n]]
            ],
            [sym("set!"), sym("ei"), sym("slen")]
          ]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("-"), sym("ei"), sym("si")]]],
          [sym("if"), [sym("<="), sym("n"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
          [sym("if"), [sym("=="), sym("n"), sym("slen")], [sym("ret"), sym("s")]],
          [
            sym("let*"),
            [
              [sym("cur"), sym("i64"), [sym("hp-get")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), [sym("and"), [sym("+"), sym("n"), 24n], -8n]]],
              [sym("w"), sym("i64"), [sym("+"), [sym("val->i64"), sym("s")], sym("si")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u>"), sym("n"), 67108864n], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
              [sym("tailcall"), "rt_substring_slow", sym("s"), sym("start"), sym("end")]
            ],
            [sym("hp-set"), sym("nxt")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8n, 0n],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("cur")],
              0n,
              [sym("or"), [sym("shl"), [sym("-"), sym("nxt"), sym("cur")], 8n], 16n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("n")],
            [
              sym("if"),
              [sym("u<="), sym("n"), 16n],
              [
                sym("if"),
                [sym("u<"), sym("n"), 8n],
                [
                  sym("if"),
                  [sym("u<"), sym("n"), 4n],
                  [
                    sym("if"),
                    [sym("u<"), sym("n"), 2n],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("cur")],
                        16n,
                        [sym("load"), sym("i8"), [sym("i64->ptr"), sym("w")], 14n]
                      ],
                      [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i16"),
                        [sym("i64->ptr"), sym("cur")],
                        16n,
                        [sym("load"), sym("i16"), [sym("i64->ptr"), sym("w")], 14n]
                      ],
                      [
                        sym("store"),
                        sym("i16"),
                        [sym("i64->ptr"), [sym("+"), sym("cur"), sym("n")]],
                        14n,
                        [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("n")]], 12n]
                      ],
                      [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
                    ]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i32"),
                      [sym("i64->ptr"), sym("cur")],
                      16n,
                      [sym("load"), sym("i32"), [sym("i64->ptr"), sym("w")], 14n]
                    ],
                    [
                      sym("store"),
                      sym("i32"),
                      [sym("i64->ptr"), [sym("+"), sym("cur"), sym("n")]],
                      12n,
                      [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("n")]], 10n]
                    ],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
                  ]
                ],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("cur")],
                    16n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 14n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("cur"), sym("n")]],
                    8n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("n")]], 6n]
                  ],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
                ]
              ]
            ],
            [sym("tailcall"), "rt_str_fill_long", sym("cur"), sym("w"), sym("n")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_str_fill_long",
      [[sym("dst"), sym("i64")], [sym("w"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>="), sym("n"), 64n],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), sym("dst"), 16n]],
          [sym("i64->ptr"), [sym("+"), sym("w"), 14n]],
          sym("n")
        ],
        [
          sym("let"),
          [[sym("off"), sym("i64"), 8n], [sym("lim"), sym("i64"), [sym("-"), sym("n"), 8n]]],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("dst")],
            16n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 14n]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("dst"), sym("n")]],
            8n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("n")]], 6n]
          ],
          [
            sym("while"),
            [sym("u<"), sym("off"), sym("lim")],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("dst"), sym("off")]],
              16n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("off")]], 14n]
            ],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), 8n]]
          ]
        ]
      ],
      [sym("ret"), [sym("i64->val"), [sym("or"), sym("dst"), 2n]]]
    ],
    [
      sym("routine"),
      "rt_str_fill_at",
      [[sym("dst"), sym("i64")], [sym("d"), sym("i64")], [sym("w"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u<="), sym("n"), 16n],
        [
          sym("if"),
          [sym("u<"), sym("n"), 8n],
          [
            sym("if"),
            [sym("u<"), sym("n"), 4n],
            [
              sym("if"),
              [sym("u<"), sym("n"), 2n],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("d")],
                16n,
                [sym("load"), sym("i8"), [sym("i64->ptr"), sym("w")], 14n]
              ],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i16"),
                  [sym("i64->ptr"), sym("d")],
                  16n,
                  [sym("load"), sym("i16"), [sym("i64->ptr"), sym("w")], 14n]
                ],
                [
                  sym("store"),
                  sym("i16"),
                  [sym("i64->ptr"), [sym("+"), sym("d"), sym("n")]],
                  14n,
                  [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("n")]], 12n]
                ]
              ]
            ],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("d")],
                16n,
                [sym("load"), sym("i32"), [sym("i64->ptr"), sym("w")], 14n]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), [sym("+"), sym("d"), sym("n")]],
                12n,
                [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("n")]], 10n]
              ]
            ]
          ],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("d")],
              16n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 14n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("d"), sym("n")]],
              8n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("n")]], 6n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("u>="), sym("n"), 64n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("d"), 16n]],
            [sym("i64->ptr"), [sym("+"), sym("w"), 14n]],
            sym("n")
          ],
          [
            sym("let"),
            [[sym("off"), sym("i64"), 8n], [sym("lim"), sym("i64"), [sym("-"), sym("n"), 8n]]],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("d")],
              16n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 14n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("d"), sym("n")]],
              8n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("n")]], 6n]
            ],
            [
              sym("while"),
              [sym("u<"), sym("off"), sym("lim")],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("d"), sym("off")]],
                16n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("off")]], 14n]
              ],
              [sym("set!"), sym("off"), [sym("+"), sym("off"), 8n]]
            ]
          ]
        ]
      ],
      [sym("ret"), [sym("i64->val"), [sym("or"), sym("dst"), 2n]]]
    ]
  ];
}

/** Core string and symbol routines rt_substring_slow through rt_b_string_downcase (part 7 of 9 of xa-air-rt-core-str-routines). */
// local
function xaAirRtCoreStrPart7(): unknown {
  return [
    [
      sym("routine"),
      "rt_substring_slow",
      [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("w1"), sym("i64"), [sym("val->i64"), sym("start")]],
          [sym("w2"), sym("i64"), [sym("val->i64"), sym("end")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("w1"), 7n], 0n],
            [sym("!="), [sym("and"), sym("w2"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
            ],
            [sym("si"), sym("i64"), [sym("sar"), sym("w1"), 3n]],
            [sym("ei"), sym("i64"), [sym("sar"), sym("w2"), 3n]]
          ],
          [sym("if"), [sym("<"), sym("si"), 0n], [sym("set!"), sym("si"), [sym("+"), sym("si"), sym("slen")]]],
          [sym("if"), [sym("<"), sym("si"), 0n], [sym("set!"), sym("si"), 0n]],
          [sym("if"), [sym(">"), sym("si"), sym("slen")], [sym("set!"), sym("si"), sym("slen")]],
          [sym("if"), [sym("<"), sym("ei"), 0n], [sym("set!"), sym("ei"), [sym("+"), sym("ei"), sym("slen")]]],
          [sym("if"), [sym("<"), sym("ei"), 0n], [sym("set!"), sym("ei"), 0n]],
          [sym("if"), [sym(">"), sym("ei"), sym("slen")], [sym("set!"), sym("ei"), sym("slen")]],
          [
            sym("let"),
            [[sym("sub_len"), sym("i64"), [sym("-"), sym("ei"), sym("si")]]],
            [
              sym("if"),
              [sym("<="), sym("sub_len"), 0n],
              [sym("progn"), [sym("call-void"), "rt_sb_charge", 1n], [sym("ret"), [sym("data"), "rt_d_empty"]]]
            ],
            [sym("call-void"), "rt_sb_charge", [sym("+"), 1n, [sym("shr"), sym("sub_len"), 6n]]],
            [sym("if"), [sym("=="), sym("sub_len"), sym("slen")], [sym("ret"), sym("s")]],
            [
              sym("let*"),
              [
                [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("sub_len")]],
                [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
                [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]]
              ],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("os"), 16n], sym("si")]],
                sym("sub_len")
              ],
              [sym("ret"), sym("out")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_string_downcase_slow",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [
            sym("slen"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
          ]
        ],
        [sym("call-void"), "rt_sb_charge", [sym("+"), 1n, [sym("shr"), sym("slen"), 6n]]],
        [sym("if"), [sym("=="), sym("slen"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [
          sym("let"),
          [
            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("-"), sym("ws"), 2n], 16n]]],
            [sym("m80"), sym("i64"), -9187201950435737472n],
            [sym("c3f"), sym("i64"), 4557430888798830399n],
            [sym("c25"), sym("i64"), 2676586395008836901n],
            [sym("has_up"), sym("i64"), 0n],
            [sym("si"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<="), [sym("+"), sym("si"), 8n], sym("slen")],
            [
              sym("let"),
              [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), sym("si")]]],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("w"), sym("m80")], 0n],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [
                      sym("and"),
                      [sym("xor"), [sym("+"), sym("w"), sym("c3f")], [sym("+"), sym("w"), sym("c25")]],
                      sym("m80")
                    ],
                    0n
                  ],
                  [sym("progn"), [sym("set!"), sym("has_up"), 1n], [sym("break")]]
                ],
                [
                  sym("let"),
                  [[sym("e8"), sym("i64"), [sym("+"), sym("si"), 8n]], [sym("j"), sym("i64"), sym("si")]],
                  [
                    sym("while"),
                    [sym("<"), sym("j"), sym("e8")],
                    [
                      sym("let"),
                      [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("j")]]]],
                      [
                        sym("if"),
                        [sym("u<"), [sym("-"), sym("c"), 65n], 26n],
                        [sym("progn"), [sym("set!"), sym("has_up"), 1n], [sym("break")]]
                      ]
                    ],
                    [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                  ],
                  [sym("if"), [sym("!="), sym("has_up"), 0n], [sym("break")]]
                ]
              ]
            ],
            [sym("set!"), sym("si"), [sym("+"), sym("si"), 8n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("has_up"), 0n],
            [
              sym("while"),
              [sym("<"), sym("si"), sym("slen")],
              [
                sym("let"),
                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("si")]]]],
                [
                  sym("if"),
                  [sym("u<"), [sym("-"), sym("c"), 65n], 26n],
                  [sym("progn"), [sym("set!"), sym("has_up"), 1n], [sym("break")]]
                ]
              ],
              [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
            ]
          ],
          [sym("if"), [sym("=="), sym("has_up"), 0n], [sym("ret"), sym("s")]]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("slen")]],
            [sym("oo"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
            [sym("os"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n]],
            [sym("m80"), sym("i64"), -9187201950435737472n],
            [sym("c3f"), sym("i64"), 4557430888798830399n],
            [sym("c25"), sym("i64"), 2676586395008836901n],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<="), [sym("+"), sym("i"), 8n], sym("slen")],
            [
              sym("let"),
              [
                [
                  sym("w"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("os"), sym("i")]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("w"), sym("m80")], 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("up"),
                      sym("i64"),
                      [
                        sym("and"),
                        [sym("xor"), [sym("+"), sym("w"), sym("c3f")], [sym("+"), sym("w"), sym("c25")]],
                        sym("m80")
                      ]
                    ]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("oo"), sym("i")]],
                    0n,
                    [sym("or"), sym("w"), [sym("shr"), sym("up"), 2n]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("e8"), sym("i64"), [sym("+"), sym("i"), 8n]], [sym("j"), sym("i64"), sym("i")]],
                  [
                    sym("while"),
                    [sym("<"), sym("j"), sym("e8")],
                    [
                      sym("let"),
                      [
                        [
                          sym("c"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("os")], sym("j")]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("u<"), [sym("-"), sym("c"), 65n], 26n],
                        [sym("set!"), sym("c"), [sym("+"), sym("c"), 32n]]
                      ],
                      [
                        sym("store"),
                        sym("i8"),
                        [sym("i64->ptr"), sym("oo")],
                        sym("j"),
                        [sym("trunc"), sym("i8"), sym("c")]
                      ],
                      [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                    ]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 8n]]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("slen")],
            [
              sym("let"),
              [
                [
                  sym("c"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("os")], sym("i")]]
                ]
              ],
              [
                sym("if"),
                [sym("u<"), [sym("-"), sym("c"), 65n], 26n],
                [sym("set!"), sym("c"), [sym("+"), sym("c"), 32n]]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), sym("oo")],
                sym("i"),
                [sym("trunc"), sym("i8"), sym("c")]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_string_downcase",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("ws"), 7n], 2n], [sym("tailcall"), "rt_err_not_str_val"]],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("tailcall"), "rt_string_downcase_slow", sym("s")]
        ],
        [
          sym("let"),
          [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]],
          [sym("if"), [sym("=="), sym("slen"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
          [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14n]]], [sym("w"), sym("i64"), 0n]],
            [
              sym("if"),
              [sym("u<="), sym("slen"), 8n],
              [
                sym("set!"),
                sym("w"),
                [
                  sym("and"),
                  [sym("load"), sym("i64"), sym("sp"), 0n],
                  [sym("shr"), -1n, [sym("shl"), [sym("-"), 8n, sym("slen")], 3n]]
                ]
              ],
              [
                sym("let"),
                [[sym("si"), sym("i64"), 0n], [sym("lim"), sym("i64"), [sym("-"), sym("slen"), 8n]]],
                [
                  sym("while"),
                  [sym("u<"), sym("si"), sym("lim")],
                  [
                    sym("let*"),
                    [
                      [sym("cw"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), sym("si")]],
                      [sym("lo"), sym("i64"), [sym("and"), sym("cw"), 9187201950435737471n]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("!="),
                        [
                          sym("and"),
                          [
                            sym("and"),
                            [
                              sym("xor"),
                              [sym("+"), sym("lo"), 4557430888798830399n],
                              [sym("+"), sym("lo"), 2676586395008836901n]
                            ],
                            [sym("xor"), sym("cw"), -1n]
                          ],
                          -9187201950435737472n
                        ],
                        0n
                      ],
                      [sym("tailcall"), "rt_string_downcase_slow", sym("s")]
                    ]
                  ],
                  [sym("set!"), sym("si"), [sym("+"), sym("si"), 8n]]
                ],
                [sym("set!"), sym("w"), [sym("load"), sym("i64"), sym("sp"), sym("lim")]]
              ]
            ],
            [
              sym("let"),
              [[sym("lo"), sym("i64"), [sym("and"), sym("w"), 9187201950435737471n]]],
              [
                sym("if"),
                [
                  sym("!="),
                  [
                    sym("and"),
                    [
                      sym("and"),
                      [
                        sym("xor"),
                        [sym("+"), sym("lo"), 4557430888798830399n],
                        [sym("+"), sym("lo"), 2676586395008836901n]
                      ],
                      [sym("xor"), sym("w"), -1n]
                    ],
                    -9187201950435737472n
                  ],
                  0n
                ],
                [sym("tailcall"), "rt_string_downcase_slow", sym("s")]
              ]
            ],
            [sym("ret"), sym("s")]
          ]
        ]
      ]
    ]
  ];
}

/** Core string and symbol routines rt_b_string_ref through rt_b_str (part 8 of 9 of xa-air-rt-core-str-routines). */
// local
function xaAirRtCoreStrPart8(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_string_ref",
      [[sym("s"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("ws"), 2n]], 8n]
            ],
            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
          ],
          [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("slen")]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("i"), 0n], [sym(">="), sym("i"), sym("slen")]],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", 1n]],
              [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
              [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
              [
                sym("b"),
                sym("i8"),
                [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]], sym("i")]
              ]
            ],
            [sym("store"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]], 0n, sym("b")],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_char_code",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 2n], [sym("tailcall"), "rt_err_not_str_val"]],
        [
          sym("let"),
          [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 6n]]],
          [sym("if"), [sym("<="), sym("slen"), 0n], [sym("ret"), [sym("i64->val"), 0n]]],
          [
            sym("let"),
            [[sym("b"), sym("i8"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("w")], 14n]]],
            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("zext"), sym("i64"), sym("b")], 3n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_symbol_to_string",
      [[sym("sym"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("sym")]]],
        [
          sym("if"),
          [sym("=="), [sym("and"), [sym("-"), sym("w"), 3n], 7n], 0n],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("w")], 5n]]
        ],
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), [sym("data"), "rt_d_nil"]]],
        [
          sym("if"),
          [sym("=="), sym("w"), [sym("val->i64"), [sym("true")]]],
          [sym("ret"), [sym("data"), "rt_d_t"]]
        ],
        [sym("tailcall"), "rt_err_type_val"]
      ]
    ],
    [
      sym("routine"),
      "rt_b_string_to_symbol",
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
          sym("let*"),
          [
            [sym("os"), sym("i64"), [sym("-"), sym("ws"), 2n]],
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("slen"), 1n],
            [
              sym("let"),
              [
                [
                  sym("c0"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]], 0n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("c0"), 116n], [sym("=="), sym("c0"), 84n]],
                [
                  sym("let"),
                  [[sym("tv"), sym("i64"), [sym("val->i64"), [sym("true")]]]],
                  [sym("if"), [sym("!="), sym("tv"), 7n], [sym("ret"), [sym("i64->val"), sym("tv")]]]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("h"), sym("i64"), -3750763034362895579n], [sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("slen")],
              [
                sym("let"),
                [
                  [
                    sym("c"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]], sym("i")]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("c"), 65n], [sym("<="), sym("c"), 90n]],
                  [sym("set!"), sym("c"), [sym("+"), sym("c"), 32n]]
                ],
                [sym("set!"), sym("h"), [sym("*"), [sym("xor"), sym("h"), sym("c")], 1099511628211n]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ],
            [
              sym("let"),
              [[sym("cur"), sym("i64"), [sym("tc-load"), sym("weak-sym-head")]]],
              [
                sym("while"),
                [sym("!="), sym("cur"), 0n],
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n], sym("h")],
                  [
                    sym("let*"),
                    [
                      [sym("nv"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 8n]],
                      [sym("no"), sym("i64"), [sym("-"), [sym("val->i64"), sym("nv")], 2n]],
                      [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("no")], 8n]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("nl"), sym("slen")],
                      [
                        sym("let"),
                        [[sym("eq_p"), sym("i64"), 1n], [sym("k"), sym("i64"), 0n]],
                        [
                          sym("while"),
                          [sym("<"), sym("k"), sym("slen")],
                          [
                            sym("let"),
                            [
                              [
                                sym("c1"),
                                sym("i64"),
                                [
                                  sym("zext"),
                                  sym("i64"),
                                  [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]], sym("k")]
                                ]
                              ],
                              [
                                sym("c2"),
                                sym("i64"),
                                [
                                  sym("zext"),
                                  sym("i64"),
                                  [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("no"), 16n]], sym("k")]
                                ]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("and"), [sym(">="), sym("c1"), 65n], [sym("<="), sym("c1"), 90n]],
                              [sym("set!"), sym("c1"), [sym("+"), sym("c1"), 32n]]
                            ],
                            [
                              sym("if"),
                              [sym("!="), sym("c1"), sym("c2")],
                              [sym("progn"), [sym("set!"), sym("eq_p"), 0n], [sym("break")]]
                            ],
                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("eq_p"), 0n],
                          [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 3n]]]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("nm"), sym("val"), [sym("call"), "rt_b_string_downcase", sym("s")]],
                [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32n]],
                [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
                [sym("head"), sym("i64"), [sym("tc-load"), sym("weak-sym-head")]]
              ],
              [sym("store"), sym("i64"), sym("pp"), 0n, 8216n],
              [sym("store"), sym("val"), sym("pp"), 8n, sym("nm")],
              [sym("store"), sym("i64"), sym("pp"), 16n, sym("h")],
              [sym("store"), sym("i64"), sym("pp"), 24n, sym("head")],
              [sym("tc-store"), sym("weak-sym-head"), sym("p")],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 3n]]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_intern_buf",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("n")]]],
        [
          sym("if"),
          [sym(">"), sym("n"), 0n],
          [
            sym("let"),
            [[sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]]],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("os"), 16n]],
              [sym("i64->ptr"), sym("buf")],
              sym("n")
            ]
          ]
        ],
        [sym("tailcall"), "rt_b_string_to_symbol", sym("s")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sym",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), [sym("val->i64"), sym("x")], 7n]]],
        [sym("if"), [sym("=="), sym("tg"), 3n], [sym("ret"), sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("tailcall"), "rt_b_string_to_symbol", sym("x")]],
        [sym("call-void"), "rt_err_user"],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_str",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("ret"), sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 0n], [sym("tailcall"), "rt_b_number_to_string", sym("x")]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 3n], [sym("=="), sym("w"), 7n]],
          [sym("tailcall"), "rt_b_symbol_to_string", sym("x")]
        ],
        [sym("tailcall"), "rt_b_format_sexp", sym("x")]
      ]
    ]
  ];
}

/** Core string and symbol routines rt_b_number_to_string through rt_b_int (part 9 of 9 of xa-air-rt-core-str-routines). */
// local
function xaAirRtCoreStrPart9(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_number_to_string",
      [[sym("n"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("n")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("x"), sym("i64"), [sym("sar"), sym("w"), 3n]],
            [sym("neg"), sym("i64"), [sym("if"), [sym("<"), sym("x"), 0n], 1n, 0n]],
            [sym("u"), sym("i64"), [sym("if"), [sym("<"), sym("x"), 0n], [sym("-"), 0n, sym("x")], sym("x")]],
            [sym("tmp"), sym("i64"), sym("u")],
            [sym("nd"), sym("i64"), 1n]
          ],
          [
            sym("while"),
            [sym("u>="), sym("tmp"), 10n],
            [sym("set!"), sym("nd"), [sym("+"), sym("nd"), 1n]],
            [sym("set!"), sym("tmp"), [sym("udiv"), sym("tmp"), 10n]]
          ],
          [
            sym("let*"),
            [
              [sym("tot"), sym("i64"), [sym("+"), sym("nd"), sym("neg")]],
              [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot")]],
              [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
              [sym("idx"), sym("i64"), [sym("-"), sym("tot"), 1n]]
            ],
            [
              sym("while"),
              [sym("u>="), sym("u"), 10n],
              [
                sym("let"),
                [[sym("d"), sym("i64"), [sym("+"), [sym("urem"), sym("u"), 10n], 48n]]],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                  sym("idx"),
                  [sym("trunc"), sym("i8"), sym("d")]
                ],
                [sym("set!"), sym("u"), [sym("udiv"), sym("u"), 10n]],
                [sym("set!"), sym("idx"), [sym("-"), sym("idx"), 1n]]
              ]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
              sym("idx"),
              [sym("trunc"), sym("i8"), [sym("+"), sym("u"), 48n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("neg"), 0n],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                0n,
                [sym("trunc"), sym("i8"), 45n]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_string_to_number",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("os"), sym("i64"), [sym("-"), sym("ws"), 2n]],
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]],
            [sym("i"), sym("i64"), 0n],
            [sym("sign"), sym("i64"), 1n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("slen")],
            [
              sym("let"),
              [
                [
                  sym("c"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]], sym("i")]
                  ]
                ]
              ],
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
              [
                [
                  sym("c"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]], sym("i")]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("c"), 45n],
                [sym("progn"), [sym("set!"), sym("sign"), -1n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]],
                [sym("if"), [sym("=="), sym("c"), 43n], [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("acc"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("slen")],
              [
                sym("let"),
                [
                  [
                    sym("d"),
                    sym("i64"),
                    [
                      sym("-"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]], sym("i")]
                      ],
                      48n
                    ]
                  ]
                ],
                [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
                [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10n], sym("d")]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("*"), sym("acc"), sym("sign")], 3n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_int",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), [sym("val->i64"), sym("x")], 7n]]],
        [sym("if"), [sym("=="), sym("tg"), 0n], [sym("ret"), sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("tailcall"), "rt_b_string_to_number", sym("x")]],
        [sym("call-void"), "rt_err_not_num"],
        [sym("ret"), [null]]
      ]
    ]
  ];
}

/** Returns M4a core string allocation, indexing, concatenation, downcasing, symbol interning, and number/string conversions. */
export function xaAirRtCoreStrRoutines(): unknown {
  const __th_1 = xaAirRtCoreStrPart9();
  const __th_2 = xaAppendFast(xaAirRtCoreStrPart8(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtCoreStrPart7(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtCoreStrPart6(), __th_3);
  const __th_5 = xaAppendFast(xaAirRtCoreStrPart5(), __th_4);
  const __th_6 = xaAppendFast(xaAirRtCoreStrPart4(), __th_5);
  const __th_7 = xaAppendFast(xaAirRtCoreStrPart3(), __th_6);
  const __th_8 = xaAppendFast(xaAirRtCoreStrPart2(), __th_7);
  return xaAppendFast(xaAirRtCoreStrPart1(), __th_8);
}

/** Core vector, formatting and printing routines rt_vec_slow through rt_vec_ref_raw (part 1 of 5 of xa-air-rt-core-vec-io-routines). */
// local
function xaAirRtCoreVecIoPart1(): unknown {
  return [
    [
      sym("routine"),
      "rt_vec_slow",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), sym("argc"), 33554432n],
        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]],
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("argc"), 3n]]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("argc")],
        [
          sym("if"),
          [sym(">"), sym("argc"), 0n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
            [sym("i64->ptr"), sym("av")],
            [sym("shl"), sym("argc"), 3n]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_vec",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), sym("argc"), 33554432n],
        [sym("tailcall"), "rt_vec_slow", sym("argc"), sym("argv")]
      ],
      [
        sym("let*"),
        [
          [sym("bytes"), sym("i64"), [sym("shl"), sym("argc"), 3n]],
          [sym("totb"), sym("i64"), [sym("+"), 16n, sym("bytes")]],
          [sym("cur"), sym("i64"), [sym("hp-get")]],
          [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("nxt"), [sym("hl-get")]],
          [sym("tailcall"), "rt_vec_slow", sym("argc"), sym("argv")]
        ],
        [sym("hp-set"), sym("nxt")],
        [
          sym("let"),
          [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
          [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
          [sym("store"), sym("i64"), sym("pp"), 8n, sym("argc")],
          [
            sym("if"),
            [sym("u>="), sym("bytes"), 32n],
            [
              sym("let"),
              [
                [sym("dp"), sym("ptr"), [sym("ptr+"), sym("pp"), 16n]],
                [sym("sp"), sym("ptr"), sym("argv")],
                [sym("end32"), sym("i64"), [sym("-"), sym("nxt"), 32n]]
              ],
              [
                sym("while"),
                [sym("u<"), [sym("ptr->i64"), sym("dp")], sym("end32")],
                [sym("store"), sym("val"), sym("dp"), 0n, [sym("load"), sym("val"), sym("sp"), 0n]],
                [sym("store"), sym("val"), sym("dp"), 8n, [sym("load"), sym("val"), sym("sp"), 8n]],
                [sym("store"), sym("val"), sym("dp"), 16n, [sym("load"), sym("val"), sym("sp"), 16n]],
                [sym("store"), sym("val"), sym("dp"), 24n, [sym("load"), sym("val"), sym("sp"), 24n]],
                [sym("set!"), sym("dp"), [sym("ptr+"), sym("dp"), 32n]],
                [sym("set!"), sym("sp"), [sym("ptr+"), sym("sp"), 32n]]
              ],
              [
                sym("let"),
                [
                  [sym("ts"), sym("ptr"), [sym("ptr+"), sym("argv"), [sym("-"), sym("bytes"), 32n]]],
                  [sym("td"), sym("ptr"), [sym("i64->ptr"), sym("end32")]]
                ],
                [sym("store"), sym("val"), sym("td"), 0n, [sym("load"), sym("val"), sym("ts"), 0n]],
                [sym("store"), sym("val"), sym("td"), 8n, [sym("load"), sym("val"), sym("ts"), 8n]],
                [sym("store"), sym("val"), sym("td"), 16n, [sym("load"), sym("val"), sym("ts"), 16n]],
                [sym("store"), sym("val"), sym("td"), 24n, [sym("load"), sym("val"), sym("ts"), 24n]]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("bytes"), 0n],
              [
                sym("progn"),
                [sym("store"), sym("val"), sym("pp"), 16n, [sym("load"), sym("val"), sym("argv"), 0n]],
                [
                  sym("if"),
                  [sym("u>="), sym("bytes"), 16n],
                  [
                    sym("progn"),
                    [sym("store"), sym("val"), sym("pp"), 24n, [sym("load"), sym("val"), sym("argv"), 8n]],
                    [
                      sym("if"),
                      [sym("=="), sym("bytes"), 24n],
                      [sym("store"), sym("val"), sym("pp"), 32n, [sym("load"), sym("val"), sym("argv"), 16n]]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_vec_len",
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
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n]],
            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
            [sym("ret"), [sym("fix-word"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n]]]
          ],
          [
            sym("if"),
            [sym("!="), sym("sub"), 104n],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("ret"),
            [
              sym("fix-word"),
              [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n], 3n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_f64_box",
      [[sym("x"), sym("f64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 16n]]],
        [
          sym("if"),
          [sym("u<="), sym("nxt"), [sym("hl-get")]],
          [
            sym("progn"),
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, 4312n],
              [sym("store"), sym("f64"), sym("pp"), 8n, sym("x")],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
            ]
          ],
          [sym("tailcall"), "rt_f64_box_slow", sym("x")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_f64_box_slow",
      [[sym("x"), sym("f64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("bits"), sym("i64"), [sym("f64->bits"), sym("x")]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16n]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
        ],
        [sym("store"), sym("i64"), sym("pp"), 0n, 4312n],
        [sym("store"), sym("i64"), sym("pp"), 8n, sym("bits")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_vec_ref",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
          [
            sym("progn"),
            [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_vref"], sym("wv")],
            [sym("ret"), [null]]
          ]
        ],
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
            [sym("=="), sym("sub"), 120n],
            [sym("tailcall"), "rt_vec_ref_raw", sym("v"), sym("idx"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 152n],
            [sym("tailcall"), "rt_vec_ref_raw", sym("v"), sym("idx"), 1n]
          ],
          [
            sym("if"),
            [sym("!="), sym("sub"), 104n],
            [
              sym("progn"),
              [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_vref"], sym("wv")],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 8n]],
              [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
            ],
            [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("i"), 0n], [sym(">="), sym("i"), sym("n")]],
              [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
            ],
            [
              sym("ret"),
              [sym("loadx"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], sym("i"), 8n, 16n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_vec_ref_raw",
      [[sym("col"), sym("val")], [sym("idx"), sym("val")], [sym("is_i64"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("oc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("col")], 5n]],
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oc")], 0n]],
          [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n], 3n]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]],
          [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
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
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("oc")], 8n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("is_i64"), 0n],
          [
            sym("tailcall"),
            "rt_i64_to_val",
            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8n, 8n]
          ],
          [
            sym("tailcall"),
            "rt_f64_box",
            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8n, 8n]
          ]
        ]
      ]
    ]
  ];
}

/** Core vector, formatting and printing routines rt_try_unbox_i64 through rt_b_at (part 2 of 5 of xa-air-rt-core-vec-io-routines). */
// local
function xaAirRtCoreVecIoPart2(): unknown {
  return [
    [
      sym("routine"),
      "rt_try_unbox_i64",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
          [sym("tag"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [sym("if"), [sym("=="), sym("tag"), 0n], [sym("ret"), [sym("sar"), sym("w"), 3n], 1n]],
        [sym("if"), [sym("!="), sym("tag"), 6n], [sym("ret"), 0n, 0n]],
        [
          sym("let*"),
          [
            [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 6n]]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("p"), 16n]]
          ],
          [sym("if"), [sym("u>"), sym("n"), 2n], [sym("ret"), 0n, 0n]],
          [
            sym("let"),
            [
              [
                sym("mag"),
                sym("i64"),
                [
                  sym("if"),
                  [sym(">"), sym("n"), 0n],
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 24n]],
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("n"), 2n],
              [
                sym("set!"),
                sym("mag"),
                [
                  sym("or"),
                  sym("mag"),
                  [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("p"), 28n]], 32n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), [sym("load"), sym("i64"), sym("p"), 8n], 0n],
              [
                sym("progn"),
                [sym("if"), [sym("u>"), sym("mag"), -9223372036854775808n], [sym("ret"), 0n, 0n]],
                [sym("ret"), [sym("-"), 0n, sym("mag")], 1n]
              ]
            ],
            [sym("if"), [sym("<"), sym("mag"), 0n], [sym("ret"), 0n, 0n]],
            [sym("ret"), sym("mag"), 1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_vec_set_raw",
      [
        [sym("v"), sym("val")],
        [sym("idx"), sym("val")],
        [sym("replacement"), sym("val")],
        [sym("sub"), sym("i64")]
      ],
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
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]], 0n],
              8n
            ]
          ],
          [sym("n"), sym("i64"), [sym("shr"), [sym("-"), sym("totb"), 8n], 3n]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]],
          [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]],
          [sym("raw_bits"), sym("i64"), 0n],
          [sym("raw_ok"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
        [
          sym("if"),
          [sym("or"), [sym("<"), sym("i"), 0n], [sym(">="), sym("i"), sym("n")]],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym(">"), sym("i"), 0n],
          [
            sym("if"),
            [sym("=="), sym("sub"), 152n],
            [
              sym("let-mv"),
              [[sym("bits"), sym("i64")], [sym("ok"), sym("i64")]],
              [sym("call"), "rt_try_unbox_i64", sym("replacement")],
              [sym("set!"), sym("raw_bits"), sym("bits")],
              [sym("set!"), sym("raw_ok"), sym("ok")]
            ],
            [
              sym("let"),
              [[sym("w"), sym("i64"), [sym("val->i64"), sym("replacement")]]],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("w"), 7n], 5n],
                [
                  sym("let"),
                  [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), [sym("load"), sym("i64"), sym("p"), 0n], 248n], 216n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("raw_bits"), [sym("load"), sym("i64"), sym("p"), 8n]],
                      [sym("set!"), sym("raw_ok"), 1n]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("raw_ok"), 0n],
          [
            sym("let*"),
            [
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
              [sym("src"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]]
            ],
            [sym("memcpy"), [sym("i64->ptr"), sym("p")], sym("src"), sym("totb")],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("p")],
              0n,
              [sym("or"), [sym("shl"), sym("totb"), 8n], sym("sub")]
            ],
            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 8n, sym("raw_bits")],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
          ]
        ],
        [
          sym("let"),
          [[sym("rev"), sym("val"), [null]], [sym("j"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("j"), sym("n")],
            [
              sym("let"),
              [
                [
                  sym("el"),
                  sym("val"),
                  [
                    sym("if"),
                    [sym("=="), sym("j"), sym("i")],
                    sym("replacement"),
                    [
                      sym("call"),
                      "rt_vec_ref_raw",
                      sym("v"),
                      [sym("fix-word"), [sym("shl"), sym("j"), 3n]],
                      [sym("if"), [sym("=="), sym("sub"), 152n], 1n, 0n]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("rev"), [sym("call"), "rt_b_cons", sym("el"), sym("rev")]]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
          ],
          [
            sym("let*"),
            [
              [sym("size"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("n"), 8n]]],
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("size")]],
              [sym("cur"), sym("val"), sym("rev")],
              [sym("j2"), sym("i64"), [sym("-"), sym("n"), 1n]]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("p")],
              0n,
              [sym("or"), [sym("shl"), sym("size"), 8n], 104n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n, sym("n")],
            [
              sym("while"),
              [sym(">="), sym("j2"), 0n],
              [
                sym("let"),
                [[sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]]]],
                [
                  sym("storex"),
                  sym("val"),
                  [sym("i64->ptr"), sym("p")],
                  sym("j2"),
                  8n,
                  16n,
                  [sym("load"), sym("val"), sym("cp"), 8n]
                ],
                [sym("set!"), sym("cur"), [sym("load"), sym("val"), sym("cp"), 16n]]
              ],
              [sym("set!"), sym("j2"), [sym("-"), sym("j2"), 1n]]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
          [
            sym("progn"),
            [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_vset"], sym("wv")],
            [sym("ret"), [null]]
          ]
        ],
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
            [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
            [sym("tailcall"), "rt_vec_set_raw", sym("v"), sym("idx"), sym("val_v"), sym("sub")]
          ],
          [
            sym("if"),
            [sym("!="), sym("sub"), 104n],
            [
              sym("progn"),
              [sym("call-void"), "rt_err_expects", [sym("data"), "rt_d_ef_vset"], sym("wv")],
              [sym("ret"), [null]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
        ],
        [
          sym("let*"),
          [
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wv"), 5n]], 8n]],
            [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
          ],
          [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("i"), 0n], [sym(">="), sym("i"), sym("n")]],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("n"), 8n]]],
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
              [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
            ],
            [sym("memcpy"), [sym("i64->ptr"), sym("p")], [sym("i64->ptr"), sym("ov")], sym("totb")],
            [sym("storex"), sym("val"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 16n, sym("val_v")],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_len",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), [sym("i64->val"), 0n]]],
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("tailcall"), "rt_b_string_length", sym("v")]],
        [sym("if"), [sym("=="), sym("tg"), 1n], [sym("tailcall"), "rt_b_length", sym("v")]],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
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
                [sym("=="), sym("sub"), 120n],
                [sym("=="), sym("sub"), 152n]
              ],
              [sym("tailcall"), "rt_b_vec_len", sym("v")]
            ]
          ]
        ],
        [sym("call-void"), "rt_err_len_type", sym("v")],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_at",
      [[sym("col"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("col")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 2n],
          [sym("tailcall"), "rt_b_char_code_at", sym("col"), sym("idx")]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 1n], [sym("=="), sym("w"), 7n]],
          [sym("tailcall"), "rt_b_nth", sym("idx"), sym("col")]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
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
                [sym("=="), sym("sub"), 120n],
                [sym("=="), sym("sub"), 152n]
              ],
              [sym("tailcall"), "rt_b_vec_ref", sym("col"), sym("idx")]
            ]
          ]
        ],
        [sym("call-void"), "rt_err_user"],
        [sym("ret"), [null]]
      ]
    ]
  ];
}

/** Core vector, formatting and printing routines rt_b_put through rt_b_print_err (part 3 of 5 of xa-air-rt-core-vec-io-routines). */
// local
function xaAirRtCoreVecIoPart3(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_put",
      [[sym("col"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("col")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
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
                [sym("=="), sym("sub"), 120n],
                [sym("=="), sym("sub"), 152n]
              ],
              [sym("tailcall"), "rt_b_vec_set", sym("col"), sym("k"), sym("v")]
            ]
          ]
        ],
        [sym("call-void"), "rt_err_not_vec"],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_quote_str",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("os0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os0")], 8n]],
          [sym("extra"), sym("i64"), 2n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("slen")],
          [
            sym("let"),
            [
              [
                sym("c"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("os0"), 16n]], sym("i")]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("c"), 34n], [sym("=="), sym("c"), 92n]],
              [sym("set!"), sym("extra"), [sym("+"), sym("extra"), 1n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("slen"), sym("extra")]]],
            [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
            [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
            [sym("wp"), sym("i64"), 1n],
            [sym("j"), sym("i64"), 0n]
          ],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
            0n,
            [sym("trunc"), sym("i8"), 34n]
          ],
          [
            sym("while"),
            [sym("<"), sym("j"), sym("slen")],
            [
              sym("let"),
              [
                [
                  sym("c"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("os"), 16n]], sym("j")]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("c"), 34n], [sym("=="), sym("c"), 92n]],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i8"),
                    [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                    sym("wp"),
                    [sym("trunc"), sym("i8"), 92n]
                  ],
                  [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1n]]
                ]
              ],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                sym("wp"),
                [sym("trunc"), sym("i8"), sym("c")]
              ],
              [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1n]],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ]
          ],
          [
            sym("store"),
            sym("i8"),
            [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
            sym("wp"),
            [sym("trunc"), sym("i8"), 34n]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_format_sexp",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("x")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), [sym("data"), "rt_d_nil"]]],
        [
          sym("if"),
          [sym("=="), sym("w"), [sym("val->i64"), [sym("true")]]],
          [sym("ret"), [sym("data"), "rt_d_t"]]
        ],
        [sym("if"), [sym("=="), sym("tg"), 0n], [sym("tailcall"), "rt_b_number_to_string", sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("tailcall"), "rt_quote_str", sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 3n], [sym("tailcall"), "rt_b_symbol_to_string", sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 4n], [sym("ret"), [sym("data"), "rt_d_clo_str"]]],
        [sym("if"), [sym("=="), sym("tg"), 6n], [sym("ret"), [sym("data"), "rt_d_big_str"]]],
        [
          sym("if"),
          [sym("=="), sym("tg"), 1n],
          [
            sym("let*"),
            [
              [sym("hd"), sym("val"), [sym("call"), "rt_b_car", sym("x")]],
              [sym("hs"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("hd")]],
              [sym("acc"), sym("val"), [sym("call"), "rt_str_append2", [sym("data"), "rt_d_lparen"], sym("hs")]],
              [sym("cur"), sym("val"), [sym("call"), "rt_b_cdr", sym("x")]]
            ],
            [
              sym("while"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
              [
                sym("let*"),
                [
                  [sym("eh"), sym("val"), [sym("call"), "rt_b_car", sym("cur")]],
                  [sym("es"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("eh")]],
                  [sym("sp"), sym("val"), [sym("call"), "rt_str_append2", sym("acc"), [sym("data"), "rt_d_sp"]]]
                ],
                [sym("set!"), sym("acc"), [sym("call"), "rt_str_append2", sym("sp"), sym("es")]],
                [sym("set!"), sym("cur"), [sym("call"), "rt_b_cdr", sym("cur")]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("val->i64"), sym("cur")], 7n],
              [
                sym("let*"),
                [
                  [sym("ds"), sym("val"), [sym("call"), "rt_str_append2", sym("acc"), [sym("data"), "rt_d_dot"]]],
                  [sym("ts"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("cur")]]
                ],
                [sym("set!"), sym("acc"), [sym("call"), "rt_str_append2", sym("ds"), sym("ts")]]
              ]
            ],
            [sym("tailcall"), "rt_str_append2", sym("acc"), [sym("data"), "rt_d_rparen"]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("let"),
            [
              [
                sym("sub"),
                sym("i64"),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 248n]
              ]
            ],
            [sym("if"), [sym("=="), sym("sub"), 216n], [sym("ret"), [sym("data"), "rt_d_f64_str"]]],
            [
              sym("if"),
              [sym("=="), sym("sub"), 104n],
              [
                sym("let"),
                [
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]],
                  [sym("acc"), sym("val"), [sym("data"), "rt_d_vec_open"]],
                  [sym("i"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("n")],
                  [
                    sym("if"),
                    [sym(">"), sym("i"), 0n],
                    [sym("set!"), sym("acc"), [sym("call"), "rt_str_append2", sym("acc"), [sym("data"), "rt_d_sp"]]]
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
                          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 5n]],
                          sym("i"),
                          8n,
                          16n
                        ]
                      ],
                      [sym("es"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("el")]]
                    ],
                    [sym("set!"), sym("acc"), [sym("call"), "rt_str_append2", sym("acc"), sym("es")]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ]
                ],
                [sym("tailcall"), "rt_str_append2", sym("acc"), [sym("data"), "rt_d_rparen"]]
              ]
            ]
          ]
        ],
        [sym("ret"), [sym("data"), "rt_d_obj_str"]]
      ]
    ],
    [
      sym("routine"),
      "rt_print_fd",
      [[sym("fd"), sym("i64")], [sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]],
          [sym("last"), sym("val"), [null]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 1n], 0n]
          ],
          [sym("call-void"), "rt_sb_cap_err"]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("if"),
            [sym(">"), sym("i"), 0n],
            [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_sp"]]
          ],
          [
            sym("let"),
            [[sym("arg"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i"), 8n, 0n]]],
            [sym("set!"), sym("last"), sym("arg")],
            [
              sym("if"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("arg")], 7n], 2n],
              [sym("call-void"), "rt_write_cstr", sym("fd"), sym("arg")],
              [
                sym("let"),
                [[sym("s"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("arg")]]],
                [sym("call-void"), "rt_write_cstr", sym("fd"), sym("s")]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_nl"]],
        [sym("ret"), sym("last")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_print",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_print_fd", 1n, sym("argc"), sym("argv")]
    ],
    [
      sym("routine"),
      "rt_b_print_err",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("tailcall"), "rt_print_fd", 2n, sym("argc"), sym("argv")]
    ],
    [
      sym("routine"),
      "rt_b_print_str",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 1n], 0n]
        ],
        [sym("call-void"), "rt_sb_cap_err"]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("s")], 7n], 2n],
        [sym("call-void"), "rt_err_type"]
      ],
      [sym("call-void"), "rt_write_cstr", 1n, sym("s")],
      [sym("call-void"), "rt_write_cstr", 1n, [sym("data"), "rt_d_nl"]],
      [sym("ret"), sym("s")]
    ],
    [
      sym("routine"),
      "rt_b_print_err_str",
      [[sym("s"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("=="), [sym("and"), [sym("tc-load"), sym("caps-mask")], 1n], 0n]
        ],
        [sym("call-void"), "rt_sb_cap_err"]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("s")], 7n], 2n],
        [sym("call-void"), "rt_err_type"]
      ],
      [sym("call-void"), "rt_write_cstr", 2n, sym("s")],
      [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_nl"]],
      [sym("ret"), sym("s")]
    ]
  ];
}

/** Core vector, formatting and printing routines rt_b_error through rt_prof_write_u00xx (part 4 of 5 of xa-air-rt-core-vec-io-routines). */
// local
function xaAirRtCoreVecIoPart4(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_error",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [
        sym("let"),
        [[sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]], [sym("i"), sym("i64"), 0n]],
        [sym("call-void"), "rt_restore_heap_regs"],
        [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_err_pfx"]],
        [
          sym("if"),
          [sym("<="), sym("argc"), 0n],
          [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_msg_error"]]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("if"),
            [sym(">"), sym("i"), 0n],
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_sp"]]
          ],
          [
            sym("let"),
            [[sym("arg"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i"), 8n, 0n]]],
            [
              sym("if"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("arg")], 7n], 2n],
              [sym("call-void"), "rt_write_cstr", 2n, sym("arg")],
              [
                sym("let"),
                [[sym("s"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("arg")]]],
                [sym("call-void"), "rt_write_cstr", 2n, sym("s")]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_nl"]],
        [sym("call-void"), "rt_print_backtrace"],
        [sym("sys-void"), sym("exit_group"), 1n],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_time_ns",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("ts"), sym("ptr"), [sym("alloca"), 16n]]],
        [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
        [sym("store"), sym("i64"), sym("ts"), 8n, 0n],
        [
          sym("let*"),
          [
            [sym("_rc"), sym("i64"), [sym("sys"), sym("clock_gettime"), 1n, [sym("ptr->i64"), sym("ts")]]],
            [sym("sec"), sym("i64"), [sym("load"), sym("i64"), sym("ts"), 0n]],
            [sym("nsec"), sym("i64"), [sym("load"), sym("i64"), sym("ts"), 8n]],
            [sym("tot"), sym("i64"), [sym("+"), [sym("*"), sym("sec"), 1000000000n], sym("nsec")]]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("tot"), 3n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sys_wall_seconds",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("ts"), sym("ptr"), [sym("alloca"), 16n]]],
        [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
        [sym("store"), sym("i64"), sym("ts"), 8n, 0n],
        [
          sym("let"),
          [[sym("rc"), sym("i64"), [sym("sys"), sym("clock_gettime"), 0n, [sym("ptr->i64"), sym("ts")]]]],
          [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), [sym("fix-word"), -8n]]],
          [
            sym("let"),
            [[sym("sec"), sym("i64"), [sym("load"), sym("i64"), sym("ts"), 0n]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">="), sym("sec"), 0n],
                [sym("=="), [sym("sar"), [sym("shl"), sym("sec"), 3n], 3n], sym("sec")]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("sec"), 3n]]]
            ],
            [sym("ret"), [sym("fix-word"), -8n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_prof_write_u64",
      [[sym("fd"), sym("i64")], [sym("v"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("buf"), sym("ptr"), [sym("alloca"), 24n]],
          [sym("pos"), sym("i64"), 24n],
          [sym("u"), sym("i64"), sym("v")]
        ],
        [
          sym("if"),
          [sym("=="), sym("u"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("pos"), 23n],
            [sym("store"), sym("i8"), sym("buf"), 23n, [sym("trunc"), sym("i8"), 48n]]
          ],
          [
            sym("while"),
            [sym("!="), sym("u"), 0n],
            [sym("set!"), sym("pos"), [sym("-"), sym("pos"), 1n]],
            [
              sym("store"),
              sym("i8"),
              sym("buf"),
              sym("pos"),
              [sym("trunc"), sym("i8"), [sym("+"), [sym("urem"), sym("u"), 10n], 48n]]
            ],
            [sym("set!"), sym("u"), [sym("udiv"), sym("u"), 10n]]
          ]
        ],
        [
          sym("call-void"),
          "rt_write_all",
          sym("fd"),
          [sym("+"), [sym("ptr->i64"), sym("buf")], sym("pos")],
          [sym("-"), 24n, sym("pos")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_prof_write_cstr_raw",
      [[sym("fd"), sym("i64")], [sym("cstr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("cstr"), 0n], [sym("ret")]],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("i64->ptr"), sym("cstr")]], [sym("n"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("!="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("n")]], 0n],
          [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
        ],
        [
          sym("if"),
          [sym(">"), sym("n"), 0n],
          [sym("call-void"), "rt_write_all", sym("fd"), sym("cstr"), sym("n")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_prof_utf8_len",
      [[sym("p"), sym("ptr")], [sym("i"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("and"), [sym(">="), sym("b"), 194n], [sym("<="), sym("b"), 223n]],
        [
          sym("let"),
          [
            [
              sym("b1"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), [sym("+"), sym("i"), 1n]]]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym(">="), sym("b1"), 128n], [sym("<="), sym("b1"), 191n]],
            [sym("ret"), 2n],
            [sym("ret"), 0n]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("and"), [sym(">="), sym("b"), 224n], [sym("<="), sym("b"), 239n]],
        [
          sym("let"),
          [
            [
              sym("b1"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), [sym("+"), sym("i"), 1n]]]
            ]
          ],
          [sym("if"), [sym("=="), sym("b1"), 0n], [sym("ret"), 0n]],
          [
            sym("let"),
            [
              [
                sym("b2"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), [sym("+"), sym("i"), 2n]]]
              ]
            ],
            [sym("if"), [sym("or"), [sym("<"), sym("b2"), 128n], [sym(">"), sym("b2"), 191n]], [sym("ret"), 0n]],
            [
              sym("if"),
              [sym("=="), sym("b"), 224n],
              [
                sym("if"),
                [sym("and"), [sym(">="), sym("b1"), 160n], [sym("<="), sym("b1"), 191n]],
                [sym("ret"), 3n],
                [sym("ret"), 0n]
              ],
              [
                sym("if"),
                [sym("=="), sym("b"), 237n],
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("b1"), 128n], [sym("<="), sym("b1"), 159n]],
                  [sym("ret"), 3n],
                  [sym("ret"), 0n]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("b1"), 128n], [sym("<="), sym("b1"), 191n]],
                  [sym("ret"), 3n],
                  [sym("ret"), 0n]
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("and"), [sym(">="), sym("b"), 240n], [sym("<="), sym("b"), 244n]],
        [
          sym("let"),
          [
            [
              sym("b1"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), [sym("+"), sym("i"), 1n]]]
            ]
          ],
          [sym("if"), [sym("=="), sym("b1"), 0n], [sym("ret"), 0n]],
          [
            sym("let"),
            [
              [
                sym("b2"),
                sym("i64"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), [sym("+"), sym("i"), 2n]]]
              ]
            ],
            [sym("if"), [sym("or"), [sym("<"), sym("b2"), 128n], [sym(">"), sym("b2"), 191n]], [sym("ret"), 0n]],
            [
              sym("let"),
              [
                [
                  sym("b3"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), [sym("+"), sym("i"), 3n]]]
                ]
              ],
              [sym("if"), [sym("or"), [sym("<"), sym("b3"), 128n], [sym(">"), sym("b3"), 191n]], [sym("ret"), 0n]],
              [
                sym("if"),
                [sym("=="), sym("b"), 240n],
                [
                  sym("if"),
                  [sym("and"), [sym(">="), sym("b1"), 144n], [sym("<="), sym("b1"), 191n]],
                  [sym("ret"), 4n],
                  [sym("ret"), 0n]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("b"), 244n],
                  [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("b1"), 128n], [sym("<="), sym("b1"), 143n]],
                    [sym("ret"), 4n],
                    [sym("ret"), 0n]
                  ],
                  [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("b1"), 128n], [sym("<="), sym("b1"), 191n]],
                    [sym("ret"), 4n],
                    [sym("ret"), 0n]
                  ]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_prof_write_u00xx",
      [[sym("fd"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("buf"), sym("ptr"), [sym("alloca"), 8n]],
          [sym("hi"), sym("i64"), [sym("and"), [sym("shr"), sym("b"), 4n], 15n]],
          [sym("lo"), sym("i64"), [sym("and"), sym("b"), 15n]],
          [
            sym("hc"),
            sym("i64"),
            [sym("if"), [sym("<"), sym("hi"), 10n], [sym("+"), sym("hi"), 48n], [sym("+"), sym("hi"), 87n]]
          ],
          [
            sym("lc"),
            sym("i64"),
            [sym("if"), [sym("<"), sym("lo"), 10n], [sym("+"), sym("lo"), 48n], [sym("+"), sym("lo"), 87n]]
          ]
        ],
        [sym("store"), sym("i8"), sym("buf"), 0n, [sym("trunc"), sym("i8"), 92n]],
        [sym("store"), sym("i8"), sym("buf"), 1n, [sym("trunc"), sym("i8"), 117n]],
        [sym("store"), sym("i8"), sym("buf"), 2n, [sym("trunc"), sym("i8"), 48n]],
        [sym("store"), sym("i8"), sym("buf"), 3n, [sym("trunc"), sym("i8"), 48n]],
        [sym("store"), sym("i8"), sym("buf"), 4n, [sym("trunc"), sym("i8"), sym("hc")]],
        [sym("store"), sym("i8"), sym("buf"), 5n, [sym("trunc"), sym("i8"), sym("lc")]],
        [sym("call-void"), "rt_write_all", sym("fd"), [sym("ptr->i64"), sym("buf")], 6n]
      ]
    ]
  ];
}

/** Core vector, formatting and printing routines rt_prof_write_json_cstr through rt_cli_env_telemetry (part 5 of 5 of xa-air-rt-core-vec-io-routines). */
// local
function xaAirRtCoreVecIoPart5(): unknown {
  return [
    [
      sym("routine"),
      "rt_prof_write_json_cstr",
      [[sym("fd"), sym("i64")], [sym("cstr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("cstr"), 0n], [sym("ret")]],
      [
        sym("let"),
        [
          [sym("p"), sym("ptr"), [sym("i64->ptr"), sym("cstr")]],
          [sym("start"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("b"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p"), sym("i")]]]],
            [sym("if"), [sym("=="), sym("b"), 0n], [sym("break")]],
            [
              sym("if"),
              [sym(">="), sym("b"), 128n],
              [
                sym("let"),
                [[sym("k"), sym("i64"), [sym("call"), "rt_prof_utf8_len", sym("p"), sym("i"), sym("b")]]],
                [
                  sym("if"),
                  [sym(">"), sym("k"), 0n],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("k")]],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym(">"), sym("i"), sym("start")],
                      [
                        sym("call-void"),
                        "rt_write_all",
                        sym("fd"),
                        [sym("+"), sym("cstr"), sym("start")],
                        [sym("-"), sym("i"), sym("start")]
                      ]
                    ],
                    [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_profj_ufffd"]],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                    [sym("set!"), sym("start"), sym("i")]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("b"), 34n],
                  [sym("=="), sym("b"), 92n],
                  [sym("<"), sym("b"), 32n],
                  [sym("=="), sym("b"), 127n]
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">"), sym("i"), sym("start")],
                    [
                      sym("call-void"),
                      "rt_write_all",
                      sym("fd"),
                      [sym("+"), sym("cstr"), sym("start")],
                      [sym("-"), sym("i"), sym("start")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("b"), 34n],
                    [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_profj_esc_q"]],
                    [
                      sym("if"),
                      [sym("=="), sym("b"), 92n],
                      [sym("call-void"), "rt_write_cstr", sym("fd"), [sym("data"), "rt_d_profj_esc_bs"]],
                      [sym("call-void"), "rt_prof_write_u00xx", sym("fd"), sym("b")]
                    ]
                  ],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]],
                  [sym("set!"), sym("start"), sym("i")]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym(">"), sym("i"), sym("start")],
          [
            sym("call-void"),
            "rt_write_all",
            sym("fd"),
            [sym("+"), sym("cstr"), sym("start")],
            [sym("-"), sym("i"), sym("start")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_print_profile",
      [[sym("json_flag"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("tab"), sym("i64"), [sym("sym-addr"), "xa_prof_table"]],
          [sym("emitted"), sym("i64"), 0n],
          [sym("top"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("json_flag"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n], 0n],
              [sym("ret")]
            ],
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_prof_hdr"]]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_profj_hdr"]],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n], 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_profj_end"]],
                [sym("ret")]
              ]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("top"), 25n],
          [
            sym("let"),
            [
              [sym("cur"), sym("i64"), sym("tab")],
              [sym("best_p"), sym("i64"), 0n],
              [sym("best_cyc"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], 0n],
              [
                sym("let"),
                [
                  [sym("calls"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
                  [sym("cyc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("u>"), sym("calls"), 0n],
                    [sym("or"), [sym("=="), sym("best_p"), 0n], [sym("u>"), sym("cyc"), sym("best_cyc")]]
                  ],
                  [sym("progn"), [sym("set!"), sym("best_p"), sym("cur")], [sym("set!"), sym("best_cyc"), sym("cyc")]]
                ]
              ],
              [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 24n]]
            ],
            [sym("if"), [sym("=="), sym("best_p"), 0n], [sym("break")]],
            [
              sym("let"),
              [
                [sym("nm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("best_p")], 0n]],
                [sym("calls"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("best_p")], 8n]],
                [sym("cyc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("best_p")], 16n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("json_flag"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_prof_at"]],
                  [sym("call-void"), "rt_prof_write_cstr_raw", 2n, sym("nm")],
                  [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_prof_calls"]],
                  [sym("call-void"), "rt_prof_write_u64", 2n, sym("calls")],
                  [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_prof_cyc"]],
                  [sym("call-void"), "rt_prof_write_u64", 2n, sym("cyc")],
                  [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_nl"]]
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">"), sym("emitted"), 0n],
                    [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_profj_comma"]]
                  ],
                  [sym("set!"), sym("emitted"), [sym("+"), sym("emitted"), 1n]],
                  [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_profj_fn"]],
                  [sym("call-void"), "rt_prof_write_json_cstr", 2n, sym("nm")],
                  [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_profj_calls"]],
                  [sym("call-void"), "rt_prof_write_u64", 2n, sym("calls")],
                  [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_profj_cyc"]],
                  [sym("call-void"), "rt_prof_write_u64", 2n, sym("cyc")],
                  [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_profj_rbrace"]]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("best_p")], 8n, 0n],
              [sym("set!"), sym("top"), [sym("+"), sym("top"), 1n]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("json_flag"), 0n],
          [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_profj_end"]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_print_profile_empty",
      [[sym("json_flag"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), sym("json_flag"), 0n],
        [
          sym("progn"),
          [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_profj_hdr"]],
          [sym("call-void"), "rt_write_cstr", 2n, [sym("data"), "rt_d_profj_end"]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_cli_env_prefix_eq1",
      [[sym("ent"), sym("i64")], [sym("pfx_s"), sym("val")], [sym("plen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("ent")]],
          [
            sym("pp"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("pfx_s")], 2n], 16n]]
          ],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("plen")],
          [
            sym("if"),
            [
              sym("!="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), sym("i")]],
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("pp"), sym("i")]]
            ],
            [sym("ret"), 0n]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), sym("plen")]], 49n],
            [
              sym("=="),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("ep"), [sym("+"), sym("plen"), 1n]]],
              0n
            ]
          ],
          [sym("ret"), 1n],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_cli_env_telemetry",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("envp"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
          ],
          [sym("flags"), sym("i64"), 0n],
          [sym("idx"), sym("i64"), 0n]
        ],
        [sym("if"), [sym("=="), sym("envp"), 0n], [sym("ret"), 0n]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [
              [
                sym("ent"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("envp")], sym("idx"), 8n, 0n]
              ]
            ],
            [sym("if"), [sym("=="), sym("ent"), 0n], [sym("break")]],
            [
              sym("if"),
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ent")], 0n]],
                65n
              ],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("!="),
                    [sym("call"), "rt_cli_env_prefix_eq1", sym("ent"), [sym("data"), "rt_d_env_gcstats"], 15n],
                    0n
                  ],
                  [sym("set!"), sym("flags"), [sym("or"), sym("flags"), 1n]]
                ],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [sym("call"), "rt_cli_env_prefix_eq1", sym("ent"), [sym("data"), "rt_d_env_profjson"], 19n],
                    0n
                  ],
                  [sym("set!"), sym("flags"), [sym("or"), sym("flags"), 2n]]
                ],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [sym("call"), "rt_cli_env_prefix_eq1", sym("ent"), [sym("data"), "rt_d_env_noavx2"], 14n],
                    0n
                  ],
                  [sym("set!"), sym("flags"), [sym("or"), sym("flags"), 4n]]
                ]
              ]
            ],
            [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]]
          ]
        ],
        [sym("ret"), sym("flags")]
      ]
    ]
  ];
}

/** Returns M4a core vector ops, f64 boxing, polymorphic len/at/put stubs, S-exp formatter, print, and error routines. */
export function xaAirRtCoreVecIoRoutines(): unknown {
  const __th_1 = xaAirRtCoreVecIoPart5();
  const __th_2 = xaAppendFast(xaAirRtCoreVecIoPart4(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtCoreVecIoPart3(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtCoreVecIoPart2(), __th_3);
  return xaAppendFast(xaAirRtCoreVecIoPart1(), __th_4);
}

