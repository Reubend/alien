// [Alien pure view (ts) | 33 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/**
 * Part 1 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_eq_bytes` .. `rt_w1d_eq_self_kind` (5 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_eq_bytes",
      [[sym("b1"), sym("i64")], [sym("b2"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("b1"), sym("b2")], [sym("ret"), 1n]],
      [
        sym("if"),
        [sym("and"), [sym(">"), sym("n"), 64n], [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]],
        [sym("tailcall"), "rt_w1d_eq_bytes_sb", sym("b1"), sym("b2"), sym("n")]
      ],
      [sym("tailcall"), "rt_w1d_eq_bytes_raw", sym("b1"), sym("n"), sym("b2"), sym("n")]
    ],
    [
      sym("routine"),
      "rt_w1d_eq_rec_top",
      [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("rem"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("s0"), sym("i64"), [sym("tc-load"), sym("stack-limit")]], [sym("slim"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym("!="), sym("s0"), 0n],
          [
            sym("let"),
            [
              [
                sym("act"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("act"), 0n],
              [sym("set!"), sym("slim"), sym("s0")],
              [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n]]],
                [
                  sym("set!"),
                  sym("slim"),
                  [sym("if"), [sym("!="), sym("sb"), 0n], [sym("+"), sym("sb"), 20480n], sym("s0")]
                ]
              ]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), sym("rem"), sym("slim")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_eq_cross_struct",
      [
        [sym("rs"), sym("val")],
        [sym("bv"), sym("val")],
        [sym("is_i64"), sym("i64")],
        [sym("nrem"), sym("i64")],
        [sym("slim"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("rp_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("rs")], 5n]],
          [sym("bp_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("bv")], 5n]],
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rp_i")], 0n]],
          [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n], 3n]],
          [sym("bn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp_i")], 8n]]
        ],
        [sym("if"), [sym("!="), sym("n"), sym("bn")], [sym("ret"), 0n]],
        [sym("if"), [sym("<="), sym("n"), 0n], [sym("ret"), 1n]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("nrem"), 0n],
            [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("nrem"), 1n], 0n],
            [sym("ret"), 2n],
            [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0n]]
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
            [sym("s0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("rp_i")], 8n]],
            [sym("v0"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("bp_i")], 0n, 8n, 16n]],
            [
              sym("r"),
              sym("i64"),
              [sym("call"), "rt_w1d_eq_rec", sym("s0"), sym("v0"), sym("nrem"), sym("slim")]
            ]
          ],
          [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
        ],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 1n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("n")],
            [
              sym("let*"),
              [
                [sym("rp_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("rs")], 5n]],
                [sym("bp_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("bv")], 5n]],
                [
                  sym("vel"),
                  sym("val"),
                  [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("bp_c")], sym("i"), 8n, 16n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("is_i64"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("rw"),
                      sym("i64"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("rp_c")], sym("i"), 8n, 8n]
                    ],
                    [sym("vw"), sym("i64"), [sym("val->i64"), sym("vel")]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("vw"), 7n], 0n],
                    [sym("if"), [sym("!="), sym("rw"), [sym("sar"), sym("vw"), 3n]], [sym("ret"), 0n]],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), sym("vw"), 7n], 6n],
                      [
                        sym("let*"),
                        [
                          [sym("qp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 6n]]],
                          [sym("sn"), sym("i64"), [sym("load"), sym("i64"), sym("qp"), 8n]],
                          [sym("nl"), sym("i64"), [sym("load"), sym("i64"), sym("qp"), 16n]]
                        ],
                        [sym("if"), [sym("u>"), sym("nl"), 2n], [sym("ret"), 0n]],
                        [
                          sym("let"),
                          [
                            [
                              sym("mg"),
                              sym("i64"),
                              [
                                sym("if"),
                                [sym(">"), sym("nl"), 0n],
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("qp"), 24n]],
                                0n
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym(">"), sym("nl"), 1n],
                            [
                              sym("set!"),
                              sym("mg"),
                              [
                                sym("or"),
                                sym("mg"),
                                [sym("shl"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("qp"), 28n]], 32n]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym(">="), sym("sn"), 0n],
                            [
                              sym("if"),
                              [sym("or"), [sym("<"), sym("mg"), 0n], [sym("!="), sym("rw"), sym("mg")]],
                              [sym("ret"), 0n]
                            ],
                            [
                              sym("if"),
                              [
                                sym("or"),
                                [sym("u>"), sym("mg"), -9223372036854775808n],
                                [sym("!="), sym("rw"), [sym("-"), 0n, sym("mg")]]
                              ],
                              [sym("ret"), 0n]
                            ]
                          ]
                        ]
                      ],
                      [sym("ret"), 0n]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("rf"),
                      sym("f64"),
                      [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("rp_c")], sym("i"), 8n, 8n]
                    ],
                    [sym("vw"), sym("i64"), [sym("val->i64"), sym("vel")]]
                  ],
                  [sym("if"), [sym("!="), [sym("and"), sym("vw"), 7n], 5n], [sym("ret"), 0n]],
                  [
                    sym("let"),
                    [[sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("vw"), 5n]]]],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("vp"), 0n], 248n], 216n],
                      [sym("ret"), 0n]
                    ],
                    [
                      sym("if"),
                      [sym("not"), [sym("f=="), sym("rf"), [sym("load"), sym("f64"), sym("vp"), 8n]]],
                      [sym("ret"), 0n]
                    ]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_eq_ieee_obj",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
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
          sym("ret"),
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("sub"), 216n],
              [sym("=="), sym("sub"), 56n],
              [sym("=="), sym("sub"), 88n],
              [sym("=="), sym("sub"), 120n]
            ],
            1n,
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_eq_self_kind",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
        [sym("if"), [sym("=="), sym("tg"), 1n], [sym("ret"), 2n]],
        [sym("if"), [sym("!="), sym("tg"), 5n], [sym("ret"), 0n]],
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
            [sym("or"), [sym("=="), sym("sub"), 104n], [sym("=="), sym("sub"), 168n]],
            [sym("ret"), 2n]
          ],
          [sym("tailcall"), "rt_w1d_eq_ieee_obj", sym("w")]
        ]
      ]
    ]
  ];
}

/**
 * Part 2 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_key_eq_rem` .. `rt_w1d_has_nan_mmap` (5 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_key_eq_rem",
      [
        [sym("a"), sym("val")],
        [sym("b"), sym("val")],
        [sym("rem"), sym("i64")],
        [sym("slim_in"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
          [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("wa"), sym("wb")],
          [
            sym("progn"),
            [sym("if"), [sym("and"), [sym("!="), sym("ta"), 1n], [sym("!="), sym("ta"), 5n]], [sym("ret"), 1n]],
            [
              sym("if"),
              [sym("=="), sym("ta"), 5n],
              [
                sym("let"),
                [
                  [
                    sym("sub"),
                    sym("i64"),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5n], 248n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("sub"), 216n],
                    [sym("!="), sym("sub"), 104n],
                    [sym("!="), sym("sub"), 168n],
                    [sym("!="), sym("sub"), 56n],
                    [sym("!="), sym("sub"), 88n],
                    [sym("!="), sym("sub"), 120n]
                  ],
                  [sym("ret"), 1n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("slim_in"), 0n],
              [sym("tailcall"), "rt_w1d_eq_rec_top", sym("a"), sym("b"), sym("rem")],
              [sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), sym("rem"), sym("slim_in")]
            ]
          ]
        ],
        [sym("if"), [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7n]], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("=="), sym("ta"), 2n],
          [
            sym("if"),
            [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("let"),
              [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6n]]],
              [
                sym("if"),
                [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6n]],
                [sym("ret"), 0n]
              ],
              [
                sym("if"),
                [sym("u<="), sym("la"), 16n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">="), sym("la"), 8n],
                    [
                      sym("ret"),
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 14n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 14n]
                          ],
                          [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 6n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 6n]
                          ]
                        ],
                        1n,
                        0n
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("la"), 4n],
                    [
                      sym("ret"),
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wa")], 14n]],
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wb")], 14n]]
                          ],
                          [
                            sym("=="),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 10n]
                            ],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 10n]
                            ]
                          ]
                        ],
                        1n,
                        0n
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("tailcall"),
                "rt_w1d_eq_bytes_raw",
                [sym("+"), sym("wa"), 14n],
                sym("la"),
                [sym("+"), sym("wb"), 14n],
                sym("la")
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("ta"), 1n],
            [sym("!="), sym("ta"), 5n],
            [sym("!="), sym("ta"), 6n],
            [sym("!="), sym("ta"), 2n]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [sym("<"), sym("slim_in"), 0n],
          [sym("tailcall"), "rt_w1d_eq_rec_top", sym("a"), sym("b"), sym("rem")],
          [sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), sym("rem"), sym("slim_in")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_key_eq",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
          [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("wa"), sym("wb")],
          [
            sym("progn"),
            [sym("if"), [sym("and"), [sym("!="), sym("ta"), 1n], [sym("!="), sym("ta"), 5n]], [sym("ret"), 1n]],
            [
              sym("if"),
              [sym("=="), sym("ta"), 5n],
              [
                sym("let"),
                [
                  [
                    sym("sub"),
                    sym("i64"),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5n], 248n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("sub"), 216n],
                    [sym("!="), sym("sub"), 104n],
                    [sym("!="), sym("sub"), 168n],
                    [sym("!="), sym("sub"), 56n],
                    [sym("!="), sym("sub"), 88n],
                    [sym("!="), sym("sub"), 120n]
                  ],
                  [sym("ret"), 1n]
                ]
              ]
            ],
            [sym("tailcall"), "rt_equal_bool", sym("a"), sym("b")]
          ]
        ],
        [sym("if"), [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7n]], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("=="), sym("ta"), 2n],
          [
            sym("if"),
            [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("let"),
              [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6n]]],
              [
                sym("if"),
                [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6n]],
                [sym("ret"), 0n]
              ],
              [
                sym("if"),
                [sym("u<="), sym("la"), 16n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">="), sym("la"), 8n],
                    [
                      sym("ret"),
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 14n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 14n]
                          ],
                          [
                            sym("=="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 6n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 6n]
                          ]
                        ],
                        1n,
                        0n
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("la"), 4n],
                    [
                      sym("ret"),
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wa")], 14n]],
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wb")], 14n]]
                          ],
                          [
                            sym("=="),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 10n]
                            ],
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 10n]
                            ]
                          ]
                        ],
                        1n,
                        0n
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("tailcall"),
                "rt_w1d_eq_bytes_raw",
                [sym("+"), sym("wa"), 14n],
                sym("la"),
                [sym("+"), sym("wb"), 14n],
                sym("la")
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("ta"), 1n],
            [sym("!="), sym("ta"), 5n],
            [sym("!="), sym("ta"), 6n],
            [sym("!="), sym("ta"), 2n]
          ],
          [sym("ret"), 0n]
        ],
        [sym("tailcall"), "rt_equal_bool", sym("a"), sym("b")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_nan_cand",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
        [sym("if"), [sym("=="), sym("tg"), 1n], [sym("ret"), 1n]],
        [sym("if"), [sym("!="), sym("tg"), 5n], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]],
            [sym("sub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("op"), 0n], 248n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 216n],
            [
              sym("let"),
              [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("op"), 8n]]],
              [sym("ret"), [sym("if"), [sym("f-ord"), sym("fv"), sym("fv")], 0n, 2n]]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("sub"), 56n],
              [sym("=="), sym("sub"), 88n],
              [sym("=="), sym("sub"), 104n],
              [sym("=="), sym("sub"), 120n],
              [sym("=="), sym("sub"), 168n],
              [sym("=="), sym("sub"), 232n]
            ],
            [sym("ret"), 1n]
          ],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sb_try_charge",
      [[sym("tc"), sym("i64")], [sym("cost"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
        [
          sym("let"),
          [
            [
              sym("cur"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("cur"), sym("cost")],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n, -1n],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]],
            0n,
            [sym("-"), sym("cur"), sym("cost")]
          ]
        ]
      ],
      [sym("ret"), 1n]
    ],
    [
      sym("routine"),
      "rt_w1d_has_nan_mmap",
      [[sym("tc"), sym("i64")], [sym("nbytes"), sym("i64")], [sym("other_bytes"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("sb"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("let*"),
            [
              [sym("total"), sym("i64"), [sym("+"), sym("nbytes"), sym("other_bytes")]],
              [sym("cur_hp"), sym("i64"), [sym("hp-get")]],
              [
                sym("sbhp"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n]
              ],
              [
                sym("used"),
                sym("i64"),
                [sym("if"), [sym("u>"), sym("cur_hp"), sym("sbhp")], [sym("-"), sym("cur_hp"), sym("sbhp")], 0n]
              ],
              [
                sym("mlft"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u>"), sym("total"), 67108864n],
                [sym("u>"), sym("used"), sym("mlft")],
                [sym("u>"), sym("total"), [sym("-"), sym("mlft"), sym("used")]]
              ],
              [sym("ret"), 0n, 3n]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("nbytes"), 3n, 34n, -1n, 0n]]],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
            [sym("ret"), 0n, [sym("if"), [sym("=="), sym("sb"), 2n], 3n, 4n]]
          ],
          [sym("ret"), sym("m"), 0n]
        ]
      ]
    ]
  ];
}

/**
 * Part 3 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_has_nan_v_grow` .. `rt_w1d_eq_self_fast` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_has_nan_v_grow",
      [
        [sym("tc"), sym("i64")],
        [sym("v_ptr"), sym("i64")],
        [sym("v_cap"), sym("i64")],
        [sym("other_bytes"), sym("i64")]
      ],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>="), sym("v_cap"), 67108864n],
        [
          sym("ret"),
          0n,
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
            3n,
            4n
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [
            sym("ncap"),
            sym("i64"),
            [sym("if"), [sym("=="), sym("v_cap"), 64n], 512n, [sym("shl"), sym("v_cap"), 1n]]
          ],
          [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 3n]],
          [
            sym("old_b"),
            sym("i64"),
            [sym("if"), [sym("=="), sym("v_cap"), 64n], 0n, [sym("shl"), sym("v_cap"), 3n]]
          ]
        ],
        [
          sym("let-mv"),
          [[sym("nv"), sym("i64")], [sym("err"), sym("i64")]],
          [
            sym("call"),
            "rt_w1d_has_nan_mmap",
            sym("tc"),
            sym("nbytes"),
            [sym("+"), sym("other_bytes"), sym("old_b")]
          ],
          [sym("if"), [sym("!="), sym("err"), 0n], [sym("ret"), 0n, sym("err")]],
          [
            sym("let"),
            [[sym("nmask"), sym("i64"), [sym("-"), sym("ncap"), 1n]], [sym("ri"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("ri"), sym("v_cap")],
              [
                sym("let"),
                [
                  [
                    sym("ek"),
                    sym("i64"),
                    [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("ri"), 8n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("ek"), 0n],
                  [
                    sym("let*"),
                    [
                      [sym("rk"), sym("i64"), [sym("shr"), sym("ek"), 3n]],
                      [
                        sym("rj"),
                        sym("i64"),
                        [
                          sym("and"),
                          [sym("*"), [sym("xor"), sym("rk"), [sym("shr"), sym("rk"), 30n]], -7046029254386353131n],
                          sym("nmask")
                        ]
                      ]
                    ],
                    [
                      sym("while"),
                      [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("nv")], sym("rj"), 8n, 0n], 0n],
                      [sym("set!"), sym("rj"), [sym("and"), [sym("+"), sym("rj"), 1n], sym("nmask")]]
                    ],
                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("nv")], sym("rj"), 8n, 0n, sym("ek")]
                  ]
                ]
              ],
              [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1n]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("v_cap"), 64n],
            [sym("sys-void"), sym("munmap"), sym("v_ptr"), [sym("shl"), sym("v_cap"), 3n]]
          ],
          [sym("ret"), sym("nv"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_has_nan_s_grow",
      [
        [sym("tc"), sym("i64")],
        [sym("s_ptr"), sym("i64")],
        [sym("s_cap"), sym("i64")],
        [sym("s_len"), sym("i64")],
        [sym("other_bytes"), sym("i64")]
      ],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>="), sym("s_cap"), 67108864n],
        [
          sym("ret"),
          0n,
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
            3n,
            4n
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [
            sym("ncap"),
            sym("i64"),
            [sym("if"), [sym("=="), sym("s_cap"), 64n], 512n, [sym("shl"), sym("s_cap"), 1n]]
          ],
          [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 3n]],
          [
            sym("old_b"),
            sym("i64"),
            [sym("if"), [sym("=="), sym("s_cap"), 64n], 0n, [sym("shl"), sym("s_cap"), 3n]]
          ]
        ],
        [
          sym("let-mv"),
          [[sym("ns"), sym("i64")], [sym("err"), sym("i64")]],
          [
            sym("call"),
            "rt_w1d_has_nan_mmap",
            sym("tc"),
            sym("nbytes"),
            [sym("+"), sym("other_bytes"), sym("old_b")]
          ],
          [sym("if"), [sym("!="), sym("err"), 0n], [sym("ret"), 0n, sym("err")]],
          [
            sym("memcpy"),
            [sym("i64->ptr"), sym("ns")],
            [sym("i64->ptr"), sym("s_ptr")],
            [sym("shl"), sym("s_len"), 3n]
          ],
          [
            sym("if"),
            [sym("!="), sym("s_cap"), 64n],
            [sym("sys-void"), sym("munmap"), sym("s_ptr"), [sym("shl"), sym("s_cap"), 3n]]
          ],
          [sym("ret"), sym("ns"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_has_nan_eq",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("ret"), [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan", sym("w")], 0n], 1n, 0n]]
    ],
    [
      sym("routine"),
      "rt_w1d_eq_self_fast",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
      ],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("let*"),
            [
              [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]],
              [sym("sub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("op"), 0n], 248n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 216n],
              [
                sym("let"),
                [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("op"), 8n]]],
                [sym("ret"), [sym("if"), [sym("f-ord"), sym("fv"), sym("fv")], 1n, 0n]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 104n],
              [
                sym("let"),
                [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]]],
                [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), 1n]],
                [sym("if"), [sym("u>"), sym("n"), 16n], [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]],
                [
                  sym("let"),
                  [[sym("k"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [sym("<"), sym("k"), sym("n")],
                    [
                      sym("let*"),
                      [
                        [sym("el"), sym("i64"), [sym("loadx"), sym("i64"), sym("op"), sym("k"), 8n, 16n]],
                        [sym("et"), sym("i64"), [sym("and"), sym("el"), 7n]]
                      ],
                      [sym("if"), [sym("=="), sym("et"), 1n], [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]],
                      [
                        sym("if"),
                        [sym("=="), sym("et"), 5n],
                        [
                          sym("let*"),
                          [
                            [sym("ep"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("el"), 5n]]],
                            [sym("esub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("ep"), 0n], 248n]]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("esub"), 216n],
                            [
                              sym("let"),
                              [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("ep"), 8n]]],
                              [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0n]]
                            ],
                            [
                              sym("if"),
                              [
                                sym("or"),
                                [sym("=="), sym("esub"), 56n],
                                [sym("=="), sym("esub"), 88n],
                                [sym("=="), sym("esub"), 104n],
                                [sym("=="), sym("esub"), 120n],
                                [sym("=="), sym("esub"), 168n],
                                [sym("=="), sym("esub"), 232n]
                              ],
                              [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                            ]
                          ]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ],
                  [sym("ret"), 1n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 168n],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), sym("op"), 8n], 0n],
                [sym("ret"), 1n],
                [
                  sym("let"),
                  [
                    [
                      sym("r"),
                      sym("i64"),
                      [sym("call"), "rt_w1d_hnode_no_nan", [sym("load"), sym("val"), sym("op"), 16n]]
                    ]
                  ],
                  [sym("if"), [sym("!="), sym("r"), 2n], [sym("ret"), sym("r")]],
                  [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("sub"), 56n],
                [sym("=="), sym("sub"), 88n],
                [sym("=="), sym("sub"), 120n],
                [sym("=="), sym("sub"), 232n]
              ],
              [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
            ],
            [sym("ret"), 1n]
          ]
        ],
        [
          sym("let"),
          [[sym("cur"), sym("i64"), sym("w")], [sym("rem"), sym("i64"), 16n]],
          [
            sym("while"),
            [sym(">"), sym("rem"), 0n],
            [
              sym("let*"),
              [
                [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]]],
                [sym("hd"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8n]],
                [sym("ht"), sym("i64"), [sym("and"), sym("hd"), 7n]]
              ],
              [sym("if"), [sym("=="), sym("ht"), 1n], [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]],
              [
                sym("if"),
                [sym("=="), sym("ht"), 5n],
                [
                  sym("let*"),
                  [
                    [sym("hp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("hd"), 5n]]],
                    [sym("hsub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("hp"), 0n], 248n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("hsub"), 216n],
                    [
                      sym("let"),
                      [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("hp"), 8n]]],
                      [sym("if"), [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]], [sym("ret"), 0n]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("or"),
                        [sym("=="), sym("hsub"), 56n],
                        [sym("=="), sym("hsub"), 88n],
                        [sym("=="), sym("hsub"), 104n],
                        [sym("=="), sym("hsub"), 120n],
                        [sym("=="), sym("hsub"), 168n],
                        [sym("=="), sym("hsub"), 232n]
                      ],
                      [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                    ]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("tl"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16n]],
                  [sym("tt"), sym("i64"), [sym("and"), sym("tl"), 7n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("tt"), 1n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("cur"), sym("tl")],
                    [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1n]]
                  ],
                  [
                    sym("progn"),
                    [sym("if"), [sym("!="), sym("tt"), 5n], [sym("ret"), 1n]],
                    [
                      sym("let*"),
                      [
                        [sym("tp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("tl"), 5n]]],
                        [sym("tsub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("tp"), 0n], 248n]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("tsub"), 216n],
                        [
                          sym("let"),
                          [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("tp"), 8n]]],
                          [sym("ret"), [sym("if"), [sym("f-ord"), sym("fv"), sym("fv")], 1n, 0n]]
                        ]
                      ],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("=="), sym("tsub"), 56n],
                          [sym("=="), sym("tsub"), 88n],
                          [sym("=="), sym("tsub"), 104n],
                          [sym("=="), sym("tsub"), 120n],
                          [sym("=="), sym("tsub"), 168n],
                          [sym("=="), sym("tsub"), 232n]
                        ],
                        [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
                      ],
                      [sym("ret"), 1n]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("tailcall"), "rt_w1d_has_nan_eq", sym("w")]
        ]
      ]
    ]
  ];
}

/**
 * Piece 1 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
 */
// local
function xaAirRtW1dHasNanPiece1(): unknown {
  return [
    sym("let*"),
    [
      [sym("v_ptr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]],
      [sym("s_ptr"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]],
      [sym("v_cap"), sym("i64"), 64n],
      [sym("v_len"), sym("i64"), 0n],
      [sym("s_cap"), sym("i64"), 64n],
      [sym("s_len"), sym("i64"), 0n],
      [sym("cur"), sym("i64"), sym("root_w")],
      [sym("res"), sym("i64"), 0n],
      [sym("zi"), sym("i64"), 0n]
    ],
    [
      sym("impl"),
      [
        sym("x86-64"),
        [
          sym("let"),
          [[sym("vz"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 0n]]],
          [
            sym("while"),
            [sym("<"), sym("zi"), 512n],
            [sym("vstore"), [sym("vec"), sym("i8"), 16n], [sym("i64->ptr"), sym("v_ptr")], sym("zi"), sym("vz")],
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              [sym("i64->ptr"), sym("v_ptr")],
              [sym("+"), sym("zi"), 16n],
              sym("vz")
            ],
            [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 32n]]
          ]
        ]
      ],
      [
        sym("aarch64"),
        [
          sym("let"),
          [[sym("vz"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 0n]]],
          [
            sym("while"),
            [sym("<"), sym("zi"), 512n],
            [sym("vstore"), [sym("vec"), sym("i8"), 16n], [sym("i64->ptr"), sym("v_ptr")], sym("zi"), sym("vz")],
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              [sym("i64->ptr"), sym("v_ptr")],
              [sym("+"), sym("zi"), 16n],
              sym("vz")
            ],
            [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 32n]]
          ]
        ]
      ],
      [
        sym("portable"),
        [
          sym("while"),
          [sym("<"), sym("zi"), 64n],
          [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("zi"), 8n, 0n, 0n],
          [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 1n]]
        ]
      ]
    ]
  ];
}

/**
 * Piece 2 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
 */
// local
function xaAirRtW1dHasNanPiece2(): unknown {
  return [
    sym("while"),
    [sym("=="), 1n, 1n],
    [
      sym("if"),
      [sym("=="), sym("cur"), 0n],
      [
        sym("progn"),
        [sym("if"), [sym("=="), sym("s_len"), 0n], [sym("break")]],
        [sym("set!"), sym("s_len"), [sym("-"), sym("s_len"), 1n]],
        [
          sym("set!"),
          sym("cur"),
          [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8n, 0n]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("!="), sym("is_sb"), 0n],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_sb_try_charge", sym("tc"), 1n], 0n],
        [sym("progn"), [sym("set!"), sym("res"), 2n], [sym("break")]]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("mask"), sym("i64"), [sym("-"), sym("v_cap"), 1n]],
        [sym("hk"), sym("i64"), [sym("shr"), sym("cur"), 3n]],
        [
          sym("idx"),
          sym("i64"),
          [
            sym("and"),
            [sym("*"), [sym("xor"), sym("hk"), [sym("shr"), sym("hk"), 30n]], -7046029254386353131n],
            sym("mask")
          ]
        ],
        [sym("seen"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let"),
          [
            [
              sym("ek"),
              sym("i64"),
              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8n, 0n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("ek"), sym("cur")],
            [sym("progn"), [sym("set!"), sym("seen"), 1n], [sym("break")]]
          ],
          [sym("if"), [sym("=="), sym("ek"), 0n], [sym("break")]],
          [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1n], sym("mask")]]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("seen"), 0n],
        [sym("progn"), [sym("set!"), sym("cur"), 0n], [sym("continue")]]
      ],
      [
        sym("if"),
        [sym(">="), [sym("shl"), sym("v_len"), 1n], sym("v_cap")],
        [
          sym("let"),
          [
            [
              sym("other_b"),
              sym("i64"),
              [sym("if"), [sym("=="), sym("s_cap"), 64n], 0n, [sym("shl"), sym("s_cap"), 3n]]
            ]
          ],
          [
            sym("let-mv"),
            [[sym("nv"), sym("i64")], [sym("err"), sym("i64")]],
            [sym("call"), "rt_w1d_has_nan_v_grow", sym("tc"), sym("v_ptr"), sym("v_cap"), sym("other_b")],
            [
              sym("if"),
              [sym("!="), sym("err"), 0n],
              [sym("progn"), [sym("set!"), sym("res"), sym("err")], [sym("break")]]
            ],
            [sym("set!"), sym("v_ptr"), sym("nv")],
            [
              sym("set!"),
              sym("v_cap"),
              [sym("if"), [sym("=="), sym("v_cap"), 64n], 512n, [sym("shl"), sym("v_cap"), 1n]]
            ],
            [
              sym("let"),
              [[sym("nmask"), sym("i64"), [sym("-"), sym("v_cap"), 1n]]],
              [
                sym("set!"),
                sym("idx"),
                [
                  sym("and"),
                  [sym("*"), [sym("xor"), sym("hk"), [sym("shr"), sym("hk"), 30n]], -7046029254386353131n],
                  sym("nmask")
                ]
              ],
              [
                sym("while"),
                [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8n, 0n], 0n],
                [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1n], sym("nmask")]]
              ]
            ]
          ]
        ]
      ],
      [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("v_ptr")], sym("idx"), 8n, 0n, sym("cur")],
      [sym("set!"), sym("v_len"), [sym("+"), sym("v_len"), 1n]]
    ]
  ];
}

/**
 * Piece 3 of the oversized `rt_w1d_has_nan` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-has-nan-form.
 */
// local
function xaAirRtW1dHasNanPiece3(): unknown {
  return [
    [
      sym("let"),
      [[sym("tg"), sym("i64"), [sym("and"), sym("cur"), 7n]]],
      [
        sym("if"),
        [sym("=="), sym("tg"), 1n],
        [
          sym("let*"),
          [
            [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]]],
            [sym("hd"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
            [sym("tl"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16n]],
            [sym("ht"), sym("i64"), [sym("and"), sym("hd"), 7n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("ht"), 1n], [sym("=="), sym("ht"), 5n]],
            [
              sym("let"),
              [
                [
                  sym("hc"),
                  sym("i64"),
                  [sym("if"), [sym("=="), sym("ht"), 1n], 1n, [sym("call"), "rt_w1d_nan_cand", sym("hd")]]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("hc"), 2n],
                [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
              ],
              [
                sym("if"),
                [sym("=="), sym("hc"), 1n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">="), sym("s_len"), sym("s_cap")],
                    [
                      sym("let"),
                      [
                        [
                          sym("other_b"),
                          sym("i64"),
                          [sym("if"), [sym("=="), sym("v_cap"), 64n], 0n, [sym("shl"), sym("v_cap"), 3n]]
                        ]
                      ],
                      [
                        sym("let-mv"),
                        [[sym("ns"), sym("i64")], [sym("err"), sym("i64")]],
                        [
                          sym("call"),
                          "rt_w1d_has_nan_s_grow",
                          sym("tc"),
                          sym("s_ptr"),
                          sym("s_cap"),
                          sym("s_len"),
                          sym("other_b")
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("err"), 0n],
                          [sym("progn"), [sym("set!"), sym("res"), sym("err")], [sym("break")]]
                        ],
                        [sym("set!"), sym("s_ptr"), sym("ns")],
                        [
                          sym("set!"),
                          sym("s_cap"),
                          [sym("if"), [sym("=="), sym("s_cap"), 64n], 512n, [sym("shl"), sym("s_cap"), 1n]]
                        ]
                      ]
                    ]
                  ],
                  [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8n, 0n, sym("hd")],
                  [sym("set!"), sym("s_len"), [sym("+"), sym("s_len"), 1n]]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("tt"), sym("i64"), [sym("and"), sym("tl"), 7n]]],
            [
              sym("if"),
              [sym("=="), sym("tt"), 1n],
              [sym("progn"), [sym("set!"), sym("cur"), sym("tl")], [sym("continue")]]
            ],
            [
              sym("if"),
              [sym("=="), sym("tt"), 5n],
              [
                sym("let"),
                [[sym("tc_c"), sym("i64"), [sym("call"), "rt_w1d_nan_cand", sym("tl")]]],
                [
                  sym("if"),
                  [sym("=="), sym("tc_c"), 2n],
                  [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("tc_c"), 1n],
                  [sym("progn"), [sym("set!"), sym("cur"), sym("tl")], [sym("continue")]]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cur"), 0n],
          [sym("continue")]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("tg"), 5n],
        [
          sym("let*"),
          [
            [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("cur"), 5n]]],
            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 0n]],
            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 216n],
            [
              sym("let"),
              [[sym("fv"), sym("f64"), [sym("load"), sym("f64"), sym("op"), 8n]]],
              [
                sym("if"),
                [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
              ],
              [sym("set!"), sym("cur"), 0n],
              [sym("continue")]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 56n],
            [
              sym("let"),
              [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]]],
              [
                sym("if"),
                [sym("!="), sym("is_sb"), 0n],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("call"), "rt_w1d_sb_try_charge", sym("tc"), [sym("+"), [sym("shr"), sym("n"), 3n], 1n]],
                    0n
                  ],
                  [sym("progn"), [sym("set!"), sym("res"), 2n], [sym("break")]]
                ]
              ],
              [
                sym("let"),
                [[sym("k"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("n")],
                  [
                    sym("let"),
                    [[sym("fv"), sym("f64"), [sym("loadx"), sym("f64"), sym("op"), sym("k"), 8n, 16n]]],
                    [
                      sym("if"),
                      [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                      [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ],
              [sym("if"), [sym("!="), sym("res"), 0n], [sym("break")]],
              [sym("set!"), sym("cur"), 0n],
              [sym("continue")]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 88n],
            [
              sym("let"),
              [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]]],
              [
                sym("if"),
                [sym("!="), sym("is_sb"), 0n],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("call"), "rt_w1d_sb_try_charge", sym("tc"), [sym("+"), [sym("shr"), sym("n"), 3n], 1n]],
                    0n
                  ],
                  [sym("progn"), [sym("set!"), sym("res"), 2n], [sym("break")]]
                ]
              ],
              [
                sym("let"),
                [[sym("k"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("n")],
                  [
                    sym("let"),
                    [[sym("fv"), sym("f64"), [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("op"), sym("k"), 4n, 16n]]]],
                    [
                      sym("if"),
                      [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                      [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ],
              [sym("if"), [sym("!="), sym("res"), 0n], [sym("break")]],
              [sym("set!"), sym("cur"), 0n],
              [sym("continue")]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 120n],
            [
              sym("let"),
              [[sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]]],
              [
                sym("if"),
                [sym("!="), sym("is_sb"), 0n],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("call"), "rt_w1d_sb_try_charge", sym("tc"), [sym("+"), [sym("shr"), sym("n"), 3n], 1n]],
                    0n
                  ],
                  [sym("progn"), [sym("set!"), sym("res"), 2n], [sym("break")]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("s0"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
                  [sym("sc"), sym("i64"), [sym("call"), "rt_w1d_nan_cand", sym("s0")]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sc"), 2n],
                  [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sc"), 1n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym(">="), sym("s_len"), sym("s_cap")],
                      [
                        sym("let"),
                        [
                          [
                            sym("other_b"),
                            sym("i64"),
                            [sym("if"), [sym("=="), sym("v_cap"), 64n], 0n, [sym("shl"), sym("v_cap"), 3n]]
                          ]
                        ],
                        [
                          sym("let-mv"),
                          [[sym("ns"), sym("i64")], [sym("err"), sym("i64")]],
                          [
                            sym("call"),
                            "rt_w1d_has_nan_s_grow",
                            sym("tc"),
                            sym("s_ptr"),
                            sym("s_cap"),
                            sym("s_len"),
                            sym("other_b")
                          ],
                          [
                            sym("if"),
                            [sym("!="), sym("err"), 0n],
                            [sym("progn"), [sym("set!"), sym("res"), sym("err")], [sym("break")]]
                          ],
                          [sym("set!"), sym("s_ptr"), sym("ns")],
                          [
                            sym("set!"),
                            sym("s_cap"),
                            [sym("if"), [sym("=="), sym("s_cap"), 64n], 512n, [sym("shl"), sym("s_cap"), 1n]]
                          ]
                        ]
                      ]
                    ],
                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8n, 0n, sym("s0")],
                    [sym("set!"), sym("s_len"), [sym("+"), sym("s_len"), 1n]]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("k"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("n")],
                  [
                    sym("let"),
                    [[sym("fv"), sym("f64"), [sym("loadx"), sym("f64"), sym("op"), sym("k"), 8n, 16n]]],
                    [
                      sym("if"),
                      [sym("not"), [sym("f-ord"), sym("fv"), sym("fv")]],
                      [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ],
              [sym("if"), [sym("!="), sym("res"), 0n], [sym("break")]],
              [sym("set!"), sym("cur"), 0n],
              [sym("continue")]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 168n],
            [
              sym("let"),
              [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]]],
              [
                sym("if"),
                [sym("<="), sym("cnt"), 0n],
                [sym("progn"), [sym("set!"), sym("cur"), 0n], [sym("continue")]]
              ],
              [
                sym("let"),
                [[sym("rh"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16n]]],
                [
                  sym("if"),
                  [sym("=="), sym("rh"), 7n],
                  [sym("progn"), [sym("set!"), sym("cur"), 0n], [sym("continue")]]
                ],
                [sym("set!"), sym("cur"), sym("rh")],
                [sym("continue")]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("sub"), 104n], [sym("=="), sym("sub"), 232n]],
            [
              sym("let"),
              [
                [
                  sym("n"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 104n],
                    [sym("load"), sym("i64"), sym("op"), 8n],
                    [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("is_sb"), 0n],
                [
                  sym("if"),
                  [sym("=="), [sym("call"), "rt_w1d_sb_try_charge", sym("tc"), [sym("+"), sym("n"), 1n]], 0n],
                  [sym("progn"), [sym("set!"), sym("res"), 2n], [sym("break")]]
                ]
              ],
              [
                sym("let"),
                [[sym("k"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("n")],
                  [
                    sym("let*"),
                    [
                      [sym("el"), sym("i64"), [sym("loadx"), sym("i64"), sym("op"), sym("k"), 8n, 16n]],
                      [sym("et"), sym("i64"), [sym("and"), sym("el"), 7n]]
                    ],
                    [
                      sym("if"),
                      [sym("or"), [sym("=="), sym("et"), 1n], [sym("=="), sym("et"), 5n]],
                      [
                        sym("let"),
                        [
                          [
                            sym("ec"),
                            sym("i64"),
                            [sym("if"), [sym("=="), sym("et"), 1n], 1n, [sym("call"), "rt_w1d_nan_cand", sym("el")]]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("ec"), 2n],
                          [sym("progn"), [sym("set!"), sym("res"), 1n], [sym("break")]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("ec"), 1n],
                          [
                            sym("progn"),
                            [
                              sym("if"),
                              [sym(">="), sym("s_len"), sym("s_cap")],
                              [
                                sym("let"),
                                [
                                  [
                                    sym("other_b"),
                                    sym("i64"),
                                    [sym("if"), [sym("=="), sym("v_cap"), 64n], 0n, [sym("shl"), sym("v_cap"), 3n]]
                                  ]
                                ],
                                [
                                  sym("let-mv"),
                                  [[sym("ns"), sym("i64")], [sym("err"), sym("i64")]],
                                  [
                                    sym("call"),
                                    "rt_w1d_has_nan_s_grow",
                                    sym("tc"),
                                    sym("s_ptr"),
                                    sym("s_cap"),
                                    sym("s_len"),
                                    sym("other_b")
                                  ],
                                  [
                                    sym("if"),
                                    [sym("!="), sym("err"), 0n],
                                    [sym("progn"), [sym("set!"), sym("res"), sym("err")], [sym("break")]]
                                  ],
                                  [sym("set!"), sym("s_ptr"), sym("ns")],
                                  [
                                    sym("set!"),
                                    sym("s_cap"),
                                    [sym("if"), [sym("=="), sym("s_cap"), 64n], 512n, [sym("shl"), sym("s_cap"), 1n]]
                                  ]
                                ]
                              ]
                            ],
                            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("s_ptr")], sym("s_len"), 8n, 0n, sym("el")],
                            [sym("set!"), sym("s_len"), [sym("+"), sym("s_len"), 1n]]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ],
              [sym("if"), [sym("!="), sym("res"), 0n], [sym("break")]],
              [sym("set!"), sym("cur"), 0n],
              [sym("continue")]
            ]
          ]
        ]
      ],
      [sym("set!"), sym("cur"), 0n]
    ]
  ];
}

/**
 * Rebuilds the oversized `rt_w1d_has_nan` routine form from inline quoted heads and same-shard
 * pieces so no helper exceeds the function size cap; the result is `equal` to the original.
 */
// local
function xaAirRtW1dHasNanForm(): unknown {
  return xaAirRtW1dConcat(
    [
      [
        sym("routine"),
        "rt_w1d_has_nan",
        [[sym("root_w"), sym("i64")]],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")]
      ],
      [
        xaAirRtW1dConcat(
          [
            [
              sym("let*"),
              [
                [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                [
                  sym("slim"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504n]], 0n]
                ],
                [
                  sym("is_sb"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
                    1n,
                    0n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]],
                [sym("progn"), [sym("call-void"), "rt_sb_stack_err"], [sym("ret"), 0n]]
              ]
            ],
            [
              xaAirRtW1dConcat(
                [
                  xaAirRtW1dHasNanPiece1(),
                  [xaAirRtW1dConcat([xaAirRtW1dHasNanPiece2(), xaAirRtW1dHasNanPiece3()])],
                  [
                    [
                      sym("if"),
                      [sym("!="), sym("v_cap"), 64n],
                      [sym("sys-void"), sym("munmap"), sym("v_ptr"), [sym("shl"), sym("v_cap"), 3n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("s_cap"), 64n],
                      [sym("sys-void"), sym("munmap"), sym("s_ptr"), [sym("shl"), sym("s_cap"), 3n]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("res"), 2n],
                      [sym("progn"), [sym("call-void"), "rt_sandbox_fuel_err"], [sym("ret"), 0n]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("res"), 3n],
                      [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), 0n]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("res"), 4n],
                      [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]
                    ],
                    [sym("ret"), sym("res")]
                  ]
                ]
              )
            ]
          ]
        )
      ]
    ]
  );
}

/**
 * Piece 1 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
 */
// local
function xaAirRtW1dEqRecPiece1(): unknown {
  return [
    sym("while"),
    [sym("=="), 1n, 1n],
    [
      sym("if"),
      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
      [sym("call-void"), "rt_w1d_sb_charge", 1n]
    ],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), sym("ta"), 1n],
        [
          sym("or"),
          [sym("<"), sym("rem"), 2n],
          [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]]
        ]
      ],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("rem"), 1n], 0n],
        [sym("ret"), 2n],
        [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0n]]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("ta"), 1n],
      [
        sym("let*"),
        [
          [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 1n]],
          [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 1n]],
          [sym("ha"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 8n]],
          [sym("hb"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 8n]],
          [sym("haw"), sym("i64"), [sym("val->i64"), sym("ha")]],
          [sym("hbw"), sym("i64"), [sym("val->i64"), sym("hb")]],
          [sym("ht"), sym("i64"), [sym("and"), sym("haw"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("haw"), sym("hbw")],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("ht"), 1n], [sym("=="), sym("ht"), 5n]],
            [
              sym("let"),
              [
                [
                  sym("r"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                    [sym("call"), "rt_w1d_eq_self_fast", sym("haw")],
                    [sym("call"), "rt_w1d_eq_rec", sym("ha"), sym("hb"), sym("nrem"), sym("slim")]
                  ]
                ]
              ],
              [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
            ]
          ],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), sym("ht"), [sym("and"), sym("hbw"), 7n]],
                [sym("=="), sym("ht"), 0n],
                [sym("=="), sym("ht"), 3n],
                [sym("=="), sym("ht"), 4n],
                [sym("=="), sym("ht"), 7n]
              ],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [sym("and"), [sym("=="), sym("ht"), 2n], [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]],
              [
                sym("let"),
                [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("haw")], 6n]]],
                [
                  sym("if"),
                  [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hbw")], 6n]],
                  [sym("ret"), 0n]
                ],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [
                      sym("call"),
                      "rt_w1d_eq_bytes_raw",
                      [sym("+"), sym("haw"), 14n],
                      sym("la"),
                      [sym("+"), sym("hbw"), 14n],
                      sym("la")
                    ],
                    0n
                  ],
                  [sym("ret"), 0n]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("r"),
                    sym("i64"),
                    [sym("call"), "rt_w1d_eq_rec", sym("ha"), sym("hb"), sym("nrem"), sym("slim")]
                  ]
                ],
                [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
              ]
            ]
          ]
        ],
        [
          sym("set!"),
          sym("ca"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 1n]], 16n]
        ],
        [
          sym("set!"),
          sym("cb"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 1n]], 16n]
        ],
        [sym("set!"), sym("wa"), [sym("val->i64"), sym("ca")]],
        [sym("set!"), sym("wb"), [sym("val->i64"), sym("cb")]],
        [sym("set!"), sym("ta"), [sym("and"), sym("wa"), 7n]],
        [
          sym("if"),
          [sym("=="), sym("wa"), sym("wb")],
          [
            sym("progn"),
            [sym("if"), [sym("and"), [sym("!="), sym("ta"), 1n], [sym("!="), sym("ta"), 5n]], [sym("ret"), 1n]],
            [
              sym("if"),
              [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("tailcall"), "rt_w1d_eq_self_fast", sym("wa")]
            ],
            [
              sym("let"),
              [[sym("sk"), sym("i64"), [sym("call"), "rt_w1d_eq_self_kind", sym("wa")]]],
              [sym("if"), [sym("=="), sym("sk"), 0n], [sym("ret"), 1n]],
              [
                sym("if"),
                [sym("=="), sym("sk"), 2n],
                [sym("ret"), [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan", sym("wa")], 0n], 1n, 0n]]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7n]], [sym("=="), sym("ta"), 0n]],
          [sym("ret"), 0n]
        ],
        [sym("continue")]
      ]
    ]
  ];
}

/**
 * Piece 2 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
 */
// local
function xaAirRtW1dEqRecPiece2(): unknown {
  return [
    sym("let*"),
    [
      [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 5n]],
      [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 5n]],
      [sym("hdra"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 0n]],
      [sym("hdrb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 0n]],
      [sym("suba"), sym("i64"), [sym("and"), sym("hdra"), 248n]],
      [sym("subb"), sym("i64"), [sym("and"), sym("hdrb"), 248n]]
    ],
    [
      sym("if"),
      [sym("!="), sym("suba"), sym("subb")],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("suba"), 152n], [sym("=="), sym("subb"), 104n]],
          [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 1n, sym("nrem"), sym("slim")]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("suba"), 104n], [sym("=="), sym("subb"), 152n]],
          [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 1n, sym("nrem"), sym("slim")]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("suba"), 120n], [sym("=="), sym("subb"), 104n]],
          [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("ca"), sym("cb"), 0n, sym("nrem"), sym("slim")]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("suba"), 104n], [sym("=="), sym("subb"), 120n]],
          [sym("tailcall"), "rt_w1d_eq_cross_struct", sym("cb"), sym("ca"), 0n, sym("nrem"), sym("slim")]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("suba"), 72n],
      [
        sym("ret"),
        [
          sym("if"),
          [
            sym("=="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]
          ],
          1n,
          0n
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("suba"), 216n],
      [
        sym("ret"),
        [
          sym("if"),
          [
            sym("f=="),
            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pa_i")], 8n],
            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pb_i")], 8n]
          ],
          1n,
          0n
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("suba"), 200n],
      [
        sym("let"),
        [
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 24n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 24n]]
        ],
        [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("bsa"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 8n]],
            [sym("bsb"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 8n]],
            [
              sym("oa"),
              sym("i64"),
              [
                sym("+"),
                [sym("+"), [sym("-"), [sym("val->i64"), sym("bsa")], 2n], 16n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 16n]
              ]
            ],
            [
              sym("ob"),
              sym("i64"),
              [
                sym("+"),
                [sym("+"), [sym("-"), [sym("val->i64"), sym("bsb")], 2n], 16n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 16n]
              ]
            ]
          ],
          [sym("tailcall"), "rt_w1d_eq_bytes", sym("oa"), sym("ob"), sym("la")]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("suba"), 168n],
      [
        sym("let"),
        [
          [sym("ca_cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
          [sym("cb_cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]]
        ],
        [sym("if"), [sym("!="), sym("ca_cnt"), sym("cb_cnt")], [sym("ret"), 0n]],
        [sym("if"), [sym("=="), sym("ca_cnt"), 0n], [sym("ret"), 1n]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("rem"), 2n],
            [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("rem"), 1n], 0n],
            [sym("ret"), 2n],
            [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("tailcall"),
            "rt_w1d_hnode_eq_sb",
            [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 16n],
            [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 16n],
            sym("nrem"),
            sym("slim")
          ]
        ],
        [
          sym("tailcall"),
          "rt_w1d_hnode_eq",
          [sym("load"), sym("val"), [sym("i64->ptr"), sym("pa_i")], 16n],
          [sym("load"), sym("val"), [sym("i64->ptr"), sym("pb_i")], 16n],
          sym("nrem"),
          sym("slim")
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("suba"), 104n],
      [
        sym("let"),
        [
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]]
        ],
        [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
        [sym("if"), [sym("=="), sym("la"), 0n], [sym("ret"), 1n]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<"), sym("rem"), 2n],
            [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("rem"), 1n], 0n],
            [sym("ret"), 2n],
            [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("la"), 1n]]
        ],
        [
          sym("let"),
          [[sym("k"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("la")],
            [
              sym("let*"),
              [
                [
                  sym("ea"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 5n]],
                    sym("k"),
                    8n,
                    16n
                  ]
                ],
                [
                  sym("eb"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 5n]],
                    sym("k"),
                    8n,
                    16n
                  ]
                ],
                [sym("eaw"), sym("i64"), [sym("val->i64"), sym("ea")]],
                [sym("ebw"), sym("i64"), [sym("val->i64"), sym("eb")]],
                [sym("et"), sym("i64"), [sym("and"), sym("eaw"), 7n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("eaw"), sym("ebw")],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("et"), 1n], [sym("=="), sym("et"), 5n]],
                  [
                    sym("let"),
                    [
                      [
                        sym("r"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                          [sym("call"), "rt_w1d_eq_self_fast", sym("eaw")],
                          [sym("call"), "rt_w1d_eq_rec", sym("ea"), sym("eb"), sym("nrem"), sym("slim")]
                        ]
                      ]
                    ],
                    [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
                  ]
                ],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("!="), sym("et"), [sym("and"), sym("ebw"), 7n]],
                      [sym("=="), sym("et"), 0n],
                      [sym("=="), sym("et"), 3n],
                      [sym("=="), sym("et"), 4n],
                      [sym("=="), sym("et"), 7n]
                    ],
                    [sym("ret"), 0n]
                  ],
                  [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("et"), 2n], [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]],
                    [
                      sym("let"),
                      [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("eaw")], 6n]]],
                      [
                        sym("if"),
                        [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ebw")], 6n]],
                        [sym("ret"), 0n]
                      ],
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [
                            sym("call"),
                            "rt_w1d_eq_bytes_raw",
                            [sym("+"), sym("eaw"), 14n],
                            sym("la"),
                            [sym("+"), sym("ebw"), 14n],
                            sym("la")
                          ],
                          0n
                        ],
                        [sym("ret"), 0n]
                      ]
                    ],
                    [
                      sym("let"),
                      [
                        [
                          sym("r"),
                          sym("i64"),
                          [sym("call"), "rt_w1d_eq_rec", sym("ea"), sym("eb"), sym("nrem"), sym("slim")]
                        ]
                      ],
                      [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
                    ]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("suba"), 136n],
      [
        sym("let"),
        [
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]]
        ],
        [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
        [
          sym("tailcall"),
          "rt_w1d_eq_bytes",
          [sym("+"), sym("pa_i"), 16n],
          [sym("+"), sym("pb_i"), 16n],
          [sym("shl"), sym("la"), 3n]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("suba"), 56n],
      [
        sym("let"),
        [
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]]
        ],
        [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("la"), 1n]]
        ],
        [
          sym("let"),
          [[sym("k"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("la")],
            [
              sym("if"),
              [
                sym("not"),
                [
                  sym("f=="),
                  [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 8n, 16n],
                  [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 8n, 16n]
                ]
              ],
              [sym("ret"), 0n]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("suba"), 88n],
      [
        sym("let"),
        [
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]]
        ],
        [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("la"), 1n]]
        ],
        [
          sym("let"),
          [[sym("k"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("la")],
            [
              sym("if"),
              [
                sym("not"),
                [
                  sym("f=="),
                  [sym("f32->f64"), [sym("loadx"), sym("f32"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 4n, 16n]],
                  [sym("f32->f64"), [sym("loadx"), sym("f32"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 4n, 16n]]
                ]
              ],
              [sym("ret"), 0n]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("suba"), 184n],
      [
        sym("let"),
        [
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]]
        ],
        [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
        [
          sym("tailcall"),
          "rt_w1d_eq_bytes",
          [sym("+"), [sym("-"), sym("wa"), 5n], 16n],
          [sym("+"), [sym("-"), sym("wb"), 5n], 16n],
          [sym("*"), sym("la"), 4n]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("suba"), 248n],
      [
        sym("let"),
        [
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]]
        ],
        [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
        [
          sym("tailcall"),
          "rt_w1d_eq_bytes",
          [sym("+"), [sym("-"), sym("wa"), 5n], 16n],
          [sym("+"), [sym("-"), sym("wb"), 5n], 16n],
          sym("la")
        ]
      ]
    ]
  ];
}

/**
 * Piece 3 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
 */
// local
function xaAirRtW1dEqRecPiece3(): unknown {
  return [
    [
      sym("if"),
      [sym("or"), [sym("=="), sym("suba"), 120n], [sym("=="), sym("suba"), 152n]],
      [
        sym("progn"),
        [sym("if"), [sym("!="), sym("hdra"), sym("hdrb")], [sym("ret"), 0n]],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("wa"), sym("wb")],
            [
              sym("or"),
              [sym("<"), sym("rem"), 2n],
              [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("rem"), 1n], 0n],
            [sym("ret"), 2n],
            [sym("progn"), [sym("call-void"), "rt_err_depth"], [sym("ret"), 0n]]
          ]
        ],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdra"), 8n], 16n], 3n]]],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("n"), 1n]]
          ],
          [
            sym("let"),
            [
              [
                sym("s0a"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ca")], 5n]], 8n]
              ],
              [
                sym("s0b"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cb")], 5n]], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("val->i64"), sym("s0a")], [sym("val->i64"), sym("s0b")]],
              [
                sym("let"),
                [
                  [
                    sym("r"),
                    sym("i64"),
                    [sym("call"), "rt_w1d_eq_rec", sym("s0a"), sym("s0b"), sym("nrem"), sym("slim")]
                  ]
                ],
                [sym("if"), [sym("!="), sym("r"), 1n], [sym("ret"), sym("r")]]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("k"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("k"), sym("n")],
              [
                sym("let"),
                [
                  [sym("pa_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ca")], 5n]],
                  [sym("pb_c"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cb")], 5n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("suba"), 120n],
                  [
                    sym("if"),
                    [
                      sym("not"),
                      [
                        sym("f=="),
                        [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pa_c")], sym("k"), 8n, 16n],
                        [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("pb_c")], sym("k"), 8n, 16n]
                      ]
                    ],
                    [sym("ret"), 0n]
                  ],
                  [
                    sym("if"),
                    [
                      sym("!="),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pa_c")], sym("k"), 8n, 16n],
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pb_c")], sym("k"), 8n, 16n]
                    ],
                    [sym("ret"), 0n]
                  ]
                ]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [sym("ret"), 1n]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Piece 4 of the oversized `rt_w1d_eq_rec` routine form: consecutive child forms of one
 * nested list, verbatim, spliced back in order by xa-air-rt-w1d-eq-rec-form.
 */
// local
function xaAirRtW1dEqRecPiece4(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("ta"), 2n],
      [
        sym("let*"),
        [
          [sym("oa"), sym("i64"), [sym("-"), sym("wa"), 2n]],
          [sym("ob"), sym("i64"), [sym("-"), sym("wb"), 2n]],
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oa")], 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob")], 8n]]
        ],
        [sym("if"), [sym("!="), sym("la"), sym("lb")], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("tailcall"),
            "rt_w1d_eq_bytes",
            [sym("+"), sym("oa"), 16n],
            [sym("+"), sym("ob"), 16n],
            sym("la")
          ],
          [
            sym("tailcall"),
            "rt_w1d_eq_bytes_raw",
            [sym("+"), sym("oa"), 16n],
            sym("la"),
            [sym("+"), sym("ob"), 16n],
            sym("lb")
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("ta"), 6n],
      [
        sym("let*"),
        [
          [sym("pa_i"), sym("i64"), [sym("-"), sym("wa"), 6n]],
          [sym("pb_i"), sym("i64"), [sym("-"), sym("wb"), 6n]],
          [sym("sa"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 8n]],
          [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 8n]],
          [sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa_i")], 16n]],
          [sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pb_i")], 16n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("!="), sym("sa"), sym("sb")], [sym("!="), sym("na"), sym("nb")]],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [sym(">"), sym("na"), 8n],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("na"), 3n]]
          ]
        ],
        [
          sym("let"),
          [[sym("k"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("k"), sym("na")],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pa_i")], sym("k"), 4n, 24n]
                ],
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pb_i")], sym("k"), 4n, 24n]
                ]
              ],
              [sym("ret"), 0n]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [sym("ret"), 0n]
  ];
}

/**
 * Rebuilds the oversized `rt_w1d_eq_rec` routine form from inline quoted heads and same-shard
 * pieces so no helper exceeds the function size cap; the result is `equal` to the original.
 */
// local
function xaAirRtW1dEqRecForm(): unknown {
  return xaAirRtW1dConcat(
    [
      [
        sym("routine"),
        "rt_w1d_eq_rec",
        [
          [sym("a"), sym("val")],
          [sym("b"), sym("val")],
          [sym("rem"), sym("i64")],
          [sym("slim"), sym("i64")]
        ],
        sym("->"),
        [sym("i64")],
        [sym("attrs"), sym("noguard")]
      ],
      [
        xaAirRtW1dConcat(
          [
            [
              sym("let*"),
              [
                [sym("wa0"), sym("i64"), [sym("val->i64"), sym("a")]],
                [sym("wb0"), sym("i64"), [sym("val->i64"), sym("b")]],
                [sym("ta0"), sym("i64"), [sym("and"), sym("wa0"), 7n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("wa0"), sym("wb0")],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("ta0"), 1n], [sym("!="), sym("ta0"), 5n]],
                    [sym("ret"), 1n]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
                    [sym("tailcall"), "rt_w1d_eq_self_fast", sym("wa0")]
                  ],
                  [
                    sym("let"),
                    [[sym("sk"), sym("i64"), [sym("call"), "rt_w1d_eq_self_kind", sym("wa0")]]],
                    [sym("if"), [sym("=="), sym("sk"), 0n], [sym("ret"), 1n]],
                    [
                      sym("if"),
                      [sym("=="), sym("sk"), 2n],
                      [sym("ret"), [sym("if"), [sym("=="), [sym("call"), "rt_w1d_has_nan", sym("wa0")], 0n], 1n, 0n]]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("!="), sym("ta0"), [sym("and"), sym("wb0"), 7n]], [sym("=="), sym("ta0"), 0n]],
                [sym("ret"), 0n]
              ]
            ],
            [
              xaAirRtW1dConcat(
                [
                  [
                    sym("let"),
                    [
                      [sym("ca"), sym("val"), sym("a")],
                      [sym("cb"), sym("val"), sym("b")],
                      [sym("wa"), sym("i64"), sym("wa0")],
                      [sym("wb"), sym("i64"), sym("wb0")],
                      [sym("ta"), sym("i64"), sym("ta0")],
                      [sym("nrem"), sym("i64"), [sym("-"), sym("rem"), 2n]]
                    ]
                  ],
                  [
                    xaAirRtW1dConcat(
                      [
                        xaAirRtW1dEqRecPiece1(),
                        [
                          xaAirRtW1dConcat(
                            [
                              [sym("if"), [sym("=="), sym("ta"), 5n]],
                              [xaAirRtW1dConcat([xaAirRtW1dEqRecPiece2(), xaAirRtW1dEqRecPiece3()])]
                            ]
                          )
                        ],
                        xaAirRtW1dEqRecPiece4()
                      ]
                    )
                  ],
                  [[sym("ret"), 0n]]
                ]
              )
            ]
          ]
        )
      ]
    ]
  );
}

/**
 * Part 4 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_equal_slow` .. `rt_b_put` (6 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_equal_slow",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("s0"), sym("i64"), [sym("tc-load"), sym("stack-limit")]], [sym("slim"), sym("i64"), 0n]],
        [
          sym("if"),
          [sym("!="), sym("s0"), 0n],
          [
            sym("let"),
            [
              [
                sym("act"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("act"), 0n],
              [sym("set!"), sym("slim"), sym("s0")],
              [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n]]],
                [
                  sym("set!"),
                  sym("slim"),
                  [sym("if"), [sym("!="), sym("sb"), 0n], [sym("+"), sym("sb"), 20480n], sym("s0")]
                ]
              ]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_eq_rec", sym("a"), sym("b"), 1024n, sym("slim")]
      ]
    ],
    [
      sym("routine"),
      "rt_equal_bool",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
          [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("wa"), sym("wb")],
          [
            sym("progn"),
            [sym("if"), [sym("and"), [sym("!="), sym("ta"), 1n], [sym("!="), sym("ta"), 5n]], [sym("ret"), 1n]],
            [
              sym("if"),
              [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("tailcall"), "rt_w1d_eq_self_fast", sym("wa")]
            ],
            [
              sym("if"),
              [sym("=="), sym("ta"), 5n],
              [
                sym("let"),
                [
                  [
                    sym("sub"),
                    sym("i64"),
                    [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], -5n], 248n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("sub"), 216n],
                    [sym("!="), sym("sub"), 104n],
                    [sym("!="), sym("sub"), 168n],
                    [sym("!="), sym("sub"), 56n],
                    [sym("!="), sym("sub"), 88n],
                    [sym("!="), sym("sub"), 120n]
                  ],
                  [sym("ret"), 1n]
                ]
              ]
            ],
            [sym("tailcall"), "rt_w1d_equal_slow", sym("a"), sym("b")]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("!="), sym("ta"), [sym("and"), sym("wb"), 7n]], [sym("=="), sym("ta"), 0n]],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("ta"), 2n],
          [
            sym("if"),
            [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("let"),
              [[sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6n]]],
              [
                sym("if"),
                [sym("!="), sym("la"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6n]],
                [sym("ret"), 0n]
              ],
              [
                sym("if"),
                [sym("u<="), sym("la"), 16n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">="), sym("la"), 8n],
                    [
                      sym("ret"),
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [
                            sym("or"),
                            [
                              sym("xor"),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 14n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 14n]
                            ],
                            [
                              sym("xor"),
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 6n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 6n]
                            ]
                          ],
                          0n
                        ],
                        1n,
                        0n
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("la"), 4n],
                    [
                      sym("ret"),
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [
                            sym("or"),
                            [
                              sym("xor"),
                              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wa")], 14n]],
                              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("wb")], 14n]]
                            ],
                            [
                              sym("xor"),
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 10n]
                              ],
                              [
                                sym("zext"),
                                sym("i64"),
                                [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 10n]
                              ]
                            ]
                          ],
                          0n
                        ],
                        1n,
                        0n
                      ]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("la"), 0n], [sym("ret"), 1n]],
                  [
                    sym("if"),
                    [
                      sym("!="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wa")], 14n]],
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wb")], 14n]]
                    ],
                    [sym("ret"), 0n]
                  ],
                  [
                    sym("if"),
                    [
                      sym("!="),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("wa"), sym("la")]], 13n]
                      ],
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("wb"), sym("la")]], 13n]
                      ]
                    ],
                    [sym("ret"), 0n]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), sym("la"), 3n],
                      [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wa")], 15n]],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wb")], 15n]]
                      ]
                    ],
                    [sym("ret"), 0n]
                  ],
                  [sym("ret"), 1n]
                ]
              ],
              [
                sym("tailcall"),
                "rt_w1d_eq_bytes_raw",
                [sym("+"), sym("wa"), 14n],
                sym("la"),
                [sym("+"), sym("wb"), 14n],
                sym("la")
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("ta"), 3n], [sym("=="), sym("ta"), 4n], [sym("=="), sym("ta"), 7n]],
          [sym("ret"), 0n]
        ],
        [sym("tailcall"), "rt_w1d_equal_slow", sym("a"), sym("b")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_len",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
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
            sym("let*"),
            [
              [sym("vp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]],
              [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("vp"), 0n]],
              [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("sub"), 104n],
                [sym("=="), sym("sub"), 168n],
                [sym("=="), sym("sub"), 136n],
                [sym("=="), sym("sub"), 56n],
                [sym("=="), sym("sub"), 88n],
                [sym("=="), sym("sub"), 184n],
                [sym("=="), sym("sub"), 248n]
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("vp"), 8n], 3n]]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 200n],
              [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), sym("vp"), 24n], 3n]]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
              [sym("ret"), [sym("fix-word"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n]]]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_err_len_type_val", sym("v")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_raws_at",
      [[sym("col"), sym("val")], [sym("idx"), sym("val")], [sym("is_i64"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("hdr"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("col")], 5n]], 0n]
          ],
          [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n], 3n]],
          [sym("i"), sym("i64"), [sym("call"), "rt_w1d_idx_bounds", sym("idx"), sym("n")]],
          [sym("oc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("col")], 5n]]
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
            "rt_w1d_i64_to_val",
            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8n, 8n]
          ],
          [
            sym("tailcall"),
            "rt_f64_box",
            [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8n, 8n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_at",
      [[sym("col"), sym("val")], [sym("idx"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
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
              [sym("=="), sym("sub"), 104n],
              [sym("tailcall"), "rt_b_vec_ref", sym("col"), sym("idx")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 120n],
              [sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 152n],
              [sym("tailcall"), "rt_w1d_raws_at", sym("col"), sym("idx"), 1n]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 200n],
              [sym("tailcall"), "rt_b_slice_ref", sym("col"), sym("idx")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 136n],
              [sym("tailcall"), "rt_b_i64_vec_ref", sym("col"), sym("idx")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 56n],
              [sym("tailcall"), "rt_b_f64_vec_ref", sym("col"), sym("idx")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 88n],
              [sym("tailcall"), "rt_b_f32_vec_ref", sym("col"), sym("idx")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 184n],
              [sym("tailcall"), "rt_b_i32_vec_ref", sym("col"), sym("idx")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 248n],
              [sym("tailcall"), "rt_b_u8_vec_ref", sym("col"), sym("idx")]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_at"], sym("w")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_put",
      [[sym("col"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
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
              [sym("=="), sym("sub"), 168n],
              [sym("tailcall"), "rt_w1d_map_put_unchecked", sym("col"), sym("k"), sym("v")]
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
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 136n],
              [sym("tailcall"), "rt_b_i64_vec_set", sym("col"), sym("k"), sym("v")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 56n],
              [sym("tailcall"), "rt_b_f64_vec_set", sym("col"), sym("k"), sym("v")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 88n],
              [sym("tailcall"), "rt_b_f32_vec_set", sym("col"), sym("k"), sym("v")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 184n],
              [sym("tailcall"), "rt_b_i32_vec_set", sym("col"), sym("k"), sym("v")]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 248n],
              [sym("tailcall"), "rt_b_u8_vec_set", sym("col"), sym("k"), sym("v")]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_put"], sym("w")]
      ]
    ]
  ];
}

/**
 * Part 5 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_b_vec_ref` .. `rt_w1d_substring_clamp` (9 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart05(): unknown {
  return [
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
          [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_vref"], sym("wv")]
        ],
        [
          sym("let"),
          [
            [
              sym("sub"),
              sym("i64"),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5n], 248n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 104n],
            [
              sym("progn"),
              [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
              [
                sym("let"),
                [
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3n]],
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
                [sym("ret"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("wv")], sym("i"), 8n, 11n]]
              ]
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
          [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_vref"], sym("wv")]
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
        [sym("if"), [sym("!="), [sym("and"), sym("w"), 7n], 5n], [sym("tailcall"), "rt_prim_oob_val"]],
        [
          sym("let*"),
          [
            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n]],
            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 104n],
            [
              sym("ret"),
              [sym("fix-word"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n], 3n]]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
            [sym("ret"), [sym("fix-word"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n]]]
          ],
          [sym("tailcall"), "rt_prim_oob_val"]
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
          [sym("tailcall"), "rt_w1d_err_not_str_val"]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]],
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
            sym("ret"),
            [
              sym("fix-word"),
              [
                sym("shl"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], [sym("+"), 14n, sym("i")]]
                ],
                3n
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_string_ref",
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
          [sym("tailcall"), "rt_w1d_err_not_str_val"]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("let"),
          [
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]],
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
            sym("let"),
            [
              [
                sym("b"),
                sym("i64"),
                [
                  sym("zext"),
                  sym("i64"),
                  [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], [sym("+"), 14n, sym("i")]]
                ]
              ],
              [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24n]], 2n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_str_copy_finish",
      [[sym("cur"), sym("i64")], [sym("src"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>="), sym("n"), 64n],
        [
          sym("impl"),
          [
            sym("x86-64"),
            [sym("call-void"), "rt_w1f_u8_copy_avx", [sym("+"), sym("cur"), 16n], sym("src"), sym("n")]
          ],
          [
            sym("aarch64"),
            [sym("call-void"), "rt_w1f_u8_copy_avx", [sym("+"), sym("cur"), 16n], sym("src"), sym("n")]
          ],
          [
            sym("portable"),
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]],
              [sym("i64->ptr"), sym("src")],
              sym("n")
            ]
          ]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]],
          [sym("i64->ptr"), sym("src")],
          sym("n")
        ]
      ],
      [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
    ],
    [
      sym("routine"),
      "rt_w1d_substring_slow",
      [[sym("s"), sym("val")], [sym("si"), sym("i64")], [sym("sub_len"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("sub_len")]],
          [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
          [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]]
        ],
        [
          sym("if"),
          [sym("u>="), sym("sub_len"), 64n],
          [
            sym("impl"),
            [
              sym("x86-64"),
              [
                sym("call-void"),
                "rt_w1f_u8_copy_avx",
                [sym("+"), sym("oo"), 16n],
                [sym("+"), [sym("+"), sym("os"), 16n], sym("si")],
                sym("sub_len")
              ]
            ],
            [
              sym("aarch64"),
              [
                sym("call-void"),
                "rt_w1f_u8_copy_avx",
                [sym("+"), sym("oo"), 16n],
                [sym("+"), [sym("+"), sym("os"), 16n], sym("si")],
                sym("sub_len")
              ]
            ],
            [
              sym("portable"),
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("os"), 16n], sym("si")]],
                sym("sub_len")
              ]
            ]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("os"), 16n], sym("si")]],
            sym("sub_len")
          ]
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_substring_sb",
      [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]],
          [sym("si"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("start")], 3n]],
          [sym("ei"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("end")], 3n]]
        ],
        [
          sym("if"),
          [sym("<"), sym("si"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("si"), [sym("+"), sym("si"), sym("slen")]],
            [sym("if"), [sym("<"), sym("si"), 0n], [sym("set!"), sym("si"), 0n]]
          ]
        ],
        [sym("if"), [sym(">"), sym("si"), sym("slen")], [sym("set!"), sym("si"), sym("slen")]],
        [
          sym("if"),
          [sym("<"), sym("ei"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("ei"), [sym("+"), sym("ei"), sym("slen")]],
            [sym("if"), [sym("<"), sym("ei"), 0n], [sym("set!"), sym("ei"), 0n]]
          ]
        ],
        [sym("if"), [sym(">"), sym("ei"), sym("slen")], [sym("set!"), sym("ei"), sym("slen")]],
        [
          sym("let"),
          [[sym("sub_len"), sym("i64"), [sym("-"), sym("ei"), sym("si")]]],
          [
            sym("if"),
            [sym("<="), sym("sub_len"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w1d_sb_charge", 1n],
              [sym("ret"), [sym("data"), "rt_d_empty"]]
            ]
          ],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("sub_len"), 6n]]],
          [
            sym("if"),
            [sym("=="), sym("sub_len"), 1n],
            [
              sym("let"),
              [
                [
                  sym("b"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], [sym("+"), 14n, sym("si")]]
                  ]
                ],
                [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24n]], 2n]]]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("si"), 0n], [sym("=="), sym("sub_len"), sym("slen")]],
            [sym("ret"), sym("s")]
          ],
          [sym("tailcall"), "rt_w1d_substring_slow", sym("s"), sym("si"), sym("sub_len")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_str_copy_med",
      [[sym("cur"), sym("i64")], [sym("src"), sym("i64")], [sym("len"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]]
        ],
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
          [sym("-"), sym("len"), 32n],
          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("len"), 32n]]
        ],
        [
          sym("vstore"),
          [sym("vec"), sym("i8"), 16n],
          sym("dp"),
          [sym("-"), sym("len"), 16n],
          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("len"), 16n]]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_substring_clamp",
      [
        [sym("ws"), sym("i64")],
        [sym("si_in"), sym("i64")],
        [sym("ei_in"), sym("i64")],
        [sym("slen"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("si"), sym("i64"), sym("si_in")], [sym("ei"), sym("i64"), sym("ei_in")]],
        [
          sym("if"),
          [sym("<"), sym("si"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("si"), [sym("+"), sym("si"), sym("slen")]],
            [sym("if"), [sym("<"), sym("si"), 0n], [sym("set!"), sym("si"), 0n]]
          ]
        ],
        [sym("if"), [sym(">"), sym("si"), sym("slen")], [sym("set!"), sym("si"), sym("slen")]],
        [
          sym("if"),
          [sym("<"), sym("ei"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("ei"), [sym("+"), sym("ei"), sym("slen")]],
            [sym("if"), [sym("<"), sym("ei"), 0n], [sym("set!"), sym("ei"), 0n]]
          ]
        ],
        [sym("if"), [sym(">"), sym("ei"), sym("slen")], [sym("set!"), sym("ei"), sym("slen")]],
        [
          sym("let"),
          [[sym("sub_len"), sym("i64"), [sym("-"), sym("ei"), sym("si")]]],
          [sym("if"), [sym("<="), sym("sub_len"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
          [
            sym("if"),
            [sym("=="), sym("sub_len"), 1n],
            [
              sym("let"),
              [
                [
                  sym("b"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], [sym("+"), 14n, sym("si")]]
                  ]
                ],
                [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24n]], 2n]]]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("si"), 0n], [sym("=="), sym("sub_len"), sym("slen")]],
            [sym("ret"), [sym("i64->val"), sym("ws")]]
          ],
          [sym("tailcall"), "rt_w1d_substring_alloc", sym("ws"), sym("si"), sym("sub_len")]
        ]
      ]
    ]
  ];
}

/**
 * Part 6 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_substring_alloc` .. `rt_w1d_str_append2_copy_long` (5 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_substring_alloc",
      [[sym("ws"), sym("i64")], [sym("si"), sym("i64")], [sym("sub_len"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("sub_len"), 24n], -8n]],
          [sym("cur"), sym("i64"), [sym("hp-get")]],
          [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("nxt"), [sym("hl-get")]],
          [sym("tailcall"), "rt_w1d_substring_slow", [sym("i64->val"), sym("ws")], sym("si"), sym("sub_len")]
        ],
        [sym("hp-set"), sym("nxt")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8n, 0n],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("cur")],
          0n,
          [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("sub_len")],
        [
          sym("let"),
          [[sym("w"), sym("i64"), [sym("+"), sym("ws"), sym("si")]]],
          [
            sym("if"),
            [sym("u<="), sym("sub_len"), 16n],
            [
              sym("if"),
              [sym("u>="), sym("sub_len"), 8n],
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
                  [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                  8n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 6n]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("sub_len"), 4n],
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
                    [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                    12n,
                    [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 10n]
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
                    [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                    14n,
                    [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 12n]
                  ],
                  [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("u<="), sym("sub_len"), 32n],
            [
              sym("progn"),
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                [sym("i64->ptr"), sym("cur")],
                16n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], [sym("i64->ptr"), sym("w")], 14n]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                0n,
                [
                  sym("vload"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]],
                  -2n
                ]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
            ]
          ],
          [
            sym("if"),
            [sym("u>"), sym("sub_len"), 64n],
            [sym("tailcall"), "rt_w1d_str_copy_finish", sym("cur"), [sym("+"), sym("w"), 14n], sym("sub_len")],
            [sym("tailcall"), "rt_w1d_str_copy_med", sym("cur"), [sym("+"), sym("w"), 14n], sym("sub_len")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_substring",
      [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("w1"), sym("i64"), [sym("val->i64"), sym("start")]],
          [sym("w2"), sym("i64"), [sym("val->i64"), sym("end")]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2n], [sym("or"), sym("w1"), sym("w2")]], 7n],
            0n
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
            [sym("tailcall"), "rt_w1d_err_not_str_val"],
            [sym("tailcall"), "rt_w1d_err_not_num_val"]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("tailcall"),
            "rt_w1d_substring_sb",
            [sym("i64->val"), sym("ws")],
            [sym("i64->val"), sym("w1")],
            [sym("i64->val"), sym("w2")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]],
            [sym("si"), sym("i64"), [sym("sar"), sym("w1"), 3n]],
            [sym("ei"), sym("i64"), [sym("sar"), sym("w2"), 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("u>"), sym("si"), sym("slen")], [sym("u>"), sym("ei"), sym("slen")]],
            [sym("tailcall"), "rt_w1d_substring_clamp", sym("ws"), sym("si"), sym("ei"), sym("slen")]
          ],
          [
            sym("let"),
            [[sym("sub_len"), sym("i64"), [sym("-"), sym("ei"), sym("si")]]],
            [sym("if"), [sym("<="), sym("sub_len"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
            [
              sym("if"),
              [sym("=="), sym("sub_len"), 1n],
              [
                sym("let"),
                [
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ws")], [sym("+"), 14n, sym("si")]]
                    ]
                  ],
                  [sym("tbl"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]]]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("tbl"), [sym("*"), sym("b"), 24n]], 2n]]]
              ]
            ],
            [sym("if"), [sym("=="), sym("sub_len"), sym("slen")], [sym("ret"), [sym("i64->val"), sym("ws")]]],
            [
              sym("if"),
              [sym("u>"), sym("sub_len"), 32n],
              [sym("tailcall"), "rt_w1d_substring_alloc", sym("ws"), sym("si"), sym("sub_len")]
            ],
            [
              sym("let*"),
              [
                [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("sub_len"), 24n], -8n]],
                [sym("cur"), sym("i64"), [sym("hp-get")]],
                [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
              ],
              [
                sym("if"),
                [sym("u>"), sym("nxt"), [sym("hl-get")]],
                [sym("tailcall"), "rt_w1d_substring_slow", [sym("i64->val"), sym("ws")], sym("si"), sym("sub_len")]
              ],
              [sym("hp-set"), sym("nxt")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nxt")], -8n, 0n],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("cur")],
                0n,
                [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("sub_len")],
              [
                sym("let"),
                [[sym("w"), sym("i64"), [sym("+"), sym("ws"), sym("si")]]],
                [
                  sym("if"),
                  [sym("u<="), sym("sub_len"), 16n],
                  [
                    sym("if"),
                    [sym("u>="), sym("sub_len"), 8n],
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
                        [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                        8n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 6n]
                      ],
                      [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
                    ],
                    [
                      sym("if"),
                      [sym("u>="), sym("sub_len"), 4n],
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
                          [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                          12n,
                          [sym("load"), sym("i32"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 10n]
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
                          [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                          14n,
                          [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]], 12n]
                        ],
                        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
                      ]
                    ]
                  ]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("cur")],
                  16n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], [sym("i64->ptr"), sym("w")], 14n]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), [sym("+"), sym("cur"), sym("sub_len")]],
                  0n,
                  [
                    sym("vload"),
                    [sym("vec"), sym("i8"), 16n],
                    [sym("i64->ptr"), [sym("+"), sym("w"), sym("sub_len")]],
                    -2n
                  ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_str_append2_slow",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("la"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 6n]
          ],
          [
            sym("lb"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 6n]
          ],
          [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("la"), sym("lb")]]],
          [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
          [sym("oa"), sym("i64"), [sym("-"), [sym("val->i64"), sym("a")], 2n]],
          [sym("ob"), sym("i64"), [sym("-"), [sym("val->i64"), sym("b")], 2n]]
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]],
          [sym("i64->ptr"), [sym("+"), sym("oa"), 16n]],
          sym("la")
        ],
        [
          sym("memcpy"),
          [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16n], sym("la")]],
          [sym("i64->ptr"), [sym("+"), sym("ob"), 16n]],
          sym("lb")
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_str_append2_sb",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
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
        ],
        [
          sym("if"),
          [sym("=="), sym("la"), 0n],
          [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1n], [sym("ret"), sym("b")]]
        ],
        [
          sym("if"),
          [sym("=="), sym("lb"), 0n],
          [sym("progn"), [sym("call-void"), "rt_w1d_sb_charge", 1n], [sym("ret"), sym("a")]]
        ],
        [
          sym("call-void"),
          "rt_w1d_sb_charge",
          [sym("+"), 1n, [sym("shr"), [sym("+"), sym("la"), sym("lb")], 6n]]
        ],
        [sym("tailcall"), "rt_w1d_str_append2_slow", sym("a"), sym("b")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_str_append2_copy_long",
      [
        [sym("cur"), sym("i64")],
        [sym("wa"), sym("i64")],
        [sym("wb"), sym("i64")],
        [sym("la"), sym("i64")],
        [sym("lb"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("memcpy"),
        [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]],
        [sym("i64->ptr"), [sym("+"), sym("wa"), 14n]],
        sym("la")
      ],
      [
        sym("memcpy"),
        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("cur"), 16n], sym("la")]],
        [sym("i64->ptr"), [sym("+"), sym("wb"), 14n]],
        sym("lb")
      ],
      [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
    ]
  ];
}

/**
 * Part 7 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_str_append2_fill` .. `rt_w1d_str_append_fill` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_str_append2_fill",
      [
        [sym("cur"), sym("i64")],
        [sym("wa"), sym("i64")],
        [sym("wb"), sym("i64")],
        [sym("la"), sym("i64")],
        [sym("lb"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("da"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
          [sym("sa"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wa"), 14n]]]
        ],
        [
          sym("if"),
          [sym(">="), sym("la"), 8n],
          [
            sym("if"),
            [sym("<="), sym("la"), 16n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("da"), 0n, [sym("load"), sym("i64"), sym("sa"), 0n]],
              [
                sym("store"),
                sym("i64"),
                sym("da"),
                [sym("-"), sym("la"), 8n],
                [sym("load"), sym("i64"), sym("sa"), [sym("-"), sym("la"), 8n]]
              ]
            ],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("da"), 0n, [sym("load"), sym("i64"), sym("sa"), 0n]],
              [sym("store"), sym("i64"), sym("da"), 8n, [sym("load"), sym("i64"), sym("sa"), 8n]],
              [
                sym("store"),
                sym("i64"),
                sym("da"),
                [sym("-"), sym("la"), 16n],
                [sym("load"), sym("i64"), sym("sa"), [sym("-"), sym("la"), 16n]]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("da"),
                [sym("-"), sym("la"), 8n],
                [sym("load"), sym("i64"), sym("sa"), [sym("-"), sym("la"), 8n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym(">="), sym("la"), 4n],
            [
              sym("progn"),
              [sym("store"), sym("i32"), sym("da"), 0n, [sym("load"), sym("i32"), sym("sa"), 0n]],
              [
                sym("store"),
                sym("i32"),
                sym("da"),
                [sym("-"), sym("la"), 4n],
                [sym("load"), sym("i32"), sym("sa"), [sym("-"), sym("la"), 4n]]
              ]
            ],
            [
              sym("progn"),
              [sym("store"), sym("i8"), sym("da"), 0n, [sym("load"), sym("i8"), sym("sa"), 0n]],
              [
                sym("if"),
                [sym(">"), sym("la"), 1n],
                [sym("store"), sym("i8"), sym("da"), 1n, [sym("load"), sym("i8"), sym("sa"), 1n]]
              ],
              [
                sym("if"),
                [sym(">"), sym("la"), 2n],
                [sym("store"), sym("i8"), sym("da"), 2n, [sym("load"), sym("i8"), sym("sa"), 2n]]
              ]
            ]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [sym("db"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("cur"), 16n], sym("la")]]],
          [sym("sb"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wb"), 14n]]]
        ],
        [
          sym("if"),
          [sym(">="), sym("lb"), 8n],
          [
            sym("if"),
            [sym("<="), sym("lb"), 16n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("db"), 0n, [sym("load"), sym("i64"), sym("sb"), 0n]],
              [
                sym("store"),
                sym("i64"),
                sym("db"),
                [sym("-"), sym("lb"), 8n],
                [sym("load"), sym("i64"), sym("sb"), [sym("-"), sym("lb"), 8n]]
              ]
            ],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("db"), 0n, [sym("load"), sym("i64"), sym("sb"), 0n]],
              [sym("store"), sym("i64"), sym("db"), 8n, [sym("load"), sym("i64"), sym("sb"), 8n]],
              [
                sym("store"),
                sym("i64"),
                sym("db"),
                [sym("-"), sym("lb"), 16n],
                [sym("load"), sym("i64"), sym("sb"), [sym("-"), sym("lb"), 16n]]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("db"),
                [sym("-"), sym("lb"), 8n],
                [sym("load"), sym("i64"), sym("sb"), [sym("-"), sym("lb"), 8n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym(">="), sym("lb"), 4n],
            [
              sym("progn"),
              [sym("store"), sym("i32"), sym("db"), 0n, [sym("load"), sym("i32"), sym("sb"), 0n]],
              [
                sym("store"),
                sym("i32"),
                sym("db"),
                [sym("-"), sym("lb"), 4n],
                [sym("load"), sym("i32"), sym("sb"), [sym("-"), sym("lb"), 4n]]
              ]
            ],
            [
              sym("progn"),
              [sym("store"), sym("i8"), sym("db"), 0n, [sym("load"), sym("i8"), sym("sb"), 0n]],
              [
                sym("if"),
                [sym(">"), sym("lb"), 1n],
                [sym("store"), sym("i8"), sym("db"), 1n, [sym("load"), sym("i8"), sym("sb"), 1n]]
              ],
              [
                sym("if"),
                [sym(">"), sym("lb"), 2n],
                [sym("store"), sym("i8"), sym("db"), 2n, [sym("load"), sym("i8"), sym("sb"), 2n]]
              ]
            ]
          ]
        ]
      ],
      [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
    ],
    [
      sym("routine"),
      "rt_str_append2",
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
            [sym("!="), [sym("and"), sym("wa"), 7n], 2n],
            [sym("!="), [sym("and"), sym("wb"), 7n], 2n]
          ],
          [sym("tailcall"), "rt_w1d_err_not_str_val"]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("tailcall"),
            "rt_w1d_str_append2_sb",
            [sym("i64->val"), sym("wa")],
            [sym("i64->val"), sym("wb")]
          ]
        ],
        [
          sym("let"),
          [
            [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wa")], 6n]],
            [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wb")], 6n]]
          ],
          [sym("if"), [sym("=="), sym("la"), 0n], [sym("ret"), [sym("i64->val"), sym("wb")]]],
          [sym("if"), [sym("=="), sym("lb"), 0n], [sym("ret"), [sym("i64->val"), sym("wa")]]],
          [
            sym("if"),
            [sym("or"), [sym("u>"), sym("la"), 67108864n], [sym("u>"), sym("lb"), 67108864n]],
            [sym("tailcall"), "rt_err_str_big_val"]
          ],
          [
            sym("let"),
            [[sym("tot"), sym("i64"), [sym("+"), sym("la"), sym("lb")]]],
            [sym("if"), [sym("u>"), sym("tot"), 67108864n], [sym("tailcall"), "rt_err_str_big_val"]],
            [
              sym("let*"),
              [
                [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("tot"), 24n], -8n]],
                [sym("cur"), sym("i64"), [sym("hp-get")]],
                [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
                [
                  sym("tailcall"),
                  "rt_w1d_str_append2_slow",
                  [sym("i64->val"), sym("wa")],
                  [sym("i64->val"), sym("wb")]
                ]
              ],
              [sym("hp-set"), sym("nxt")],
              [
                sym("let"),
                [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]],
                [sym("store"), sym("i64"), sym("pp"), 8n, sym("tot")],
                [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16n, sym("tot")], [sym("trunc"), sym("i8"), 0n]]
              ],
              [
                sym("let"),
                [[sym("lb2"), sym("i64"), [sym("-"), sym("tot"), sym("la")]]],
                [
                  sym("if"),
                  [sym("or"), [sym("u>"), sym("la"), 32n], [sym("u>"), sym("lb2"), 32n]],
                  [
                    sym("tailcall"),
                    "rt_w1d_str_append2_copy_long",
                    sym("cur"),
                    sym("wa"),
                    sym("wb"),
                    sym("la"),
                    sym("lb2")
                  ]
                ],
                [
                  sym("tailcall"),
                  "rt_w1d_str_append2_fill",
                  sym("cur"),
                  sym("wa"),
                  sym("wb"),
                  sym("la"),
                  sym("lb2")
                ]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_str_append_copy_long",
      [[sym("cur"), sym("i64")], [sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("dst"), sym("i64"), [sym("+"), sym("cur"), 16n]], [sym("j"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("argc")],
          [
            sym("let*"),
            [
              [
                sym("ws"),
                sym("i64"),
                [sym("val->i64"), [sym("loadx"), sym("val"), sym("argv"), sym("j"), 8n, 0n]]
              ],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("slen"), 0n],
              [
                sym("progn"),
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("dst")],
                  [sym("i64->ptr"), [sym("+"), sym("ws"), 14n]],
                  sym("slen")
                ],
                [sym("set!"), sym("dst"), [sym("+"), sym("dst"), sym("slen")]]
              ]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_str_append_fill",
      [[sym("cur"), sym("i64")], [sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
          [sym("j"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("j"), sym("argc")],
          [
            sym("let*"),
            [
              [
                sym("ws"),
                sym("i64"),
                [sym("val->i64"), [sym("loadx"), sym("val"), sym("argv"), sym("j"), 8n, 0n]]
              ],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("slen"), 0n],
              [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14n]]]],
                [
                  sym("if"),
                  [sym(">="), sym("slen"), 8n],
                  [
                    sym("if"),
                    [sym("<="), sym("slen"), 16n],
                    [
                      sym("let"),
                      [[sym("o8"), sym("i64"), [sym("-"), sym("slen"), 8n]]],
                      [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("o8"), sym("i64"), [sym("-"), sym("slen"), 8n]],
                        [sym("o16"), sym("i64"), [sym("-"), sym("slen"), 16n]]
                      ],
                      [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                      [sym("store"), sym("i64"), sym("dst"), 8n, [sym("load"), sym("i64"), sym("sp"), 8n]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("slen"), 4n],
                    [
                      sym("let"),
                      [[sym("o4"), sym("i64"), [sym("-"), sym("slen"), 4n]]],
                      [sym("store"), sym("i32"), sym("dst"), 0n, [sym("load"), sym("i32"), sym("sp"), 0n]],
                      [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                    ],
                    [
                      sym("progn"),
                      [sym("store"), sym("i8"), sym("dst"), 0n, [sym("load"), sym("i8"), sym("sp"), 0n]],
                      [
                        sym("if"),
                        [sym(">"), sym("slen"), 1n],
                        [sym("store"), sym("i8"), sym("dst"), 1n, [sym("load"), sym("i8"), sym("sp"), 1n]]
                      ],
                      [
                        sym("if"),
                        [sym(">"), sym("slen"), 2n],
                        [sym("store"), sym("i8"), sym("dst"), 2n, [sym("load"), sym("i8"), sym("sp"), 2n]]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("slen")]]
              ]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
      ]
    ]
  ];
}

/**
 * Part 8 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_b_string_append` .. `rt_w1d_join_copy_long` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart08(): unknown {
  return [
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
      [sym("if"), [sym("<="), sym("argc"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
      [
        sym("if"),
        [sym("=="), sym("argc"), 1n],
        [
          sym("let*"),
          [
            [sym("s"), sym("val"), [sym("load"), sym("val"), sym("argv"), 0n]],
            [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
            [sym("tailcall"), "rt_w1d_err_not_str_val"]
          ],
          [sym("ret"), sym("s")]
        ]
      ],
      [
        sym("let"),
        [[sym("tot"), sym("i64"), 0n], [sym("big"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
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
              [
                sym("if"),
                [sym(">"), sym("argc"), 1030n],
                [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_efs_sapp"], sym("ws")],
                [sym("tailcall"), "rt_w1d_err_not_str_val"]
              ]
            ],
            [
              sym("let"),
              [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]],
              [sym("if"), [sym("u>"), sym("slen"), 67108864n], [sym("tailcall"), "rt_err_str_big_val"]],
              [sym("if"), [sym("u>"), sym("slen"), 32n], [sym("set!"), sym("big"), 1n]],
              [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("slen")]],
              [sym("if"), [sym("u>"), sym("tot"), 67108864n], [sym("tailcall"), "rt_err_str_big_val"]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("if"), [sym("=="), sym("tot"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [
          sym("let*"),
          [
            [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("tot"), 24n], -8n]],
            [sym("cur"), sym("i64"), [sym("hp-get")]],
            [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
            [sym("tailcall"), "rt_variadic_string_append", [null], sym("argc"), [sym("ptr->i64"), sym("argv")]]
          ],
          [sym("hp-set"), sym("nxt")],
          [
            sym("let"),
            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
            [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]],
            [sym("store"), sym("i64"), sym("pp"), 8n, sym("tot")],
            [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16n, sym("tot")], [sym("trunc"), sym("i8"), 0n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("!="), sym("big"), 0n], [sym("u>"), sym("tot"), 256n]],
            [sym("tailcall"), "rt_w1d_str_append_copy_long", sym("cur"), sym("argc"), sym("argv")]
          ],
          [sym("tailcall"), "rt_w1d_str_append_fill", sym("cur"), sym("argc"), sym("argv")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_string_join_slow",
      [[sym("lst"), sym("val")], [sym("sep"), sym("val")], [sym("tot"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot")]],
          [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
          [sym("c2"), sym("val"), sym("lst")],
          [
            sym("seplen"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sep")]], 6n]
          ],
          [sym("fst"), sym("i64"), 1n]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("c2")], 7n], 1n],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("fst"), 0n], [sym(">"), sym("seplen"), 0n]],
            [
              sym("progn"),
              [
                sym("memcpy"),
                [sym("i64->ptr"), sym("dst")],
                [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sep")], 14n]],
                sym("seplen")
              ],
              [sym("set!"), sym("dst"), [sym("+"), sym("dst"), sym("seplen")]]
            ]
          ],
          [sym("set!"), sym("fst"), 0n],
          [
            sym("let*"),
            [
              [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("c2")], 1n]]],
              [sym("el"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
              [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
              [sym("we"), sym("i64"), [sym("val->i64"), sym("el")]],
              [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("elen"), 0n],
              [
                sym("progn"),
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("dst")],
                  [sym("i64->ptr"), [sym("+"), sym("we"), 14n]],
                  sym("elen")
                ],
                [sym("set!"), sym("dst"), [sym("+"), sym("dst"), sym("elen")]]
              ]
            ],
            [sym("set!"), sym("c2"), sym("tl")]
          ]
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_string_join_sb",
      [[sym("lst"), sym("val")], [sym("sep"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1d_sb_charge", 1n],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("lst")], [sym("cnt"), sym("i64"), 0n], [sym("sum"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [sym("call-void"), "rt_w1d_sb_charge", 1n],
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
              [[sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]],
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
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sep")]], 6n]
            ],
            [
              sym("tot"),
              sym("i64"),
              [sym("+"), sym("sum"), [sym("*"), [sym("-"), sym("cnt"), 1n], sym("seplen")]]
            ]
          ],
          [sym("if"), [sym("=="), sym("tot"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
          [
            sym("call-void"),
            "rt_w1d_sb_charge",
            [sym("shr"), [sym("if"), [sym("u>"), sym("tot"), 67108864n], 67108864n, sym("tot")], 6n]
          ],
          [sym("tailcall"), "rt_w1d_string_join_slow", sym("lst"), sym("sep"), sym("tot")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_join_copy_long",
      [
        [sym("cur"), sym("i64")],
        [sym("lst"), sym("val")],
        [sym("sep"), sym("val")],
        [sym("seplen"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("dst"), sym("i64"), [sym("+"), sym("cur"), 16n]],
          [sym("c2"), sym("i64"), [sym("val->i64"), sym("lst")]],
          [sym("fst"), sym("i64"), 1n]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), sym("c2"), 7n], 1n],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("fst"), 0n], [sym(">"), sym("seplen"), 0n]],
            [
              sym("progn"),
              [
                sym("memcpy"),
                [sym("i64->ptr"), sym("dst")],
                [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sep")], 14n]],
                sym("seplen")
              ],
              [sym("set!"), sym("dst"), [sym("+"), sym("dst"), sym("seplen")]]
            ]
          ],
          [sym("set!"), sym("fst"), 0n],
          [
            sym("let*"),
            [
              [
                sym("we"),
                sym("i64"),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 7n]]
              ],
              [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("elen"), 0n],
              [
                sym("progn"),
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("dst")],
                  [sym("i64->ptr"), [sym("+"), sym("we"), 14n]],
                  sym("elen")
                ],
                [sym("set!"), sym("dst"), [sym("+"), sym("dst"), sym("elen")]]
              ]
            ],
            [
              sym("set!"),
              sym("c2"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 15n]]
            ]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
      ]
    ]
  ];
}

/**
 * Part 9 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_join_fill_nosep` .. `rt_w1d_join_nosep` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart09(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_join_fill_nosep",
      [[sym("cur"), sym("i64")], [sym("lw"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
          [sym("c2"), sym("i64"), sym("lw")]
        ],
        [
          sym("while"),
          [sym("!="), sym("c2"), 7n],
          [
            sym("let*"),
            [
              [
                sym("we"),
                sym("i64"),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 7n]]
              ],
              [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("elen"), 0n],
              [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("we"), 14n]]]],
                [
                  sym("if"),
                  [sym(">="), sym("elen"), 8n],
                  [
                    sym("if"),
                    [sym("<="), sym("elen"), 16n],
                    [
                      sym("let"),
                      [[sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8n]]],
                      [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8n]],
                        [sym("o16"), sym("i64"), [sym("-"), sym("elen"), 16n]]
                      ],
                      [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                      [sym("store"), sym("i64"), sym("dst"), 8n, [sym("load"), sym("i64"), sym("sp"), 8n]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("elen"), 4n],
                    [
                      sym("let"),
                      [[sym("o4"), sym("i64"), [sym("-"), sym("elen"), 4n]]],
                      [sym("store"), sym("i32"), sym("dst"), 0n, [sym("load"), sym("i32"), sym("sp"), 0n]],
                      [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                    ],
                    [
                      sym("progn"),
                      [sym("store"), sym("i8"), sym("dst"), 0n, [sym("load"), sym("i8"), sym("sp"), 0n]],
                      [
                        sym("if"),
                        [sym(">"), sym("elen"), 1n],
                        [sym("store"), sym("i8"), sym("dst"), 1n, [sym("load"), sym("i8"), sym("sp"), 1n]]
                      ],
                      [
                        sym("if"),
                        [sym(">"), sym("elen"), 2n],
                        [sym("store"), sym("i8"), sym("dst"), 2n, [sym("load"), sym("i8"), sym("sp"), 2n]]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("elen")]]
              ]
            ]
          ],
          [
            sym("set!"),
            sym("c2"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 15n]]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_join_nosep",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lw"), sym("i64"), [sym("val->i64"), sym("lst")]]],
        [sym("if"), [sym("=="), sym("lw"), 7n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [sym("if"), [sym("!="), [sym("and"), sym("lw"), 7n], 1n], [sym("tailcall"), "rt_err_pair_val"]],
        [
          sym("let"),
          [
            [
              sym("tl0"),
              sym("i64"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 15n]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("tl0"), 7n],
            [
              sym("let"),
              [[sym("el0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 7n]]],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("el0")], 7n], 2n],
                [sym("tailcall"), "rt_w1d_err_not_str_val"]
              ],
              [sym("ret"), sym("el0")]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("c"), sym("i64"), sym("lw")], [sym("tot"), sym("i64"), 0n], [sym("big"), sym("i64"), 0n]],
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
                [sym("tailcall"), "rt_w1d_err_not_str_val"]
              ],
              [
                sym("let"),
                [[sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]],
                [sym("if"), [sym("u>"), sym("elen"), 67108864n], [sym("tailcall"), "rt_err_str_big_val"]],
                [sym("if"), [sym("u>"), sym("elen"), 32n], [sym("set!"), sym("big"), 1n]],
                [sym("set!"), sym("tot"), [sym("+"), sym("tot"), sym("elen")]],
                [sym("if"), [sym("u>"), sym("tot"), 67108864n], [sym("tailcall"), "rt_err_str_big_val"]]
              ]
            ],
            [
              sym("set!"),
              sym("c"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15n]]
            ]
          ],
          [sym("if"), [sym("!="), sym("c"), 7n], [sym("tailcall"), "rt_err_pair_val"]],
          [sym("if"), [sym("=="), sym("tot"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("tot"), 24n], -8n]],
              [sym("cur"), sym("i64"), [sym("hp-get")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
              [
                sym("tailcall"),
                "rt_w1d_string_join_slow",
                [sym("i64->val"), sym("lw")],
                [sym("data"), "rt_d_empty"],
                sym("tot")
              ]
            ],
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("tot")],
              [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16n, sym("tot")], [sym("trunc"), sym("i8"), 0n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("!="), sym("big"), 0n], [sym("u>"), sym("tot"), 1024n]],
              [
                sym("tailcall"),
                "rt_w1d_join_copy_long",
                sym("cur"),
                [sym("i64->val"), sym("lw")],
                [sym("data"), "rt_d_empty"],
                0n
              ]
            ],
            [sym("tailcall"), "rt_w1d_join_fill_nosep", sym("cur"), sym("lw")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 10 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_join_fill_sep1` .. `rt_w1d_join_sep1` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart10(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_join_fill_sep1",
      [[sym("cur"), sym("i64")], [sym("lw"), sym("i64")], [sym("sepb"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
          [
            sym("w0"),
            sym("i64"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 7n]]
          ],
          [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w0")], 6n]],
          [
            sym("c2"),
            sym("i64"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 15n]]
          ]
        ],
        [
          sym("if"),
          [sym(">"), sym("e0"), 0n],
          [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("w0"), 14n]]]],
            [
              sym("if"),
              [sym(">="), sym("e0"), 8n],
              [
                sym("if"),
                [sym("<="), sym("e0"), 16n],
                [
                  sym("let"),
                  [[sym("o8"), sym("i64"), [sym("-"), sym("e0"), 8n]]],
                  [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                  [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                ],
                [
                  sym("let"),
                  [
                    [sym("o8"), sym("i64"), [sym("-"), sym("e0"), 8n]],
                    [sym("o16"), sym("i64"), [sym("-"), sym("e0"), 16n]]
                  ],
                  [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                  [sym("store"), sym("i64"), sym("dst"), 8n, [sym("load"), sym("i64"), sym("sp"), 8n]],
                  [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                  [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                ]
              ],
              [
                sym("if"),
                [sym(">="), sym("e0"), 4n],
                [
                  sym("let"),
                  [[sym("o4"), sym("i64"), [sym("-"), sym("e0"), 4n]]],
                  [sym("store"), sym("i32"), sym("dst"), 0n, [sym("load"), sym("i32"), sym("sp"), 0n]],
                  [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i8"), sym("dst"), 0n, [sym("load"), sym("i8"), sym("sp"), 0n]],
                  [
                    sym("if"),
                    [sym(">"), sym("e0"), 1n],
                    [sym("store"), sym("i8"), sym("dst"), 1n, [sym("load"), sym("i8"), sym("sp"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("e0"), 2n],
                    [sym("store"), sym("i8"), sym("dst"), 2n, [sym("load"), sym("i8"), sym("sp"), 2n]]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("e0")]]
          ]
        ],
        [
          sym("while"),
          [sym("!="), sym("c2"), 7n],
          [sym("store"), sym("i8"), sym("dst"), 0n, [sym("trunc"), sym("i8"), sym("sepb")]],
          [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), 1n]],
          [
            sym("let*"),
            [
              [
                sym("we"),
                sym("i64"),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 7n]]
              ],
              [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("elen"), 0n],
              [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("we"), 14n]]]],
                [
                  sym("if"),
                  [sym(">="), sym("elen"), 8n],
                  [
                    sym("if"),
                    [sym("<="), sym("elen"), 16n],
                    [
                      sym("let"),
                      [[sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8n]]],
                      [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8n]],
                        [sym("o16"), sym("i64"), [sym("-"), sym("elen"), 16n]]
                      ],
                      [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                      [sym("store"), sym("i64"), sym("dst"), 8n, [sym("load"), sym("i64"), sym("sp"), 8n]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("elen"), 4n],
                    [
                      sym("let"),
                      [[sym("o4"), sym("i64"), [sym("-"), sym("elen"), 4n]]],
                      [sym("store"), sym("i32"), sym("dst"), 0n, [sym("load"), sym("i32"), sym("sp"), 0n]],
                      [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                    ],
                    [
                      sym("progn"),
                      [sym("store"), sym("i8"), sym("dst"), 0n, [sym("load"), sym("i8"), sym("sp"), 0n]],
                      [
                        sym("if"),
                        [sym(">"), sym("elen"), 1n],
                        [sym("store"), sym("i8"), sym("dst"), 1n, [sym("load"), sym("i8"), sym("sp"), 1n]]
                      ],
                      [
                        sym("if"),
                        [sym(">"), sym("elen"), 2n],
                        [sym("store"), sym("i8"), sym("dst"), 2n, [sym("load"), sym("i8"), sym("sp"), 2n]]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("elen")]]
              ]
            ]
          ],
          [
            sym("set!"),
            sym("c2"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 15n]]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_join_sep1",
      [[sym("lst"), sym("val")], [sym("sepb"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lw"), sym("i64"), [sym("val->i64"), sym("lst")]]],
        [sym("if"), [sym("=="), sym("lw"), 7n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [sym("if"), [sym("!="), [sym("and"), sym("lw"), 7n], 1n], [sym("tailcall"), "rt_err_pair_val"]],
        [
          sym("let"),
          [
            [
              sym("tl0"),
              sym("i64"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 15n]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("tl0"), 7n],
            [
              sym("let"),
              [[sym("el0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 7n]]],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("el0")], 7n], 2n],
                [sym("tailcall"), "rt_w1d_err_not_str_val"]
              ],
              [sym("ret"), sym("el0")]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("c"), sym("i64"), sym("lw")], [sym("tot"), sym("i64"), -1n], [sym("big"), sym("i64"), 0n]],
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
                [sym("tailcall"), "rt_w1d_err_not_str_val"]
              ],
              [
                sym("let"),
                [[sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]],
                [sym("if"), [sym("u>"), sym("elen"), 67108864n], [sym("tailcall"), "rt_err_str_big_val"]],
                [sym("if"), [sym("u>"), sym("elen"), 32n], [sym("set!"), sym("big"), 1n]],
                [sym("set!"), sym("tot"), [sym("+"), [sym("+"), sym("tot"), sym("elen")], 1n]],
                [sym("if"), [sym("u>"), sym("tot"), 67108864n], [sym("tailcall"), "rt_err_str_big_val"]]
              ]
            ],
            [
              sym("set!"),
              sym("c"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15n]]
            ]
          ],
          [sym("if"), [sym("!="), sym("c"), 7n], [sym("tailcall"), "rt_err_pair_val"]],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("tot"), 24n], -8n]],
              [sym("cur"), sym("i64"), [sym("hp-get")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
              [
                sym("let"),
                [
                  [
                    sym("sep1"),
                    sym("val"),
                    [
                      sym("i64->val"),
                      [
                        sym("or"),
                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]], [sym("*"), sym("sepb"), 24n]],
                        2n
                      ]
                    ]
                  ]
                ],
                [sym("tailcall"), "rt_w1d_string_join_slow", [sym("i64->val"), sym("lw")], sym("sep1"), sym("tot")]
              ]
            ],
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("tot")],
              [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16n, sym("tot")], [sym("trunc"), sym("i8"), 0n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("!="), sym("big"), 0n], [sym("u>"), sym("tot"), 1024n]],
              [
                sym("let"),
                [
                  [
                    sym("sep1"),
                    sym("val"),
                    [
                      sym("i64->val"),
                      [
                        sym("or"),
                        [sym("+"), [sym("val->i64"), [sym("data"), "rt_d_byte_strs"]], [sym("*"), sym("sepb"), 24n]],
                        2n
                      ]
                    ]
                  ]
                ],
                [
                  sym("tailcall"),
                  "rt_w1d_join_copy_long",
                  sym("cur"),
                  [sym("i64->val"), sym("lw")],
                  sym("sep1"),
                  1n
                ]
              ]
            ],
            [sym("tailcall"), "rt_w1d_join_fill_sep1", sym("cur"), sym("lw"), sym("sepb")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 11 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_join_fill_sepN` .. `rt_b_string_join` (3 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart11(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_join_fill_sepN",
      [
        [sym("cur"), sym("i64")],
        [sym("lw"), sym("i64")],
        [sym("wsep"), sym("i64")],
        [sym("seplen"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("cur"), 16n]]],
          [
            sym("w0"),
            sym("i64"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 7n]]
          ],
          [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w0")], 6n]],
          [
            sym("c2"),
            sym("i64"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 15n]]
          ]
        ],
        [
          sym("if"),
          [sym(">"), sym("e0"), 0n],
          [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("w0"), 14n]]]],
            [
              sym("if"),
              [sym(">="), sym("e0"), 8n],
              [
                sym("if"),
                [sym("<="), sym("e0"), 16n],
                [
                  sym("let"),
                  [[sym("o8"), sym("i64"), [sym("-"), sym("e0"), 8n]]],
                  [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                  [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                ],
                [
                  sym("let"),
                  [
                    [sym("o8"), sym("i64"), [sym("-"), sym("e0"), 8n]],
                    [sym("o16"), sym("i64"), [sym("-"), sym("e0"), 16n]]
                  ],
                  [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                  [sym("store"), sym("i64"), sym("dst"), 8n, [sym("load"), sym("i64"), sym("sp"), 8n]],
                  [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                  [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                ]
              ],
              [
                sym("if"),
                [sym(">="), sym("e0"), 4n],
                [
                  sym("let"),
                  [[sym("o4"), sym("i64"), [sym("-"), sym("e0"), 4n]]],
                  [sym("store"), sym("i32"), sym("dst"), 0n, [sym("load"), sym("i32"), sym("sp"), 0n]],
                  [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i8"), sym("dst"), 0n, [sym("load"), sym("i8"), sym("sp"), 0n]],
                  [
                    sym("if"),
                    [sym(">"), sym("e0"), 1n],
                    [sym("store"), sym("i8"), sym("dst"), 1n, [sym("load"), sym("i8"), sym("sp"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("e0"), 2n],
                    [sym("store"), sym("i8"), sym("dst"), 2n, [sym("load"), sym("i8"), sym("sp"), 2n]]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("e0")]]
          ]
        ],
        [
          sym("while"),
          [sym("!="), sym("c2"), 7n],
          [
            sym("let"),
            [[sym("ssp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("wsep"), 14n]]]],
            [
              sym("if"),
              [sym(">="), sym("seplen"), 8n],
              [
                sym("let"),
                [[sym("so8"), sym("i64"), [sym("-"), sym("seplen"), 8n]]],
                [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("ssp"), 0n]],
                [
                  sym("store"),
                  sym("i64"),
                  sym("dst"),
                  sym("so8"),
                  [sym("load"), sym("i64"), sym("ssp"), sym("so8")]
                ]
              ],
              [
                sym("if"),
                [sym(">="), sym("seplen"), 4n],
                [
                  sym("let"),
                  [[sym("so4"), sym("i64"), [sym("-"), sym("seplen"), 4n]]],
                  [sym("store"), sym("i32"), sym("dst"), 0n, [sym("load"), sym("i32"), sym("ssp"), 0n]],
                  [
                    sym("store"),
                    sym("i32"),
                    sym("dst"),
                    sym("so4"),
                    [sym("load"), sym("i32"), sym("ssp"), sym("so4")]
                  ]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("i8"), sym("dst"), 0n, [sym("load"), sym("i8"), sym("ssp"), 0n]],
                  [sym("store"), sym("i8"), sym("dst"), 1n, [sym("load"), sym("i8"), sym("ssp"), 1n]],
                  [
                    sym("if"),
                    [sym(">"), sym("seplen"), 2n],
                    [sym("store"), sym("i8"), sym("dst"), 2n, [sym("load"), sym("i8"), sym("ssp"), 2n]]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("seplen")]],
          [
            sym("let*"),
            [
              [
                sym("we"),
                sym("i64"),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 7n]]
              ],
              [sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("elen"), 0n],
              [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("we"), 14n]]]],
                [
                  sym("if"),
                  [sym(">="), sym("elen"), 8n],
                  [
                    sym("if"),
                    [sym("<="), sym("elen"), 16n],
                    [
                      sym("let"),
                      [[sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8n]]],
                      [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("o8"), sym("i64"), [sym("-"), sym("elen"), 8n]],
                        [sym("o16"), sym("i64"), [sym("-"), sym("elen"), 16n]]
                      ],
                      [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("sp"), 0n]],
                      [sym("store"), sym("i64"), sym("dst"), 8n, [sym("load"), sym("i64"), sym("sp"), 8n]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o16"), [sym("load"), sym("i64"), sym("sp"), sym("o16")]],
                      [sym("store"), sym("i64"), sym("dst"), sym("o8"), [sym("load"), sym("i64"), sym("sp"), sym("o8")]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("elen"), 4n],
                    [
                      sym("let"),
                      [[sym("o4"), sym("i64"), [sym("-"), sym("elen"), 4n]]],
                      [sym("store"), sym("i32"), sym("dst"), 0n, [sym("load"), sym("i32"), sym("sp"), 0n]],
                      [sym("store"), sym("i32"), sym("dst"), sym("o4"), [sym("load"), sym("i32"), sym("sp"), sym("o4")]]
                    ],
                    [
                      sym("progn"),
                      [sym("store"), sym("i8"), sym("dst"), 0n, [sym("load"), sym("i8"), sym("sp"), 0n]],
                      [
                        sym("if"),
                        [sym(">"), sym("elen"), 1n],
                        [sym("store"), sym("i8"), sym("dst"), 1n, [sym("load"), sym("i8"), sym("sp"), 1n]]
                      ],
                      [
                        sym("if"),
                        [sym(">"), sym("elen"), 2n],
                        [sym("store"), sym("i8"), sym("dst"), 2n, [sym("load"), sym("i8"), sym("sp"), 2n]]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("dst"), [sym("ptr+"), sym("dst"), sym("elen")]]
              ]
            ]
          ],
          [
            sym("set!"),
            sym("c2"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c2")], 15n]]
          ]
        ],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 2n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_join_sepN",
      [[sym("lst"), sym("val")], [sym("sep"), sym("val")], [sym("seplen"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("lw"), sym("i64"), [sym("val->i64"), sym("lst")]],
          [sym("wsep"), sym("i64"), [sym("val->i64"), sym("sep")]]
        ],
        [sym("if"), [sym("=="), sym("lw"), 7n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [sym("if"), [sym("!="), [sym("and"), sym("lw"), 7n], 1n], [sym("tailcall"), "rt_err_pair_val"]],
        [
          sym("let"),
          [
            [
              sym("tl0"),
              sym("i64"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 15n]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("tl0"), 7n],
            [
              sym("let"),
              [[sym("el0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("lw")], 7n]]],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("el0")], 7n], 2n],
                [sym("tailcall"), "rt_w1d_err_not_str_val"]
              ],
              [sym("ret"), sym("el0")]
            ]
          ]
        ],
        [sym("if"), [sym("u>"), sym("seplen"), 67108864n], [sym("tailcall"), "rt_err_str_big_val"]],
        [
          sym("let"),
          [
            [sym("c"), sym("i64"), sym("lw")],
            [sym("tot"), sym("i64"), [sym("-"), 0n, sym("seplen")]],
            [sym("big"), sym("i64"), 0n]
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
                [sym("tailcall"), "rt_w1d_err_not_str_val"]
              ],
              [
                sym("let"),
                [[sym("elen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("we")], 6n]]],
                [sym("if"), [sym("u>"), sym("elen"), 67108864n], [sym("tailcall"), "rt_err_str_big_val"]],
                [sym("if"), [sym("u>"), sym("elen"), 32n], [sym("set!"), sym("big"), 1n]],
                [sym("set!"), sym("tot"), [sym("+"), [sym("+"), sym("tot"), sym("elen")], sym("seplen")]],
                [sym("if"), [sym(">"), sym("tot"), 67108864n], [sym("tailcall"), "rt_err_str_big_val"]]
              ]
            ],
            [
              sym("set!"),
              sym("c"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15n]]
            ]
          ],
          [sym("if"), [sym("!="), sym("c"), 7n], [sym("tailcall"), "rt_err_pair_val"]],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("and"), [sym("+"), sym("tot"), 24n], -8n]],
              [sym("cur"), sym("i64"), [sym("hp-get")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totb")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u<"), sym("nxt"), sym("cur")], [sym("u>"), sym("nxt"), [sym("hl-get")]]],
              [
                sym("tailcall"),
                "rt_w1d_string_join_slow",
                [sym("i64->val"), sym("lw")],
                [sym("i64->val"), sym("wsep")],
                sym("tot")
              ]
            ],
            [sym("hp-set"), sym("nxt")],
            [
              sym("let"),
              [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
              [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 16n]],
              [sym("store"), sym("i64"), sym("pp"), 8n, sym("tot")],
              [sym("store"), sym("i8"), sym("pp"), [sym("+"), 16n, sym("tot")], [sym("trunc"), sym("i8"), 0n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), sym("big"), 0n],
                [sym("u>"), sym("tot"), 1024n],
                [sym("u>"), sym("seplen"), 16n]
              ],
              [
                sym("tailcall"),
                "rt_w1d_join_copy_long",
                sym("cur"),
                [sym("i64->val"), sym("lw")],
                [sym("i64->val"), sym("wsep")],
                sym("seplen")
              ]
            ],
            [sym("tailcall"), "rt_w1d_join_fill_sepN", sym("cur"), sym("lw"), sym("wsep"), sym("seplen")]
          ]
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
        sym("let"),
        [[sym("wsep"), sym("i64"), [sym("val->i64"), sym("sep")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wsep"), 7n], 2n],
          [sym("tailcall"), "rt_w1d_err_not_str_val"]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("tailcall"), "rt_w1d_string_join_sb", sym("lst"), sym("sep")]
        ],
        [
          sym("let"),
          [[sym("seplen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsep")], 6n]]],
          [sym("if"), [sym("=="), sym("seplen"), 0n], [sym("tailcall"), "rt_w1d_join_nosep", sym("lst")]],
          [
            sym("if"),
            [sym("=="), sym("seplen"), 1n],
            [
              sym("tailcall"),
              "rt_w1d_join_sep1",
              sym("lst"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("wsep")], 14n]]
            ]
          ],
          [sym("tailcall"), "rt_w1d_join_sepN", sym("lst"), sym("sep"), sym("seplen")]
        ]
      ]
    ]
  ];
}

/**
 * Part 12 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_vec_set_slow` .. `rt_w1d_nth_sb` (5 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart12(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_vec_set_slow",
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
          [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]],
          [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
          [sym("ov"), sym("i64"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]
        ],
        [sym("memcpy"), [sym("i64->ptr"), sym("p")], [sym("i64->ptr"), sym("ov")], sym("totb")],
        [sym("storex"), sym("val"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 16n, sym("val_v")],
        [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_vec_set_long",
      [
        [sym("cur"), sym("i64")],
        [sym("ov"), sym("i64")],
        [sym("totb"), sym("i64")],
        [sym("i"), sym("i64")],
        [sym("val_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("memcpy"), [sym("i64->ptr"), sym("cur")], [sym("i64->ptr"), sym("ov")], sym("totb")],
      [sym("storex"), sym("val"), [sym("i64->ptr"), sym("cur")], sym("i"), 8n, 16n, sym("val_v")],
      [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 5n]]]
    ],
    [
      sym("routine"),
      "rt_b_vec_set",
      [[sym("v"), sym("val")], [sym("idx"), sym("val")], [sym("val_v"), sym("val")]],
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
          [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_vset"], sym("wv")]
        ],
        [
          sym("let*"),
          [
            [sym("ov"), sym("i64"), [sym("-"), sym("wv"), 5n]],
            [
              sym("sub"),
              sym("i64"),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 0n], 248n]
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
            [sym("tailcall"), "rt_w1d_err_expects_val", [sym("data"), "rt_d_ef_vset"], sym("wv")]
          ],
          [sym("if"), [sym("!="), [sym("and"), sym("wi"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
          [
            sym("let*"),
            [
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ov")], 8n]],
              [sym("i"), sym("i64"), [sym("sar"), sym("wi"), 3n]]
            ],
            [sym("if"), [sym("<"), sym("i"), 0n], [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("n")]]],
            [sym("if"), [sym("u>="), sym("i"), sym("n")], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("let"),
              [[sym("totb"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("n"), 3n]]]],
              [
                sym("if"),
                [sym("u>"), [sym("+"), [sym("hp-get")], sym("totb")], [sym("hl-get")]],
                [sym("tailcall"), "rt_w1d_vec_set_slow", sym("v"), sym("i"), sym("val_v")]
              ],
              [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("hp-get")]]],
                [sym("hp-set"), [sym("+"), sym("cur"), sym("totb")]],
                [
                  sym("if"),
                  [sym("u>"), sym("totb"), 64n],
                  [
                    sym("tailcall"),
                    "rt_w1d_vec_set_long",
                    sym("cur"),
                    [sym("-"), [sym("val->i64"), sym("v")], 5n],
                    sym("totb"),
                    sym("i"),
                    sym("val_v")
                  ]
                ],
                [
                  sym("let"),
                  [
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]]]
                  ],
                  [
                    sym("if"),
                    [sym("u<="), sym("totb"), 32n],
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
                    ]
                  ]
                ],
                [sym("storex"), sym("val"), [sym("i64->ptr"), sym("cur")], sym("i"), 8n, 16n, sym("val_v")],
                [sym("ret"), [sym("i64->val"), [sym("+"), sym("cur"), 5n]]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_append",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("argc"), 0n], [sym("ret"), [null]]],
      [sym("if"), [sym("=="), sym("argc"), 1n], [sym("ret"), [sym("load"), sym("val"), sym("argv"), 0n]]],
      [
        sym("if"),
        [sym("and"), [sym("=="), sym("argc"), 2n], [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]],
        [
          sym("let*"),
          [
            [sym("a"), sym("val"), [sym("load"), sym("val"), sym("argv"), 0n]],
            [sym("b"), sym("val"), [sym("load"), sym("val"), sym("argv"), 8n]],
            [sym("c0"), sym("i64"), [sym("val->i64"), sym("a")]]
          ],
          [sym("if"), [sym("!="), [sym("and"), sym("c0"), 7n], 1n], [sym("ret"), sym("b")]],
          [
            sym("let"),
            [[sym("n"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("and"), [sym("=="), [sym("and"), sym("c0"), 7n], 1n], [sym("<="), sym("n"), 33554432n]],
              [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]],
              [
                sym("set!"),
                sym("c0"),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("c0"), 1n]], 16n]]
              ]
            ],
            [
              sym("if"),
              [sym("<="), sym("n"), 33554432n],
              [
                sym("let*"),
                [
                  [sym("totb"), sym("i64"), [sym("*"), sym("n"), 24n]],
                  [sym("hp0"), sym("i64"), [sym("hp-get")]],
                  [sym("hlim"), sym("i64"), [sym("hl-get")]],
                  [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), sym("totb")]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("u>="), sym("nxt"), sym("hp0")], [sym("u<="), sym("nxt"), sym("hlim")]],
                  [
                    sym("progn"),
                    [sym("hp-set"), sym("nxt")],
                    [
                      sym("let"),
                      [[sym("wp"), sym("i64"), sym("hp0")], [sym("c1"), sym("i64"), [sym("val->i64"), sym("a")]]],
                      [
                        sym("while"),
                        [sym("u<"), sym("wp"), sym("nxt")],
                        [
                          sym("let*"),
                          [
                            [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("c1"), 1n]]],
                            [sym("hd"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
                            [sym("tl"), sym("i64"), [sym("val->i64"), [sym("load"), sym("val"), sym("cp"), 16n]]],
                            [sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("wp")]],
                            [sym("nwp"), sym("i64"), [sym("+"), sym("wp"), 24n]]
                          ],
                          [sym("store"), sym("i64"), sym("wpp"), 0n, 6152n],
                          [sym("store"), sym("val"), sym("wpp"), 8n, sym("hd")],
                          [sym("store"), sym("val"), sym("wpp"), 16n, [sym("i64->val"), [sym("or"), sym("nwp"), 1n]]],
                          [sym("set!"), sym("wp"), sym("nwp")],
                          [sym("set!"), sym("c1"), sym("tl")]
                        ]
                      ],
                      [sym("store"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("wp"), 24n]], 16n, sym("b")],
                      [sym("ret"), [sym("i64->val"), [sym("or"), sym("hp0"), 1n]]]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("tailcall"), "rt_variadic_append", [null], sym("argc"), [sym("ptr->i64"), sym("argv")]]
    ],
    [
      sym("routine"),
      "rt_w1d_nth_sb",
      [[sym("i"), sym("i64")], [sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]], [sym("rem"), sym("i64"), sym("i")]],
        [
          sym("while"),
          [sym("and"), [sym(">"), sym("rem"), 0n], [sym("=="), [sym("and"), sym("cur"), 7n], 1n]],
          [sym("if"), [sym("=="), [sym("and"), sym("rem"), 63n], 0n], [sym("call-void"), "rt_sb_charge", 1n]],
          [
            sym("set!"),
            sym("cur"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]
          ],
          [sym("set!"), sym("rem"), [sym("-"), sym("rem"), 1n]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 8n]],
          [sym("ret"), [null]]
        ]
      ]
    ]
  ];
}

/**
 * Part 13 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_b_nth` .. `rt_b_length` (3 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart13(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_nth",
      [[sym("idx"), sym("val")], [sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wi"), sym("i64"), [sym("val->i64"), sym("idx")]],
          [sym("cur"), sym("i64"), [sym("val->i64"), sym("lst")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wi"), 7n], 0n],
          [sym("tailcall"), "rt_w1d_err_not_num_val"]
        ],
        [
          sym("if"),
          [sym("u>="), sym("wi"), 512n],
          [
            sym("if"),
            [sym("<"), sym("wi"), 0n],
            [sym("ret"), [null]],
            [
              sym("if"),
              [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
              [sym("tailcall"), "rt_w1d_nth_sb", [sym("sar"), sym("wi"), 3n], sym("lst")]
            ]
          ]
        ],
        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n], [sym("ret"), [null]]],
        [
          sym("if"),
          [sym("=="), sym("wi"), 0n],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7n]]
        ],
        [
          sym("set!"),
          sym("cur"),
          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
        ],
        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n], [sym("ret"), [null]]],
        [
          sym("if"),
          [sym("=="), sym("wi"), 8n],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7n]]
        ],
        [
          sym("set!"),
          sym("cur"),
          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
        ],
        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n], [sym("ret"), [null]]],
        [
          sym("if"),
          [sym("=="), sym("wi"), 16n],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7n]]
        ],
        [
          sym("set!"),
          sym("cur"),
          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
        ],
        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n], [sym("ret"), [null]]],
        [
          sym("if"),
          [sym("=="), sym("wi"), 24n],
          [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7n]]
        ],
        [
          sym("let"),
          [[sym("i"), sym("i64"), [sym("-"), [sym("sar"), sym("wi"), 3n], 3n]]],
          [
            sym("while"),
            [
              sym("and"),
              [sym(">="), sym("i"), 4n],
              [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n]
            ],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ],
            [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n], [sym("ret"), [null]]],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ],
            [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n], [sym("ret"), [null]]],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ],
            [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n], [sym("ret"), [null]]],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ],
            [sym("set!"), sym("i"), [sym("-"), sym("i"), 4n]]
          ],
          [
            sym("while"),
            [
              sym("and"),
              [sym(">"), sym("i"), 0n],
              [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n]
            ],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ],
            [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n],
            [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 7n]],
            [sym("ret"), [null]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_length_sb",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cur"), sym("i64"), [sym("val->i64"), sym("v")]], [sym("cnt"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("=="), [sym("and"), sym("cur"), 7n], 1n],
          [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
          [sym("if"), [sym("=="), [sym("and"), sym("cnt"), 63n], 0n], [sym("call-void"), "rt_sb_charge", 1n]],
          [
            sym("set!"),
            sym("cur"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cur"), 1n]], 16n]]
          ]
        ],
        [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cnt"), 3n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_length",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 2n],
          [
            sym("ret"),
            [
              sym("fix-word"),
              [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 2n]], 8n], 3n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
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
                sym("ret"),
                [
                  sym("fix-word"),
                  [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n], 3n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
              [sym("ret"), [sym("fix-word"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n]]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("tailcall"), "rt_w1d_length_sb", sym("v")]
        ],
        [
          sym("let"),
          [[sym("cur"), sym("i64"), sym("w")], [sym("cnt"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("=="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ],
            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
            [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n], [sym("break")]],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ],
            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
            [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n], [sym("break")]],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ],
            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]],
            [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("cur"), 1n], 7n], 0n], [sym("break")]],
            [
              sym("set!"),
              sym("cur"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cur")], 15n]]
            ],
            [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cnt"), 3n]]]
        ]
      ]
    ]
  ];
}

/**
 * Part 14 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_b_reverse`, verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart14(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_reverse",
      [[sym("lst"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_reverse_onto", sym("lst"), [null]]
      ],
      [
        sym("let"),
        [[sym("c1"), sym("i64"), [sym("val->i64"), sym("lst")]]],
        [sym("if"), [sym("!="), [sym("and"), [sym("-"), sym("c1"), 1n], 7n], 0n], [sym("ret"), [null]]],
        [
          sym("let"),
          [
            [
              sym("t1"),
              sym("i64"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c1")], 15n]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("-"), sym("t1"), 1n], 7n], 0n],
            [
              sym("let*"),
              [[sym("hp0"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 24n]]],
              [
                sym("if"),
                [sym("u>"), sym("nxt"), [sym("hl-get")]],
                [sym("tailcall"), "rt_reverse_onto", sym("lst"), [null]]
              ],
              [sym("hp-set"), sym("nxt")],
              [
                sym("let"),
                [[sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]]],
                [sym("store"), sym("i64"), sym("wpp"), 0n, 6152n],
                [
                  sym("store"),
                  sym("val"),
                  sym("wpp"),
                  8n,
                  [sym("load"), sym("val"), [sym("i64->ptr"), sym("c1")], 7n]
                ],
                [sym("store"), sym("i64"), sym("wpp"), 16n, 7n],
                [sym("ret"), [sym("i64->val"), [sym("+"), sym("hp0"), 1n]]]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("t2"),
                sym("i64"),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("t1")], 15n]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("-"), sym("t2"), 1n], 7n], 0n],
              [
                sym("let*"),
                [[sym("hp0"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 48n]]],
                [
                  sym("if"),
                  [sym("u>"), sym("nxt"), [sym("hl-get")]],
                  [sym("tailcall"), "rt_reverse_onto", sym("lst"), [null]]
                ],
                [sym("hp-set"), sym("nxt")],
                [
                  sym("let"),
                  [[sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]]],
                  [sym("store"), sym("i64"), sym("wpp"), 0n, 6152n],
                  [
                    sym("store"),
                    sym("val"),
                    sym("wpp"),
                    8n,
                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("c1")], 7n]
                  ],
                  [sym("store"), sym("i64"), sym("wpp"), 16n, 7n],
                  [sym("store"), sym("i64"), sym("wpp"), 24n, 6152n],
                  [
                    sym("store"),
                    sym("val"),
                    sym("wpp"),
                    32n,
                    [sym("load"), sym("val"), [sym("i64->ptr"), sym("t1")], 7n]
                  ],
                  [sym("store"), sym("i64"), sym("wpp"), 40n, [sym("+"), sym("hp0"), 1n]],
                  [sym("ret"), [sym("i64->val"), [sym("+"), sym("hp0"), 25n]]]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("hp0"), sym("i64"), [sym("hp-get")]],
                [sym("lim"), sym("i64"), [sym("hl-get")]],
                [sym("wp"), sym("i64"), [sym("+"), sym("hp0"), 48n]]
              ],
              [
                sym("if"),
                [sym("u>"), sym("wp"), sym("lim")],
                [sym("tailcall"), "rt_reverse_onto", sym("lst"), [null]]
              ],
              [
                sym("let"),
                [[sym("wpp"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]], [sym("hdr"), sym("i64"), 6152n]],
                [sym("store"), sym("i64"), sym("wpp"), 0n, sym("hdr")],
                [
                  sym("store"),
                  sym("val"),
                  sym("wpp"),
                  8n,
                  [sym("load"), sym("val"), [sym("i64->ptr"), sym("c1")], 7n]
                ],
                [sym("store"), sym("i64"), sym("wpp"), 16n, 7n],
                [sym("store"), sym("i64"), sym("wpp"), 24n, sym("hdr")],
                [
                  sym("store"),
                  sym("val"),
                  sym("wpp"),
                  32n,
                  [sym("load"), sym("val"), [sym("i64->ptr"), sym("t1")], 7n]
                ],
                [sym("store"), sym("i64"), sym("wpp"), 40n, [sym("+"), sym("hp0"), 1n]],
                [
                  sym("let"),
                  [[sym("c"), sym("i64"), sym("t2")]],
                  [
                    sym("while"),
                    [sym("u<="), [sym("+"), sym("wp"), 96n], sym("lim")],
                    [
                      sym("let*"),
                      [
                        [sym("w"), sym("ptr"), [sym("i64->ptr"), sym("wp")]],
                        [
                          sym("cn1"),
                          sym("i64"),
                          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15n]]
                        ],
                        [sym("v0"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7n]]
                      ],
                      [sym("store"), sym("i64"), sym("w"), 0n, sym("hdr")],
                      [sym("store"), sym("val"), sym("w"), 8n, sym("v0")],
                      [sym("store"), sym("i64"), sym("w"), 16n, [sym("-"), sym("wp"), 23n]],
                      [
                        sym("if"),
                        [sym("!="), [sym("and"), [sym("-"), sym("cn1"), 1n], 7n], 0n],
                        [
                          sym("progn"),
                          [sym("hp-set"), [sym("+"), sym("wp"), 24n]],
                          [sym("ret"), [sym("i64->val"), [sym("+"), sym("wp"), 1n]]]
                        ]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("cn2"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn1")], 15n]]
                          ],
                          [sym("v1"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn1")], 7n]]
                        ],
                        [sym("store"), sym("i64"), sym("w"), 24n, sym("hdr")],
                        [sym("store"), sym("val"), sym("w"), 32n, sym("v1")],
                        [sym("store"), sym("i64"), sym("w"), 40n, [sym("+"), sym("wp"), 1n]],
                        [
                          sym("if"),
                          [sym("!="), [sym("and"), [sym("-"), sym("cn2"), 1n], 7n], 0n],
                          [
                            sym("progn"),
                            [sym("hp-set"), [sym("+"), sym("wp"), 48n]],
                            [sym("ret"), [sym("i64->val"), [sym("+"), sym("wp"), 25n]]]
                          ]
                        ],
                        [
                          sym("let"),
                          [
                            [
                              sym("cn3"),
                              sym("i64"),
                              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn2")], 15n]]
                            ],
                            [sym("v2"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn2")], 7n]]
                          ],
                          [sym("store"), sym("i64"), sym("w"), 48n, sym("hdr")],
                          [sym("store"), sym("val"), sym("w"), 56n, sym("v2")],
                          [sym("store"), sym("i64"), sym("w"), 64n, [sym("+"), sym("wp"), 25n]],
                          [
                            sym("if"),
                            [sym("!="), [sym("and"), [sym("-"), sym("cn3"), 1n], 7n], 0n],
                            [
                              sym("progn"),
                              [sym("hp-set"), [sym("+"), sym("wp"), 72n]],
                              [sym("ret"), [sym("i64->val"), [sym("+"), sym("wp"), 49n]]]
                            ]
                          ],
                          [
                            sym("let"),
                            [
                              [
                                sym("cn4"),
                                sym("i64"),
                                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn3")], 15n]]
                              ],
                              [sym("v3"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cn3")], 7n]]
                            ],
                            [sym("store"), sym("i64"), sym("w"), 72n, sym("hdr")],
                            [sym("store"), sym("val"), sym("w"), 80n, sym("v3")],
                            [sym("store"), sym("i64"), sym("w"), 88n, [sym("+"), sym("wp"), 49n]],
                            [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 96n]],
                            [sym("set!"), sym("c"), sym("cn4")],
                            [
                              sym("if"),
                              [sym("!="), [sym("and"), [sym("-"), sym("c"), 1n], 7n], 0n],
                              [
                                sym("progn"),
                                [sym("hp-set"), sym("wp")],
                                [sym("ret"), [sym("i64->val"), [sym("-"), sym("wp"), 23n]]]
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
                      [[sym("nxt1"), sym("i64"), [sym("+"), sym("wp"), 24n]]],
                      [
                        sym("if"),
                        [sym("u>"), sym("nxt1"), sym("lim")],
                        [
                          sym("progn"),
                          [sym("hp-set"), sym("wp")],
                          [
                            sym("tailcall"),
                            "rt_reverse_onto",
                            [sym("i64->val"), sym("c")],
                            [sym("i64->val"), [sym("-"), sym("wp"), 23n]]
                          ]
                        ]
                      ],
                      [
                        sym("let*"),
                        [
                          [sym("w"), sym("ptr"), [sym("i64->ptr"), sym("wp")]],
                          [
                            sym("cn"),
                            sym("i64"),
                            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 15n]]
                          ],
                          [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("c")], 7n]]
                        ],
                        [sym("store"), sym("i64"), sym("w"), 0n, sym("hdr")],
                        [sym("store"), sym("val"), sym("w"), 8n, sym("v")],
                        [sym("store"), sym("i64"), sym("w"), 16n, [sym("-"), sym("wp"), 23n]],
                        [sym("set!"), sym("wp"), sym("nxt1")],
                        [sym("set!"), sym("c"), sym("cn")],
                        [
                          sym("if"),
                          [sym("!="), [sym("and"), [sym("-"), sym("c"), 1n], 7n], 0n],
                          [
                            sym("progn"),
                            [sym("hp-set"), sym("wp")],
                            [sym("ret"), [sym("i64->val"), [sym("-"), sym("wp"), 23n]]]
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

/**
 * Part 15 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_big_to_str` .. `rt_w1d_quote_bytes` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart15(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_big_to_str",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("nl"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 6n]], 16n]
          ]
        ],
        [sym("if"), [sym("<="), sym("nl"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
        [
          sym("let*"),
          [
            [sym("max_dig"), sym("i64"), [sym("+"), [sym("*"), sym("nl"), 10n], 2n]],
            [
              sym("wstr"),
              sym("val"),
              [
                sym("if"),
                [sym(">"), sym("nl"), 256n],
                [sym("call"), "rt_str_alloc", [sym("shl"), sym("nl"), 2n]],
                [null]
              ]
            ],
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("max_dig")]],
            [
              sym("sbuf"),
              sym("i64"),
              [sym("if"), [sym("<="), sym("nl"), 256n], [sym("ptr->i64"), [sym("alloca"), 1024n]], 0n]
            ],
            [
              sym("wbuf_i"),
              sym("i64"),
              [
                sym("if"),
                [sym("<="), sym("nl"), 256n],
                sym("sbuf"),
                [sym("+"), [sym("-"), [sym("val->i64"), sym("wstr")], 2n], 16n]
              ]
            ],
            [sym("src_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("x")], 6n]],
            [sym("sign2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("src_i")], 8n]],
            [sym("wp"), sym("i64"), sym("max_dig")],
            [sym("rem_nl"), sym("i64"), sym("nl")],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("rem_nl")],
            [
              sym("storex"),
              sym("i32"),
              [sym("i64->ptr"), sym("wbuf_i")],
              sym("i"),
              4n,
              0n,
              [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("src_i")], sym("i"), 4n, 24n]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("while"),
            [sym(">"), sym("rem_nl"), 0n],
            [
              sym("if"),
              [sym(">"), sym("rem_nl"), 64n],
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("rem_nl"), 5n]]
              ]
            ],
            [
              sym("let"),
              [[sym("rem"), sym("i64"), 0n], [sym("k"), sym("i64"), [sym("-"), sym("rem_nl"), 1n]]],
              [
                sym("while"),
                [sym(">="), sym("k"), 0n],
                [
                  sym("let*"),
                  [
                    [
                      sym("cur"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("shl"), sym("rem"), 32n],
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("wbuf_i")], sym("k"), 4n, 0n]
                        ]
                      ]
                    ],
                    [sym("q"), sym("i64"), [sym("udiv"), sym("cur"), 10n]]
                  ],
                  [sym("set!"), sym("rem"), [sym("urem"), sym("cur"), 10n]],
                  [
                    sym("storex"),
                    sym("i32"),
                    [sym("i64->ptr"), sym("wbuf_i")],
                    sym("k"),
                    4n,
                    0n,
                    [sym("trunc"), sym("i32"), sym("q")]
                  ]
                ],
                [sym("set!"), sym("k"), [sym("-"), sym("k"), 1n]]
              ],
              [
                sym("while"),
                [
                  sym("and"),
                  [sym(">"), sym("rem_nl"), 0n],
                  [
                    sym("=="),
                    [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("wbuf_i")], [sym("-"), sym("rem_nl"), 1n], 4n, 0n],
                    0n
                  ]
                ],
                [sym("set!"), sym("rem_nl"), [sym("-"), sym("rem_nl"), 1n]]
              ],
              [sym("set!"), sym("wp"), [sym("-"), sym("wp"), 1n]],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                sym("wp"),
                [sym("trunc"), sym("i8"), [sym("+"), sym("rem"), 48n]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("<"), sym("sign2"), 0n],
            [
              sym("progn"),
              [sym("set!"), sym("wp"), [sym("-"), sym("wp"), 1n]],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
                sym("wp"),
                [sym("trunc"), sym("i8"), 45n]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("dlen"), sym("i64"), [sym("-"), sym("max_dig"), sym("wp")]],
              [sym("res"), sym("val"), [sym("call"), "rt_str_alloc", sym("dlen")]],
              [sym("ro"), sym("i64"), [sym("-"), [sym("val->i64"), sym("res")], 2n]],
              [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]]
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("ro"), 16n]],
              [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16n], sym("wp")]],
              sym("dlen")
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_quote_bytes",
      [[sym("s_or_sl"), sym("val")], [sym("is_slice"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("slen"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("is_slice"), 0n],
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 2n]], 8n],
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 5n]], 24n]
            ]
          ],
          [sym("extra"), sym("i64"), 2n],
          [sym("src0"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("is_slice"), 0n],
          [sym("set!"), sym("src0"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 2n], 16n]],
          [
            sym("let*"),
            [
              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 5n]]],
              [sym("bs"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]]
            ],
            [
              sym("set!"),
              sym("src0"),
              [
                sym("+"),
                [sym("-"), [sym("val->i64"), sym("bs")], 2n],
                [sym("+"), 16n, [sym("load"), sym("i64"), sym("sp"), 16n]]
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("p0"), sym("ptr"), [sym("i64->ptr"), sym("src0")]], [sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("slen")],
            [
              sym("let"),
              [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p0"), sym("i")]]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("c"), 34n],
                  [sym("=="), sym("c"), 92n],
                  [sym("=="), sym("c"), 10n],
                  [sym("=="), sym("c"), 9n],
                  [sym("=="), sym("c"), 13n]
                ],
                [sym("set!"), sym("extra"), [sym("+"), sym("extra"), 1n]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", [sym("+"), sym("slen"), sym("extra")]]],
            [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
            [sym("src1"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("is_slice"), 0n],
            [sym("set!"), sym("src1"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 2n], 16n]],
            [
              sym("let*"),
              [
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s_or_sl")], 5n]]],
                [sym("bs"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]]
              ],
              [
                sym("set!"),
                sym("src1"),
                [
                  sym("+"),
                  [sym("-"), [sym("val->i64"), sym("bs")], 2n],
                  [sym("+"), 16n, [sym("load"), sym("i64"), sym("sp"), 16n]]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("p1"), sym("ptr"), [sym("i64->ptr"), sym("src1")]],
              [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("oo"), 16n]]],
              [sym("wp"), sym("i64"), 1n],
              [sym("j"), sym("i64"), 0n]
            ],
            [sym("store"), sym("i8"), sym("op"), 0n, [sym("trunc"), sym("i8"), 34n]],
            [
              sym("while"),
              [sym("<"), sym("j"), sym("slen")],
              [
                sym("let"),
                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("p1"), sym("j")]]]],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("c"), 34n], [sym("=="), sym("c"), 92n]],
                  [
                    sym("progn"),
                    [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), 92n]],
                    [sym("store"), sym("i8"), sym("op"), [sym("+"), sym("wp"), 1n], [sym("trunc"), sym("i8"), sym("c")]],
                    [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 2n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("c"), 10n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), 92n]],
                      [sym("store"), sym("i8"), sym("op"), [sym("+"), sym("wp"), 1n], [sym("trunc"), sym("i8"), 110n]],
                      [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 2n]]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("c"), 9n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), 92n]],
                        [sym("store"), sym("i8"), sym("op"), [sym("+"), sym("wp"), 1n], [sym("trunc"), sym("i8"), 116n]],
                        [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 2n]]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("c"), 13n],
                        [
                          sym("progn"),
                          [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), 92n]],
                          [sym("store"), sym("i8"), sym("op"), [sym("+"), sym("wp"), 1n], [sym("trunc"), sym("i8"), 114n]],
                          [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 2n]]
                        ],
                        [
                          sym("progn"),
                          [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), sym("c")]],
                          [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1n]]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [sym("store"), sym("i8"), sym("op"), sym("wp"), [sym("trunc"), sym("i8"), 34n]],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 16 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_fmt_sym` .. `rt_w1d_join_rev_chunks` (3 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart16(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_fmt_sym",
      [[sym("sym"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("sn"), sym("val"), [sym("call"), "rt_b_symbol_to_string", sym("sym")]],
          [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("sn")], 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("slen"), 0n],
          [
            sym("ret"),
            [sym("call"), "rt_str_append2", [sym("data"), "rt_d_fmt_bar"], [sym("data"), "rt_d_fmt_bar"]]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("sp_i"), sym("i64"), [sym("+"), sym("os"), 16n]],
            [sym("lut_i"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_lut_delim"]]],
            [sym("needs_bar"), sym("i64"), 0n],
            [sym("esc_extra"), sym("i64"), 0n],
            [
              sym("c0"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], 0n]]
            ],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("if"), [sym("=="), sym("c0"), 35n], [sym("set!"), sym("needs_bar"), 1n]],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("slen"), 1n], [sym("=="), sym("c0"), 46n]],
            [sym("set!"), sym("needs_bar"), 1n]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("slen"), 3n],
              [sym("=="), sym("c0"), 110n],
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], 1n]],
                105n
              ],
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], 2n]],
                108n
              ]
            ],
            [sym("set!"), sym("needs_bar"), 1n]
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
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("i")]]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("c"), 124n], [sym("=="), sym("c"), 92n]],
                [
                  sym("progn"),
                  [sym("set!"), sym("needs_bar"), 1n],
                  [sym("set!"), sym("esc_extra"), [sym("+"), sym("esc_extra"), 1n]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [
                      sym("!="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("lut_i")], sym("c")]],
                      0n
                    ],
                    [sym("and"), [sym(">="), sym("c"), 65n], [sym("<="), sym("c"), 90n]]
                  ],
                  [sym("set!"), sym("needs_bar"), 1n]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("needs_bar"), 0n],
            [
              sym("let"),
              [
                [
                  sym("k0"),
                  sym("i64"),
                  [sym("if"), [sym("and"), [sym("=="), sym("c0"), 45n], [sym(">"), sym("slen"), 1n]], 1n, 0n]
                ]
              ],
              [
                sym("while"),
                [sym("<"), sym("k0"), sym("slen")],
                [
                  sym("let"),
                  [
                    [
                      sym("dk"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("k0")]]
                    ]
                  ],
                  [sym("if"), [sym("or"), [sym("<"), sym("dk"), 48n], [sym(">"), sym("dk"), 57n]], [sym("break")]]
                ],
                [sym("set!"), sym("k0"), [sym("+"), sym("k0"), 1n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("k0"), sym("slen")],
                [sym("set!"), sym("needs_bar"), 1n],
                [
                  sym("let"),
                  [
                    [
                      sym("p1"),
                      sym("i64"),
                      [sym("if"), [sym("or"), [sym("=="), sym("c0"), 45n], [sym("=="), sym("c0"), 43n]], 1n, 0n]
                    ],
                    [sym("e1"), sym("i64"), 0n]
                  ],
                  [sym("set!"), sym("e1"), sym("p1")],
                  [
                    sym("while"),
                    [sym("<"), sym("e1"), sym("slen")],
                    [
                      sym("let"),
                      [
                        [
                          sym("d1"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("e1")]]
                        ]
                      ],
                      [sym("if"), [sym("or"), [sym("<"), sym("d1"), 48n], [sym(">"), sym("d1"), 57n]], [sym("break")]]
                    ],
                    [sym("set!"), sym("e1"), [sym("+"), sym("e1"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("e1"), sym("p1")],
                    [
                      sym("let"),
                      [
                        [sym("e2"), sym("i64"), sym("e1")],
                        [sym("has_dot"), sym("i64"), 0n],
                        [sym("bad_dot"), sym("i64"), 0n]
                      ],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym("<"), sym("e1"), sym("slen")],
                          [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("e1")]],
                            46n
                          ]
                        ],
                        [
                          sym("progn"),
                          [sym("set!"), sym("e2"), [sym("+"), sym("e1"), 1n]],
                          [
                            sym("while"),
                            [sym("<"), sym("e2"), sym("slen")],
                            [
                              sym("let"),
                              [
                                [
                                  sym("d2"),
                                  sym("i64"),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("e2")]]
                                ]
                              ],
                              [sym("if"), [sym("or"), [sym("<"), sym("d2"), 48n], [sym(">"), sym("d2"), 57n]], [sym("break")]]
                            ],
                            [sym("set!"), sym("e2"), [sym("+"), sym("e2"), 1n]]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("e2"), [sym("+"), sym("e1"), 1n]],
                            [sym("set!"), sym("bad_dot"), 1n],
                            [sym("set!"), sym("has_dot"), 1n]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("bad_dot"), 0n],
                        [
                          sym("let"),
                          [[sym("e3"), sym("i64"), sym("e2")], [sym("has_exp"), sym("i64"), 0n]],
                          [
                            sym("if"),
                            [sym("<"), sym("e2"), sym("slen")],
                            [
                              sym("let"),
                              [
                                [
                                  sym("ce"),
                                  sym("i64"),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("e2")]]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("or"), [sym("=="), sym("ce"), 101n], [sym("=="), sym("ce"), 69n]],
                                [
                                  sym("let"),
                                  [[sym("j"), sym("i64"), [sym("+"), sym("e2"), 1n]]],
                                  [
                                    sym("if"),
                                    [sym("<"), sym("j"), sym("slen")],
                                    [
                                      sym("let"),
                                      [
                                        [
                                          sym("cs"),
                                          sym("i64"),
                                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("j")]]
                                        ]
                                      ],
                                      [
                                        sym("if"),
                                        [sym("or"), [sym("=="), sym("cs"), 45n], [sym("=="), sym("cs"), 43n]],
                                        [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
                                      ]
                                    ]
                                  ],
                                  [sym("set!"), sym("e3"), sym("j")],
                                  [
                                    sym("while"),
                                    [sym("<"), sym("e3"), sym("slen")],
                                    [
                                      sym("let"),
                                      [
                                        [
                                          sym("d3"),
                                          sym("i64"),
                                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp_i")], sym("e3")]]
                                        ]
                                      ],
                                      [sym("if"), [sym("or"), [sym("<"), sym("d3"), 48n], [sym(">"), sym("d3"), 57n]], [sym("break")]]
                                    ],
                                    [sym("set!"), sym("e3"), [sym("+"), sym("e3"), 1n]]
                                  ],
                                  [
                                    sym("if"),
                                    [sym(">"), sym("e3"), sym("j")],
                                    [sym("set!"), sym("has_exp"), 1n],
                                    [sym("set!"), sym("e3"), -1n]
                                  ]
                                ]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym("=="), sym("e3"), sym("slen")],
                              [sym("or"), [sym("!="), sym("has_dot"), 0n], [sym("!="), sym("has_exp"), 0n]]
                            ],
                            [sym("set!"), sym("needs_bar"), 1n]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("needs_bar"), 0n], [sym("ret"), sym("sn")]],
          [
            sym("let*"),
            [
              [
                sym("out"),
                sym("val"),
                [sym("call"), "rt_str_alloc", [sym("+"), [sym("+"), sym("slen"), sym("esc_extra")], 2n]]
              ],
              [sym("sp2"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("sn")], 2n], 16n]],
              [sym("op2"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("out")], 2n], 16n]],
              [sym("wp"), sym("i64"), 1n],
              [sym("j"), sym("i64"), 0n]
            ],
            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op2")], 0n, [sym("trunc"), sym("i8"), 124n]],
            [
              sym("while"),
              [sym("<"), sym("j"), sym("slen")],
              [
                sym("let"),
                [
                  [
                    sym("c"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sp2")], sym("j")]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("c"), 124n], [sym("=="), sym("c"), 92n]],
                  [
                    sym("progn"),
                    [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op2")], sym("wp"), [sym("trunc"), sym("i8"), 92n]],
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("op2")],
                      [sym("+"), sym("wp"), 1n],
                      [sym("trunc"), sym("i8"), sym("c")]
                    ],
                    [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 2n]]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), sym("op2")],
                      sym("wp"),
                      [sym("trunc"), sym("i8"), sym("c")]
                    ],
                    [sym("set!"), sym("wp"), [sym("+"), sym("wp"), 1n]]
                  ]
                ]
              ],
              [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
            ],
            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("op2")], sym("wp"), [sym("trunc"), sym("i8"), 124n]],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fmt_tag_len",
      [[sym("pfx"), sym("val")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("ns"), sym("val"), [sym("call"), "rt_w1d_u64_to_str", sym("n")]],
          [sym("s1"), sym("val"), [sym("call"), "rt_str_append2", sym("pfx"), sym("ns")]]
        ],
        [sym("tailcall"), "rt_str_append2", sym("s1"), [sym("data"), "rt_d_fmt_gt"]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_join_rev_chunks",
      [[sym("rchunks"), sym("val")], [sym("tot_len"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("if"), [sym("<="), sym("tot_len"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
      [
        sym("let*"),
        [
          [sym("out"), sym("val"), [sym("call"), "rt_str_alloc", sym("tot_len")]],
          [sym("oo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 2n]],
          [sym("pos"), sym("i64"), sym("tot_len")],
          [sym("cur"), sym("val"), sym("rchunks")]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("let*"),
            [
              [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]]],
              [sym("s"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
              [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
              [sym("os"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]],
              [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("slen"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("pos"), [sym("-"), sym("pos"), sym("slen")]],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), [sym("+"), sym("oo"), 16n], sym("pos")]],
                  [sym("i64->ptr"), [sym("+"), sym("os"), 16n]],
                  sym("slen")
                ]
              ]
            ],
            [sym("set!"), sym("cur"), sym("tl")]
          ]
        ],
        [sym("ret"), sym("out")]
      ]
    ]
  ];
}

/**
 * Part 17 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_fmt_list`, verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart17(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_fmt_list",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [
            sym("stk"),
            sym("val"),
            [sym("call"), "rt_b_cons", [sym("call"), "rt_b_cons", [sym("fix-word"), 8n], sym("x")], [null]]
          ],
          [sym("out"), sym("val"), [null]],
          [sym("tot"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("stk")], 7n], 1n],
          [
            sym("let*"),
            [
              [
                sym("ent"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("stk")], 1n]], 8n]
              ],
              [
                sym("rest"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("stk")], 1n]], 16n]
              ],
              [
                sym("tag"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ent")], 1n]], 8n]
              ],
              [
                sym("item"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ent")], 1n]], 16n]
              ]
            ],
            [sym("set!"), sym("stk"), sym("rest")],
            [
              sym("if"),
              [sym("=="), sym("tag"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("item"), sym("out")]],
                [
                  sym("set!"),
                  sym("tot"),
                  [
                    sym("+"),
                    sym("tot"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("item")], 2n]], 8n]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("and"), [sym("val->i64"), sym("item")], 7n], 1n],
                [
                  sym("let"),
                  [[sym("s"), sym("val"), [sym("call"), "rt_w1d_fmt_inner", sym("item")]]],
                  [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", sym("s"), sym("out")]],
                  [
                    sym("set!"),
                    sym("tot"),
                    [
                      sym("+"),
                      sym("tot"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("s")], 2n]], 8n]
                    ]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("hd"),
                      sym("val"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("item")], 1n]], 8n]
                    ],
                    [
                      sym("tl"),
                      sym("val"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("item")], 1n]], 16n]
                    ],
                    [sym("isq"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), [sym("and"), [sym("val->i64"), sym("hd")], 7n], 3n],
                      [sym("=="), [sym("and"), [sym("val->i64"), sym("tl")], 7n], 1n],
                      [
                        sym("=="),
                        [
                          sym("val->i64"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("tl")], 1n]], 16n]
                        ],
                        7n
                      ]
                    ],
                    [
                      sym("let*"),
                      [
                        [
                          sym("sn"),
                          sym("val"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hd")], 3n]], 8n]
                        ],
                        [sym("sn_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("sn")], 2n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sn_i")], 8n], 5n],
                          [
                            sym("=="),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sn_i"), 16n]], 0n]
                            ],
                            113n
                          ],
                          [
                            sym("=="),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sn_i"), 16n]], 1n]
                            ],
                            117n
                          ],
                          [
                            sym("=="),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sn_i"), 16n]], 2n]
                            ],
                            111n
                          ],
                          [
                            sym("=="),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sn_i"), 16n]], 3n]
                            ],
                            116n
                          ],
                          [
                            sym("=="),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("sn_i"), 16n]], 4n]
                            ],
                            101n
                          ]
                        ],
                        [sym("set!"), sym("isq"), 1n]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("isq"), 1n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_fmt_squote"], sym("out")]],
                      [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1n]],
                      [
                        sym("set!"),
                        sym("stk"),
                        [
                          sym("call"),
                          "rt_b_cons",
                          [
                            sym("call"),
                            "rt_b_cons",
                            [sym("fix-word"), 8n],
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("tl")], 1n]], 8n]
                          ],
                          sym("stk")
                        ]
                      ]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("rl"), sym("val"), [null]],
                        [sym("cur"), sym("val"), sym("item")],
                        [sym("fst"), sym("i64"), 1n]
                      ],
                      [sym("set!"), sym("out"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_lparen"], sym("out")]],
                      [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1n]],
                      [
                        sym("while"),
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
                        [
                          sym("let"),
                          [
                            [
                              sym("el"),
                              sym("val"),
                              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
                            ]
                          ],
                          [sym("set!"), sym("rl"), [sym("call"), "rt_b_cons", sym("el"), sym("rl")]],
                          [
                            sym("set!"),
                            sym("cur"),
                            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
                          ]
                        ]
                      ],
                      [
                        sym("set!"),
                        sym("stk"),
                        [
                          sym("call"),
                          "rt_b_cons",
                          [sym("call"), "rt_b_cons", [sym("fix-word"), 0n], [sym("data"), "rt_d_rparen"]],
                          sym("stk")
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), [sym("val->i64"), sym("cur")], 7n],
                        [
                          sym("progn"),
                          [
                            sym("set!"),
                            sym("stk"),
                            [
                              sym("call"),
                              "rt_b_cons",
                              [sym("call"), "rt_b_cons", [sym("fix-word"), 8n], sym("cur")],
                              sym("stk")
                            ]
                          ],
                          [
                            sym("set!"),
                            sym("stk"),
                            [
                              sym("call"),
                              "rt_b_cons",
                              [sym("call"), "rt_b_cons", [sym("fix-word"), 0n], [sym("data"), "rt_d_dot"]],
                              sym("stk")
                            ]
                          ]
                        ]
                      ],
                      [
                        sym("while"),
                        [sym("=="), [sym("and"), [sym("val->i64"), sym("rl")], 7n], 1n],
                        [
                          sym("if"),
                          [sym("=="), sym("fst"), 0n],
                          [
                            sym("set!"),
                            sym("stk"),
                            [
                              sym("call"),
                              "rt_b_cons",
                              [sym("call"), "rt_b_cons", [sym("fix-word"), 0n], [sym("data"), "rt_d_sp"]],
                              sym("stk")
                            ]
                          ]
                        ],
                        [
                          sym("set!"),
                          sym("stk"),
                          [
                            sym("call"),
                            "rt_b_cons",
                            [
                              sym("call"),
                              "rt_b_cons",
                              [sym("fix-word"), 8n],
                              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rl")], 1n]], 8n]
                            ],
                            sym("stk")
                          ]
                        ],
                        [sym("set!"), sym("fst"), 0n],
                        [
                          sym("set!"),
                          sym("rl"),
                          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("rl")], 1n]], 16n]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_join_rev_chunks", sym("out"), sym("tot")]
      ]
    ]
  ];
}

/**
 * Part 18 of the Group G polymorphic routine bundle assembled by xa-air-rt-w1d-poly-routines:
 * `rt_w1d_fmt_inner` .. `rt_b_sym` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dPolyPart18(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_fmt_inner",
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
        [sym("if"), [sym("=="), sym("tg"), 6n], [sym("tailcall"), "rt_b_number_to_string", sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 0n]],
        [sym("if"), [sym("=="), sym("tg"), 3n], [sym("tailcall"), "rt_w1d_fmt_sym", sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 4n], [sym("ret"), [sym("data"), "rt_d_clo_str"]]],
        [sym("if"), [sym("=="), sym("tg"), 1n], [sym("tailcall"), "rt_w1d_fmt_list", sym("x")]],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("let*"),
            [
              [sym("op_i"), sym("i64"), [sym("-"), sym("w"), 5n]],
              [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 0n]],
              [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 216n],
              [sym("ret"), [sym("call-rt"), "rt_b_f64_to_str", sym("x")]]
            ],
            [sym("if"), [sym("=="), sym("sub"), 200n], [sym("tailcall"), "rt_w1d_quote_bytes", sym("x"), 1n]],
            [
              sym("if"),
              [sym("=="), sym("sub"), 168n],
              [
                sym("tailcall"),
                "rt_w1d_fmt_tag_len",
                [sym("data"), "rt_d_fmt_map_pfx"],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 136n],
              [
                sym("tailcall"),
                "rt_w1d_fmt_tag_len",
                [sym("data"), "rt_d_fmt_i64v_pfx"],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 56n],
              [
                sym("tailcall"),
                "rt_w1d_fmt_tag_len",
                [sym("data"), "rt_d_fmt_f64v_pfx"],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 88n],
              [
                sym("tailcall"),
                "rt_w1d_fmt_tag_len",
                [sym("data"), "rt_d_fmt_f32v_pfx"],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 184n],
              [
                sym("tailcall"),
                "rt_w1d_fmt_tag_len",
                [sym("data"), "rt_d_fmt_i32v_pfx"],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 248n],
              [
                sym("tailcall"),
                "rt_w1d_fmt_tag_len",
                [sym("data"), "rt_d_fmt_u8v_pfx"],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8n]
              ]
            ],
            [sym("if"), [sym("=="), sym("sub"), 176n], [sym("ret"), [sym("data"), "rt_d_fmt_fut"]]],
            [
              sym("if"),
              [sym("=="), sym("sub"), 64n],
              [
                sym("tailcall"),
                "rt_w1d_fmt_tag_len",
                [sym("data"), "rt_d_fmt_eb_pfx"],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 24n]
              ]
            ],
            [sym("if"), [sym("=="), sym("sub"), 96n], [sym("ret"), [sym("data"), "rt_d_fmt_mb"]]],
            [
              sym("if"),
              [sym("=="), sym("sub"), 72n],
              [
                sym("let*"),
                [
                  [sym("pv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8n]],
                  [sym("ns"), sym("val"), [sym("call"), "rt_w1d_u64_to_str", [sym("shr"), sym("pv"), 32n]]],
                  [sym("ls"), sym("val"), [sym("call"), "rt_w1d_u64_to_str", [sym("and"), sym("pv"), 4294967295n]]],
                  [
                    sym("s1"),
                    sym("val"),
                    [sym("call"), "rt_str_append2", [sym("data"), "rt_d_fmt_pid_pfx"], sym("ns")]
                  ],
                  [sym("s2"), sym("val"), [sym("call"), "rt_str_append2", sym("s1"), [sym("data"), "rt_d_fmt_dotch"]]],
                  [sym("s3"), sym("val"), [sym("call"), "rt_str_append2", sym("s2"), sym("ls")]]
                ],
                [sym("tailcall"), "rt_str_append2", sym("s3"), [sym("data"), "rt_d_fmt_gt"]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 104n],
              [
                sym("let"),
                [
                  [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("op_i")], 8n]],
                  [sym("rchunks"), sym("val"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_vec_open"], [null]]],
                  [sym("tot"), sym("i64"), 2n],
                  [sym("i"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("n")],
                  [
                    sym("if"),
                    [sym(">"), sym("i"), 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_sp"], sym("rchunks")]],
                      [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1n]]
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
                          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 5n]],
                          sym("i"),
                          8n,
                          16n
                        ]
                      ],
                      [sym("es"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("el")]]
                    ],
                    [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
                    [
                      sym("set!"),
                      sym("tot"),
                      [
                        sym("+"),
                        sym("tot"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("es")], 2n]], 8n]
                      ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ]
                ],
                [
                  sym("set!"),
                  sym("rchunks"),
                  [sym("call"), "rt_b_cons", [sym("data"), "rt_d_rparen"], sym("rchunks")]
                ],
                [sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), [sym("+"), sym("tot"), 1n]]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
              [
                sym("let"),
                [
                  [sym("n"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 8n], 3n]],
                  [sym("rchunks"), sym("val"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_vec_open"], [null]]],
                  [sym("tot"), sym("i64"), 2n],
                  [sym("i"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("n")],
                  [
                    sym("if"),
                    [sym(">"), sym("i"), 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", [sym("data"), "rt_d_sp"], sym("rchunks")]],
                      [sym("set!"), sym("tot"), [sym("+"), sym("tot"), 1n]]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("oc"), sym("i64"), [sym("-"), [sym("val->i64"), sym("x")], 5n]],
                      [
                        sym("el"),
                        sym("val"),
                        [
                          sym("if"),
                          [sym("=="), sym("i"), 0n],
                          [sym("load"), sym("val"), [sym("i64->ptr"), sym("oc")], 8n],
                          [
                            sym("if"),
                            [sym("=="), sym("sub"), 120n],
                            [
                              sym("call"),
                              "rt_f64_box",
                              [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8n, 8n]
                            ],
                            [
                              sym("call"),
                              "rt_w1d_i64_to_val",
                              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("oc")], sym("i"), 8n, 8n]
                            ]
                          ]
                        ]
                      ],
                      [sym("es"), sym("val"), [sym("call"), "rt_b_format_sexp", sym("el")]]
                    ],
                    [sym("set!"), sym("rchunks"), [sym("call"), "rt_b_cons", sym("es"), sym("rchunks")]],
                    [
                      sym("set!"),
                      sym("tot"),
                      [
                        sym("+"),
                        sym("tot"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("es")], 2n]], 8n]
                      ]
                    ],
                    [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                  ]
                ],
                [
                  sym("set!"),
                  sym("rchunks"),
                  [sym("call"), "rt_b_cons", [sym("data"), "rt_d_rparen"], sym("rchunks")]
                ],
                [sym("tailcall"), "rt_w1d_join_rev_chunks", sym("rchunks"), [sym("+"), sym("tot"), 1n]]
              ]
            ]
          ]
        ],
        [sym("ret"), [sym("data"), "rt_d_obj_str"]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_format_sexp",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("and"), [sym("val->i64"), sym("x")], 7n], 1n],
        [sym("tailcall"), "rt_w1d_fmt_list", sym("x")]
      ],
      [sym("tailcall"), "rt_w1d_fmt_inner", sym("x")]
    ],
    [
      sym("routine"),
      "rt_b_str",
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
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("ret"), sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 0n], [sym("tailcall"), "rt_b_number_to_string", sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 6n], [sym("tailcall"), "rt_b_number_to_string", sym("x")]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 3n], [sym("=="), sym("w"), 7n]],
          [sym("tailcall"), "rt_b_symbol_to_string", sym("x")]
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
            [sym("if"), [sym("=="), sym("sub"), 200n], [sym("tailcall"), "rt_b_slice_to_string", sym("x")]],
            [sym("if"), [sym("=="), sym("sub"), 216n], [sym("tailcall"), "rt_b_f64_to_str", sym("x")]]
          ]
        ],
        [sym("tailcall"), "rt_b_format_sexp", sym("x")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_sym",
      [[sym("x"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), [sym("val->i64"), sym("x")], 7n]]],
        [sym("if"), [sym("=="), sym("tg"), 3n], [sym("ret"), sym("x")]],
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("tailcall"), "rt_b_string_to_symbol", sym("x")]],
        [
          sym("if"),
          [sym("=="), sym("tg"), 5n],
          [
            sym("let"),
            [
              [
                sym("sub"),
                sym("i64"),
                [
                  sym("and"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("x")], 5n]], 0n],
                  248n
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("sub"), 200n], [sym("tailcall"), "rt_b_slice_to_symbol", sym("x")]]
          ]
        ],
        [
          sym("tailcall"),
          "rt_w1d_err_expects_val",
          [sym("data"), "rt_d_ef_sym"],
          [sym("val->i64"), sym("x")]
        ]
      ]
    ]
  ];
}

/** Part 19 of the Group G polymorphic routine bundle: frameless strbuf copy/clear/to-str and sandboxed byte-eq helpers. */
// local
function xaAirRtW1dPolyPart19(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_eq_bytes_sb",
      [[sym("b1"), sym("i64")], [sym("b2"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("n"), 6n]],
      [sym("tailcall"), "rt_w1d_eq_bytes_raw", sym("b1"), sym("n"), sym("b2"), sym("n")]
    ],
    [
      sym("routine"),
      "rt_w1d_strbuf_copy_long",
      [
        [sym("sb"), sym("val")],
        [sym("src_i"), sym("i64")],
        [sym("dst_i"), sym("i64")],
        [sym("count"), sym("i64")],
        [sym("new_n"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst_i")]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src_i")]]
        ],
        [
          sym("if"),
          [sym("u>="), sym("count"), 2048n],
          [
            sym("impl"),
            [sym("x86-64"), [sym("call-void"), "rt_w1f_u8_copy_avx", sym("dst_i"), sym("src_i"), sym("count")]],
            [sym("aarch64"), [sym("call-void"), "rt_w1f_u8_copy_avx", sym("dst_i"), sym("src_i"), sym("count")]],
            [sym("portable"), [sym("memcpy"), sym("dp"), sym("sp"), sym("count")]]
          ],
          [
            sym("let"),
            [[sym("off"), sym("i64"), 0n], [sym("lim"), sym("i64"), [sym("-"), sym("count"), 32n]]],
            [
              sym("while"),
              [sym("u<"), sym("off"), sym("lim")],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("dp"),
                sym("off"),
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("off")]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("dp"),
                [sym("+"), sym("off"), 16n],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("+"), sym("off"), 16n]]
              ],
              [sym("set!"), sym("off"), [sym("+"), sym("off"), 32n]]
            ],
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              sym("dp"),
              sym("lim"),
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("lim")]
            ],
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              sym("dp"),
              [sym("-"), sym("count"), 16n],
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("count"), 16n]]
            ]
          ]
        ]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sb")]], 3n, sym("new_n")],
      [sym("ret"), sym("sb")]
    ],
    [
      sym("routine"),
      "rt_w1d_strbuf_to_str_slow",
      [[sym("sb"), sym("val")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("n"), 6n]]]
      ],
      [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("data"), "rt_d_empty"]]],
      [
        sym("let*"),
        [
          [sym("out"), sym("val"), [sym("call"), "rt_str_alloc_any", sym("n")]],
          [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("out")], 14n]]],
          [sym("src"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("sb")], 19n]]]
        ],
        [
          sym("if"),
          [sym("u>="), sym("n"), 512n],
          [sym("memcpy"), sym("dst"), sym("src"), sym("n")],
          [
            sym("if"),
            [sym("u>"), sym("n"), 32n],
            [
              sym("let"),
              [[sym("off"), sym("i64"), 0n], [sym("lim"), sym("i64"), [sym("-"), sym("n"), 32n]]],
              [
                sym("while"),
                [sym("u<"), sym("off"), sym("lim")],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("dst"),
                  sym("off"),
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("src"), sym("off")]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("dst"),
                  [sym("+"), sym("off"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("src"), [sym("+"), sym("off"), 16n]]
                ],
                [sym("set!"), sym("off"), [sym("+"), sym("off"), 32n]]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("dst"),
                sym("lim"),
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("src"), sym("lim")]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("dst"),
                [sym("-"), sym("n"), 16n],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("src"), [sym("-"), sym("n"), 16n]]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("n"), 16n],
              [
                sym("progn"),
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("dst"),
                  0n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("src"), 0n]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("dst"),
                  [sym("-"), sym("n"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("src"), [sym("-"), sym("n"), 16n]]
                ]
              ],
              [
                sym("if"),
                [sym(">="), sym("n"), 8n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("src"), 0n]],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("dst"),
                    [sym("-"), sym("n"), 8n],
                    [sym("load"), sym("i64"), sym("src"), [sym("-"), sym("n"), 8n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("n"), 4n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i32"), sym("dst"), 0n, [sym("load"), sym("i32"), sym("src"), 0n]],
                    [
                      sym("store"),
                      sym("i32"),
                      sym("dst"),
                      [sym("-"), sym("n"), 4n],
                      [sym("load"), sym("i32"), sym("src"), [sym("-"), sym("n"), 4n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("n"), 2n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i16"), sym("dst"), 0n, [sym("load"), sym("i16"), sym("src"), 0n]],
                      [
                        sym("store"),
                        sym("i8"),
                        sym("dst"),
                        [sym("-"), sym("n"), 1n],
                        [sym("load"), sym("i8"), sym("src"), [sym("-"), sym("n"), 1n]]
                      ]
                    ],
                    [sym("store"), sym("i8"), sym("dst"), 0n, [sym("load"), sym("i8"), sym("src"), 0n]]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_str_fill_long",
      [[sym("dst"), sym("i64")], [sym("src_i"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("dst"), 16n]]],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src_i")]]
        ],
        [
          sym("if"),
          [sym("u>="), sym("n"), 512n],
          [sym("memcpy"), sym("dp"), sym("sp"), sym("n")],
          [
            sym("let"),
            [[sym("off"), sym("i64"), 0n], [sym("lim"), sym("i64"), [sym("-"), sym("n"), 32n]]],
            [
              sym("while"),
              [sym("u<"), sym("off"), sym("lim")],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("dp"),
                sym("off"),
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("off")]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("dp"),
                [sym("+"), sym("off"), 16n],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("+"), sym("off"), 16n]]
              ],
              [sym("set!"), sym("off"), [sym("+"), sym("off"), 32n]]
            ],
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              sym("dp"),
              sym("lim"),
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("lim")]
            ],
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              sym("dp"),
              [sym("-"), sym("n"), 16n],
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("n"), 16n]]
            ]
          ]
        ]
      ],
      [sym("ret"), [sym("i64->val"), [sym("or"), sym("dst"), 2n]]]
    ],
    [
      sym("routine"),
      "rt_w1d_strbuf_clear_slow",
      [[sym("sb"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_w1d_strbuf_writable", sym("sb")], 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("sb")]], 3n, 0n],
          [sym("ret"), sym("sb")]
        ]
      ],
      [sym("tailcall"), "rt_b_strbuf_clear", sym("sb")]
    ]
  ];
}

/**
 * Part 20 of the Group G polymorphic routine bundle: bounded byte scan (`rt_w1d_bounded_scan`, `rt_b_bytes_find_byte_in`)
 * and `rt_w1d_sfind_tail8` (placed here so data_bytes and data_str stay under the 3000 LOC shard cap).
 */
// local
function xaAirRtW1dPolyPart20(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_bounded_scan",
      [
        [sym("s"), sym("val")],
        [sym("start"), sym("val")],
        [sym("end"), sym("val")],
        [sym("mode"), sym("i64")],
        [sym("target"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("a"), sym("i64"), [sym("val->i64"), sym("start")]],
          [sym("b"), sym("i64"), [sym("val->i64"), sym("end")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
          [sym("tailcall"), "rt_w1d_err_not_str_val"]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), sym("a"), sym("b")], 7n], 0n],
          [sym("tailcall"), "rt_prim_oob_val"]
        ],
        [
          sym("let*"),
          [
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]],
            [sym("lo"), sym("i64"), [sym("sar"), sym("a"), 3n]],
            [sym("hi"), sym("i64"), [sym("sar"), sym("b"), 3n]]
          ],
          [sym("if"), [sym("<"), sym("hi"), 0n], [sym("set!"), sym("hi"), 0n]],
          [sym("if"), [sym(">"), sym("hi"), sym("n")], [sym("set!"), sym("hi"), sym("n")]],
          [sym("if"), [sym("<"), sym("lo"), 0n], [sym("set!"), sym("lo"), 0n]],
          [sym("if"), [sym(">"), sym("lo"), sym("hi")], [sym("set!"), sym("lo"), sym("hi")]],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [sym("+"), 1n, [sym("shr"), [sym("-"), sym("hi"), sym("lo")], 6n]]
            ]
          ],
          [
            sym("let"),
            [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14n]]]],
            [
              sym("if"),
              [sym("=="), sym("mode"), 0n],
              [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("lo"), sym("hi"), sym("target")]
            ],
            [
              sym("if"),
              [sym("=="), sym("mode"), 1n],
              [sym("tailcall"), "rt_w1d_json_special", [sym("+"), sym("ws"), 14n], sym("lo"), sym("hi")]
            ],
            [sym("tailcall"), "rt_w1d_skip_ws_rest", [sym("+"), sym("ws"), 14n], sym("lo"), sym("hi")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_bytes_find_byte_in",
      [
        [sym("s"), sym("val")],
        [sym("start"), sym("val")],
        [sym("end"), sym("val")],
        [sym("ch"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("a"), sym("i64"), [sym("val->i64"), sym("start")]],
          [sym("b"), sym("i64"), [sym("val->i64"), sym("end")]],
          [sym("wch"), sym("i64"), [sym("val->i64"), sym("ch")]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [
              sym("and"),
              [sym("or"), [sym("or"), [sym("xor"), sym("ws"), 2n], sym("a")], [sym("or"), sym("b"), sym("wch")]],
              7n
            ],
            0n
          ],
          [
            sym("progn"),
            [sym("if"), [sym("!="), [sym("and"), sym("wch"), 7n], 0n], [sym("tailcall"), "rt_prim_oob_val"]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("ws"), 7n], 2n],
              [sym("tailcall"), "rt_w1d_err_not_str_val"]
            ],
            [sym("tailcall"), "rt_prim_oob_val"]
          ]
        ],
        [
          sym("let"),
          [[sym("target"), sym("i64"), [sym("and"), [sym("sar"), sym("wch"), 3n], 255n]]],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [sym("tailcall"), "rt_w1d_bounded_scan", sym("s"), sym("start"), sym("end"), 0n, sym("target")]
          ],
          [
            sym("let*"),
            [
              [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]],
              [sym("lo"), sym("i64"), [sym("sar"), sym("a"), 3n]],
              [sym("hi"), sym("i64"), [sym("sar"), sym("b"), 3n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("u>"), sym("hi"), sym("n")], [sym("u>"), sym("lo"), sym("hi")]],
              [
                sym("progn"),
                [sym("if"), [sym("<"), sym("hi"), 0n], [sym("set!"), sym("hi"), 0n]],
                [sym("if"), [sym(">"), sym("hi"), sym("n")], [sym("set!"), sym("hi"), sym("n")]],
                [sym("if"), [sym("<"), sym("lo"), 0n], [sym("set!"), sym("lo"), 0n]],
                [sym("if"), [sym(">"), sym("lo"), sym("hi")], [sym("set!"), sym("lo"), sym("hi")]]
              ]
            ],
            [sym("if"), [sym("=="), sym("lo"), sym("hi")], [sym("ret"), [sym("i64->val"), -8n]]],
            [
              sym("let"),
              [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 14n]]]],
              [
                sym("impl"),
                [
                  sym("x86-64"),
                  [
                    sym("if"),
                    [sym(">="), sym("n"), 16n],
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
                          [sym(">="), [sym("-"), sym("hi"), sym("lo")], 64n],
                          [
                            sym("!="),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_has_avx2_fma"]], 0n],
                            0n
                          ]
                        ],
                        [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("lo"), sym("hi"), sym("target")]
                      ],
                      [
                        sym("if"),
                        [sym("<="), [sym("+"), sym("lo"), 16n], sym("hi")],
                        [
                          sym("let"),
                          [
                            [
                              sym("m0"),
                              sym("i64"),
                              [
                                sym("vmask"),
                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("lo")], sym("vt")]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("!="), sym("m0"), 0n],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("lo"), [sym("ctz"), sym("m0")]], 3n]]]
                          ],
                          [
                            sym("let"),
                            [
                              [sym("p"), sym("i64"), [sym("+"), sym("lo"), 16n]],
                              [sym("cap"), sym("i64"), [sym("+"), sym("lo"), 272n]]
                            ],
                            [sym("if"), [sym(">"), sym("cap"), sym("hi")], [sym("set!"), sym("cap"), sym("hi")]],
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
                            [sym("if"), [sym("=="), sym("p"), sym("hi")], [sym("ret"), [sym("i64->val"), -8n]]],
                            [
                              sym("if"),
                              [sym("<"), [sym("-"), sym("hi"), sym("p")], 16n],
                              [
                                sym("let*"),
                                [
                                  [
                                    sym("base"),
                                    sym("i64"),
                                    [
                                      sym("select"),
                                      [sym("<="), [sym("+"), sym("p"), 16n], sym("n")],
                                      sym("p"),
                                      [sym("-"), sym("n"), 16n]
                                    ]
                                  ],
                                  [
                                    sym("mt"),
                                    sym("i64"),
                                    [
                                      sym("shr"),
                                      [
                                        sym("vmask"),
                                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("base")], sym("vt")]
                                      ],
                                      [sym("-"), sym("p"), sym("base")]
                                    ]
                                  ]
                                ],
                                [
                                  sym("if"),
                                  [sym("!="), sym("mt"), 0n],
                                  [
                                    sym("let"),
                                    [[sym("idx"), sym("i64"), [sym("+"), sym("p"), [sym("ctz"), sym("mt")]]]],
                                    [
                                      sym("if"),
                                      [sym("<"), sym("idx"), sym("hi")],
                                      [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3n]]]
                                    ]
                                  ]
                                ],
                                [sym("ret"), [sym("i64->val"), -8n]]
                              ]
                            ],
                            [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("p"), sym("hi"), sym("target")]
                          ]
                        ]
                      ],
                      [
                        sym("let*"),
                        [
                          [
                            sym("base"),
                            sym("i64"),
                            [
                              sym("select"),
                              [sym("<="), [sym("+"), sym("lo"), 16n], sym("n")],
                              sym("lo"),
                              [sym("-"), sym("n"), 16n]
                            ]
                          ],
                          [
                            sym("mt"),
                            sym("i64"),
                            [
                              sym("shr"),
                              [
                                sym("vmask"),
                                [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("base")], sym("vt")]
                              ],
                              [sym("-"), sym("lo"), sym("base")]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("mt"), 0n],
                          [
                            sym("let"),
                            [[sym("idx"), sym("i64"), [sym("+"), sym("lo"), [sym("ctz"), sym("mt")]]]],
                            [
                              sym("if"),
                              [sym("<"), sym("idx"), sym("hi")],
                              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("idx"), 3n]]]
                            ]
                          ]
                        ],
                        [sym("ret"), [sym("i64->val"), -8n]]
                      ]
                    ]
                  ]
                ],
                [
                  sym("portable"),
                  [
                    sym("if"),
                    [sym(">="), [sym("-"), sym("hi"), sym("lo")], 16n],
                    [sym("tailcall"), "rt_w1d_find_byte_words", sym("sp"), sym("lo"), sym("hi"), sym("target")]
                  ]
                ]
              ],
              [
                sym("while"),
                [sym("<"), sym("lo"), sym("hi")],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("lo")]],
                    sym("target")
                  ],
                  [sym("ret"), [sym("fix-word"), [sym("shl"), sym("lo"), 3n]]]
                ],
                [sym("set!"), sym("lo"), [sym("+"), sym("lo"), 1n]]
              ],
              [sym("ret"), [sym("i64->val"), -8n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_sfind_tail8",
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
          [sym("ones"), sym("i64"), 72340172838076673n],
          [sym("highs"), sym("i64"), -9187201950435737472n],
          [
            sym("pat0"),
            sym("i64"),
            [sym("*"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0n]], sym("ones")]
          ],
          [sym("x0"), sym("i64"), [sym("xor"), [sym("load"), sym("i64"), sym("hp"), sym("si")], sym("pat0")]],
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
            sym("tailcall"),
            "rt_w1d_sfind_tail",
            sym("hp"),
            sym("np"),
            [sym("+"), sym("si"), [sym("shr"), [sym("ctz"), sym("hz0")], 3n]],
            sym("lim"),
            sym("nlen")
          ]
        ],
        [
          sym("let*"),
          [
            [sym("last8"), sym("i64"), [sym("-"), sym("lim"), 7n]],
            [
              sym("y0"),
              sym("i64"),
              [sym("xor"), [sym("load"), sym("i64"), sym("hp"), sym("last8")], sym("pat0")]
            ],
            [
              sym("hy0"),
              sym("i64"),
              [
                sym("and"),
                [sym("and"), [sym("-"), sym("y0"), sym("ones")], [sym("xor"), sym("y0"), -1n]],
                sym("highs")
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("hy0"), 0n],
            [
              sym("let"),
              [
                [sym("cand"), sym("i64"), [sym("+"), sym("last8"), [sym("shr"), [sym("ctz"), sym("hy0")], 3n]]],
                [sym("lo"), sym("i64"), [sym("+"), sym("si"), 8n]]
              ],
              [
                sym("tailcall"),
                "rt_w1d_sfind_tail",
                sym("hp"),
                sym("np"),
                [sym("select"), [sym("<"), sym("cand"), sym("lo")], sym("lo"), sym("cand")],
                sym("lim"),
                sym("nlen")
              ]
            ]
          ],
          [sym("ret"), [sym("i64->val"), -8n]]
        ]
      ]
    ]
  ];
}

/**
 * Returns Wave 1 Data upgraded polymorphic routines (equal, len, at, put, format-sexp, str, sym)
 * that override M4a core stubs to handle maps, slices, packed vectors, and BigInts.
 */
export function xaAirRtW1dPolyRoutines(): unknown {
  return xaAirRtW1dConcat(
    [
      xaAirRtW1dPolyPart01(),
      xaAirRtW1dPolyPart02(),
      xaAirRtW1dPolyPart03(),
      [xaAirRtW1dHasNanForm()],
      [xaAirRtW1dEqRecForm()],
      xaAirRtW1dPolyPart04(),
      xaAirRtW1dPolyPart05(),
      xaAirRtW1dPolyPart06(),
      xaAirRtW1dPolyPart07(),
      xaAirRtW1dPolyPart08(),
      xaAirRtW1dPolyPart09(),
      xaAirRtW1dPolyPart10(),
      xaAirRtW1dPolyPart11(),
      xaAirRtW1dPolyPart12(),
      xaAirRtW1dPolyPart13(),
      xaAirRtW1dPolyPart14(),
      xaAirRtW1dPolyPart15(),
      xaAirRtW1dPolyPart16(),
      xaAirRtW1dPolyPart17(),
      xaAirRtW1dPolyPart18(),
      xaAirRtW1dPolyPart19(),
      xaAirRtW1dPolyPart20()
    ]
  );
}

/** The beam result sort kernels shared by f64-beam-sort and the pool walk of f32-beam-search. */
export function xaAirRtW1dBeamSort(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_pairs_order",
      [[sym("h"), sym("i64")], [sym("n"), sym("i64")], [sym("wh"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("pe"), sym("i64"), [sym("+"), sym("h"), [sym("shl"), sym("n"), 4n]]],
          [sym("p"), sym("i64"), [sym("+"), sym("h"), 16n]],
          [sym("q"), sym("i64"), sym("h")]
        ],
        [
          sym("while"),
          [
            sym("and"),
            [sym("<"), sym("p"), sym("pe")],
            [
              sym("f<"),
              [sym("load"), sym("f64"), [sym("i64->ptr"), sym("p")], 0n],
              [sym("load"), sym("f64"), [sym("i64->ptr"), sym("p")], -16n]
            ]
          ],
          [sym("set!"), sym("p"), [sym("+"), sym("p"), 16n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym(">="), sym("p"), sym("pe")], [sym("=="), sym("wh"), 0n]],
          [sym("ret"), [sym("select"), [sym(">="), sym("p"), sym("pe")], 2n, 0n]]
        ],
        [sym("set!"), sym("p"), [sym("+"), sym("h"), 16n]],
        [
          sym("while"),
          [
            sym("and"),
            [sym("<"), sym("p"), sym("pe")],
            [
              sym("f<"),
              [sym("load"), sym("f64"), [sym("i64->ptr"), sym("p")], 0n],
              [sym("load"), sym("f64"), [sym("i64->ptr"), sym("q")], 0n]
            ],
            [
              sym("or"),
              [sym(">="), [sym("+"), sym("p"), 16n], sym("pe")],
              [
                sym("f<"),
                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("p")], 16n],
                [sym("load"), sym("f64"), [sym("i64->ptr"), sym("q")], 0n]
              ]
            ]
          ],
          [sym("set!"), sym("p"), [sym("+"), sym("p"), 32n]],
          [sym("set!"), sym("q"), [sym("+"), sym("q"), 16n]]
        ],
        [sym("ret"), [sym("select"), [sym(">="), sym("p"), sym("pe")], 1n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_pairs_select",
      [[sym("h"), sym("i64")], [sym("n"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("pe"), sym("i64"), [sym("+"), sym("h"), [sym("shl"), sym("n"), 4n]]],
          [
            sym("pm"),
            sym("i64"),
            [
              sym("+"),
              sym("h"),
              [
                sym("shl"),
                [sym("-"), [sym("select"), [sym("<"), sym("m"), sym("n")], sym("m"), sym("n")], 1n],
                4n
              ]
            ]
          ],
          [sym("pt"), sym("i64"), [sym("+"), sym("h"), 16n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("pt"), sym("pe")],
          [
            sym("let"),
            [[sym("key"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pt")], 0n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<="), sym("pt"), sym("pm")],
                [sym("f<"), sym("key"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pm")], 0n]]
              ],
              [
                sym("let"),
                [
                  [sym("pay"), sym("f64"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pt")], 8n]],
                  [sym("pj"), sym("i64"), [sym("select"), [sym("<="), sym("pt"), sym("pm")], sym("pt"), sym("pm")]]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("pt"), sym("pm")],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("f64"),
                      [sym("i64->ptr"), sym("pt")],
                      0n,
                      [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pm")], 0n]
                    ],
                    [
                      sym("store"),
                      sym("f64"),
                      [sym("i64->ptr"), sym("pt")],
                      8n,
                      [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pm")], 8n]
                    ]
                  ]
                ],
                [
                  sym("while"),
                  [
                    sym("and"),
                    [sym(">"), sym("pj"), sym("h")],
                    [sym("f<"), sym("key"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], -16n]]
                  ],
                  [
                    sym("store"),
                    sym("f64"),
                    [sym("i64->ptr"), sym("pj")],
                    0n,
                    [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], -16n]
                  ],
                  [
                    sym("store"),
                    sym("f64"),
                    [sym("i64->ptr"), sym("pj")],
                    8n,
                    [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], -8n]
                  ],
                  [sym("set!"), sym("pj"), [sym("-"), sym("pj"), 16n]]
                ],
                [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 0n, sym("key")],
                [sym("store"), sym("f64"), [sym("i64->ptr"), sym("pj")], 8n, sym("pay")],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym(">"), sym("pj"), sym("h")],
                    [sym("not"), [sym("f<"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pj")], -16n], sym("key")]]
                  ],
                  [sym("ret"), 0n]
                ]
              ],
              [
                sym("if"),
                [sym("not"), [sym("f<"), [sym("load"), sym("f64"), [sym("i64->ptr"), sym("pm")], 0n], sym("key")]],
                [sym("ret"), 0n]
              ]
            ]
          ],
          [sym("set!"), sym("pt"), [sym("+"), sym("pt"), 16n]]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_beam_sort_run",
      [[sym("ws"), sym("i64")], [sym("b"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11n]]],
          [sym("k"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8n, 0n]]],
          [
            sym("rn0"),
            sym("i64"),
            [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8n, 24n]]
          ],
          [
            sym("rn"),
            sym("i64"),
            [
              sym("select"),
              [sym("and"), [sym(">="), sym("rn0"), 0n], [sym("<="), sym("rn0"), sym("k")]],
              sym("rn0"),
              sym("k")
            ]
          ],
          [
            sym("rb"),
            sym("i64"),
            [sym("+"), [sym("+"), sym("ws"), 11n], [sym("shl"), [sym("+"), sym("b"), 4n], 3n]]
          ],
          [
            sym("sel"),
            sym("i64"),
            [
              sym("select"),
              [sym("and"), [sym(">"), sym("m"), 0n], [sym("<="), [sym("shl"), sym("m"), 2n], sym("k")]],
              1n,
              0n
            ]
          ],
          [
            sym("o"),
            sym("i64"),
            [sym("call"), "rt_w1d_pairs_order", sym("rb"), sym("rn"), [sym("-"), 1n, sym("sel")]]
          ],
          [sym("j"), sym("i64"), [sym("-"), [sym("shr"), sym("rn"), 1n], 1n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("o"), 2n], [sym("!="), sym("sel"), 0n]],
          [sym("call-void"), "rt_w1d_pairs_reverse", sym("rb"), sym("rn")]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("o"), 2n],
            [
              sym("and"),
              [sym("!="), sym("sel"), 0n],
              [sym("!="), [sym("call"), "rt_w1d_pairs_select", sym("rb"), sym("rn"), sym("m")], 0n]
            ]
          ],
          [sym("ret")]
        ],
        [
          sym("if"),
          [sym("=="), sym("o"), 0n],
          [
            sym("while"),
            [sym(">="), sym("j"), 0n],
            [
              sym("call-void"),
              "rt_w1d_heap_down_max",
              sym("rb"),
              sym("rn"),
              sym("j"),
              [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("rb")], sym("j"), 16n, 0n],
              [sym("loadx"), sym("f64"), [sym("i64->ptr"), sym("rb")], sym("j"), 16n, 8n],
              0n
            ],
            [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]]
          ]
        ],
        [
          sym("if"),
          [sym(">"), sym("rn"), 1n],
          [
            sym("call-void"),
            "rt_w1d_heap_down_max",
            sym("rb"),
            sym("rn"),
            0n,
            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rb")], 0n],
            [sym("load"), sym("f64"), [sym("i64->ptr"), sym("rb")], 8n],
            [sym("-"), sym("rn"), 1n]
          ]
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/** Public beam builtins: copying rt_b_* forms and in-place rt_fbip_* forms (unique s in mutable memory). */
export function xaAirRtW1dBeamPub(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_f64_beam_reset",
      [
        [sym("s"), sym("val")],
        [sym("beam_v"), sym("val")],
        [sym("k_v"), sym("val")],
        [sym("a_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("=="),
          [sym("call"), "rt_w1d_beam_reset_chk", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("let"),
        [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
        [
          sym("call-void"),
          "rt_w1d_beam_reset_run",
          [sym("val->i64"), sym("c")],
          [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("k_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("a_v")], 3n]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f64_beam_reset",
      [
        [sym("s"), sym("val")],
        [sym("beam_v"), sym("val")],
        [sym("k_v"), sym("val")],
        [sym("a_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
        [sym("tailcall"), "rt_b_f64_beam_reset", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")]
      ],
      [
        sym("if"),
        [
          sym("=="),
          [sym("call"), "rt_w1d_beam_reset_chk", sym("s"), sym("beam_v"), sym("k_v"), sym("a_v")],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("call-void"),
        "rt_w1d_beam_reset_run",
        [sym("val->i64"), sym("s")],
        [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n],
        [sym("sar"), [sym("val->i64"), sym("k_v")], 3n],
        [sym("sar"), [sym("val->i64"), sym("a_v")], 3n]
      ],
      [sym("ret"), sym("s")]
    ],
    [
      sym("routine"),
      "rt_b_f64_beam_merge",
      [
        [sym("s"), sym("val")],
        [sym("ko_v"), sym("val")],
        [sym("ids"), sym("val")],
        [sym("io_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("beam_v"), sym("val")],
        [sym("skip"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("=="),
          [
            sym("call"),
            "rt_w1d_beam_merge_chk",
            sym("s"),
            sym("ko_v"),
            sym("ids"),
            sym("io_v"),
            sym("cnt_v"),
            sym("beam_v"),
            sym("skip")
          ],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("let"),
        [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
        [
          sym("call-void"),
          "rt_w1d_beam_merge_run",
          [sym("val->i64"), sym("c")],
          [sym("sar"), [sym("val->i64"), sym("ko_v")], 3n],
          [sym("val->i64"), sym("ids")],
          [sym("sar"), [sym("val->i64"), sym("io_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n],
          [sym("val->i64"), sym("skip")]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f64_beam_merge",
      [
        [sym("s"), sym("val")],
        [sym("ko_v"), sym("val")],
        [sym("ids"), sym("val")],
        [sym("io_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("beam_v"), sym("val")],
        [sym("skip"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
        [
          sym("tailcall"),
          "rt_b_f64_beam_merge",
          sym("s"),
          sym("ko_v"),
          sym("ids"),
          sym("io_v"),
          sym("cnt_v"),
          sym("beam_v"),
          sym("skip")
        ]
      ],
      [
        sym("if"),
        [
          sym("=="),
          [
            sym("call"),
            "rt_w1d_beam_merge_chk",
            sym("s"),
            sym("ko_v"),
            sym("ids"),
            sym("io_v"),
            sym("cnt_v"),
            sym("beam_v"),
            sym("skip")
          ],
          0n
        ],
        [sym("ret"), [null]]
      ],
      [
        sym("call-void"),
        "rt_w1d_beam_merge_run",
        [sym("val->i64"), sym("s")],
        [sym("sar"), [sym("val->i64"), sym("ko_v")], 3n],
        [sym("val->i64"), sym("ids")],
        [sym("sar"), [sym("val->i64"), sym("io_v")], 3n],
        [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n],
        [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n],
        [sym("val->i64"), sym("skip")]
      ],
      [sym("ret"), sym("s")]
    ],
    [
      sym("routine"),
      "rt_b_f64_beam_pop",
      [[sym("s"), sym("val")], [sym("beam_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("let"),
        [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
        [
          sym("call-void"),
          "rt_w1d_beam_pop_run",
          [sym("val->i64"), sym("c")],
          [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f64_beam_pop",
      [[sym("s"), sym("val")], [sym("beam_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
        [sym("tailcall"), "rt_b_f64_beam_pop", sym("s"), sym("beam_v")]
      ],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("call-void"),
        "rt_w1d_beam_pop_run",
        [sym("val->i64"), sym("s")],
        [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n]
      ],
      [sym("ret"), sym("s")]
    ],
    [
      sym("routine"),
      "rt_b_f64_beam_sort",
      [[sym("s"), sym("val")], [sym("beam_v"), sym("val")], [sym("m_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("m_v")], 7n], 0n],
          [sym("<"), [sym("val->i64"), sym("m_v")], 0n]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("let"),
        [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
        [
          sym("call-void"),
          "rt_w1d_beam_sort_run",
          [sym("val->i64"), sym("c")],
          [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("m_v")], 3n]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f64_beam_sort",
      [[sym("s"), sym("val")], [sym("beam_v"), sym("val")], [sym("m_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
        [sym("tailcall"), "rt_b_f64_beam_sort", sym("s"), sym("beam_v"), sym("m_v")]
      ],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_beam_chk", sym("s"), sym("beam_v")], 0n],
        [sym("ret"), [null]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), [sym("val->i64"), sym("m_v")], 7n], 0n],
          [sym("<"), [sym("val->i64"), sym("m_v")], 0n]
        ],
        [sym("tailcall"), "rt_prim_oob_val"]
      ],
      [
        sym("call-void"),
        "rt_w1d_beam_sort_run",
        [sym("val->i64"), sym("s")],
        [sym("sar"), [sym("val->i64"), sym("beam_v")], 3n],
        [sym("sar"), [sym("val->i64"), sym("m_v")], 3n]
      ],
      [sym("ret"), sym("s")]
    ]
  ];
}

/** One best-first expansion step over a beam block (visited filter + score + merge + pop) and its builtin forms. */
export function xaAirRtW1dBeamStep(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_beam_step_chk",
      [
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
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
          [sym("wv"), sym("i64"), [sym("val->i64"), sym("v")]],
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
            [sym("!="), [sym("and"), sym("wv"), 7n], 5n],
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], -5n], 248n], 184n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_i32v", sym("wv")], [sym("ret"), -1n]]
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
                  [sym("val->i64"), sym("off_v")],
                  [sym("or"), [sym("val->i64"), sym("cnt_v")], [sym("val->i64"), sym("sl_v")]]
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
            [sym("off"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("off_v")], 3n]],
            [sym("cnt"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n]],
            [sym("sl"), sym("i64"), [sym("sar"), [sym("val->i64"), sym("sl_v")], 3n]],
            [
              sym("ns"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("s")]], 3n]
            ],
            [sym("nf"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wf")], 3n]],
            [sym("nv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wv")], 3n]],
            [sym("nk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wk")], 3n]],
            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("s")], 11n]]],
            [sym("bk"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8n, 0n]]],
            [sym("ba"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8n, 16n]]],
            [
              sym("bend"),
              sym("i64"),
              [sym("+"), [sym("+"), sym("b"), 4n], [sym("shl"), [sym("+"), sym("bk"), sym("ba")], 1n]]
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
              [sym("<"), sym("off"), 0n],
              [sym("<"), sym("cnt"), 0n],
              [sym(">"), sym("cnt"), 512n],
              [sym(">"), sym("off"), sym("nv")],
              [sym(">"), [sym("+"), sym("off"), sym("cnt")], sym("nv")],
              [sym("<="), sym("sl"), sym("bend")],
              [sym(">"), sym("sl"), sym("ns")]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), -1n]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
            [
              sym("call-void"),
              "rt_w1d_sb_charge",
              [sym("+"), 1n, [sym("*"), sym("cnt"), [sym("+"), sym("rs"), 1n]]]
            ]
          ],
          [
            sym("let"),
            [
              [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("val->i64"), sym("v")], 11n]]],
              [sym("nrow"), sym("i64"), [sym("udiv"), sym("nf"), sym("rs")]],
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
                    [
                      sym("sext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("ip"), [sym("+"), sym("off"), sym("i")], 4n, 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), sym("x"), 0n],
                    [sym(">="), sym("x"), sym("nrow")],
                    [sym(">="), sym("x"), [sym("shl"), [sym("-"), sym("ns"), sym("sl")], 1n]],
                    [sym("and"), [sym(">"), sym("nk"), 0n], [sym(">="), sym("x"), sym("nk")]]
                  ],
                  [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), -1n]]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), 1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_beam_step_run",
      [
        [sym("ws"), sym("i64")],
        [sym("b"), sym("i64")],
        [sym("wq"), sym("i64")],
        [sym("wf"), sym("i64")],
        [sym("rs"), sym("i64")],
        [sym("wv"), sym("i64")],
        [sym("off"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("wk"), sym("i64")],
        [sym("sl"), sym("i64")]
      ],
      sym("->"),
      null,
      [
        sym("let*"),
        [
          [sym("buf"), sym("ptr"), [sym("alloca"), 4096n]],
          [sym("ids"), sym("ptr"), [sym("alloca"), 2048n]],
          [
            sym("vp"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("wv"), 11n], [sym("shl"), sym("off"), 2n]]]
          ],
          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ws"), 11n]]],
          [
            sym("st"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("ws"), 11n], [sym("shl"), sym("sl"), 3n]]]
          ],
          [
            sym("gen"),
            sym("i64"),
            [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), [sym("-"), sym("sl"), 1n], 8n, 0n]]
          ],
          [sym("g32"), sym("i32"), [sym("trunc"), sym("i32"), sym("gen")]],
          [sym("w"), sym("i64"), 0n],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("cnt")],
          [
            sym("let*"),
            [
              [
                sym("x"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("vp"), sym("i"), 4n, 0n]]
              ],
              [
                sym("nw"),
                sym("i64"),
                [
                  sym("select"),
                  [
                    sym("!="),
                    [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("st"), sym("x"), 4n, 0n]],
                    [sym("sext"), sym("i64"), sym("g32")]
                  ],
                  1n,
                  0n
                ]
              ]
            ],
            [sym("storex"), sym("i32"), sym("st"), sym("x"), 4n, 0n, sym("g32")],
            [sym("storex"), sym("i32"), sym("ids"), sym("w"), 4n, 0n, [sym("trunc"), sym("i32"), sym("x")]],
            [sym("set!"), sym("w"), [sym("+"), sym("w"), sym("nw")]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("if"),
          [sym(">"), sym("w"), 0n],
          [
            sym("progn"),
            [
              sym("call-void"),
              "rt_w1d_f32_dots",
              [sym("+"), sym("wq"), 11n],
              [sym("+"), sym("wf"), 11n],
              sym("rs"),
              sym("rs"),
              [sym("ptr->i64"), sym("ids")],
              0n,
              sym("w"),
              [sym("ptr->i64"), sym("buf")]
            ],
            [
              sym("call-void"),
              "rt_w1d_beam_merge_core",
              sym("ws"),
              [sym("ptr->i64"), sym("buf")],
              [sym("ptr->i64"), sym("ids")],
              0n,
              sym("w"),
              sym("b"),
              sym("wk")
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("k"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8n, 0n]]],
            [sym("cn"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8n, 8n]]],
            [sym("rn"), sym("i64"), [sym("f64->i64"), [sym("loadx"), sym("f64"), sym("sp"), sym("b"), 8n, 24n]]],
            [
              sym("rp"),
              sym("ptr"),
              [
                sym("i64->ptr"),
                [sym("+"), [sym("+"), sym("ws"), 11n], [sym("shl"), [sym("+"), sym("b"), 4n], 3n]]
              ]
            ],
            [
              sym("cp"),
              sym("ptr"),
              [
                sym("i64->ptr"),
                [
                  sym("+"),
                  [sym("+"), sym("ws"), 11n],
                  [sym("shl"), [sym("+"), [sym("+"), sym("b"), 4n], [sym("shl"), sym("k"), 1n]], 3n]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<="), sym("cn"), 0n],
              [
                sym("and"),
                [sym(">="), sym("rn"), sym("k")],
                [sym(">"), sym("k"), 0n],
                [sym("f>"), [sym("load"), sym("f64"), sym("cp"), 0n], [sym("load"), sym("f64"), sym("rp"), 0n]]
              ]
            ],
            [sym("storex"), sym("f64"), sym("sp"), [sym("-"), sym("b"), 1n], 8n, 0n, [sym("f"), -1.0]],
            [
              sym("progn"),
              [
                sym("storex"),
                sym("f64"),
                sym("sp"),
                [sym("-"), sym("b"), 1n],
                8n,
                0n,
                [sym("load"), sym("f64"), sym("cp"), 8n]
              ],
              [sym("call-void"), "rt_w1d_beam_pop_run", sym("ws"), sym("b")]
            ]
          ]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_f32_beam_step",
      [
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("skip"), sym("val")],
        [sym("sl_v"), sym("val")]
      ],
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
              "rt_w1d_beam_step_chk",
              sym("s"),
              sym("b_v"),
              sym("q"),
              sym("fl"),
              sym("rs_v"),
              sym("v"),
              sym("off_v"),
              sym("cnt_v"),
              sym("skip"),
              sym("sl_v")
            ]
          ]
        ],
        [sym("if"), [sym("<"), sym("lim"), 0n], [sym("ret"), [null]]],
        [
          sym("let"),
          [[sym("c"), sym("val"), [sym("call"), "rt_w1d_f64v_copy", sym("s")]]],
          [
            sym("call-void"),
            "rt_w1d_beam_step_run",
            [sym("val->i64"), sym("c")],
            [sym("sar"), [sym("val->i64"), sym("b_v")], 3n],
            [sym("val->i64"), sym("q")],
            [sym("val->i64"), sym("fl")],
            [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n],
            [sym("val->i64"), sym("v")],
            [sym("sar"), [sym("val->i64"), sym("off_v")], 3n],
            [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n],
            [sym("val->i64"), sym("skip")],
            [sym("sar"), [sym("val->i64"), sym("sl_v")], 3n]
          ],
          [sym("ret"), sym("c")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_fbip_f32_beam_step",
      [
        [sym("s"), sym("val")],
        [sym("b_v"), sym("val")],
        [sym("q"), sym("val")],
        [sym("fl"), sym("val")],
        [sym("rs_v"), sym("val")],
        [sym("v"), sym("val")],
        [sym("off_v"), sym("val")],
        [sym("cnt_v"), sym("val")],
        [sym("skip"), sym("val")],
        [sym("sl_v"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("call"), "rt_w1d_f64v_inplace", sym("s")], 0n],
        [
          sym("tailcall"),
          "rt_b_f32_beam_step",
          sym("s"),
          sym("b_v"),
          sym("q"),
          sym("fl"),
          sym("rs_v"),
          sym("v"),
          sym("off_v"),
          sym("cnt_v"),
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
              "rt_w1d_beam_step_chk",
              sym("s"),
              sym("b_v"),
              sym("q"),
              sym("fl"),
              sym("rs_v"),
              sym("v"),
              sym("off_v"),
              sym("cnt_v"),
              sym("skip"),
              sym("sl_v")
            ]
          ]
        ],
        [sym("if"), [sym("<"), sym("lim"), 0n], [sym("ret"), [null]]],
        [
          sym("call-void"),
          "rt_w1d_beam_step_run",
          [sym("val->i64"), sym("s")],
          [sym("sar"), [sym("val->i64"), sym("b_v")], 3n],
          [sym("val->i64"), sym("q")],
          [sym("val->i64"), sym("fl")],
          [sym("sar"), [sym("val->i64"), sym("rs_v")], 3n],
          [sym("val->i64"), sym("v")],
          [sym("sar"), [sym("val->i64"), sym("off_v")], 3n],
          [sym("sar"), [sym("val->i64"), sym("cnt_v")], 3n],
          [sym("val->i64"), sym("skip")],
          [sym("sar"), [sym("val->i64"), sym("sl_v")], 3n]
        ],
        [sym("ret"), sym("s")]
      ]
    ]
  ];
}

