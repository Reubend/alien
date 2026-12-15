// [Alien pure view (ts) | 28 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/**
 * Part 17 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_map_put_root_split` .. `rt_w1d_map_put_root_ins` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart17(): unknown {
  return [[sym("routine"), "rt_w1d_map_put_root_split", [
    [sym("m"), sym("val")],
    [sym("k"), sym("val")],
    [sym("v"), sym("val")],
    [sym("h"), sym("i64")],
    [sym("sflag"), sym("i64")]
  ], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [
    sym("let*"),
    [
      [sym("slot_idx"), sym("i64"), [sym("and"), sym("sflag"), 31n]],
      [sym("fbip"), sym("i64"), [sym("and"), sym("sflag"), 65536n]],
      [
        sym("rw"),
        sym("i64"),
        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
      ],
      [
        sym("el"),
        sym("val"),
        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("rw")], sym("slot_idx"), 8n, 11n]
      ],
      [
        sym("pkw"),
        sym("i64"),
        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("el")]], 7n]]
      ],
      [sym("ptg"), sym("i64"), [sym("and"), sym("pkw"), 7n]],
      [sym("h0"), sym("i64"), 0n]
    ],
    [
      sym("if"),
      [sym("=="), sym("ptg"), 2n],
      [
        sym("let"),
        [[sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("u>"), sym("plen"), 32n]],
          [
            sym("if"),
            [sym("!="), sym("fbip"), 0n],
            [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
            [sym("tailcall"), "rt_w1d_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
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
            [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("plen")], -1800455987208640293n]]
          ],
          [
            sym("if"),
            [sym(">="), sym("plen"), 8n],
            [
              sym("if"),
              [sym("<="), sym("plen"), 16n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n], sym("seed")]
                  ],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("plen"), 1n, 6n],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h0"),
                  [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("a0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n], sym("seed")]
                  ],
                  [
                    sym("b0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 22n], sym("sn")]
                  ],
                  [
                    sym("h1"),
                    sym("i64"),
                    [sym("xor"), [sym("*"), sym("a0"), sym("b0")], [sym("umulh"), sym("a0"), sym("b0")]]
                  ],
                  [
                    sym("a1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("plen"), 1n, -2n],
                      sym("h1")
                    ]
                  ],
                  [
                    sym("b1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("plen"), 1n, 6n],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h0"),
                  [sym("xor"), [sym("*"), sym("a1"), sym("b1")], [sym("umulh"), sym("a1"), sym("b1")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("plen"), 4n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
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
                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("plen"), 1n, 10n]
                      ],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h0"),
                  [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("plen"), 0n],
                [
                  sym("let*"),
                  [
                    [
                      sym("w"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                        [
                          sym("or"),
                          [
                            sym("shl"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("plen"), 1n], 1n, 14n]
                            ],
                            8n
                          ],
                          [
                            sym("shl"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("plen"), 1n, 13n]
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
                    sym("h0"),
                    [sym("xor"), [sym("*"), sym("a"), sym("sn")], [sym("umulh"), sym("a"), sym("sn")]]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h0"),
                  [sym("xor"), [sym("*"), sym("seed"), sym("sn")], [sym("umulh"), sym("seed"), sym("sn")]]
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("ptg"), 3n],
        [sym("set!"), sym("h0"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 13n]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("ptg"), 0n], [sym("=="), sym("ptg"), 7n]],
          [
            sym("let*"),
            [
              [
                sym("seed"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
              ],
              [sym("x"), sym("i64"), [sym("xor"), sym("pkw"), sym("seed")]],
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
            [sym("!="), sym("fbip"), 0n],
            [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
            [sym("tailcall"), "rt_w1d_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
          ]
        ]
      ]
    ],
    [
      sym("let"),
      [
        [sym("i0"), sym("i64"), [sym("and"), [sym("shr"), sym("h0"), 5n], 31n]],
        [sym("i1"), sym("i64"), [sym("and"), [sym("shr"), sym("h"), 5n], 31n]]
      ],
      [
        sym("if"),
        [sym("=="), sym("i0"), sym("i1")],
        [
          sym("if"),
          [sym("!="), sym("fbip"), 0n],
          [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
          [sym("tailcall"), "rt_w1d_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("fbip"), 0n],
        [
          sym("tailcall"),
          "rt_w1d_fbip_map_put_root_split_do",
          sym("m"),
          sym("k"),
          sym("v"),
          sym("slot_idx"),
          [sym("or"), sym("i0"), [sym("shl"), sym("i1"), 8n]]
        ],
        [
          sym("tailcall"),
          "rt_w1d_map_put_root_split_do",
          sym("m"),
          sym("k"),
          sym("v"),
          sym("slot_idx"),
          [sym("or"), sym("i0"), [sym("shl"), sym("i1"), 8n]]
        ]
      ]
    ]
  ]], [
    sym("routine"),
    "rt_w1d_map_put_root_ins",
    [
      [sym("m"), sym("val")],
      [sym("k"), sym("val")],
      [sym("v"), sym("val")],
      [sym("slot_idx"), sym("i64")],
      [sym("nbmap"), sym("i64")]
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
          sym("need"),
          sym("i64"),
          [sym("+"), [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 8n], 56n]
        ]
      ],
      [
        sym("if"),
        [sym("u>"), [sym("+"), [sym("hp-get")], sym("need")], [sym("hl-get")]],
        [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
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
            [sym("new_totb"), sym("i64"), [sym("-"), sym("need"), 48n]],
            [sym("pre_b"), sym("i64"), [sym("shl"), sym("slot_idx"), 3n]],
            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("rw"), 5n]]]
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
            [[sym("np"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("hn_p"), sym("new_totb")]]]],
            [sym("store"), sym("i64"), sym("np"), 0n, 6312n],
            [
              sym("store"),
              sym("i64"),
              sym("np"),
              8n,
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 3n], 1n]
            ],
            [sym("store"), sym("val"), sym("np"), 16n, [sym("i64->val"), [sym("+"), sym("hn_p"), 5n]]]
          ],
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
          [sym("ret"), [sym("i64->val"), [sym("+"), [sym("+"), sym("hn_p"), sym("new_totb")], 5n]]]
        ]
      ]
    ]
  ]];
}

/**
 * Part 18 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_map_put_root_upd` .. `rt_w1d_map_put_lvl2_upd` (3 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart18(): unknown {
  return [[
    sym("routine"),
    "rt_w1d_map_put_root_upd",
    [
      [sym("m"), sym("val")],
      [sym("k"), sym("val")],
      [sym("v"), sym("val")],
      [sym("slot_idx"), sym("i64")]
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
        [sym("u>"), [sym("+"), [sym("hp-get")], [sym("+"), sym("totb"), 48n]], [sym("hl-get")]],
        [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
      ],
      [
        sym("let*"),
        [
          [sym("cur"), sym("i64"), [sym("hp-get")]],
          [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), [sym("+"), sym("totb"), 48n]]],
          [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]
        ],
        [sym("hp-set"), sym("nxt")],
        [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
        [sym("store"), sym("val"), sym("pp"), 8n, sym("k")],
        [sym("store"), sym("val"), sym("pp"), 16n, sym("v")],
        [
          sym("let*"),
          [
            [sym("hn_p"), sym("i64"), [sym("+"), sym("cur"), 24n]],
            [sym("cd"), sym("ptr"), [sym("i64->ptr"), sym("hn_p")]],
            [
              sym("cs"),
              sym("ptr"),
              [
                sym("i64->ptr"),
                [
                  sym("-"),
                  [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]],
                  5n
                ]
              ]
            ],
            [sym("mp_new"), sym("i64"), [sym("+"), sym("hn_p"), sym("totb")]],
            [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("mp_new")]]
          ],
          [sym("store"), sym("i64"), sym("np"), 0n, 6312n],
          [
            sym("store"),
            sym("i64"),
            sym("np"),
            8n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 3n]
          ],
          [sym("store"), sym("val"), sym("np"), 16n, [sym("i64->val"), [sym("or"), sym("hn_p"), 5n]]],
          [
            sym("if"),
            [sym(">"), sym("totb"), 64n],
            [
              sym("let"),
              [[sym("end64"), sym("i64"), [sym("-"), sym("mp_new"), 64n]]],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                [sym("i64->ptr"), sym("end64")],
                0n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("totb"), 64n]]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                [sym("i64->ptr"), sym("end64")],
                16n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("totb"), 48n]]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                [sym("i64->ptr"), sym("end64")],
                32n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("totb"), 32n]]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                [sym("i64->ptr"), sym("end64")],
                48n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("totb"), 16n]]
              ],
              [
                sym("while"),
                [sym("u<"), [sym("ptr->i64"), sym("cd")], sym("end64")],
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
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("cd"),
                  32n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 32n]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("cd"),
                  48n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), 48n]
                ],
                [sym("set!"), sym("cd"), [sym("ptr+"), sym("cd"), 64n]],
                [sym("set!"), sym("cs"), [sym("ptr+"), sym("cs"), 64n]]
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
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("cd"),
                  [sym("-"), sym("totb"), 32n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("totb"), 32n]]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("cd"),
                  [sym("-"), sym("totb"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("totb"), 16n]]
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
            [sym("i64->ptr"), sym("hn_p")],
            sym("slot_idx"),
            8n,
            16n,
            [sym("i64->val"), [sym("or"), sym("cur"), 1n]]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("mp_new"), 5n]]]
        ]
      ]
    ]
  ], [
    sym("routine"),
    "rt_w1d_map_put_child_slow",
    [
      [sym("m"), sym("val")],
      [sym("k"), sym("val")],
      [sym("v"), sym("val")],
      [sym("h"), sym("i64")],
      [sym("r_slot"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [
      sym("let*"),
      [
        [
          sym("root"),
          sym("val"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 16n]
        ],
        [
          sym("el"),
          sym("val"),
          [
            sym("loadx"),
            sym("val"),
            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("root")], 5n]],
            sym("r_slot"),
            8n,
            16n
          ]
        ]
      ],
      [
        sym("let-mv"),
        [[sym("nc"), sym("val")], [sym("added"), sym("i64")]],
        [sym("call"), "rt_w1d_hnode_put", sym("el"), [sym("shr"), sym("h"), 5n], 5n, sym("k"), sym("v")],
        [
          sym("if"),
          [sym("=="), [sym("val->i64"), sym("nc")], [sym("val->i64"), sym("el")]],
          [sym("ret"), sym("m")]
        ],
        [
          sym("let*"),
          [
            [
              sym("root2"),
              sym("val"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 16n]
            ],
            [
              sym("nroot"),
              sym("val"),
              [sym("call"), "rt_w1d_hnode_replace", sym("root2"), sym("r_slot"), sym("nc")]
            ],
            [
              sym("cnt"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 8n]
            ]
          ],
          [sym("tailcall"), "rt_w1d_map_alloc", [sym("+"), sym("cnt"), sym("added")], sym("nroot")]
        ]
      ]
    ]
  ], [sym("routine"), "rt_w1d_map_put_lvl2_upd", [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")], [sym("slots"), sym("i64")]], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [
    sym("let*"),
    [
      [
        sym("rw"),
        sym("i64"),
        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
      ],
      [
        sym("cw"),
        sym("i64"),
        [
          sym("val->i64"),
          [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("rw")], [sym("and"), sym("slots"), 255n], 8n, 11n]
        ]
      ],
      [
        sym("need"),
        sym("i64"),
        [
          sym("+"),
          [
            sym("+"),
            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 8n],
            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], -5n], 8n]
          ],
          48n
        ]
      ]
    ],
    [
      sym("if"),
      [sym("u>"), [sym("+"), [sym("hp-get")], sym("need")], [sym("hl-get")]],
      [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
    ],
    [
      sym("let*"),
      [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
      [sym("hp-set"), [sym("+"), sym("cur"), sym("need")]],
      [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
      [sym("store"), sym("val"), sym("pp"), 8n, sym("k")],
      [sym("store"), sym("val"), sym("pp"), 16n, sym("v")],
      [
        sym("let*"),
        [
          [sym("ch_p"), sym("i64"), [sym("+"), sym("cur"), 24n]],
          [
            sym("c_src"),
            sym("i64"),
            [
              sym("-"),
              [
                sym("val->i64"),
                [
                  sym("loadx"),
                  sym("val"),
                  [
                    sym("i64->ptr"),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
                  ],
                  [sym("and"), sym("slots"), 255n],
                  8n,
                  11n
                ]
              ],
              5n
            ]
          ],
          [
            sym("c_totb"),
            sym("i64"),
            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c_src")], 0n], 8n]
          ]
        ],
        [
          sym("let"),
          [
            [sym("cd"), sym("ptr"), [sym("i64->ptr"), sym("ch_p")]],
            [sym("cs"), sym("ptr"), [sym("i64->ptr"), sym("c_src")]]
          ],
          [
            sym("if"),
            [sym(">"), sym("c_totb"), 32n],
            [
              sym("let"),
              [[sym("rem"), sym("i64"), sym("c_totb")]],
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
                [sym("i64->ptr"), sym("ch_p")],
                [sym("-"), sym("c_totb"), 32n],
                [
                  sym("vload"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("c_src")],
                  [sym("-"), sym("c_totb"), 32n]
                ]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                [sym("i64->ptr"), sym("ch_p")],
                [sym("-"), sym("c_totb"), 16n],
                [
                  sym("vload"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("c_src")],
                  [sym("-"), sym("c_totb"), 16n]
                ]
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
                [sym("-"), sym("c_totb"), 16n],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("c_totb"), 16n]]
              ]
            ]
          ]
        ],
        [
          sym("storex"),
          sym("val"),
          [sym("i64->ptr"), sym("ch_p")],
          [sym("shr"), sym("slots"), 8n],
          8n,
          16n,
          [sym("i64->val"), [sym("-"), sym("ch_p"), 23n]]
        ],
        [
          sym("let*"),
          [
            [sym("rt_p"), sym("i64"), [sym("+"), sym("ch_p"), sym("c_totb")]],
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
              sym("r_totb"),
              sym("i64"),
              [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r_src")], 0n], 8n]
            ],
            [sym("mp_new"), sym("i64"), [sym("+"), sym("rt_p"), sym("r_totb")]],
            [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("mp_new")]]
          ],
          [sym("store"), sym("i64"), sym("np"), 0n, 6312n],
          [
            sym("store"),
            sym("i64"),
            sym("np"),
            8n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 3n]
          ],
          [sym("store"), sym("val"), sym("np"), 16n, [sym("i64->val"), [sym("+"), sym("rt_p"), 5n]]],
          [
            sym("let"),
            [
              [sym("rd"), sym("ptr"), [sym("i64->ptr"), sym("rt_p")]],
              [sym("rs"), sym("ptr"), [sym("i64->ptr"), sym("r_src")]]
            ],
            [
              sym("if"),
              [sym(">"), sym("r_totb"), 32n],
              [
                sym("let"),
                [[sym("end32"), sym("i64"), [sym("-"), sym("mp_new"), 32n]]],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("end32")],
                  0n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), [sym("-"), sym("r_totb"), 32n]]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("end32")],
                  16n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), [sym("-"), sym("r_totb"), 16n]]
                ],
                [
                  sym("while"),
                  [sym("u<"), [sym("ptr->i64"), sym("rd")], sym("end32")],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("rd"),
                    0n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), 0n]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("rd"),
                    16n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), 16n]
                  ],
                  [sym("set!"), sym("rd"), [sym("ptr+"), sym("rd"), 32n]],
                  [sym("set!"), sym("rs"), [sym("ptr+"), sym("rs"), 32n]]
                ]
              ],
              [
                sym("progn"),
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("rd"),
                  0n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), 0n]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("rd"),
                  [sym("-"), sym("r_totb"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), [sym("-"), sym("r_totb"), 16n]]
                ]
              ]
            ]
          ],
          [
            sym("storex"),
            sym("val"),
            [sym("i64->ptr"), sym("rt_p")],
            [sym("and"), sym("slots"), 255n],
            8n,
            16n,
            [sym("i64->val"), [sym("+"), sym("ch_p"), 5n]]
          ],
          [sym("ret"), [sym("i64->val"), [sym("+"), sym("mp_new"), 5n]]]
        ]
      ]
    ]
  ]]];
}

/**
 * Part 19 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_map_put_lvl2_ins`, verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart19(): unknown {
  return [[sym("routine"), "rt_w1d_map_put_lvl2_ins", [
    [sym("m"), sym("val")],
    [sym("k"), sym("val")],
    [sym("v"), sym("val")],
    [sym("slots"), sym("i64")],
    [sym("nbmap"), sym("i64")]
  ], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("let*"), [
    [
      sym("rw"),
      sym("i64"),
      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
    ],
    [
      sym("cw"),
      sym("i64"),
      [
        sym("val->i64"),
        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("rw")], [sym("and"), sym("slots"), 255n], 8n, 11n]
      ]
    ],
    [
      sym("need"),
      sym("i64"),
      [
        sym("+"),
        [
          sym("+"),
          [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 8n],
          [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], -5n], 8n]
        ],
        56n
      ]
    ]
  ], [
    sym("if"),
    [sym("u>"), [sym("+"), [sym("hp-get")], sym("need")], [sym("hl-get")]],
    [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
  ], [sym("let*"), [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]], [sym("hp-set"), [sym("+"), sym("cur"), sym("need")]], [sym("store"), sym("i64"), sym("pp"), 0n, 6152n], [sym("store"), sym("val"), sym("pp"), 8n, sym("k")], [sym("store"), sym("val"), sym("pp"), 16n, sym("v")], [sym("store"), sym("i64"), sym("pp"), 32n, sym("nbmap")], [
    sym("let*"),
    [
      [sym("ch_p"), sym("i64"), [sym("+"), sym("cur"), 24n]],
      [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("ch_p")]],
      [
        sym("c_src"),
        sym("i64"),
        [
          sym("-"),
          [
            sym("val->i64"),
            [
              sym("loadx"),
              sym("val"),
              [
                sym("i64->ptr"),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
              ],
              [sym("and"), sym("slots"), 255n],
              8n,
              11n
            ]
          ],
          5n
        ]
      ],
      [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("c_src")]],
      [sym("c_old"), sym("i64"), [sym("shr"), [sym("load"), sym("i64"), sym("sp"), 0n], 8n]],
      [sym("pre_b"), sym("i64"), [sym("shl"), [sym("shr"), sym("slots"), 8n], 3n]]
    ],
    [
      sym("store"),
      sym("i64"),
      sym("dp"),
      0n,
      [sym("or"), [sym("shl"), [sym("+"), sym("c_old"), 8n], 8n], 232n]
    ],
    [
      sym("store"),
      sym("val"),
      sym("dp"),
      [sym("+"), 16n, sym("pre_b")],
      [sym("i64->val"), [sym("-"), sym("ch_p"), 23n]]
    ],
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
      [[sym("tail_b"), sym("i64"), [sym("-"), [sym("-"), sym("c_old"), 16n], sym("pre_b")]]],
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
              [sym("-"), sym("c_old"), 24n],
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("c_old"), 32n]]
            ],
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              sym("dp"),
              [sym("-"), sym("c_old"), 8n],
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("-"), sym("c_old"), 16n]]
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
    [
      sym("let*"),
      [
        [sym("rt_p"), sym("i64"), [sym("+"), sym("ch_p"), [sym("+"), sym("c_old"), 8n]]],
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
          sym("r_totb"),
          sym("i64"),
          [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r_src")], 0n], 8n]
        ],
        [sym("mp_new"), sym("i64"), [sym("+"), sym("rt_p"), sym("r_totb")]],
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
          [sym("rd"), sym("ptr"), [sym("i64->ptr"), sym("rt_p")]],
          [sym("rs"), sym("ptr"), [sym("i64->ptr"), sym("r_src")]]
        ],
        [
          sym("if"),
          [sym(">"), sym("r_totb"), 32n],
          [
            sym("let"),
            [[sym("end32"), sym("i64"), [sym("-"), sym("mp_new"), 32n]]],
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              [sym("i64->ptr"), sym("end32")],
              0n,
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), [sym("-"), sym("r_totb"), 32n]]
            ],
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              [sym("i64->ptr"), sym("end32")],
              16n,
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), [sym("-"), sym("r_totb"), 16n]]
            ],
            [
              sym("while"),
              [sym("u<"), [sym("ptr->i64"), sym("rd")], sym("end32")],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("rd"),
                0n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), 0n]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                sym("rd"),
                16n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), 16n]
              ],
              [sym("set!"), sym("rd"), [sym("ptr+"), sym("rd"), 32n]],
              [sym("set!"), sym("rs"), [sym("ptr+"), sym("rs"), 32n]]
            ]
          ],
          [
            sym("progn"),
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              sym("rd"),
              0n,
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), 0n]
            ],
            [
              sym("vstore"),
              [sym("vec"), sym("i8"), 16n],
              sym("rd"),
              [sym("-"), sym("r_totb"), 16n],
              [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), [sym("-"), sym("r_totb"), 16n]]
            ]
          ]
        ]
      ],
      [
        sym("storex"),
        sym("val"),
        [sym("i64->ptr"), sym("rt_p")],
        [sym("and"), sym("slots"), 255n],
        8n,
        16n,
        [sym("i64->val"), [sym("+"), sym("ch_p"), 5n]]
      ],
      [sym("ret"), [sym("i64->val"), [sym("+"), sym("mp_new"), 5n]]]
    ]
  ]]]]];
}

/**
 * Part 20 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_map_put_lvl2_split_do` .. `rt_w1d_map_put_lvl2_split` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart20(): unknown {
  return [[sym("routine"), "rt_w1d_map_put_lvl2_split_do", [
    [sym("m"), sym("val")],
    [sym("k"), sym("val")],
    [sym("v"), sym("val")],
    [sym("slots"), sym("i64")],
    [sym("i01"), sym("i64")]
  ], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("let*"), [
    [
      sym("rw"),
      sym("i64"),
      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
    ],
    [
      sym("cw"),
      sym("i64"),
      [
        sym("val->i64"),
        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("rw")], [sym("and"), sym("slots"), 255n], 8n, 11n]
      ]
    ],
    [
      sym("need"),
      sym("i64"),
      [
        sym("+"),
        [
          sym("+"),
          [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 8n],
          [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], -5n], 8n]
        ],
        80n
      ]
    ]
  ], [
    sym("if"),
    [sym("u>"), [sym("+"), [sym("hp-get")], sym("need")], [sym("hl-get")]],
    [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
  ], [
    sym("let*"),
    [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
    [sym("hp-set"), [sym("+"), sym("cur"), sym("need")]],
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
          sym("c_src"),
          sym("i64"),
          [
            sym("-"),
            [
              sym("val->i64"),
              [
                sym("loadx"),
                sym("val"),
                [sym("i64->ptr"), sym("r_src")],
                [sym("and"), sym("slots"), 255n],
                8n,
                16n
              ]
            ],
            5n
          ]
        ],
        [
          sym("old_cel"),
          sym("val"),
          [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("c_src")], [sym("shr"), sym("slots"), 8n], 8n, 16n]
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
          [sym("store"), sym("val"), sym("pp"), 40n, sym("old_cel")],
          [sym("store"), sym("val"), sym("pp"), 48n, sym("new_pr")]
        ],
        [
          sym("progn"),
          [sym("store"), sym("val"), sym("pp"), 40n, sym("new_pr")],
          [sym("store"), sym("val"), sym("pp"), 48n, sym("old_cel")]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("ch_p"), sym("i64"), [sym("+"), sym("cur"), 56n]],
          [
            sym("c_totb"),
            sym("i64"),
            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c_src")], 0n], 8n]
          ]
        ],
        [
          sym("let"),
          [
            [sym("cd"), sym("ptr"), [sym("i64->ptr"), sym("ch_p")]],
            [sym("cs"), sym("ptr"), [sym("i64->ptr"), sym("c_src")]]
          ],
          [
            sym("if"),
            [sym(">"), sym("c_totb"), 32n],
            [
              sym("let"),
              [[sym("end32"), sym("i64"), [sym("+"), sym("ch_p"), [sym("-"), sym("c_totb"), 32n]]]],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                [sym("i64->ptr"), sym("end32")],
                0n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("c_totb"), 32n]]
              ],
              [
                sym("vstore"),
                [sym("vec"), sym("i8"), 16n],
                [sym("i64->ptr"), sym("end32")],
                16n,
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("c_totb"), 16n]]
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
                [sym("-"), sym("c_totb"), 16n],
                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("cs"), [sym("-"), sym("c_totb"), 16n]]
              ]
            ]
          ]
        ],
        [
          sym("storex"),
          sym("val"),
          [sym("i64->ptr"), sym("ch_p")],
          [sym("shr"), sym("slots"), 8n],
          8n,
          16n,
          [sym("i64->val"), [sym("+"), sym("cur"), 29n]]
        ],
        [
          sym("let*"),
          [
            [sym("rt_p"), sym("i64"), [sym("+"), sym("ch_p"), sym("c_totb")]],
            [
              sym("r_totb"),
              sym("i64"),
              [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("r_src")], 0n], 8n]
            ],
            [sym("mp_new"), sym("i64"), [sym("+"), sym("rt_p"), sym("r_totb")]],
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
              [sym("rd"), sym("ptr"), [sym("i64->ptr"), sym("rt_p")]],
              [sym("rs"), sym("ptr"), [sym("i64->ptr"), sym("r_src")]]
            ],
            [
              sym("if"),
              [sym(">"), sym("r_totb"), 32n],
              [
                sym("let"),
                [[sym("end32"), sym("i64"), [sym("-"), sym("mp_new"), 32n]]],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("end32")],
                  0n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), [sym("-"), sym("r_totb"), 32n]]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("i64->ptr"), sym("end32")],
                  16n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), [sym("-"), sym("r_totb"), 16n]]
                ],
                [
                  sym("while"),
                  [sym("u<"), [sym("ptr->i64"), sym("rd")], sym("end32")],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("rd"),
                    0n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), 0n]
                  ],
                  [
                    sym("vstore"),
                    [sym("vec"), sym("i8"), 16n],
                    sym("rd"),
                    16n,
                    [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), 16n]
                  ],
                  [sym("set!"), sym("rd"), [sym("ptr+"), sym("rd"), 32n]],
                  [sym("set!"), sym("rs"), [sym("ptr+"), sym("rs"), 32n]]
                ]
              ],
              [
                sym("progn"),
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("rd"),
                  0n,
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), 0n]
                ],
                [
                  sym("vstore"),
                  [sym("vec"), sym("i8"), 16n],
                  sym("rd"),
                  [sym("-"), sym("r_totb"), 16n],
                  [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("rs"), [sym("-"), sym("r_totb"), 16n]]
                ]
              ]
            ]
          ],
          [
            sym("storex"),
            sym("val"),
            [sym("i64->ptr"), sym("rt_p")],
            [sym("and"), sym("slots"), 255n],
            8n,
            16n,
            [sym("i64->val"), [sym("+"), sym("ch_p"), 5n]]
          ],
          [sym("ret"), [sym("i64->val"), [sym("+"), sym("mp_new"), 5n]]]
        ]
      ]
    ]
  ]]], [sym("routine"), "rt_w1d_map_put_lvl2_split", [
    [sym("m"), sym("val")],
    [sym("k"), sym("val")],
    [sym("v"), sym("val")],
    [sym("h"), sym("i64")],
    [sym("sflag"), sym("i64")]
  ], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [
    sym("let*"),
    [
      [sym("r_slot"), sym("i64"), [sym("and"), sym("sflag"), 255n]],
      [sym("c_slot"), sym("i64"), [sym("and"), [sym("shr"), sym("sflag"), 8n], 255n]],
      [sym("fbip"), sym("i64"), [sym("and"), sym("sflag"), 65536n]],
      [
        sym("rw"),
        sym("i64"),
        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
      ],
      [
        sym("cw"),
        sym("i64"),
        [sym("val->i64"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("rw")], sym("r_slot"), 8n, 11n]]
      ],
      [
        sym("cel"),
        sym("val"),
        [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("cw")], sym("c_slot"), 8n, 11n]
      ],
      [
        sym("pkw"),
        sym("i64"),
        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("cel")]], 7n]]
      ],
      [sym("ptg"), sym("i64"), [sym("and"), sym("pkw"), 7n]],
      [sym("h0"), sym("i64"), 0n]
    ],
    [
      sym("if"),
      [sym("=="), sym("ptg"), 2n],
      [
        sym("let"),
        [[sym("plen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("u>"), sym("plen"), 32n]],
          [
            sym("if"),
            [sym("!="), sym("fbip"), 0n],
            [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
            [
              sym("tailcall"),
              "rt_w1d_map_put_child_slow",
              sym("m"),
              sym("k"),
              sym("v"),
              sym("h"),
              sym("r_slot")
            ]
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
            [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("plen")], -1800455987208640293n]]
          ],
          [
            sym("if"),
            [sym(">="), sym("plen"), 8n],
            [
              sym("if"),
              [sym("<="), sym("plen"), 16n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n], sym("seed")]
                  ],
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("plen"), 1n, 6n],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h0"),
                  [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                ]
              ],
              [
                sym("let*"),
                [
                  [
                    sym("a0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 14n], sym("seed")]
                  ],
                  [
                    sym("b0"),
                    sym("i64"),
                    [sym("xor"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 22n], sym("sn")]
                  ],
                  [
                    sym("h1"),
                    sym("i64"),
                    [sym("xor"), [sym("*"), sym("a0"), sym("b0")], [sym("umulh"), sym("a0"), sym("b0")]]
                  ],
                  [
                    sym("a1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("plen"), 1n, -2n],
                      sym("h1")
                    ]
                  ],
                  [
                    sym("b1"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pkw")], sym("plen"), 1n, 6n],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h0"),
                  [sym("xor"), [sym("*"), sym("a1"), sym("b1")], [sym("umulh"), sym("a1"), sym("b1")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("plen"), 4n],
              [
                sym("let*"),
                [
                  [
                    sym("a"),
                    sym("i64"),
                    [
                      sym("xor"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pkw")], 14n]],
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
                        [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("pkw")], sym("plen"), 1n, 10n]
                      ],
                      sym("sn")
                    ]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h0"),
                  [sym("xor"), [sym("*"), sym("a"), sym("b")], [sym("umulh"), sym("a"), sym("b")]]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("plen"), 0n],
                [
                  sym("let*"),
                  [
                    [
                      sym("w"),
                      sym("i64"),
                      [
                        sym("or"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("pkw")], 14n]],
                        [
                          sym("or"),
                          [
                            sym("shl"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("plen"), 1n], 1n, 14n]
                            ],
                            8n
                          ],
                          [
                            sym("shl"),
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("plen"), 1n, 13n]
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
                    sym("h0"),
                    [sym("xor"), [sym("*"), sym("a"), sym("sn")], [sym("umulh"), sym("a"), sym("sn")]]
                  ]
                ],
                [
                  sym("set!"),
                  sym("h0"),
                  [sym("xor"), [sym("*"), sym("seed"), sym("sn")], [sym("umulh"), sym("seed"), sym("sn")]]
                ]
              ]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("ptg"), 3n],
        [sym("set!"), sym("h0"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 13n]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("ptg"), 0n], [sym("=="), sym("ptg"), 7n]],
          [
            sym("let*"),
            [
              [
                sym("seed"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
              ],
              [sym("x"), sym("i64"), [sym("xor"), sym("pkw"), sym("seed")]],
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
            [sym("!="), sym("fbip"), 0n],
            [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
            [
              sym("tailcall"),
              "rt_w1d_map_put_child_slow",
              sym("m"),
              sym("k"),
              sym("v"),
              sym("h"),
              sym("r_slot")
            ]
          ]
        ]
      ]
    ],
    [
      sym("let"),
      [
        [sym("i0"), sym("i64"), [sym("and"), [sym("shr"), sym("h0"), 10n], 31n]],
        [sym("i1"), sym("i64"), [sym("and"), [sym("shr"), sym("h"), 10n], 31n]]
      ],
      [
        sym("if"),
        [sym("=="), sym("i0"), sym("i1")],
        [
          sym("if"),
          [sym("!="), sym("fbip"), 0n],
          [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
          [
            sym("tailcall"),
            "rt_w1d_map_put_child_slow",
            sym("m"),
            sym("k"),
            sym("v"),
            sym("h"),
            sym("r_slot")
          ]
        ]
      ],
      [
        sym("if"),
        [sym("!="), sym("fbip"), 0n],
        [
          sym("tailcall"),
          "rt_w1d_fbip_map_put_lvl2_split_do",
          sym("m"),
          sym("k"),
          sym("v"),
          [sym("and"), sym("sflag"), 65535n],
          [sym("or"), sym("i0"), [sym("shl"), sym("i1"), 8n]]
        ],
        [
          sym("tailcall"),
          "rt_w1d_map_put_lvl2_split_do",
          sym("m"),
          sym("k"),
          sym("v"),
          [sym("and"), sym("sflag"), 65535n],
          [sym("or"), sym("i0"), [sym("shl"), sym("i1"), 8n]]
        ]
      ]
    ]
  ]]];
}

/**
 * Part 21 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_map_put_lvl2` .. `rt_w1d_map_put_str_lvl2` (6 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart21(): unknown {
  return [[
    sym("routine"),
    "rt_w1d_map_put_lvl2",
    [
      [sym("m"), sym("val")],
      [sym("k"), sym("val")],
      [sym("v"), sym("val")],
      [sym("h"), sym("i64")],
      [sym("r_slot"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [
          sym("root"),
          sym("val"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]
        ],
        [
          sym("el"),
          sym("val"),
          [
            sym("loadx"),
            sym("val"),
            [sym("i64->ptr"), [sym("val->i64"), sym("root")]],
            sym("r_slot"),
            8n,
            11n
          ]
        ],
        [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 5n]]],
        [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
        [sym("bit"), sym("i64"), [sym("shl"), 1n, [sym("and"), [sym("shr"), sym("h"), 5n], 31n]]]
      ],
      [
        sym("if"),
        [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
        [
          sym("let"),
          [[sym("c_slot"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]]],
          [
            sym("tailcall"),
            "rt_w1d_map_put_lvl2_ins",
            sym("m"),
            sym("k"),
            sym("v"),
            [sym("or"), sym("r_slot"), [sym("shl"), sym("c_slot"), 8n]],
            [sym("or"), sym("bm"), sym("bit")]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("c_slot"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
          [sym("cel"), sym("val"), [sym("loadx"), sym("val"), sym("cp"), sym("c_slot"), 8n, 16n]],
          [sym("cew"), sym("i64"), [sym("val->i64"), sym("cel")]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("cew"), 4n], 0n],
          [
            sym("if"),
            [
              sym("=="),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cew")], 7n]],
              [sym("val->i64"), sym("k")]
            ],
            [
              sym("if"),
              [
                sym("=="),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cew")], 15n]],
                [sym("val->i64"), sym("v")]
              ],
              [sym("ret"), sym("m")],
              [
                sym("tailcall"),
                "rt_w1d_map_put_lvl2_upd",
                sym("m"),
                sym("k"),
                sym("v"),
                [sym("or"), sym("r_slot"), [sym("shl"), sym("c_slot"), 8n]]
              ]
            ],
            [
              sym("tailcall"),
              "rt_w1d_map_put_lvl2_split",
              sym("m"),
              sym("k"),
              sym("v"),
              sym("h"),
              [sym("or"), sym("r_slot"), [sym("shl"), sym("c_slot"), 8n]]
            ]
          ]
        ]
      ],
      [
        sym("tailcall"),
        "rt_w1d_map_put_child_slow",
        sym("m"),
        sym("k"),
        sym("v"),
        sym("h"),
        sym("r_slot")
      ]
    ]
  ], [
    sym("routine"),
    "rt_w1d_map_put_empty_slow",
    [[sym("h"), sym("i64")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [
      sym("let*"),
      [
        [sym("pr"), sym("val"), [sym("call"), "rt_b_cons", sym("k"), sym("v")]],
        [
          sym("hn"),
          sym("val"),
          [
            sym("call"),
            "rt_w1d_hnode_mk1",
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
            ],
            sym("pr")
          ]
        ]
      ],
      [sym("tailcall"), "rt_w1d_map_alloc", 1n, sym("hn")]
    ]
  ], [
    sym("routine"),
    "rt_w1d_map_put_h",
    [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")], [sym("h"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [
          sym("root"),
          sym("val"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 16n]
        ]
      ],
      [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("root")], 7n],
        [sym("tailcall"), "rt_w1d_map_put_empty_slow", sym("h"), sym("k"), sym("v")]
      ],
      [
        sym("let-mv"),
        [[sym("nroot"), sym("val")], [sym("added"), sym("i64")]],
        [sym("call"), "rt_w1d_hnode_put", sym("root"), sym("h"), 0n, sym("k"), sym("v")],
        [
          sym("if"),
          [sym("=="), [sym("val->i64"), sym("nroot")], [sym("val->i64"), sym("root")]],
          [sym("ret"), sym("m")]
        ],
        [
          sym("let"),
          [
            [
              sym("cnt"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 8n]
            ]
          ],
          [sym("tailcall"), "rt_w1d_map_alloc", [sym("+"), sym("cnt"), sym("added")], sym("nroot")]
        ]
      ]
    ]
  ], [
    sym("routine"),
    "rt_w1d_map_put_slow",
    [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("h"), sym("i64"), [sym("call"), "rt_val_hash", sym("k")]]],
      [sym("tailcall"), "rt_w1d_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
    ]
  ], [sym("routine"), "rt_w1d_map_put_str_leaf_lvl2", [
    [sym("m"), sym("val")],
    [sym("k"), sym("val")],
    [sym("v"), sym("val")],
    [sym("h"), sym("i64")],
    [sym("sflag"), sym("i64")],
    [sym("cel"), sym("val")]
  ], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("let*"), [
    [sym("cew"), sym("i64"), [sym("val->i64"), sym("cel")]],
    [
      sym("pkw"),
      sym("i64"),
      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cew")], 7n]]
    ],
    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
    [sym("fbip"), sym("i64"), [sym("and"), sym("sflag"), 65536n]]
  ], [
    sym("if"),
    [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
    [
      sym("let"),
      [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("pkw"), 7n], 2n],
        [sym("tailcall"), "rt_w1d_map_put_lvl2_split", sym("m"), sym("k"), sym("v"), sym("h"), sym("sflag")]
      ],
      [
        sym("if"),
        [sym("u<="), sym("slen"), 32n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("slen")],
            [sym("tailcall"), "rt_w1d_map_put_lvl2_split", sym("m"), sym("k"), sym("v"), sym("h"), sym("sflag")]
          ],
          [
            sym("let"),
            [[sym("eq"), sym("i64"), 0n]],
            [
              sym("if"),
              [sym(">="), sym("slen"), 8n],
              [
                sym("if"),
                [sym("<="), sym("slen"), 16n],
                [
                  sym("if"),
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
                  ],
                  [sym("set!"), sym("eq"), 1n]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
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
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 22n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22n]
                        ]
                      ],
                      0n
                    ],
                    [
                      sym("=="),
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
                      ],
                      0n
                    ]
                  ],
                  [sym("set!"), sym("eq"), 1n]
                ]
              ],
              [
                sym("if"),
                [sym(">="), sym("slen"), 4n],
                [
                  sym("if"),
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
                  ],
                  [sym("set!"), sym("eq"), 1n]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), sym("slen"), 0n],
                    [
                      sym("=="),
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
                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 13n]],
                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 13n]]
                          ],
                          [
                            sym("xor"),
                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("slen"), 1n], 1n, 14n]],
                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("slen"), 1n], 1n, 14n]]
                          ]
                        ]
                      ],
                      0n
                    ]
                  ],
                  [sym("set!"), sym("eq"), 1n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("eq"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cew")], 15n]],
                    [sym("val->i64"), sym("v")]
                  ],
                  [sym("ret"), sym("m")]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("fbip"), 0n],
                  [
                    sym("let"),
                    [
                      [sym("cel_i"), sym("i64"), [sym("-"), sym("cew"), 1n]],
                      [sym("own_lo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("m")], 4n]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("u>="), sym("cel_i"), sym("own_lo")],
                        [sym("u<"), sym("cel_i"), [sym("tc-load"), sym("nursery-end")]]
                      ],
                      [
                        sym("progn"),
                        [sym("store"), sym("val"), [sym("i64->ptr"), sym("cel_i")], 8n, sym("k")],
                        [sym("store"), sym("val"), [sym("i64->ptr"), sym("cel_i")], 16n, sym("v")],
                        [sym("ret"), sym("m")]
                      ]
                    ],
                    [
                      sym("tailcall"),
                      "rt_w1d_fbip_map_put_lvl2_upd",
                      sym("m"),
                      sym("k"),
                      sym("v"),
                      [sym("and"), sym("sflag"), 65535n]
                    ]
                  ]
                ],
                [
                  sym("tailcall"),
                  "rt_w1d_map_put_lvl2_upd",
                  sym("m"),
                  sym("k"),
                  sym("v"),
                  [sym("and"), sym("sflag"), 65535n]
                ]
              ],
              [sym("tailcall"), "rt_w1d_map_put_lvl2_split", sym("m"), sym("k"), sym("v"), sym("h"), sym("sflag")]
            ]
          ]
        ]
      ]
    ]
  ], [
    sym("if"),
    [sym("!="), sym("fbip"), 0n],
    [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
    [
      sym("tailcall"),
      "rt_w1d_map_put_child_slow",
      sym("m"),
      sym("k"),
      sym("v"),
      sym("h"),
      [sym("and"), sym("sflag"), 255n]
    ]
  ]]], [
    sym("routine"),
    "rt_w1d_map_put_str_lvl2",
    [
      [sym("m"), sym("val")],
      [sym("k"), sym("val")],
      [sym("v"), sym("val")],
      [sym("h"), sym("i64")],
      [sym("r_slot"), sym("i64")]
    ],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [
          sym("root"),
          sym("val"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]
        ],
        [
          sym("el"),
          sym("val"),
          [
            sym("loadx"),
            sym("val"),
            [sym("i64->ptr"), [sym("val->i64"), sym("root")]],
            sym("r_slot"),
            8n,
            11n
          ]
        ],
        [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 5n]]],
        [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
        [sym("bit"), sym("i64"), [sym("shl"), 1n, [sym("and"), [sym("shr"), sym("h"), 5n], 31n]]]
      ],
      [
        sym("if"),
        [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
        [
          sym("let"),
          [[sym("c_slot"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]]],
          [
            sym("tailcall"),
            "rt_w1d_map_put_lvl2_ins",
            sym("m"),
            sym("k"),
            sym("v"),
            [sym("or"), sym("r_slot"), [sym("shl"), sym("c_slot"), 8n]],
            [sym("or"), sym("bm"), sym("bit")]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("c_slot"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
          [sym("cel"), sym("val"), [sym("loadx"), sym("val"), sym("cp"), sym("c_slot"), 8n, 16n]],
          [sym("cew"), sym("i64"), [sym("val->i64"), sym("cel")]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("cew"), 4n], 0n],
          [
            sym("if"),
            [
              sym("=="),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cew")], 7n]],
              [sym("val->i64"), sym("k")]
            ],
            [
              sym("if"),
              [
                sym("=="),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cew")], 15n]],
                [sym("val->i64"), sym("v")]
              ],
              [sym("ret"), sym("m")],
              [
                sym("tailcall"),
                "rt_w1d_map_put_lvl2_upd",
                sym("m"),
                sym("k"),
                sym("v"),
                [sym("or"), sym("r_slot"), [sym("shl"), sym("c_slot"), 8n]]
              ]
            ],
            [
              sym("tailcall"),
              "rt_w1d_map_put_str_leaf_lvl2",
              sym("m"),
              sym("k"),
              sym("v"),
              sym("h"),
              [sym("or"), sym("r_slot"), [sym("shl"), sym("c_slot"), 8n]],
              sym("cel")
            ]
          ]
        ]
      ],
      [
        sym("tailcall"),
        "rt_w1d_map_put_child_slow",
        sym("m"),
        sym("k"),
        sym("v"),
        sym("h"),
        sym("r_slot")
      ]
    ]
  ]];
}

/**
 * Part 22 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_map_put_str_leaf_root` .. `rt_w1d_map_put_str_mid` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart22(): unknown {
  return [[sym("routine"), "rt_w1d_map_put_str_leaf_root", [
    [sym("m"), sym("val")],
    [sym("k"), sym("val")],
    [sym("v"), sym("val")],
    [sym("h"), sym("i64")],
    [sym("sflag"), sym("i64")],
    [sym("el"), sym("val")]
  ], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [sym("let*"), [
    [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]],
    [
      sym("pkw"),
      sym("i64"),
      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]]
    ],
    [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
    [sym("fbip"), sym("i64"), [sym("and"), sym("sflag"), 65536n]]
  ], [
    sym("if"),
    [sym("!="), [sym("tc-load"), sym("sandbox")], 2n],
    [
      sym("let"),
      [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("pkw"), 7n], 2n],
        [sym("tailcall"), "rt_w1d_map_put_root_split", sym("m"), sym("k"), sym("v"), sym("h"), sym("sflag")]
      ],
      [
        sym("if"),
        [sym("u<="), sym("slen"), 32n],
        [
          sym("progn"),
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 6n], sym("slen")],
            [sym("tailcall"), "rt_w1d_map_put_root_split", sym("m"), sym("k"), sym("v"), sym("h"), sym("sflag")]
          ],
          [
            sym("let"),
            [[sym("eq"), sym("i64"), 0n]],
            [
              sym("if"),
              [sym(">="), sym("slen"), 8n],
              [
                sym("if"),
                [sym("<="), sym("slen"), 16n],
                [
                  sym("if"),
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
                  ],
                  [sym("set!"), sym("eq"), 1n]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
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
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pkw")], 22n],
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 22n]
                        ]
                      ],
                      0n
                    ],
                    [
                      sym("=="),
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
                      ],
                      0n
                    ]
                  ],
                  [sym("set!"), sym("eq"), 1n]
                ]
              ],
              [
                sym("if"),
                [sym(">="), sym("slen"), 4n],
                [
                  sym("if"),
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
                  ],
                  [sym("set!"), sym("eq"), 1n]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), sym("slen"), 0n],
                    [
                      sym("=="),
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
                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], sym("slen"), 1n, 13n]],
                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 13n]]
                          ],
                          [
                            sym("xor"),
                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("pkw")], [sym("shr"), sym("slen"), 1n], 1n, 14n]],
                            [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("slen"), 1n], 1n, 14n]]
                          ]
                        ]
                      ],
                      0n
                    ]
                  ],
                  [sym("set!"), sym("eq"), 1n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("eq"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]],
                    [sym("val->i64"), sym("v")]
                  ],
                  [sym("ret"), sym("m")]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("fbip"), 0n],
                  [
                    sym("let"),
                    [
                      [sym("el_i"), sym("i64"), [sym("-"), sym("ew"), 1n]],
                      [sym("own_lo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("m")], 4n]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("u>="), sym("el_i"), sym("own_lo")],
                        [sym("u<"), sym("el_i"), [sym("tc-load"), sym("nursery-end")]]
                      ],
                      [
                        sym("progn"),
                        [sym("store"), sym("val"), [sym("i64->ptr"), sym("el_i")], 8n, sym("k")],
                        [sym("store"), sym("val"), [sym("i64->ptr"), sym("el_i")], 16n, sym("v")],
                        [sym("ret"), sym("m")]
                      ]
                    ],
                    [
                      sym("tailcall"),
                      "rt_w1d_fbip_map_put_root_upd",
                      sym("m"),
                      sym("k"),
                      sym("v"),
                      [sym("and"), sym("sflag"), 31n]
                    ]
                  ]
                ],
                [
                  sym("tailcall"),
                  "rt_w1d_map_put_root_upd",
                  sym("m"),
                  sym("k"),
                  sym("v"),
                  [sym("and"), sym("sflag"), 31n]
                ]
              ],
              [sym("tailcall"), "rt_w1d_map_put_root_split", sym("m"), sym("k"), sym("v"), sym("h"), sym("sflag")]
            ]
          ]
        ]
      ]
    ]
  ], [
    sym("if"),
    [sym("!="), sym("fbip"), 0n],
    [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")],
    [sym("tailcall"), "rt_w1d_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
  ]]], [
    sym("routine"),
    "rt_w1d_map_put_str_h",
    [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")], [sym("h"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [
          sym("root"),
          sym("val"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]
        ]
      ],
      [
        sym("let"),
        [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
        [
          sym("if"),
          [sym("=="), [sym("val->i64"), sym("root")], 7n],
          [
            sym("let*"),
            [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 72n]]],
            [
              sym("if"),
              [sym("u<="), sym("nxt"), [sym("hl-get")]],
              [
                sym("progn"),
                [sym("hp-set"), sym("nxt")],
                [
                  sym("let"),
                  [[sym("p0"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                  [sym("store"), sym("i64"), sym("p0"), 0n, 6152n],
                  [sym("store"), sym("val"), sym("p0"), 8n, sym("k")],
                  [sym("store"), sym("val"), sym("p0"), 16n, sym("v")],
                  [sym("store"), sym("i64"), sym("p0"), 24n, 6376n],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("p0"),
                    32n,
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ],
                  [sym("store"), sym("val"), sym("p0"), 40n, [sym("i64->val"), [sym("or"), sym("cur"), 1n]]],
                  [sym("store"), sym("i64"), sym("p0"), 48n, 6312n],
                  [sym("store"), sym("i64"), sym("p0"), 56n, 1n],
                  [
                    sym("store"),
                    sym("val"),
                    sym("p0"),
                    64n,
                    [sym("i64->val"), [sym("or"), [sym("+"), sym("cur"), 24n], 5n]]
                  ],
                  [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("cur"), 48n], 5n]]]
                ]
              ]
            ],
            [sym("tailcall"), "rt_w1d_map_put_empty_slow", sym("h"), sym("k"), sym("v")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("root")], 5n]]],
            [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
            [
              sym("bit"),
              sym("i64"),
              [
                sym("zext"),
                sym("i64"),
                [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
              ]
            ],
            [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
            [
              sym("tailcall"),
              "rt_w1d_map_put_root_ins",
              sym("m"),
              sym("k"),
              sym("v"),
              sym("slot_idx"),
              [sym("or"), sym("bm"), sym("bit")]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("el"), sym("val"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8n, 16n]],
              [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
              [
                sym("tailcall"),
                "rt_w1d_map_put_str_lvl2",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("h"),
                sym("slot_idx")
              ]
            ],
            [
              sym("if"),
              [
                sym("=="),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                [sym("val->i64"), sym("k")]
              ],
              [
                sym("if"),
                [
                  sym("=="),
                  [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]],
                  [sym("val->i64"), sym("v")]
                ],
                [sym("ret"), sym("m")],
                [sym("tailcall"), "rt_w1d_map_put_root_upd", sym("m"), sym("k"), sym("v"), sym("slot_idx")]
              ],
              [
                sym("tailcall"),
                "rt_w1d_map_put_str_leaf_root",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("h"),
                sym("slot_idx"),
                sym("el")
              ]
            ]
          ]
        ]
      ]
    ]
  ], [
    sym("routine"),
    "rt_w1d_map_put_str_long",
    [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
    sym("->"),
    [sym("val")],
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
      [sym("tailcall"), "rt_w1d_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
    ]
  ], [
    sym("routine"),
    "rt_w1d_map_put_str_mid",
    [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")], [sym("slen"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
        [
          sym("seed"),
          sym("i64"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
        ],
        [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293n]],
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
        ],
        [
          sym("h"),
          sym("i64"),
          [sym("xor"), [sym("*"), sym("a1"), sym("b1")], [sym("umulh"), sym("a1"), sym("b1")]]
        ]
      ],
      [sym("tailcall"), "rt_w1d_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
    ]
  ]];
}

/**
 * Part 23 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_map_put_str` .. `rt_w1d_map_put_unchecked` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart23(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_map_put_str",
      [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
      ],
      [
        sym("let*"),
        [
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("slen"), 16n],
          [
            sym("if"),
            [sym("u<="), sym("slen"), 32n],
            [sym("tailcall"), "rt_w1d_map_put_str_mid", sym("m"), sym("k"), sym("v"), sym("slen")],
            [sym("tailcall"), "rt_w1d_map_put_str_long", sym("m"), sym("k"), sym("v")]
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
          [sym("tailcall"), "rt_w1d_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_put_unchecked",
      [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("mp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]]],
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("kw"), 7n]],
          [sym("h"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 2n],
          [sym("tailcall"), "rt_w1d_map_put_str", sym("m"), sym("k"), sym("v")]
        ],
        [
          sym("let"),
          [[sym("root"), sym("val"), [sym("load"), sym("val"), sym("mp"), 16n]]],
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
              [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
            ]
          ],
          [
            sym("let"),
            [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
            [
              sym("if"),
              [sym("=="), [sym("val->i64"), sym("root")], 7n],
              [
                sym("let*"),
                [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 72n]]],
                [
                  sym("if"),
                  [sym("u<="), sym("nxt"), [sym("hl-get")]],
                  [
                    sym("progn"),
                    [sym("hp-set"), sym("nxt")],
                    [
                      sym("let"),
                      [[sym("p0"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                      [sym("store"), sym("i64"), sym("p0"), 0n, 6152n],
                      [sym("store"), sym("val"), sym("p0"), 8n, sym("k")],
                      [sym("store"), sym("val"), sym("p0"), 16n, sym("v")],
                      [sym("store"), sym("i64"), sym("p0"), 24n, 6376n],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("p0"),
                        32n,
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                        ]
                      ],
                      [sym("store"), sym("val"), sym("p0"), 40n, [sym("i64->val"), [sym("or"), sym("cur"), 1n]]],
                      [sym("store"), sym("i64"), sym("p0"), 48n, 6312n],
                      [sym("store"), sym("i64"), sym("p0"), 56n, 1n],
                      [
                        sym("store"),
                        sym("val"),
                        sym("p0"),
                        64n,
                        [sym("i64->val"), [sym("or"), [sym("+"), sym("cur"), 24n], 5n]]
                      ],
                      [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("cur"), 48n], 5n]]]
                    ]
                  ]
                ],
                [sym("tailcall"), "rt_w1d_map_put_empty_slow", sym("h"), sym("k"), sym("v")]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("root")], 5n]]],
                [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
                [
                  sym("bit"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                  ]
                ],
                [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                [
                  sym("tailcall"),
                  "rt_w1d_map_put_root_ins",
                  sym("m"),
                  sym("k"),
                  sym("v"),
                  sym("slot_idx"),
                  [sym("or"), sym("bm"), sym("bit")]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("el"), sym("val"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8n, 16n]],
                  [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                  [sym("tailcall"), "rt_w1d_map_put_lvl2", sym("m"), sym("k"), sym("v"), sym("h"), sym("slot_idx")]
                ],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                    sym("kw")
                  ],
                  [
                    sym("if"),
                    [
                      sym("=="),
                      [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]],
                      [sym("val->i64"), sym("v")]
                    ],
                    [sym("ret"), sym("m")],
                    [sym("tailcall"), "rt_w1d_map_put_root_upd", sym("m"), sym("k"), sym("v"), sym("slot_idx")]
                  ],
                  [
                    sym("tailcall"),
                    "rt_w1d_map_put_root_split",
                    sym("m"),
                    sym("k"),
                    sym("v"),
                    sym("h"),
                    sym("slot_idx")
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
 * Part 24 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_b_map_put`, verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart24(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_map_put",
      [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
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
          sym("let"),
          [[sym("mp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), sym("mp"), 0n], 6312n],
            [sym("tailcall"), "rt_w1d_err_not_map_val"]
          ],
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
              [sym("tailcall"), "rt_w1d_map_put_str", sym("m"), sym("k"), sym("v")]
            ],
            [
              sym("let"),
              [[sym("root"), sym("val"), [sym("load"), sym("val"), sym("mp"), 16n]]],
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
                  [sym("tailcall"), "rt_w1d_map_put_slow", sym("m"), sym("k"), sym("v")]
                ]
              ],
              [
                sym("let"),
                [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
                [
                  sym("if"),
                  [sym("=="), [sym("val->i64"), sym("root")], 7n],
                  [
                    sym("let*"),
                    [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 72n]]],
                    [
                      sym("if"),
                      [sym("u<="), sym("nxt"), [sym("hl-get")]],
                      [
                        sym("progn"),
                        [sym("hp-set"), sym("nxt")],
                        [
                          sym("let"),
                          [[sym("p0"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                          [sym("store"), sym("i64"), sym("p0"), 0n, 6152n],
                          [sym("store"), sym("val"), sym("p0"), 8n, sym("k")],
                          [sym("store"), sym("val"), sym("p0"), 16n, sym("v")],
                          [sym("store"), sym("i64"), sym("p0"), 24n, 6376n],
                          [
                            sym("store"),
                            sym("i64"),
                            sym("p0"),
                            32n,
                            [
                              sym("zext"),
                              sym("i64"),
                              [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                            ]
                          ],
                          [sym("store"), sym("val"), sym("p0"), 40n, [sym("i64->val"), [sym("or"), sym("cur"), 1n]]],
                          [sym("store"), sym("i64"), sym("p0"), 48n, 6312n],
                          [sym("store"), sym("i64"), sym("p0"), 56n, 1n],
                          [
                            sym("store"),
                            sym("val"),
                            sym("p0"),
                            64n,
                            [sym("i64->val"), [sym("or"), [sym("+"), sym("cur"), 24n], 5n]]
                          ],
                          [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("cur"), 48n], 5n]]]
                        ]
                      ]
                    ],
                    [sym("tailcall"), "rt_w1d_map_put_empty_slow", sym("h"), sym("k"), sym("v")]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("root")], 5n]]],
                    [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
                    [
                      sym("bit"),
                      sym("i64"),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                      ]
                    ],
                    [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                    [
                      sym("tailcall"),
                      "rt_w1d_map_put_root_ins",
                      sym("m"),
                      sym("k"),
                      sym("v"),
                      sym("slot_idx"),
                      [sym("or"), sym("bm"), sym("bit")]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("el"), sym("val"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8n, 16n]],
                      [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                      [sym("tailcall"), "rt_w1d_map_put_lvl2", sym("m"), sym("k"), sym("v"), sym("h"), sym("slot_idx")]
                    ],
                    [
                      sym("if"),
                      [
                        sym("=="),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                        sym("kw")
                      ],
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]],
                          [sym("val->i64"), sym("v")]
                        ],
                        [sym("ret"), sym("m")],
                        [sym("tailcall"), "rt_w1d_map_put_root_upd", sym("m"), sym("k"), sym("v"), sym("slot_idx")]
                      ],
                      [
                        sym("tailcall"),
                        "rt_w1d_map_put_root_split",
                        sym("m"),
                        sym("k"),
                        sym("v"),
                        sym("h"),
                        sym("slot_idx")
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

/** Cold collision-bucket helper for `rt_w1d_fbip_hnode_put` (depth 65), kept out of the hot trie-node frame. */
// local
function xaAirRtW1dFbipHnodePutCollForm(): unknown {
  return [
    sym("routine"),
    "rt_w1d_fbip_hnode_put_coll",
    [
      [sym("hn"), sym("val")],
      [sym("k"), sym("val")],
      [sym("v"), sym("val")],
      [sym("own_lo"), sym("i64")]
    ],
    sym("->"),
    [sym("val"), sym("i64")],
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
                sym("let*"),
                [
                  [sym("ns0"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                  [sym("ab0"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                  [sym("ne0"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                  [
                    sym("lo0a"),
                    sym("i64"),
                    [sym("select"), [sym("u<"), sym("ns0"), sym("ab0")], sym("ab0"), sym("ns0")]
                  ],
                  [
                    sym("lo0"),
                    sym("i64"),
                    [sym("select"), [sym("u<"), sym("lo0a"), sym("own_lo")], sym("own_lo"), sym("lo0a")]
                  ],
                  [sym("pr_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("u>="), sym("pr_i"), sym("lo0")], [sym("u<"), sym("pr_i"), sym("ne0")]],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("!="), [sym("val->i64"), sym("pk")], [sym("val->i64"), sym("k")]],
                      [sym("store"), sym("val"), [sym("i64->ptr"), sym("pr_i")], 8n, sym("k")]
                    ],
                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("pr_i")], 16n, sym("v")],
                    [sym("ret"), sym("hn"), 0n]
                  ]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("npr"), sym("val"), [sym("call"), "rt_b_cons", sym("k"), sym("v")]],
                  [sym("ns1"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                  [sym("ab1"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                  [sym("ne1"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                  [
                    sym("lo1a"),
                    sym("i64"),
                    [sym("select"), [sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
                  ],
                  [
                    sym("lo1"),
                    sym("i64"),
                    [sym("select"), [sym("u<"), sym("lo1a"), sym("own_lo")], sym("own_lo"), sym("lo1a")]
                  ],
                  [sym("hn_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("u>="), sym("hn_i"), sym("lo1")], [sym("u<"), sym("hn_i"), sym("ne1")]],
                  [
                    sym("progn"),
                    [sym("storex"), sym("val"), [sym("i64->ptr"), sym("hn_i")], sym("i"), 8n, 16n, sym("npr")],
                    [sym("ret"), sym("hn"), 0n]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("nhn"), sym("val"), [sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("i"), sym("npr")]]],
                  [sym("ret"), sym("nhn"), 0n]
                ]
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
  ];
}

/** Hot trie-node routine `rt_w1d_fbip_hnode_put` for depth >= 2 and non-owned FBIP updates (under 150 LOC cap). */
// local
function xaAirRtW1dFbipHnodePutForm(): unknown {
  return [sym("routine"), "rt_w1d_fbip_hnode_put", [
    [sym("hn"), sym("val")],
    [sym("h_rem"), sym("i64")],
    [sym("depth"), sym("i64")],
    [sym("k"), sym("val")],
    [sym("v"), sym("val")],
    [sym("own_lo"), sym("i64")]
  ], sym("->"), [sym("val"), sym("i64")], [sym("let"), [
    [
      sym("bm"),
      sym("i64"),
      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 8n]
    ]
  ], [
    sym("if"),
    [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
    [sym("tailcall"), "rt_w1d_fbip_hnode_put_coll", sym("hn"), sym("k"), sym("v"), sym("own_lo")]
  ], [sym("let*"), [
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
  ], [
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
  ], [sym("let*"), [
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
  ], [
    sym("if"),
    [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
    [
      sym("let-mv"),
      [[sym("nc"), sym("val")], [sym("added"), sym("i64")]],
      [
        sym("call"),
        "rt_w1d_fbip_hnode_put",
        sym("el"),
        [sym("shr"), sym("h_rem"), 5n],
        [sym("+"), sym("depth"), 5n],
        sym("k"),
        sym("v"),
        sym("own_lo")
      ],
      [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("nc")], [sym("val->i64"), sym("el")]],
        [sym("ret"), sym("hn"), sym("added")]
      ],
      [
        sym("let*"),
        [
          [sym("ns1"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ab1"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
          [sym("ne1"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [
            sym("lo1a"),
            sym("i64"),
            [sym("select"), [sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
          ],
          [
            sym("lo1"),
            sym("i64"),
            [sym("select"), [sym("u<"), sym("lo1a"), sym("own_lo")], sym("own_lo"), sym("lo1a")]
          ],
          [sym("hn_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("u>="), sym("hn_i"), sym("lo1")], [sym("u<"), sym("hn_i"), sym("ne1")]],
          [
            sym("progn"),
            [sym("storex"), sym("val"), [sym("i64->ptr"), sym("hn_i")], sym("slot_idx"), 8n, 16n, sym("nc")],
            [sym("ret"), sym("hn"), sym("added")]
          ]
        ]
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
  ], [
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
        [sym("=="), sym("ktg"), 2n],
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
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("el")], 1n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("val->i64"), sym("pv")], [sym("val->i64"), sym("v")]],
          [sym("ret"), sym("hn"), 0n]
        ],
        [
          sym("let*"),
          [
            [sym("ns0"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
            [sym("ab0"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
            [sym("ne0"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
            [
              sym("lo0a"),
              sym("i64"),
              [sym("select"), [sym("u<"), sym("ns0"), sym("ab0")], sym("ab0"), sym("ns0")]
            ],
            [
              sym("lo0"),
              sym("i64"),
              [sym("select"), [sym("u<"), sym("lo0a"), sym("own_lo")], sym("own_lo"), sym("lo0a")]
            ],
            [sym("el_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("el")], 1n]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("u>="), sym("el_i"), sym("lo0")], [sym("u<"), sym("el_i"), sym("ne0")]],
            [
              sym("progn"),
              [
                sym("if"),
                [sym("!="), [sym("val->i64"), sym("pk")], [sym("val->i64"), sym("k")]],
                [sym("store"), sym("val"), [sym("i64->ptr"), sym("el_i")], 8n, sym("k")]
              ],
              [sym("store"), sym("val"), [sym("i64->ptr"), sym("el_i")], 16n, sym("v")],
              [sym("ret"), sym("hn"), 0n]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("npr"), sym("val"), [sym("call"), "rt_b_cons", sym("k"), sym("v")]],
            [sym("ns1"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
            [sym("ab1"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
            [sym("ne1"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
            [
              sym("lo1a"),
              sym("i64"),
              [sym("select"), [sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
            ],
            [
              sym("lo1"),
              sym("i64"),
              [sym("select"), [sym("u<"), sym("lo1a"), sym("own_lo")], sym("own_lo"), sym("lo1a")]
            ],
            [sym("hn_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("u>="), sym("hn_i"), sym("lo1")], [sym("u<"), sym("hn_i"), sym("ne1")]],
            [
              sym("progn"),
              [sym("storex"), sym("val"), [sym("i64->ptr"), sym("hn_i")], sym("slot_idx"), 8n, 16n, sym("npr")],
              [sym("ret"), sym("hn"), 0n]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("nhn"),
                sym("val"),
                [sym("call"), "rt_w1d_hnode_replace", sym("hn"), sym("slot_idx"), sym("npr")]
              ]
            ],
            [sym("ret"), sym("nhn"), 0n]
          ]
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
              [sym("=="), sym("pk2t"), 2n],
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
          [sym("ns1"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ab1"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
          [sym("ne1"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [
            sym("lo1a"),
            sym("i64"),
            [sym("select"), [sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
          ],
          [
            sym("lo1"),
            sym("i64"),
            [sym("select"), [sym("u<"), sym("lo1a"), sym("own_lo")], sym("own_lo"), sym("lo1a")]
          ],
          [sym("hn_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("u>="), sym("hn_i"), sym("lo1")], [sym("u<"), sym("hn_i"), sym("ne1")]],
          [
            sym("progn"),
            [sym("storex"), sym("val"), [sym("i64->ptr"), sym("hn_i")], sym("slot_idx"), 8n, 16n, sym("sub")],
            [sym("ret"), sym("hn"), 1n]
          ]
        ],
        [
          sym("let"),
          [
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
  ]]]]];
}

/** Part 25a of the Group B HAMT map routine bundle: frameless FBIP single-bump root insert/update/split helpers. */
// local
function xaAirRtW1dHamtPart25a(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_root_ins",
      [
        [sym("m"), sym("val")],
        [sym("k"), sym("val")],
        [sym("v"), sym("val")],
        [sym("slot_idx"), sym("i64")],
        [sym("nbmap"), sym("i64")]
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
            sym("need"),
            sym("i64"),
            [sym("+"), [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rw")], -5n], 8n], 32n]
          ]
        ],
        [
          sym("if"),
          [sym("u>"), [sym("+"), [sym("hp-get")], sym("need")], [sym("hl-get")]],
          [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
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
              [sym("pre_b"), sym("i64"), [sym("shl"), sym("slot_idx"), 3n]],
              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("rw"), 5n]]]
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
              [[sym("mp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]]]],
              [sym("store"), sym("i64"), sym("mp"), 8n, [sym("+"), [sym("load"), sym("i64"), sym("mp"), 8n], 1n]],
              [sym("store"), sym("val"), sym("mp"), 16n, [sym("i64->val"), [sym("+"), sym("hn_p"), 5n]]]
            ],
            [
              sym("if"),
              [sym(">"), sym("pre_b"), 0n],
              [
                sym("if"),
                [sym(">"), sym("pre_b"), 32n],
                [
                  sym("let"),
                  [[sym("off"), sym("i64"), 16n]],
                  [
                    sym("while"),
                    [sym("<"), sym("off"), [sym("-"), sym("pre_b"), 16n]],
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
                  sym("let"),
                  [
                    [sym("dt"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 24n, sym("pre_b")]]],
                    [sym("st"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 16n, sym("pre_b")]]]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("tail_b"), 32n],
                    [
                      sym("let"),
                      [[sym("off"), sym("i64"), 0n]],
                      [
                        sym("while"),
                        [sym("<"), sym("off"), [sym("-"), sym("tail_b"), 32n]],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("dt"),
                          sym("off"),
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), sym("off")]
                        ],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("dt"),
                          [sym("+"), sym("off"), 16n],
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), [sym("+"), sym("off"), 16n]]
                        ],
                        [sym("set!"), sym("off"), [sym("+"), sym("off"), 32n]]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dt"),
                        [sym("-"), sym("tail_b"), 32n],
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), [sym("-"), sym("tail_b"), 32n]]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dt"),
                        [sym("-"), sym("tail_b"), 16n],
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), [sym("-"), sym("tail_b"), 16n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym(">="), sym("tail_b"), 16n],
                      [
                        sym("progn"),
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("dt"),
                          0n,
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), 0n]
                        ],
                        [
                          sym("vstore"),
                          [sym("vec"), sym("i8"), 16n],
                          sym("dt"),
                          [sym("-"), sym("tail_b"), 16n],
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), [sym("-"), sym("tail_b"), 16n]]
                        ]
                      ],
                      [sym("store"), sym("i64"), sym("dt"), 0n, [sym("load"), sym("i64"), sym("st"), 0n]]
                    ]
                  ]
                ]
              ]
            ],
            [sym("ret"), sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_root_upd",
      [
        [sym("m"), sym("val")],
        [sym("k"), sym("val")],
        [sym("v"), sym("val")],
        [sym("slot_idx"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("r_src"),
            sym("i64"),
            [
              sym("-"),
              [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]],
              5n
            ]
          ],
          [sym("own_lo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("m")], 4n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("r_src"), sym("own_lo")],
            [sym("u>="), sym("r_src"), [sym("tc-load"), sym("nursery-end")]]
          ],
          [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
        ],
        [
          sym("let*"),
          [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 24n]]],
          [
            sym("if"),
            [sym("u>"), sym("nxt"), [sym("hl-get")]],
            [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
          ],
          [sym("hp-set"), sym("nxt")],
          [
            sym("let"),
            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
            [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
            [sym("store"), sym("val"), sym("pp"), 8n, sym("k")],
            [sym("store"), sym("val"), sym("pp"), 16n, sym("v")],
            [
              sym("storex"),
              sym("val"),
              [sym("i64->ptr"), sym("r_src")],
              sym("slot_idx"),
              8n,
              16n,
              [sym("i64->val"), [sym("+"), sym("cur"), 1n]]
            ],
            [sym("ret"), sym("m")]
          ]
        ]
      ]
    ]
  ];
}

/** Part 25b of the Group B HAMT map routine bundle: frameless FBIP root/lvl2 split and lvl2 insert helpers. */
// local
function xaAirRtW1dHamtPart25b(): unknown {
  return [[
    sym("routine"),
    "rt_w1d_fbip_map_put_root_split_do",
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
          sym("r_src"),
          sym("i64"),
          [
            sym("-"),
            [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]],
            5n
          ]
        ],
        [sym("own_lo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("m")], 4n]]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("u<"), sym("r_src"), sym("own_lo")],
          [sym("u>="), sym("r_src"), [sym("tc-load"), sym("nursery-end")]]
        ],
        [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
      ],
      [
        sym("let*"),
        [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 56n]]],
        [
          sym("if"),
          [sym("u>"), sym("nxt"), [sym("hl-get")]],
          [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
        ],
        [sym("hp-set"), sym("nxt")],
        [
          sym("let"),
          [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
          [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
          [sym("store"), sym("val"), sym("pp"), 8n, sym("k")],
          [sym("store"), sym("val"), sym("pp"), 16n, sym("v")],
          [sym("store"), sym("i64"), sym("pp"), 24n, 8424n],
          [
            sym("let*"),
            [
              [sym("i0"), sym("i64"), [sym("and"), sym("i01"), 31n]],
              [sym("i1"), sym("i64"), [sym("shr"), sym("i01"), 8n]],
              [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
            ],
            [
              sym("store"),
              sym("i64"),
              sym("pp"),
              32n,
              [
                sym("or"),
                [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), sym("i0"), 4n, 0n]],
                [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), sym("i1"), 4n, 0n]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("old_el"),
                  sym("val"),
                  [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("r_src")], sym("slot_idx"), 8n, 16n]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("i0"), sym("i1")],
                [
                  sym("progn"),
                  [sym("store"), sym("val"), sym("pp"), 40n, sym("old_el")],
                  [sym("store"), sym("val"), sym("pp"), 48n, [sym("i64->val"), [sym("+"), sym("cur"), 1n]]]
                ],
                [
                  sym("progn"),
                  [sym("store"), sym("val"), sym("pp"), 40n, [sym("i64->val"), [sym("+"), sym("cur"), 1n]]],
                  [sym("store"), sym("val"), sym("pp"), 48n, sym("old_el")]
                ]
              ]
            ]
          ],
          [
            sym("storex"),
            sym("val"),
            [sym("i64->ptr"), sym("r_src")],
            sym("slot_idx"),
            8n,
            16n,
            [sym("i64->val"), [sym("+"), sym("cur"), 29n]]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("val->i64"), sym("m")]],
            3n,
            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 3n], 1n]
          ],
          [sym("ret"), sym("m")]
        ]
      ]
    ]
  ], [sym("routine"), "rt_w1d_fbip_map_put_lvl2_ins", [
    [sym("m"), sym("val")],
    [sym("k"), sym("val")],
    [sym("v"), sym("val")],
    [sym("slots"), sym("i64")],
    [sym("nbmap"), sym("i64")]
  ], sym("->"), [sym("val")], [sym("attrs"), sym("noguard")], [
    sym("let*"),
    [
      [
        sym("rw"),
        sym("i64"),
        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
      ],
      [
        sym("cw"),
        sym("i64"),
        [
          sym("val->i64"),
          [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("rw")], [sym("and"), sym("slots"), 255n], 8n, 11n]
        ]
      ],
      [
        sym("need"),
        sym("i64"),
        [sym("+"), [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cw")], -5n], 8n], 32n]
      ]
    ],
    [
      sym("if"),
      [sym("u>"), [sym("+"), [sym("hp-get")], sym("need")], [sym("hl-get")]],
      [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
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
          [sym("ch_p"), sym("i64"), [sym("+"), sym("cur"), 24n]],
          [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("ch_p")]],
          [sym("new_totb"), sym("i64"), [sym("-"), sym("need"), 24n]],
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
            sym("sp"),
            sym("ptr"),
            [
              sym("i64->ptr"),
              [
                sym("-"),
                [
                  sym("val->i64"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), sym("r_src")],
                    [sym("and"), sym("slots"), 255n],
                    8n,
                    16n
                  ]
                ],
                5n
              ]
            ]
          ]
        ],
        [sym("store"), sym("i64"), sym("dp"), 0n, [sym("or"), [sym("shl"), sym("new_totb"), 8n], 232n]],
        [
          sym("storex"),
          sym("val"),
          [sym("i64->ptr"), sym("r_src")],
          [sym("and"), sym("slots"), 255n],
          8n,
          16n,
          [sym("i64->val"), [sym("+"), sym("ch_p"), 5n]]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("val->i64"), sym("m")]],
          3n,
          [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 3n], 1n]
        ],
        [
          sym("let"),
          [[sym("pre_b"), sym("i64"), [sym("shl"), [sym("shr"), sym("slots"), 8n], 3n]]],
          [
            sym("store"),
            sym("val"),
            sym("dp"),
            [sym("+"), 16n, sym("pre_b")],
            [sym("i64->val"), [sym("-"), sym("ch_p"), 23n]]
          ],
          [
            sym("if"),
            [sym(">"), sym("pre_b"), 0n],
            [
              sym("if"),
              [sym(">"), sym("pre_b"), 32n],
              [
                sym("let"),
                [[sym("off"), sym("i64"), 16n]],
                [
                  sym("while"),
                  [sym("<"), sym("off"), [sym("-"), sym("pre_b"), 16n]],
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
                sym("let"),
                [
                  [sym("dt"), sym("ptr"), [sym("ptr+"), sym("dp"), [sym("+"), 24n, sym("pre_b")]]],
                  [sym("st"), sym("ptr"), [sym("ptr+"), sym("sp"), [sym("+"), 16n, sym("pre_b")]]]
                ],
                [
                  sym("if"),
                  [sym(">"), sym("tail_b"), 32n],
                  [
                    sym("let"),
                    [[sym("off"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [sym("<"), sym("off"), [sym("-"), sym("tail_b"), 32n]],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dt"),
                        sym("off"),
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), sym("off")]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dt"),
                        [sym("+"), sym("off"), 16n],
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), [sym("+"), sym("off"), 16n]]
                      ],
                      [sym("set!"), sym("off"), [sym("+"), sym("off"), 32n]]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dt"),
                      [sym("-"), sym("tail_b"), 32n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), [sym("-"), sym("tail_b"), 32n]]
                    ],
                    [
                      sym("vstore"),
                      [sym("vec"), sym("i8"), 16n],
                      sym("dt"),
                      [sym("-"), sym("tail_b"), 16n],
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), [sym("-"), sym("tail_b"), 16n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("tail_b"), 16n],
                    [
                      sym("progn"),
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dt"),
                        0n,
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), 0n]
                      ],
                      [
                        sym("vstore"),
                        [sym("vec"), sym("i8"), 16n],
                        sym("dt"),
                        [sym("-"), sym("tail_b"), 16n],
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("st"), [sym("-"), sym("tail_b"), 16n]]
                      ]
                    ],
                    [sym("store"), sym("i64"), sym("dt"), 0n, [sym("load"), sym("i64"), sym("st"), 0n]]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("ret"), sym("m")]
      ]
    ]
  ]]];
}

/** Part 25c of the Group B HAMT map routine bundle: frameless FBIP lvl2 split-do & lvl2 probes. */
// local
function xaAirRtW1dHamtPart25c(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_lvl2_split_do",
      [
        [sym("m"), sym("val")],
        [sym("k"), sym("val")],
        [sym("v"), sym("val")],
        [sym("slots"), sym("i64")],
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
            sym("c_src"),
            sym("i64"),
            [
              sym("-"),
              [
                sym("val->i64"),
                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("rw")], [sym("and"), sym("slots"), 255n], 8n, 11n]
              ],
              5n
            ]
          ],
          [sym("own_lo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("m")], 4n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("c_src"), sym("own_lo")],
            [sym("u>="), sym("c_src"), [sym("tc-load"), sym("nursery-end")]]
          ],
          [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
        ],
        [
          sym("let*"),
          [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 56n]]],
          [
            sym("if"),
            [sym("u>"), sym("nxt"), [sym("hl-get")]],
            [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
          ],
          [sym("hp-set"), sym("nxt")],
          [
            sym("let"),
            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
            [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
            [sym("store"), sym("val"), sym("pp"), 8n, sym("k")],
            [sym("store"), sym("val"), sym("pp"), 16n, sym("v")],
            [sym("store"), sym("i64"), sym("pp"), 24n, 8424n],
            [
              sym("let*"),
              [
                [sym("i0"), sym("i64"), [sym("and"), sym("i01"), 31n]],
                [sym("i1"), sym("i64"), [sym("shr"), sym("i01"), 8n]],
                [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("pp"),
                32n,
                [
                  sym("or"),
                  [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), sym("i0"), 4n, 0n]],
                  [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("bt"), sym("i1"), 4n, 0n]]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("c_slot"), sym("i64"), [sym("shr"), sym("slots"), 8n]],
                  [
                    sym("old_cel"),
                    sym("val"),
                    [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("c_src")], sym("c_slot"), 8n, 16n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<"), sym("i0"), sym("i1")],
                  [
                    sym("progn"),
                    [sym("store"), sym("val"), sym("pp"), 40n, sym("old_cel")],
                    [sym("store"), sym("val"), sym("pp"), 48n, [sym("i64->val"), [sym("+"), sym("cur"), 1n]]]
                  ],
                  [
                    sym("progn"),
                    [sym("store"), sym("val"), sym("pp"), 40n, [sym("i64->val"), [sym("+"), sym("cur"), 1n]]],
                    [sym("store"), sym("val"), sym("pp"), 48n, sym("old_cel")]
                  ]
                ],
                [
                  sym("storex"),
                  sym("val"),
                  [sym("i64->ptr"), sym("c_src")],
                  sym("c_slot"),
                  8n,
                  16n,
                  [sym("i64->val"), [sym("+"), sym("cur"), 29n]]
                ]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("val->i64"), sym("m")]],
              3n,
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 3n], 1n]
            ],
            [sym("ret"), sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_lvl2_upd",
      [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")], [sym("slots"), sym("i64")]],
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
            sym("c_src"),
            sym("i64"),
            [
              sym("-"),
              [
                sym("val->i64"),
                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("rw")], [sym("and"), sym("slots"), 255n], 8n, 11n]
              ],
              5n
            ]
          ],
          [sym("own_lo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("m")], 4n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("c_src"), sym("own_lo")],
            [sym("u>="), sym("c_src"), [sym("tc-load"), sym("nursery-end")]]
          ],
          [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
        ],
        [
          sym("let*"),
          [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 24n]]],
          [
            sym("if"),
            [sym("u>"), sym("nxt"), [sym("hl-get")]],
            [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
          ],
          [sym("hp-set"), sym("nxt")],
          [
            sym("let"),
            [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
            [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
            [sym("store"), sym("val"), sym("pp"), 8n, sym("k")],
            [sym("store"), sym("val"), sym("pp"), 16n, sym("v")],
            [
              sym("storex"),
              sym("val"),
              [sym("i64->ptr"), sym("c_src")],
              [sym("shr"), sym("slots"), 8n],
              8n,
              16n,
              [sym("i64->val"), [sym("+"), sym("cur"), 1n]]
            ],
            [sym("ret"), sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_lvl2",
      [
        [sym("m"), sym("val")],
        [sym("k"), sym("val")],
        [sym("v"), sym("val")],
        [sym("h"), sym("i64")],
        [sym("r_slot"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("c_src"),
            sym("i64"),
            [
              sym("-"),
              [
                sym("val->i64"),
                [
                  sym("loadx"),
                  sym("val"),
                  [
                    sym("i64->ptr"),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
                  ],
                  sym("r_slot"),
                  8n,
                  11n
                ]
              ],
              5n
            ]
          ],
          [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c_src")], 8n]],
          [sym("bit"), sym("i64"), [sym("shl"), 1n, [sym("and"), [sym("shr"), sym("h"), 5n], 31n]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
          [
            sym("let"),
            [
              [
                sym("r_src"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]],
                  5n
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u>="), sym("r_src"), [sym("-"), [sym("val->i64"), sym("m")], 4n]],
                [sym("u<"), sym("r_src"), [sym("tc-load"), sym("nursery-end")]]
              ],
              [
                sym("tailcall"),
                "rt_w1d_fbip_map_put_lvl2_ins",
                sym("m"),
                sym("k"),
                sym("v"),
                [
                  sym("or"),
                  sym("r_slot"),
                  [sym("shl"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]], 8n]
                ],
                [sym("or"), sym("bm"), sym("bit")]
              ]
            ],
            [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("c_slot"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
            [
              sym("cel"),
              sym("val"),
              [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("c_src")], sym("c_slot"), 8n, 16n]
            ],
            [sym("cew"), sym("i64"), [sym("val->i64"), sym("cel")]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("cew"), 4n], 0n],
            [
              sym("if"),
              [
                sym("=="),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cew")], 7n]],
                [sym("val->i64"), sym("k")]
              ],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cew")], 15n]],
                    [sym("val->i64"), sym("v")]
                  ],
                  [sym("ret"), sym("m")]
                ],
                [
                  sym("let"),
                  [[sym("cel_i"), sym("i64"), [sym("-"), sym("cew"), 1n]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("u>="), sym("cel_i"), [sym("-"), [sym("val->i64"), sym("m")], 4n]],
                      [sym("u<"), sym("cel_i"), [sym("tc-load"), sym("nursery-end")]]
                    ],
                    [
                      sym("progn"),
                      [sym("store"), sym("val"), [sym("i64->ptr"), sym("cel_i")], 16n, sym("v")],
                      [sym("ret"), sym("m")]
                    ]
                  ],
                  [
                    sym("tailcall"),
                    "rt_w1d_fbip_map_put_lvl2_upd",
                    sym("m"),
                    sym("k"),
                    sym("v"),
                    [sym("or"), sym("r_slot"), [sym("shl"), sym("c_slot"), 8n]]
                  ]
                ]
              ],
              [
                sym("tailcall"),
                "rt_w1d_map_put_lvl2_split",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("h"),
                [sym("or"), [sym("or"), sym("r_slot"), [sym("shl"), sym("c_slot"), 8n]], 65536n]
              ]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_str_lvl2",
      [
        [sym("m"), sym("val")],
        [sym("k"), sym("val")],
        [sym("v"), sym("val")],
        [sym("h"), sym("i64")],
        [sym("r_slot"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("c_src"),
            sym("i64"),
            [
              sym("-"),
              [
                sym("val->i64"),
                [
                  sym("loadx"),
                  sym("val"),
                  [
                    sym("i64->ptr"),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]]
                  ],
                  sym("r_slot"),
                  8n,
                  11n
                ]
              ],
              5n
            ]
          ],
          [sym("bm"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c_src")], 8n]],
          [sym("bit"), sym("i64"), [sym("shl"), 1n, [sym("and"), [sym("shr"), sym("h"), 5n], 31n]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
          [
            sym("let"),
            [
              [
                sym("r_src"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]],
                  5n
                ]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u>="), sym("r_src"), [sym("-"), [sym("val->i64"), sym("m")], 4n]],
                [sym("u<"), sym("r_src"), [sym("tc-load"), sym("nursery-end")]]
              ],
              [
                sym("tailcall"),
                "rt_w1d_fbip_map_put_lvl2_ins",
                sym("m"),
                sym("k"),
                sym("v"),
                [
                  sym("or"),
                  sym("r_slot"),
                  [sym("shl"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]], 8n]
                ],
                [sym("or"), sym("bm"), sym("bit")]
              ]
            ],
            [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("c_slot"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
            [
              sym("cel"),
              sym("val"),
              [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("c_src")], sym("c_slot"), 8n, 16n]
            ],
            [sym("cew"), sym("i64"), [sym("val->i64"), sym("cel")]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("cew"), 4n], 0n],
            [
              sym("if"),
              [
                sym("=="),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cew")], 7n]],
                [sym("val->i64"), sym("k")]
              ],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cew")], 15n]],
                    [sym("val->i64"), sym("v")]
                  ],
                  [sym("ret"), sym("m")]
                ],
                [
                  sym("let"),
                  [[sym("cel_i"), sym("i64"), [sym("-"), sym("cew"), 1n]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("u>="), sym("cel_i"), [sym("-"), [sym("val->i64"), sym("m")], 4n]],
                      [sym("u<"), sym("cel_i"), [sym("tc-load"), sym("nursery-end")]]
                    ],
                    [
                      sym("progn"),
                      [sym("store"), sym("val"), [sym("i64->ptr"), sym("cel_i")], 16n, sym("v")],
                      [sym("ret"), sym("m")]
                    ]
                  ],
                  [
                    sym("tailcall"),
                    "rt_w1d_fbip_map_put_lvl2_upd",
                    sym("m"),
                    sym("k"),
                    sym("v"),
                    [sym("or"), sym("r_slot"), [sym("shl"), sym("c_slot"), 8n]]
                  ]
                ]
              ],
              [
                sym("tailcall"),
                "rt_w1d_map_put_str_leaf_lvl2",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("h"),
                [sym("or"), [sym("or"), sym("r_slot"), [sym("shl"), sym("c_slot"), 8n]], 65536n],
                sym("cel")
              ]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
      ]
    ]
  ];
}

/**
 * Part 25 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_fbip_map_put_h` .. `rt_w1d_fbip_map_put_str_long` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart25(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_h",
      [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")], [sym("h"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("root"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 16n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("val->i64"), sym("root")], 7n],
          [
            sym("let*"),
            [
              [sym("pr"), sym("val"), [sym("call"), "rt_b_cons", sym("k"), sym("v")]],
              [
                sym("hn"),
                sym("val"),
                [
                  sym("call"),
                  "rt_w1d_hnode_mk1",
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
                  ],
                  sym("pr")
                ]
              ],
              [sym("ns1"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ab1"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
              [sym("ne1"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
              [
                sym("lo1"),
                sym("i64"),
                [sym("select"), [sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
              ],
              [sym("m_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("m")], 5n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("u>="), sym("m_i"), sym("lo1")], [sym("u<"), sym("m_i"), sym("ne1")]],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m_i")], 8n, 1n],
                [sym("store"), sym("val"), [sym("i64->ptr"), sym("m_i")], 16n, sym("hn")],
                [sym("ret"), sym("m")]
              ]
            ],
            [sym("tailcall"), "rt_w1d_map_alloc", 1n, sym("hn")]
          ]
        ],
        [
          sym("let"),
          [[sym("own_lo"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("m")], 5n], 1n]]],
          [
            sym("let-mv"),
            [[sym("nroot"), sym("val")], [sym("added"), sym("i64")]],
            [sym("call"), "rt_w1d_fbip_hnode_put", sym("root"), sym("h"), 0n, sym("k"), sym("v"), sym("own_lo")],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("val->i64"), sym("nroot")], [sym("val->i64"), sym("root")]],
                [sym("=="), sym("added"), 0n]
              ],
              [sym("ret"), sym("m")]
            ],
            [
              sym("let*"),
              [
                [sym("m_i"), sym("i64"), [sym("-"), [sym("val->i64"), sym("m")], 5n]],
                [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m_i")], 8n]],
                [sym("ns1"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                [sym("ab1"), sym("i64"), [sym("tc-load"), sym("arena-base")]],
                [sym("ne1"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                [
                  sym("lo1"),
                  sym("i64"),
                  [sym("select"), [sym("u<"), sym("ns1"), sym("ab1")], sym("ab1"), sym("ns1")]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym("u>="), sym("m_i"), sym("lo1")], [sym("u<"), sym("m_i"), sym("ne1")]],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m_i")], 8n, [sym("+"), sym("cnt"), sym("added")]],
                  [sym("store"), sym("val"), [sym("i64->ptr"), sym("m_i")], 16n, sym("nroot")],
                  [sym("ret"), sym("m")]
                ]
              ],
              [sym("tailcall"), "rt_w1d_map_alloc", [sym("+"), sym("cnt"), sym("added")], sym("nroot")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_slow",
      [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("h"), sym("i64"), [sym("call"), "rt_val_hash", sym("k")]]],
        [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_str_h",
      [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")], [sym("h"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("root"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m")]], 11n]
          ],
          [sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]
        ],
        [
          sym("if"),
          [sym("=="), [sym("val->i64"), sym("root")], 7n],
          [
            sym("let*"),
            [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 48n]]],
            [
              sym("if"),
              [sym("u<="), sym("nxt"), [sym("hl-get")]],
              [
                sym("progn"),
                [sym("hp-set"), sym("nxt")],
                [
                  sym("let"),
                  [
                    [sym("p0"), sym("ptr"), [sym("i64->ptr"), sym("cur")]],
                    [sym("mp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]]]
                  ],
                  [sym("store"), sym("i64"), sym("p0"), 0n, 6152n],
                  [sym("store"), sym("val"), sym("p0"), 8n, sym("k")],
                  [sym("store"), sym("val"), sym("p0"), 16n, sym("v")],
                  [sym("store"), sym("i64"), sym("p0"), 24n, 6376n],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("p0"),
                    32n,
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                    ]
                  ],
                  [sym("store"), sym("val"), sym("p0"), 40n, [sym("i64->val"), [sym("+"), sym("cur"), 1n]]],
                  [sym("store"), sym("i64"), sym("mp"), 8n, 1n],
                  [sym("store"), sym("val"), sym("mp"), 16n, [sym("i64->val"), [sym("+"), sym("cur"), 29n]]],
                  [sym("ret"), sym("m")]
                ]
              ]
            ],
            [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("root")], 5n]]],
            [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
            [
              sym("bit"),
              sym("i64"),
              [
                sym("zext"),
                sym("i64"),
                [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
              ]
            ],
            [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
            [
              sym("tailcall"),
              "rt_w1d_fbip_map_put_root_ins",
              sym("m"),
              sym("k"),
              sym("v"),
              sym("slot_idx"),
              [sym("or"), sym("bm"), sym("bit")]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("el"), sym("val"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8n, 16n]],
              [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
              [
                sym("tailcall"),
                "rt_w1d_fbip_map_put_str_lvl2",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("h"),
                sym("slot_idx")
              ]
            ],
            [
              sym("if"),
              [
                sym("=="),
                [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                [sym("val->i64"), sym("k")]
              ],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]],
                    [sym("val->i64"), sym("v")]
                  ],
                  [sym("ret"), sym("m")]
                ],
                [
                  sym("let"),
                  [
                    [sym("el_i"), sym("i64"), [sym("-"), sym("ew"), 1n]],
                    [sym("own_lo"), sym("i64"), [sym("-"), [sym("val->i64"), sym("m")], 4n]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("u>="), sym("el_i"), sym("own_lo")],
                      [sym("u<"), sym("el_i"), [sym("tc-load"), sym("nursery-end")]]
                    ],
                    [
                      sym("progn"),
                      [sym("store"), sym("val"), [sym("i64->ptr"), sym("el_i")], 16n, sym("v")],
                      [sym("ret"), sym("m")]
                    ]
                  ],
                  [sym("tailcall"), "rt_w1d_fbip_map_put_root_upd", sym("m"), sym("k"), sym("v"), sym("slot_idx")]
                ]
              ],
              [
                sym("tailcall"),
                "rt_w1d_map_put_str_leaf_root",
                sym("m"),
                sym("k"),
                sym("v"),
                sym("h"),
                [sym("or"), sym("slot_idx"), 65536n],
                sym("el")
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_str_long",
      [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [
            sym("h"),
            sym("i64"),
            [
              sym("call"),
              "rt_w1d_hash_bytes_raw",
              [sym("+"), sym("kw"), 14n],
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w1d_fbip_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
      ]
    ]
  ];
}

/** Part 26a of the Group B HAMT map routine bundle: `rt_w1d_fbip_map_put_str_mid` and `rt_w1d_fbip_map_put_str`. */
// local
function xaAirRtW1dHamtPart26a(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_str_mid",
      [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [
            sym("seed"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
          ],
          [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293n]],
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
          ],
          [
            sym("h"),
            sym("i64"),
            [sym("xor"), [sym("*"), sym("a1"), sym("b1")], [sym("umulh"), sym("a1"), sym("b1")]]
          ]
        ],
        [sym("tailcall"), "rt_w1d_fbip_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_fbip_map_put_str",
      [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]
        ],
        [
          sym("if"),
          [sym("u>"), sym("slen"), 16n],
          [
            sym("if"),
            [sym("u<="), sym("slen"), 32n],
            [sym("tailcall"), "rt_w1d_fbip_map_put_str_mid", sym("m"), sym("k"), sym("v"), sym("slen")],
            [sym("tailcall"), "rt_w1d_fbip_map_put_str_long", sym("m"), sym("k"), sym("v")]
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
          [sym("tailcall"), "rt_w1d_fbip_map_put_str_h", sym("m"), sym("k"), sym("v"), sym("h")]
        ]
      ]
    ]
  ];
}

/**
 * Part 26 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_fbip_map_put`, verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart26(): unknown {
  return [[
    sym("routine"),
    "rt_fbip_map_put",
    [[sym("m"), sym("val")], [sym("k"), sym("val")], [sym("v"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
      [sym("tailcall"), "rt_b_map_put", sym("m"), sym("k"), sym("v")]
    ],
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
          [sym("tailcall"), "rt_b_map_put", sym("m"), sym("k"), sym("v")]
        ]
      ],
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
          [sym("tailcall"), "rt_w1d_fbip_map_put_str", sym("m"), sym("k"), sym("v")]
        ],
        [
          sym("let"),
          [[sym("root"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("w")], 11n]]],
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
              [sym("tailcall"), "rt_w1d_fbip_map_put_slow", sym("m"), sym("k"), sym("v")]
            ]
          ],
          [
            sym("let"),
            [[sym("bt"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_bit32"]]]]],
            [
              sym("if"),
              [sym("=="), [sym("val->i64"), sym("root")], 7n],
              [
                sym("let*"),
                [[sym("cur"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), 48n]]],
                [
                  sym("if"),
                  [sym("u<="), sym("nxt"), [sym("hl-get")]],
                  [
                    sym("progn"),
                    [sym("hp-set"), sym("nxt")],
                    [
                      sym("let"),
                      [[sym("p0"), sym("ptr"), [sym("i64->ptr"), sym("cur")]]],
                      [sym("store"), sym("i64"), sym("p0"), 0n, 6152n],
                      [sym("store"), sym("val"), sym("p0"), 8n, sym("k")],
                      [sym("store"), sym("val"), sym("p0"), 16n, sym("v")],
                      [sym("store"), sym("i64"), sym("p0"), 24n, 6376n],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("p0"),
                        32n,
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                        ]
                      ],
                      [sym("store"), sym("val"), sym("p0"), 40n, [sym("i64->val"), [sym("+"), sym("cur"), 1n]]],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n, 1n],
                      [
                        sym("store"),
                        sym("val"),
                        [sym("i64->ptr"), sym("w")],
                        11n,
                        [sym("i64->val"), [sym("+"), sym("cur"), 29n]]
                      ],
                      [sym("ret"), sym("m")]
                    ]
                  ]
                ],
                [sym("tailcall"), "rt_w1d_fbip_map_put_h", sym("m"), sym("k"), sym("v"), sym("h")]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("root")], 5n]]],
                [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
                [
                  sym("bit"),
                  sym("i64"),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("loadx"), sym("i32"), sym("bt"), [sym("and"), sym("h"), 31n], 4n, 0n]
                  ]
                ],
                [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n],
                [
                  sym("tailcall"),
                  "rt_w1d_fbip_map_put_root_ins",
                  sym("m"),
                  sym("k"),
                  sym("v"),
                  sym("slot_idx"),
                  [sym("or"), sym("bm"), sym("bit")]
                ]
              ],
              [
                sym("let*"),
                [
                  [sym("el"), sym("val"), [sym("loadx"), sym("val"), sym("cp"), sym("slot_idx"), 8n, 16n]],
                  [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("ew"), 4n], 0n],
                  [
                    sym("tailcall"),
                    "rt_w1d_fbip_map_put_lvl2",
                    sym("m"),
                    sym("k"),
                    sym("v"),
                    sym("h"),
                    sym("slot_idx")
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                    sym("kw")
                  ],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [
                        sym("=="),
                        [sym("val->i64"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]],
                        [sym("val->i64"), sym("v")]
                      ],
                      [sym("ret"), sym("m")]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("el_i"), sym("i64"), [sym("-"), sym("ew"), 1n]],
                        [sym("own_lo"), sym("i64"), [sym("-"), sym("w"), 4n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym("u>="), sym("el_i"), sym("own_lo")],
                          [sym("u<"), sym("el_i"), [sym("tc-load"), sym("nursery-end")]]
                        ],
                        [
                          sym("progn"),
                          [sym("store"), sym("val"), [sym("i64->ptr"), sym("el_i")], 16n, sym("v")],
                          [sym("ret"), sym("m")]
                        ]
                      ],
                      [sym("tailcall"), "rt_w1d_fbip_map_put_root_upd", sym("m"), sym("k"), sym("v"), sym("slot_idx")]
                    ]
                  ],
                  [
                    sym("tailcall"),
                    "rt_w1d_map_put_root_split",
                    sym("m"),
                    sym("k"),
                    sym("v"),
                    sym("h"),
                    [sym("or"), sym("slot_idx"), 65536n]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ]];
}

/**
 * Part 27 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_hnode_del` .. `rt_b_map_del` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart27(): unknown {
  return [[sym("routine"), "rt_w1d_hnode_del", [
    [sym("hn"), sym("val")],
    [sym("h_rem"), sym("i64")],
    [sym("depth"), sym("i64")],
    [sym("k"), sym("val")]
  ], sym("->"), [sym("val"), sym("i64")], [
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
                sym("progn"),
                [sym("if"), [sym("<="), sym("ns"), 1n], [sym("ret"), [null], 1n]],
                [
                  sym("if"),
                  [sym("=="), sym("ns"), 2n],
                  [
                    sym("let"),
                    [[sym("other_idx"), sym("i64"), [sym("if"), [sym("=="), sym("i"), 0n], 1n, 0n]]],
                    [
                      sym("ret"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                        sym("other_idx"),
                        8n,
                        16n
                      ],
                      1n
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("nhn"), sym("val"), [sym("call"), "rt_w1d_hnode_remove", sym("hn"), sym("i"), 4294967296n]]],
                  [sym("ret"), sym("nhn"), 1n]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("hn"), 0n]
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
              [sym("and"), sym("h_rem"), 31n],
              4n,
              0n
            ]
          ]
        ]
      ],
      [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n], [sym("ret"), sym("hn"), 0n]],
      [
        sym("let*"),
        [
          [sym("slot_idx"), sym("i64"), [sym("popcnt"), [sym("and"), sym("bm"), [sym("-"), sym("bit"), 1n]]]],
          [
            sym("hdr"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]], 0n]
          ],
          [sym("ns"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]],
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
          [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
          [
            sym("let*"),
            [
              [sym("pk"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
              [sym("pkw"), sym("i64"), [sym("val->i64"), sym("pk")]],
              [sym("kw"), sym("i64"), [sym("val->i64"), sym("k")]],
              [sym("ktg"), sym("i64"), [sym("and"), sym("kw"), 7n]],
              [sym("matched"), sym("i64"), 0n]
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
                sym("progn"),
                [sym("if"), [sym("<="), sym("ns"), 1n], [sym("ret"), [null], 1n]],
                [
                  sym("if"),
                  [sym("=="), sym("ns"), 2n],
                  [
                    sym("let*"),
                    [
                      [sym("other_idx"), sym("i64"), [sym("if"), [sym("=="), sym("slot_idx"), 0n], 1n, 0n]],
                      [
                        sym("rem"),
                        sym("val"),
                        [
                          sym("loadx"),
                          sym("val"),
                          [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                          sym("other_idx"),
                          8n,
                          16n
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), [sym("val->i64"), sym("rem")], 7n], 1n],
                      [sym("ret"), sym("rem"), 1n]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [
                      sym("nhn"),
                      sym("val"),
                      [
                        sym("call"),
                        "rt_w1d_hnode_remove",
                        sym("hn"),
                        sym("slot_idx"),
                        [sym("xor"), sym("bm"), sym("bit")]
                      ]
                    ]
                  ],
                  [sym("ret"), sym("nhn"), 1n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("matched"), 2n],
              [
                sym("if"),
                [
                  sym("=="),
                  [
                    sym("if"),
                    [sym("<"), sym("depth"), 64n],
                    [sym("shr"), [sym("call"), "rt_val_hash", sym("pk")], sym("depth")],
                    0n
                  ],
                  sym("h_rem")
                ],
                [sym("call-void"), "rt_err_depth"]
              ]
            ],
            [sym("ret"), sym("hn"), 0n]
          ]
        ],
        [
          sym("let-mv"),
          [[sym("nc"), sym("val")], [sym("deld"), sym("i64")]],
          [
            sym("call"),
            "rt_w1d_hnode_del",
            sym("el"),
            [sym("shr"), sym("h_rem"), 5n],
            [sym("+"), sym("depth"), 5n],
            sym("k")
          ],
          [sym("if"), [sym("=="), sym("deld"), 0n], [sym("ret"), sym("hn"), 0n]],
          [
            sym("if"),
            [sym("=="), [sym("val->i64"), sym("nc")], 7n],
            [
              sym("progn"),
              [sym("if"), [sym("<="), sym("ns"), 1n], [sym("ret"), [null], 1n]],
              [
                sym("if"),
                [sym("=="), sym("ns"), 2n],
                [
                  sym("let*"),
                  [
                    [sym("other_idx"), sym("i64"), [sym("if"), [sym("=="), sym("slot_idx"), 0n], 1n, 0n]],
                    [
                      sym("rem"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                        sym("other_idx"),
                        8n,
                        16n
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), [sym("val->i64"), sym("rem")], 7n], 1n],
                    [sym("ret"), sym("rem"), 1n]
                  ]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("nhn"),
                    sym("val"),
                    [
                      sym("call"),
                      "rt_w1d_hnode_remove",
                      sym("hn"),
                      sym("slot_idx"),
                      [sym("xor"), sym("bm"), sym("bit")]
                    ]
                  ]
                ],
                [sym("ret"), sym("nhn"), 1n]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("ns"), 1n],
              [sym("=="), [sym("and"), [sym("val->i64"), sym("nc")], 7n], 1n]
            ],
            [sym("ret"), sym("nc"), 1n]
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
            [sym("ret"), sym("nhn"), 1n]
          ]
        ]
      ]
    ]
  ]], [
    sym("routine"),
    "rt_w1d_map_del_h",
    [[sym("m"), sym("val")], [sym("h"), sym("i64")], [sym("k"), sym("val")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [
        [
          sym("root"),
          sym("val"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 16n]
        ]
      ],
      [
        sym("let-mv"),
        [[sym("nroot"), sym("val")], [sym("deld"), sym("i64")]],
        [sym("call"), "rt_w1d_hnode_del", sym("root"), sym("h"), 0n, sym("k")],
        [sym("if"), [sym("=="), sym("deld"), 0n], [sym("ret"), sym("m")]],
        [sym("if"), [sym("=="), [sym("val->i64"), sym("nroot")], 7n], [sym("tailcall"), "rt_b_make_map"]],
        [
          sym("if"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("nroot")], 7n], 1n],
          [
            sym("let*"),
            [
              [
                sym("hk"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_val_hash",
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("nroot")], 1n]], 8n]
                ]
              ],
              [
                sym("wrapped"),
                sym("val"),
                [sym("call"), "rt_w1d_hnode_mk1", [sym("shl"), 1n, [sym("and"), sym("hk"), 31n]], sym("nroot")]
              ],
              [
                sym("cnt"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 8n]
              ]
            ],
            [sym("tailcall"), "rt_w1d_map_alloc", [sym("-"), sym("cnt"), 1n], sym("wrapped")]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("cnt"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 8n]
            ]
          ],
          [sym("tailcall"), "rt_w1d_map_alloc", [sym("-"), sym("cnt"), 1n], sym("nroot")]
        ]
      ]
    ]
  ], [
    sym("routine"),
    "rt_w1d_map_del_slow",
    [[sym("m"), sym("val")], [sym("k"), sym("val")]],
    sym("->"),
    [sym("val")],
    [
      sym("let"),
      [[sym("h"), sym("i64"), [sym("call"), "rt_val_hash", sym("k")]]],
      [sym("tailcall"), "rt_w1d_map_del_h", sym("m"), sym("h"), sym("k")]
    ]
  ], [
    sym("routine"),
    "rt_b_map_del",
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
        sym("let"),
        [[sym("mp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]]],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), sym("mp"), 0n], 6312n],
          [sym("tailcall"), "rt_w1d_err_not_map_val"]
        ],
        [
          sym("let"),
          [[sym("root"), sym("val"), [sym("load"), sym("val"), sym("mp"), 16n]]],
          [sym("if"), [sym("=="), [sym("val->i64"), sym("root")], 7n], [sym("ret"), sym("m")]],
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
                [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("tg"), 7n]],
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
                  [sym("and"), [sym("=="), sym("tg"), 2n], [sym("!="), [sym("tc-load"), sym("sandbox")], 2n]],
                  [
                    sym("let"),
                    [[sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("kw")], 6n]]],
                    [
                      sym("if"),
                      [sym("u>"), sym("slen"), 16n],
                      [sym("tailcall"), "rt_w1d_map_del_slow", sym("m"), sym("k")]
                    ],
                    [
                      sym("let*"),
                      [
                        [
                          sym("seed"),
                          sym("i64"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]], 0n]
                        ],
                        [sym("sn"), sym("i64"), [sym("*"), [sym("xor"), sym("seed"), sym("slen")], -1800455987208640293n]]
                      ],
                      [
                        sym("if"),
                        [sym(">="), sym("slen"), 8n],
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
                          sym("if"),
                          [sym(">="), sym("slen"), 4n],
                          [
                            sym("let*"),
                            [
                              [
                                sym("a"),
                                sym("i64"),
                                [sym("xor"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("kw")], 14n]], sym("seed")]
                              ],
                              [
                                sym("b"),
                                sym("i64"),
                                [sym("xor"), [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 10n]], sym("sn")]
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
                                [sym("wv"), sym("i64"), [sym("or"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("kw")], 14n]], [sym("or"), [sym("shl"), [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], [sym("shr"), sym("slen"), 1n], 1n, 14n]], 8n], [sym("shl"), [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), [sym("i64->ptr"), sym("kw")], sym("slen"), 1n, 13n]], 16n]]]],
                                [sym("a"), sym("i64"), [sym("xor"), sym("wv"), sym("seed")]]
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
                      ]
                    ]
                  ],
                  [sym("tailcall"), "rt_w1d_map_del_slow", sym("m"), sym("k")]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("root")], 5n]]],
                [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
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
              [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n], [sym("ret"), sym("m")]],
              [sym("tailcall"), "rt_w1d_map_del_h", sym("m"), sym("h"), sym("k")]
            ]
          ]
        ]
      ]
    ]
  ]];
}

/**
 * Part 28 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_key_rank` .. `rt_w1d_cmp_f64` (4 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart28(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_key_rank",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [sym("if"), [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("tg"), 6n]], [sym("ret"), 0n]],
        [sym("if"), [sym("=="), sym("tg"), 2n], [sym("ret"), 2n]],
        [sym("if"), [sym("=="), sym("tg"), 3n], [sym("ret"), 3n]],
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret"), 4n]],
        [sym("if"), [sym("=="), sym("tg"), 1n], [sym("ret"), 5n]],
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
            [sym("if"), [sym("=="), sym("sub"), 216n], [sym("ret"), 1n]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("sub"), 104n],
                [sym("=="), sym("sub"), 120n],
                [sym("=="), sym("sub"), 152n]
              ],
              [sym("ret"), 6n]
            ],
            [sym("if"), [sym("=="), sym("sub"), 168n], [sym("ret"), 7n]],
            [sym("if"), [sym("=="), sym("sub"), 200n], [sym("ret"), 8n]],
            [sym("if"), [sym("=="), sym("sub"), 136n], [sym("ret"), 9n]],
            [sym("if"), [sym("=="), sym("sub"), 56n], [sym("ret"), 11n]],
            [sym("if"), [sym("=="), sym("sub"), 88n], [sym("ret"), 12n]],
            [sym("if"), [sym("=="), sym("sub"), 184n], [sym("ret"), 13n]],
            [sym("if"), [sym("=="), sym("sub"), 248n], [sym("ret"), 14n]]
          ]
        ],
        [sym("ret"), 10n]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_cmp_i64",
      [[sym("a"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("if"),
          [sym("<"), sym("a"), sym("b")],
          -1n,
          [sym("if"), [sym(">"), sym("a"), sym("b")], 1n, 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_cmp_num",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
          [sym("ta"), sym("i64"), [sym("and"), sym("wa"), 7n]],
          [sym("tb"), sym("i64"), [sym("and"), sym("wb"), 7n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("ta"), 0n], [sym("=="), sym("tb"), 0n]],
          [sym("tailcall"), "rt_w1d_cmp_i64", [sym("sar"), sym("wa"), 3n], [sym("sar"), sym("wb"), 3n]]
        ],
        [
          sym("let*"),
          [
            [
              sym("sa"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("ta"), 0n],
                [sym("if"), [sym("<"), sym("wa"), 0n], -1n, 1n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 6n]], 8n]
              ]
            ],
            [
              sym("sb"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("tb"), 0n],
                [sym("if"), [sym("<"), sym("wb"), 0n], -1n, 1n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 6n]], 8n]
              ]
            ]
          ],
          [sym("if"), [sym("<"), sym("sa"), sym("sb")], [sym("ret"), -1n]],
          [sym("if"), [sym(">"), sym("sa"), sym("sb")], [sym("ret"), 1n]],
          [
            sym("if"),
            [sym("=="), sym("ta"), 0n],
            [sym("ret"), [sym("if"), [sym(">"), sym("sa"), 0n], -1n, 1n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("tb"), 0n],
            [sym("ret"), [sym("if"), [sym(">"), sym("sa"), 0n], 1n, -1n]]
          ],
          [
            sym("let*"),
            [
              [sym("pa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("wa"), 6n]]],
              [sym("pb"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("wb"), 6n]]],
              [sym("la"), sym("i64"), [sym("load"), sym("i64"), sym("pa"), 16n]],
              [sym("lb"), sym("i64"), [sym("load"), sym("i64"), sym("pb"), 16n]],
              [sym("mag_cmp"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("<"), sym("la"), sym("lb")],
              [sym("set!"), sym("mag_cmp"), -1n],
              [
                sym("if"),
                [sym(">"), sym("la"), sym("lb")],
                [sym("set!"), sym("mag_cmp"), 1n],
                [
                  sym("let"),
                  [[sym("i"), sym("i64"), [sym("-"), sym("la"), 1n]]],
                  [
                    sym("while"),
                    [sym(">="), sym("i"), 0n],
                    [
                      sym("let"),
                      [
                        [
                          sym("da"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("pa"), sym("i"), 4n, 24n]]
                        ],
                        [
                          sym("db"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("loadx"), sym("i32"), sym("pb"), sym("i"), 4n, 24n]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("u<"), sym("da"), sym("db")],
                        [sym("progn"), [sym("set!"), sym("mag_cmp"), -1n], [sym("break")]]
                      ],
                      [
                        sym("if"),
                        [sym("u>"), sym("da"), sym("db")],
                        [sym("progn"), [sym("set!"), sym("mag_cmp"), 1n], [sym("break")]]
                      ]
                    ],
                    [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]]
                  ]
                ]
              ]
            ],
            [sym("ret"), [sym("if"), [sym("<"), sym("sa"), 0n], [sym("-"), 0n, sym("mag_cmp")], sym("mag_cmp")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_cmp_f64",
      [[sym("a"), sym("f64")], [sym("b"), sym("f64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("f<"), sym("a"), sym("b")], [sym("ret"), -1n]],
      [sym("if"), [sym("f>"), sym("a"), sym("b")], [sym("ret"), 1n]],
      [
        sym("if"),
        [sym("f=="), sym("a"), sym("b")],
        [
          sym("let"),
          [
            [sym("ba"), sym("i64"), [sym("f64->bits"), sym("a")]],
            [sym("bb"), sym("i64"), [sym("f64->bits"), sym("b")]]
          ],
          [sym("if"), [sym("<"), sym("ba"), sym("bb")], [sym("ret"), -1n]],
          [sym("if"), [sym(">"), sym("ba"), sym("bb")], [sym("ret"), 1n]],
          [sym("ret"), 0n]
        ]
      ],
      [sym("if"), [sym("f-ord"), sym("a"), sym("a")], [sym("ret"), -1n]],
      [sym("if"), [sym("f-ord"), sym("b"), sym("b")], [sym("ret"), 1n]],
      [sym("ret"), 0n]
    ]
  ];
}

/**
 * Part 29 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_cmp_str` .. `rt_w1d_key_cache_sync` (9 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart29(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_cmp_str",
      [[sym("a"), sym("val")], [sym("b"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("oa"), sym("i64"), [sym("-"), [sym("val->i64"), sym("a")], 2n]],
          [sym("ob"), sym("i64"), [sym("-"), [sym("val->i64"), sym("b")], 2n]],
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("oa")], 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ob")], 8n]],
          [sym("m"), sym("i64"), [sym("if"), [sym("<"), sym("la"), sym("lb")], sym("la"), sym("lb")]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym(">="), sym("m"), 64n]],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("m"), 6n]]
        ],
        [
          sym("tailcall"),
          "rt_w1d_cmp_bytes",
          [sym("+"), sym("oa"), 16n],
          sym("la"),
          [sym("+"), sym("ob"), 16n],
          sym("lb")
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_key_cmp_push",
      [
        [sym("a"), sym("val")],
        [sym("b"), sym("val")],
        [sym("index"), sym("i64")],
        [sym("pending"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), [sym("val->i64"), sym("a")], [sym("val->i64"), sym("b")]],
        [sym("ret"), sym("pending")]
      ],
      [
        sym("let*"),
        [
          [sym("pair"), sym("val"), [sym("call"), "rt_b_cons", sym("a"), sym("b")]],
          [
            sym("entry"),
            sym("val"),
            [sym("call"), "rt_b_cons", sym("pair"), [sym("fix-word"), [sym("shl"), sym("index"), 3n]]]
          ]
        ],
        [sym("tailcall"), "rt_b_cons", sym("entry"), sym("pending")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_key_cmp_map_push",
      [
        [sym("maps"), sym("val")],
        [sym("ka"), sym("val")],
        [sym("kb"), sym("val")],
        [sym("pending"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("if"), [sym("=="), [sym("val->i64"), sym("ka")], 7n], [sym("ret"), sym("pending")]],
      [
        sym("let*"),
        [
          [sym("keys"), sym("val"), [sym("call"), "rt_b_cons", sym("ka"), sym("kb")]],
          [sym("payload"), sym("val"), [sym("call"), "rt_b_cons", sym("maps"), sym("keys")]],
          [sym("entry"), sym("val"), [sym("call"), "rt_b_cons", sym("payload"), [sym("fix-word"), -8n]]]
        ],
        [sym("tailcall"), "rt_b_cons", sym("entry"), sym("pending")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_key_cache_new",
      null,
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("cache"), sym("val"), [sym("call"), "rt_w1d_alloc_nil_vec", 4n]],
          [sym("table"), sym("val"), [sym("call"), "rt_w1d_alloc_nil_vec", 8n]],
          [sym("meta"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cache")], 5n]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("meta")], 24n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("meta")], 40n, 0n],
        [sym("call-void"), "rt_w1d_key_store", [sym("+"), sym("meta"), 16n], sym("table")],
        [sym("call-void"), "rt_w1d_key_cache_reindex", sym("cache"), sym("table")],
        [sym("ret"), sym("cache")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_key_store",
      [[sym("addr"), sym("i64")], [sym("v"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_rem_slot", sym("addr"), [sym("val->i64"), sym("v")]]
    ],
    [
      sym("routine"),
      "rt_w1d_key_bucket",
      [[sym("table"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("word"), sym("i64"), [sym("shr"), [sym("val->i64"), sym("v")], 3n]],
          [sym("p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("table")], 5n]],
          [
            sym("mask"),
            sym("i64"),
            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n], 1n]
          ],
          [
            sym("slot"),
            sym("i64"),
            [
              sym("and"),
              [sym("*"), [sym("xor"), sym("word"), [sym("shr"), sym("word"), 17n]], -7046029254386353131n],
              sym("mask")
            ]
          ]
        ],
        [sym("ret"), [sym("+"), sym("p"), [sym("+"), 16n, [sym("shl"), sym("slot"), 3n]]]]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_key_bucket_insert",
      [[sym("table"), sym("val")], [sym("record"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("record")], 5n]],
          [sym("v"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("p")], 16n]],
          [sym("bucket"), sym("i64"), [sym("call"), "rt_w1d_key_bucket", sym("table"), sym("v")]],
          [sym("next"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("bucket")], 0n]]
        ],
        [sym("call-void"), "rt_w1d_key_store", [sym("+"), sym("p"), 32n], sym("next")],
        [sym("call-void"), "rt_w1d_key_store", sym("bucket"), sym("record")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_key_cache_reindex",
      [[sym("cache"), sym("val")], [sym("table"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tp"), sym("i64"), [sym("-"), [sym("val->i64"), sym("table")], 5n]],
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp")], 8n]],
          [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1n]],
          [sym("p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cache")], 5n]],
          [
            sym("count"),
            sym("i64"),
            [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 24n], 3n]
          ],
          [sym("cur"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("p")], 40n]],
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("nsz"), sym("i64"), [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]],
          [sym("adepth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]],
          [
            sym("tbl_in_nurs"),
            sym("b1"),
            [
              sym("and"),
              [sym("=="), sym("adepth"), 0n],
              [sym("u<"), [sym("-"), sym("tp"), sym("ns")], sym("nsz")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [
            sym("call-void"),
            "rt_w1d_sb_charge",
            [sym("+"), 1n, [sym("shr"), [sym("+"), sym("cap"), sym("count")], 6n]]
          ]
        ],
        [
          sym("memset"),
          [sym("i64->ptr"), [sym("+"), sym("tp"), 16n]],
          [sym("trunc"), sym("i8"), 0n],
          [sym("shl"), sym("cap"), 3n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("p")],
          32n,
          [
            sym("shl"),
            [sym("+"), [sym("tc-load"), sym("gc-major-cnt")], [sym("tc-load"), sym("gc-minor-cnt")]],
            3n
          ]
        ],
        [
          sym("while"),
          [sym("!="), [sym("val->i64"), sym("cur")], 0n],
          [
            sym("let*"),
            [
              [sym("cw"), sym("i64"), [sym("val->i64"), sym("cur")]],
              [sym("cp"), sym("i64"), [sym("-"), sym("cw"), 5n]],
              [sym("vw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 16n]],
              [sym("word"), sym("i64"), [sym("shr"), sym("vw"), 3n]],
              [
                sym("slot"),
                sym("i64"),
                [
                  sym("and"),
                  [sym("*"), [sym("xor"), sym("word"), [sym("shr"), sym("word"), 17n]], -7046029254386353131n],
                  sym("mask")
                ]
              ],
              [sym("bucket"), sym("i64"), [sym("+"), sym("tp"), [sym("+"), 16n, [sym("shl"), sym("slot"), 3n]]]],
              [sym("next"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("bucket")], 0n]],
              [sym("nw"), sym("i64"), [sym("val->i64"), sym("next")]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("adepth"), 0n],
                [
                  sym("or"),
                  [sym("u<"), [sym("-"), sym("cp"), sym("ns")], sym("nsz")],
                  [sym("=="), sym("nw"), 0n],
                  [sym("u>="), [sym("-"), [sym("-"), sym("nw"), 5n], sym("ns")], sym("nsz")]
                ]
              ],
              [sym("store"), sym("val"), [sym("i64->ptr"), sym("cp")], 32n, sym("next")],
              [sym("call-void"), "rt_rem_slot", [sym("+"), sym("cp"), 32n], sym("nw")]
            ],
            [
              sym("if"),
              [
                sym("or"),
                sym("tbl_in_nurs"),
                [
                  sym("and"),
                  [sym("=="), sym("adepth"), 0n],
                  [sym("u>="), [sym("-"), sym("cp"), sym("ns")], sym("nsz")]
                ]
              ],
              [sym("store"), sym("val"), [sym("i64->ptr"), sym("bucket")], 0n, sym("cur")],
              [sym("call-void"), "rt_rem_slot", sym("bucket"), sym("cw")]
            ],
            [sym("set!"), sym("cur"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("cp")], 40n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_key_cache_sync",
      [[sym("cache"), sym("val")], [sym("table"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cache")], 5n]], 32n],
          [
            sym("shl"),
            [sym("+"), [sym("tc-load"), sym("gc-major-cnt")], [sym("tc-load"), sym("gc-minor-cnt")]],
            3n
          ]
        ],
        [sym("call-void"), "rt_w1d_key_cache_reindex", sym("cache"), sym("table")]
      ]
    ]
  ];
}

/**
 * Part 30 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_key_cache_visit` .. `rt_w1d_key_prepare_push` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart30(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_key_cache_visit",
      [[sym("cache"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val"), sym("i64")],
      [
        sym("let*"),
        [
          [sym("mp0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cache")], 5n]],
          [sym("table"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("mp0")], 16n]],
          [
            sym("epoch"),
            sym("i64"),
            [
              sym("shl"),
              [sym("+"), [sym("tc-load"), sym("gc-major-cnt")], [sym("tc-load"), sym("gc-minor-cnt")]],
              3n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mp0")], 32n], sym("epoch")],
          [sym("call-void"), "rt_w1d_key_cache_reindex", sym("cache"), sym("table")]
        ],
        [
          sym("let*"),
          [
            [sym("tp0"), sym("i64"), [sym("-"), [sym("val->i64"), sym("table")], 5n]],
            [sym("cap0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp0")], 8n]],
            [sym("word0"), sym("i64"), [sym("shr"), [sym("val->i64"), sym("v")], 3n]],
            [
              sym("slot0"),
              sym("i64"),
              [
                sym("and"),
                [sym("*"), [sym("xor"), sym("word0"), [sym("shr"), sym("word0"), 17n]], -7046029254386353131n],
                [sym("-"), sym("cap0"), 1n]
              ]
            ],
            [
              sym("bucket0"),
              sym("i64"),
              [sym("+"), sym("tp0"), [sym("+"), 16n, [sym("shl"), sym("slot0"), 3n]]]
            ],
            [sym("cur"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("bucket0")], 0n]],
            [sym("steps"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("!="), [sym("val->i64"), sym("cur")], 0n],
            [
              sym("let"),
              [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 5n]]]],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), sym("p"), 16n], [sym("val->i64"), sym("v")]],
                [sym("ret"), sym("cur"), 0n]
              ],
              [sym("set!"), sym("cur"), [sym("load"), sym("val"), sym("p"), 32n]]
            ],
            [sym("set!"), sym("steps"), [sym("+"), sym("steps"), 1n]],
            [
              sym("if"),
              [sym("=="), sym("steps"), 64n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                  [sym("call-void"), "rt_w1d_sb_charge", 1n]
                ],
                [sym("set!"), sym("steps"), 0n]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [
                sym("count0"),
                sym("i64"),
                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mp0")], 24n], 3n]
              ],
              [sym("hp0"), sym("i64"), [sym("hp-get")]],
              [sym("lim"), sym("i64"), [sym("hl-get")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 48n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("<"), sym("count0"), sym("cap0")],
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
                    [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]],
                    [sym("record"), sym("val"), [sym("i64->val"), [sym("or"), sym("hp0"), 5n]]],
                    [sym("head"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("mp0")], 40n]],
                    [sym("bnext"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("bucket0")], 0n]],
                    [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                    [sym("nsz"), sym("i64"), [sym("-"), [sym("tc-load"), sym("nursery-end")], sym("ns")]]
                  ],
                  [sym("store"), sym("i64"), sym("rp"), 0n, 12392n],
                  [sym("store"), sym("i64"), sym("rp"), 8n, 4n],
                  [sym("store"), sym("val"), sym("rp"), 16n, sym("v")],
                  [sym("store"), sym("val"), sym("rp"), 24n, [null]],
                  [sym("store"), sym("val"), sym("rp"), 32n, sym("bnext")],
                  [sym("store"), sym("val"), sym("rp"), 40n, sym("head")],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("mp0")],
                    24n,
                    [sym("shl"), [sym("+"), sym("count0"), 1n], 3n]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), [sym("-"), sym("mp0"), sym("ns")], sym("nsz")],
                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("mp0")], 40n, sym("record")],
                    [sym("call-void"), "rt_rem_slot", [sym("+"), sym("mp0"), 40n], [sym("val->i64"), sym("record")]]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), [sym("-"), sym("tp0"), sym("ns")], sym("nsz")],
                    [sym("store"), sym("val"), [sym("i64->ptr"), sym("bucket0")], 0n, sym("record")],
                    [sym("call-void"), "rt_rem_slot", sym("bucket0"), [sym("val->i64"), sym("record")]]
                  ],
                  [sym("ret"), sym("record"), 1n]
                ]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("record"), sym("val"), [sym("call"), "rt_w1d_alloc_nil_vec", 4n]],
            [
              sym("count"),
              sym("i64"),
              [
                sym("shr"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cache")], 5n]], 24n],
                3n
              ]
            ],
            [
              sym("cap"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("table")], 5n]], 8n]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("=="), sym("count"), sym("cap")], [sym("<"), sym("cap"), 16777216n]],
            [
              sym("let"),
              [
                [
                  sym("ncap"),
                  sym("i64"),
                  [sym("if"), [sym("<="), sym("cap"), 4194304n], [sym("shl"), sym("cap"), 2n], 16777216n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
                [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), 1n, [sym("shr"), sym("ncap"), 6n]]]
              ],
              [sym("set!"), sym("table"), [sym("call"), "rt_w1d_alloc_nil_vec", sym("ncap")]],
              [
                sym("call-void"),
                "rt_w1d_key_store",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("cache")], 5n], 16n],
                sym("table")
              ],
              [sym("call-void"), "rt_w1d_key_cache_reindex", sym("cache"), sym("table")]
            ],
            [sym("call-void"), "rt_w1d_key_cache_sync", sym("cache"), sym("table")]
          ],
          [
            sym("let*"),
            [
              [sym("mp"), sym("i64"), [sym("-"), [sym("val->i64"), sym("cache")], 5n]],
              [sym("p"), sym("i64"), [sym("-"), [sym("val->i64"), sym("record")], 5n]],
              [sym("head"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("mp")], 40n]]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("mp")],
              24n,
              [sym("shl"), [sym("+"), sym("count"), 1n], 3n]
            ],
            [sym("call-void"), "rt_w1d_key_store", [sym("+"), sym("p"), 16n], sym("v")],
            [sym("call-void"), "rt_w1d_key_store", [sym("+"), sym("p"), 40n], sym("head")],
            [sym("call-void"), "rt_w1d_key_store", [sym("+"), sym("mp"), 40n], sym("record")],
            [sym("call-void"), "rt_w1d_key_bucket_insert", sym("table"), sym("record")]
          ],
          [sym("ret"), sym("record"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_key_prepare_push",
      [[sym("v"), sym("val")], [sym("pending"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
        ],
        [sym("if"), [sym("=="), sym("tg"), 1n], [sym("tailcall"), "rt_b_cons", sym("v"), sym("pending")]],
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
              [sym("or"), [sym("=="), sym("sub"), 104n], [sym("=="), sym("sub"), 168n]],
              [sym("tailcall"), "rt_b_cons", sym("v"), sym("pending")]
            ]
          ]
        ],
        [sym("ret"), sym("pending")]
      ]
    ]
  ];
}

/**
 * Part 31 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_key_prepare`, verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart31(): unknown {
  return [[sym("routine"), "rt_w1d_key_prepare", [[sym("m"), sym("val")], [sym("cache"), sym("val")]], sym("->"), [sym("val")], [sym("let-mv"), [[sym("root"), sym("val")], [sym("fresh"), sym("i64")]], [sym("call"), "rt_w1d_key_cache_visit", sym("cache"), sym("m")], [sym("if"), [sym("=="), sym("fresh"), 0n], [sym("ret"), sym("root")]], [sym("let"), [
    [sym("pending"), sym("val"), [null]],
    [sym("cur"), sym("val"), sym("m")],
    [sym("has_cur"), sym("i64"), 1n],
    [sym("is_root"), sym("i64"), 1n]
  ], [
    sym("while"),
    [sym("or"), [sym("!="), sym("has_cur"), 0n], [sym("!="), [sym("val->i64"), sym("pending")], 7n]],
    [
      sym("if"),
      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
      [sym("call-void"), "rt_w1d_sb_charge", 1n]
    ],
    [
      sym("if"),
      [sym("=="), sym("has_cur"), 0n],
      [
        sym("let"),
        [
          [
            sym("top"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pending")], 1n]], 8n]
          ]
        ],
        [
          sym("set!"),
          sym("pending"),
          [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pending")], 1n]], 16n]
        ],
        [
          sym("if"),
          [sym("=="), [sym("val->i64"), sym("top")], 8n],
          [
            sym("let*"),
            [
              [
                sym("record"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pending")], 1n]], 8n]
              ],
              [
                sym("p1"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pending")], 1n]], 16n]
              ],
              [
                sym("raw"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("p1")], 1n]], 8n]
              ]
            ],
            [
              sym("set!"),
              sym("pending"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("p1")], 1n]], 16n]
            ],
            [
              sym("let*"),
              [
                [
                  sym("map_val"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("record")], 5n]], 16n]
                ],
                [
                  sym("n"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("map_val")], 5n]], 8n]
                ],
                [sym("sorted"), sym("val"), [sym("call"), "rt_w1d_sort_keys", sym("raw"), sym("n"), sym("cache")]]
              ],
              [
                sym("call-void"),
                "rt_w1d_key_store",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("record")], 5n], 24n],
                sym("sorted")
              ]
            ],
            [sym("continue")]
          ],
          [sym("progn"), [sym("set!"), sym("cur"), sym("top")], [sym("set!"), sym("has_cur"), 1n]]
        ]
      ]
    ],
    [sym("set!"), sym("has_cur"), 0n],
    [
      sym("let"),
      [[sym("memo"), sym("val"), sym("root")]],
      [
        sym("if"),
        [sym("=="), sym("is_root"), 0n],
        [
          sym("let-mv"),
          [[sym("record"), sym("val")], [sym("added"), sym("i64")]],
          [sym("call"), "rt_w1d_key_cache_visit", sym("cache"), sym("cur")],
          [sym("if"), [sym("=="), sym("added"), 0n], [sym("continue")]],
          [sym("set!"), sym("memo"), sym("record")]
        ],
        [sym("set!"), sym("is_root"), 0n]
      ],
      [
        sym("let*"),
        [
          [sym("cw"), sym("i64"), [sym("val->i64"), sym("cur")]],
          [sym("tg"), sym("i64"), [sym("and"), sym("cw"), 7n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("tg"), 1n],
          [
            sym("let*"),
            [
              [sym("a"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cw"), 1n]], 8n]],
              [sym("b"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("cw"), 1n]], 16n]],
              [sym("aw"), sym("i64"), [sym("val->i64"), sym("a")]],
              [sym("atg"), sym("i64"), [sym("and"), sym("aw"), 7n]],
              [sym("bw"), sym("i64"), [sym("val->i64"), sym("b")]],
              [sym("btg"), sym("i64"), [sym("and"), sym("bw"), 7n]],
              [sym("a_cont"), sym("i64"), 0n],
              [sym("b_cont"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("atg"), 1n],
              [sym("set!"), sym("a_cont"), 1n],
              [
                sym("if"),
                [sym("=="), sym("atg"), 5n],
                [
                  sym("let"),
                  [
                    [
                      sym("sub"),
                      sym("i64"),
                      [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("aw"), 5n]], 0n], 248n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("sub"), 104n], [sym("=="), sym("sub"), 168n]],
                    [sym("set!"), sym("a_cont"), 1n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("btg"), 1n],
              [sym("set!"), sym("b_cont"), 1n],
              [
                sym("if"),
                [sym("=="), sym("btg"), 5n],
                [
                  sym("let"),
                  [
                    [
                      sym("sub"),
                      sym("i64"),
                      [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("bw"), 5n]], 0n], 248n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("sub"), 104n], [sym("=="), sym("sub"), 168n]],
                    [sym("set!"), sym("b_cont"), 1n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("a_cont"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), sym("b_cont"), 0n],
                  [sym("set!"), sym("pending"), [sym("call"), "rt_b_cons", sym("b"), sym("pending")]]
                ],
                [sym("set!"), sym("cur"), sym("a")],
                [sym("set!"), sym("has_cur"), 1n]
              ],
              [
                sym("if"),
                [sym("!="), sym("b_cont"), 0n],
                [sym("progn"), [sym("set!"), sym("cur"), sym("b")], [sym("set!"), sym("has_cur"), 1n]]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cw"), 5n]], 0n], 248n],
              104n
            ],
            [
              sym("let"),
              [
                [sym("vnode"), sym("val"), sym("cur")],
                [sym("i"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("cw"), 5n]], 8n]]
              ],
              [
                sym("while"),
                [sym(">"), sym("i"), 0n],
                [sym("set!"), sym("i"), [sym("-"), sym("i"), 1n]],
                [
                  sym("let*"),
                  [
                    [
                      sym("item"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("vnode")], 5n]],
                        sym("i"),
                        8n,
                        16n
                      ]
                    ],
                    [sym("iw"), sym("i64"), [sym("val->i64"), sym("item")]],
                    [sym("itg"), sym("i64"), [sym("and"), sym("iw"), 7n]],
                    [sym("ic"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("itg"), 1n],
                    [sym("set!"), sym("ic"), 1n],
                    [
                      sym("if"),
                      [sym("=="), sym("itg"), 5n],
                      [
                        sym("let"),
                        [[sym("sub"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("iw"), 5n]], 0n], 248n]]],
                        [
                          sym("if"),
                          [sym("or"), [sym("=="), sym("sub"), 104n], [sym("=="), sym("sub"), 168n]],
                          [sym("set!"), sym("ic"), 1n]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("ic"), 0n],
                    [
                      sym("if"),
                      [sym("=="), sym("has_cur"), 0n],
                      [sym("progn"), [sym("set!"), sym("cur"), sym("item")], [sym("set!"), sym("has_cur"), 1n]],
                      [
                        sym("progn"),
                        [sym("set!"), sym("pending"), [sym("call"), "rt_b_cons", sym("cur"), sym("pending")]],
                        [sym("set!"), sym("cur"), sym("item")]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("raw"), sym("val"), [sym("call"), "rt_w1d_map_keys_raw", sym("cur")]],
                [sym("mcur"), sym("val"), sym("raw")],
                [sym("mval"), sym("val"), sym("cur")]
              ],
              [sym("set!"), sym("pending"), [sym("call"), "rt_b_cons", sym("raw"), sym("pending")]],
              [sym("set!"), sym("pending"), [sym("call"), "rt_b_cons", sym("memo"), sym("pending")]],
              [sym("set!"), sym("pending"), [sym("call"), "rt_b_cons", [sym("fix-word"), 8n], sym("pending")]],
              [
                sym("while"),
                [sym("!="), [sym("val->i64"), sym("mcur")], 7n],
                [
                  sym("let*"),
                  [
                    [
                      sym("k"),
                      sym("val"),
                      [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("mcur")], 1n]], 8n]
                    ],
                    [sym("value"), sym("val"), [sym("call"), "rt_b_map_get_raw", sym("mval"), sym("k")]]
                  ],
                  [
                    sym("set!"),
                    sym("pending"),
                    [sym("call"), "rt_w1d_key_prepare_push", sym("value"), sym("pending")]
                  ],
                  [sym("set!"), sym("pending"), [sym("call"), "rt_w1d_key_prepare_push", sym("k"), sym("pending")]],
                  [
                    sym("set!"),
                    sym("mcur"),
                    [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("mcur")], 1n]], 16n]
                  ]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ], [sym("ret"), sym("root")]]]]];
}

/**
 * Part 32 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_key_cmp` .. `rt_w1d_key_cmp_charge` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart32(): unknown {
  return [[sym("routine"), "rt_w1d_key_cmp", [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("initial"), sym("val")]], sym("->"), [sym("i64")], [sym("let"), [
    [sym("left"), sym("val"), sym("a")],
    [sym("right"), sym("val"), sym("b")],
    [sym("pending"), sym("val"), [null]],
    [sym("cache"), sym("val"), sym("initial")]
  ], [
    sym("while"),
    [sym("=="), 1n, 1n],
    [
      sym("if"),
      [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
      [sym("call-void"), "rt_w1d_sb_charge", 1n]
    ],
    [
      sym("if"),
      [sym("!="), [sym("val->i64"), sym("left")], [sym("val->i64"), sym("right")]],
      [
        sym("let"),
        [
          [sym("ra"), sym("i64"), [sym("call"), "rt_w1d_key_rank", sym("left")]],
          [sym("rb"), sym("i64"), [sym("call"), "rt_w1d_key_rank", sym("right")]]
        ],
        [sym("if"), [sym("<"), sym("ra"), sym("rb")], [sym("ret"), -1n]],
        [sym("if"), [sym(">"), sym("ra"), sym("rb")], [sym("ret"), 1n]],
        [
          sym("if"),
          [sym("=="), sym("ra"), 5n],
          [
            sym("let"),
            [
              [
                sym("lt"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("left")], 1n]], 16n]
              ],
              [
                sym("rt"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("right")], 1n]], 16n]
              ],
              [
                sym("lh"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("left")], 1n]], 8n]
              ],
              [
                sym("rh"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("right")], 1n]], 8n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("val->i64"), sym("lh")], [sym("val->i64"), sym("rh")]],
              [sym("progn"), [sym("set!"), sym("left"), sym("lt")], [sym("set!"), sym("right"), sym("rt")]],
              [
                sym("progn"),
                [
                  sym("set!"),
                  sym("pending"),
                  [sym("call"), "rt_w1d_key_cmp_push", sym("lt"), sym("rt"), 0n, sym("pending")]
                ],
                [sym("set!"), sym("left"), sym("lh")],
                [sym("set!"), sym("right"), sym("rh")]
              ]
            ],
            [sym("continue")]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("ra"), 6n], [sym("=="), sym("ra"), 7n]],
          [
            sym("let"),
            [
              [
                sym("la"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("ra"), 6n],
                  [sym("sar"), [sym("val->i64"), [sym("call"), "rt_b_vec_len", sym("left")]], 3n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("left")], 5n]], 8n]
                ]
              ],
              [
                sym("lb"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("ra"), 6n],
                  [sym("sar"), [sym("val->i64"), [sym("call"), "rt_b_vec_len", sym("right")]], 3n],
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("right")], 5n]], 8n]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("la"), sym("lb")], [sym("ret"), -1n]],
            [sym("if"), [sym(">"), sym("la"), sym("lb")], [sym("ret"), 1n]],
            [
              sym("if"),
              [sym(">"), sym("la"), 0n],
              [
                sym("if"),
                [sym("=="), sym("ra"), 6n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym(">"), sym("la"), 1n],
                    [
                      sym("set!"),
                      sym("pending"),
                      [sym("call"), "rt_w1d_key_cmp_push", sym("left"), sym("right"), 1n, sym("pending")]
                    ]
                  ],
                  [sym("set!"), sym("left"), [sym("call"), "rt_b_vec_ref", sym("left"), [sym("fix-word"), 0n]]],
                  [sym("set!"), sym("right"), [sym("call"), "rt_b_vec_ref", sym("right"), [sym("fix-word"), 0n]]],
                  [sym("continue")]
                ],
                [
                  sym("let"),
                  [[sym("ka"), sym("val"), [null]], [sym("kb"), sym("val"), [null]]],
                  [
                    sym("if"),
                    [sym("=="), sym("la"), 1n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("ka"), [sym("call"), "rt_w1d_map_keys_raw", sym("left")]],
                      [sym("set!"), sym("kb"), [sym("call"), "rt_w1d_map_keys_raw", sym("right")]]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("=="), [sym("val->i64"), sym("cache")], 7n],
                        [sym("set!"), sym("cache"), [sym("call"), "rt_w1d_key_cache_new"]]
                      ],
                      [
                        sym("let"),
                        [
                          [sym("a_record"), sym("val"), [sym("call"), "rt_w1d_key_prepare", sym("left"), sym("cache")]],
                          [sym("b_record"), sym("val"), [sym("call"), "rt_w1d_key_prepare", sym("right"), sym("cache")]]
                        ],
                        [
                          sym("set!"),
                          sym("ka"),
                          [
                            sym("load"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a_record")], 5n]],
                            24n
                          ]
                        ],
                        [
                          sym("set!"),
                          sym("kb"),
                          [
                            sym("load"),
                            sym("val"),
                            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b_record")], 5n]],
                            24n
                          ]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("maps"), sym("val"), [sym("call"), "rt_b_cons", sym("left"), sym("right")]]],
                    [
                      sym("set!"),
                      sym("pending"),
                      [sym("call"), "rt_w1d_key_cmp_map_push", sym("maps"), sym("ka"), sym("kb"), sym("pending")]
                    ]
                  ],
                  [sym("set!"), sym("left"), sym("ka")],
                  [sym("set!"), sym("right"), sym("kb")],
                  [sym("continue")]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("c"), sym("i64"), [sym("call"), "rt_w1d_key_cmp_atom", sym("left"), sym("right"), sym("ra")]]],
            [sym("if"), [sym("!="), sym("c"), 0n], [sym("ret"), sym("c")]]
          ]
        ]
      ]
    ],
    [sym("if"), [sym("=="), [sym("val->i64"), sym("pending")], 7n], [sym("ret"), 0n]],
    [
      sym("let*"),
      [
        [sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pending")], 1n]]],
        [sym("item"), sym("val"), [sym("load"), sym("val"), sym("p"), 8n]],
        [sym("ip"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("item")], 1n]]],
        [sym("pair"), sym("val"), [sym("load"), sym("val"), sym("ip"), 8n]],
        [sym("index"), sym("i64"), [sym("sar"), [sym("load"), sym("i64"), sym("ip"), 16n], 3n]],
        [sym("values_ptr"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pair")], 1n]]]
      ],
      [sym("set!"), sym("pending"), [sym("load"), sym("val"), sym("p"), 16n]],
      [
        sym("if"),
        [sym("<"), sym("index"), 0n],
        [
          sym("let*"),
          [
            [sym("maps"), sym("val"), [sym("load"), sym("val"), sym("values_ptr"), 8n]],
            [sym("keys"), sym("val"), [sym("load"), sym("val"), sym("values_ptr"), 16n]],
            [sym("kp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("keys")], 1n]]],
            [sym("ka"), sym("val"), [sym("load"), sym("val"), sym("kp"), 8n]],
            [sym("kb"), sym("val"), [sym("load"), sym("val"), sym("kp"), 16n]],
            [sym("ap"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("ka")], 1n]]],
            [sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("kb")], 1n]]],
            [sym("k_a"), sym("val"), [sym("load"), sym("val"), sym("ap"), 8n]],
            [sym("k_b"), sym("val"), [sym("load"), sym("val"), sym("bp"), 8n]],
            [sym("next_a"), sym("val"), [sym("load"), sym("val"), sym("ap"), 16n]],
            [sym("next_b"), sym("val"), [sym("load"), sym("val"), sym("bp"), 16n]]
          ],
          [
            sym("set!"),
            sym("left"),
            [
              sym("call"),
              "rt_b_map_get_raw",
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("maps")], 1n]], 8n],
              sym("k_a")
            ]
          ],
          [
            sym("set!"),
            sym("right"),
            [
              sym("call"),
              "rt_b_map_get_raw",
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("maps")], 1n]], 16n],
              sym("k_b")
            ]
          ],
          [
            sym("set!"),
            sym("pending"),
            [sym("call"), "rt_w1d_key_cmp_map_push", sym("maps"), sym("next_a"), sym("next_b"), sym("pending")]
          ]
        ],
        [
          sym("progn"),
          [sym("set!"), sym("left"), [sym("load"), sym("val"), sym("values_ptr"), 8n]],
          [sym("set!"), sym("right"), [sym("load"), sym("val"), sym("values_ptr"), 16n]],
          [
            sym("if"),
            [sym(">"), sym("index"), 0n],
            [
              sym("let"),
              [
                [
                  sym("n"),
                  sym("i64"),
                  [sym("sar"), [sym("val->i64"), [sym("call"), "rt_b_vec_len", sym("left")]], 3n]
                ],
                [sym("idx"), sym("val"), [sym("fix-word"), [sym("shl"), sym("index"), 3n]]]
              ],
              [
                sym("if"),
                [sym("<"), [sym("+"), sym("index"), 1n], sym("n")],
                [
                  sym("set!"),
                  sym("pending"),
                  [
                    sym("call"),
                    "rt_w1d_key_cmp_push",
                    sym("left"),
                    sym("right"),
                    [sym("+"), sym("index"), 1n],
                    sym("pending")
                  ]
                ]
              ],
              [sym("set!"), sym("left"), [sym("call"), "rt_b_vec_ref", sym("left"), sym("idx")]],
              [sym("set!"), sym("right"), [sym("call"), "rt_b_vec_ref", sym("right"), sym("idx")]]
            ]
          ]
        ]
      ]
    ]
  ], [sym("ret"), 0n]]], [
    sym("routine"),
    "rt_w1d_key_cmp_charge",
    [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("ra"), sym("i64")]],
    sym("->"),
    null,
    [sym("attrs"), sym("noguard")],
    [
      sym("let"),
      [
        [sym("wa"), sym("i64"), [sym("val->i64"), sym("a")]],
        [sym("wb"), sym("i64"), [sym("val->i64"), sym("b")]],
        [sym("sh"), sym("i64"), -1n],
        [sym("m"), sym("i64"), 0n]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), sym("ra"), 0n],
          [sym("=="), [sym("and"), sym("wa"), 7n], 6n],
          [sym("=="), [sym("and"), sym("wb"), 7n], 6n]
        ],
        [
          sym("let"),
          [
            [
              sym("na"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 6n]], 16n]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("na"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 6n]], 16n]],
            [sym("set!"), sym("m"), [sym("shl"), sym("na"), 2n]]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), sym("ra"), 8n],
        [
          sym("let"),
          [
            [
              sym("la"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 24n]
            ],
            [
              sym("lb"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 24n]
            ]
          ],
          [sym("set!"), sym("m"), [sym("if"), [sym("<"), sym("la"), sym("lb")], sym("la"), sym("lb")]]
        ]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("ra"), 9n], [sym("=="), sym("ra"), 11n]],
        [sym("set!"), sym("sh"), 3n]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("ra"), 12n], [sym("=="), sym("ra"), 13n]],
        [sym("set!"), sym("sh"), 2n]
      ],
      [sym("if"), [sym("=="), sym("ra"), 14n], [sym("set!"), sym("sh"), 0n]],
      [
        sym("if"),
        [sym(">="), sym("sh"), 0n],
        [
          sym("let"),
          [[sym("na"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wa"), 5n]], 8n]]],
          [
            sym("if"),
            [sym("=="), sym("na"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wb"), 5n]], 8n]],
            [sym("set!"), sym("m"), [sym("shl"), sym("na"), sym("sh")]]
          ]
        ]
      ],
      [
        sym("if"),
        [sym(">="), sym("m"), 64n],
        [sym("call-void"), "rt_w1d_sb_charge", [sym("shr"), sym("m"), 6n]]
      ],
      [sym("ret")]
    ]
  ]];
}

/**
 * Part 33 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_key_cmp_atom` .. `rt_w1d_alloc_nil_vec` (2 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart33(): unknown {
  return [[
    sym("routine"),
    "rt_w1d_key_cmp_atom",
    [[sym("a"), sym("val")], [sym("b"), sym("val")], [sym("ra"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [
      sym("if"),
      [
        sym("and"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("or"), [sym("=="), sym("ra"), 0n], [sym(">="), sym("ra"), 8n]]
      ],
      [sym("call-void"), "rt_w1d_key_cmp_charge", sym("a"), sym("b"), sym("ra")]
    ],
    [sym("if"), [sym("=="), sym("ra"), 0n], [sym("tailcall"), "rt_w1d_cmp_num", sym("a"), sym("b")]],
    [
      sym("if"),
      [sym("=="), sym("ra"), 1n],
      [
        sym("let"),
        [
          [
            sym("fa"),
            sym("f64"),
            [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]], 8n]
          ],
          [
            sym("fb"),
            sym("f64"),
            [sym("load"), sym("f64"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5n]], 8n]
          ]
        ],
        [sym("tailcall"), "rt_w1d_cmp_f64", sym("fa"), sym("fb")]
      ]
    ],
    [sym("if"), [sym("=="), sym("ra"), 2n], [sym("tailcall"), "rt_w1d_cmp_str", sym("a"), sym("b")]],
    [
      sym("if"),
      [sym("=="), sym("ra"), 3n],
      [
        sym("let"),
        [
          [
            sym("sa"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("a")]], 5n]
          ],
          [
            sym("sb"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("b")]], 5n]
          ]
        ],
        [sym("tailcall"), "rt_w1d_cmp_str", sym("sa"), sym("sb")]
      ]
    ],
    [sym("if"), [sym("=="), sym("ra"), 4n], [sym("ret"), 0n]],
    [
      sym("if"),
      [sym("=="), sym("ra"), 8n],
      [
        sym("let*"),
        [
          [sym("oa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]]],
          [sym("ob"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5n]]],
          [sym("sa"), sym("val"), [sym("load"), sym("val"), sym("oa"), 8n]],
          [sym("sb"), sym("val"), [sym("load"), sym("val"), sym("ob"), 8n]]
        ],
        [
          sym("tailcall"),
          "rt_w1d_cmp_bytes",
          [
            sym("+"),
            [sym("-"), [sym("val->i64"), sym("sa")], 2n],
            [sym("+"), 16n, [sym("load"), sym("i64"), sym("oa"), 16n]]
          ],
          [sym("load"), sym("i64"), sym("oa"), 24n],
          [
            sym("+"),
            [sym("-"), [sym("val->i64"), sym("sb")], 2n],
            [sym("+"), 16n, [sym("load"), sym("i64"), sym("ob"), 16n]]
          ],
          [sym("load"), sym("i64"), sym("ob"), 24n]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("ra"), 9n],
      [
        sym("let*"),
        [
          [sym("oa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]]],
          [sym("ob"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5n]]],
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), sym("oa"), 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), sym("ob"), 8n]]
        ],
        [sym("if"), [sym("<"), sym("la"), sym("lb")], [sym("ret"), -1n]],
        [sym("if"), [sym(">"), sym("la"), sym("lb")], [sym("ret"), 1n]],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("la")],
            [
              sym("let"),
              [
                [sym("va"), sym("i64"), [sym("loadx"), sym("i64"), sym("oa"), sym("i"), 8n, 16n]],
                [sym("vb"), sym("i64"), [sym("loadx"), sym("i64"), sym("ob"), sym("i"), 8n, 16n]]
              ],
              [sym("if"), [sym("<"), sym("va"), sym("vb")], [sym("ret"), -1n]],
              [sym("if"), [sym(">"), sym("va"), sym("vb")], [sym("ret"), 1n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("ra"), 11n],
      [
        sym("let*"),
        [
          [sym("oa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]]],
          [sym("ob"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5n]]],
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), sym("oa"), 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), sym("ob"), 8n]]
        ],
        [sym("if"), [sym("<"), sym("la"), sym("lb")], [sym("ret"), -1n]],
        [sym("if"), [sym(">"), sym("la"), sym("lb")], [sym("ret"), 1n]],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("la")],
            [
              sym("let*"),
              [
                [sym("fa"), sym("f64"), [sym("loadx"), sym("f64"), sym("oa"), sym("i"), 8n, 16n]],
                [sym("fb"), sym("f64"), [sym("loadx"), sym("f64"), sym("ob"), sym("i"), 8n, 16n]],
                [sym("cf"), sym("i64"), [sym("call"), "rt_w1d_cmp_f64", sym("fa"), sym("fb")]]
              ],
              [sym("if"), [sym("!="), sym("cf"), 0n], [sym("ret"), sym("cf")]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("ra"), 12n],
      [
        sym("let*"),
        [
          [sym("oa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]]],
          [sym("ob"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5n]]],
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), sym("oa"), 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), sym("ob"), 8n]]
        ],
        [sym("if"), [sym("<"), sym("la"), sym("lb")], [sym("ret"), -1n]],
        [sym("if"), [sym(">"), sym("la"), sym("lb")], [sym("ret"), 1n]],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("la")],
            [
              sym("let*"),
              [
                [sym("fa"), sym("f64"), [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("oa"), sym("i"), 4n, 16n]]],
                [sym("fb"), sym("f64"), [sym("f32->f64"), [sym("loadx"), sym("f32"), sym("ob"), sym("i"), 4n, 16n]]],
                [sym("cf"), sym("i64"), [sym("call"), "rt_w1d_cmp_f64", sym("fa"), sym("fb")]]
              ],
              [sym("if"), [sym("!="), sym("cf"), 0n], [sym("ret"), sym("cf")]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("ra"), 13n],
      [
        sym("let*"),
        [
          [sym("oa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]]],
          [sym("ob"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5n]]],
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), sym("oa"), 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), sym("ob"), 8n]]
        ],
        [sym("if"), [sym("<"), sym("la"), sym("lb")], [sym("ret"), -1n]],
        [sym("if"), [sym(">"), sym("la"), sym("lb")], [sym("ret"), 1n]],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("la")],
            [
              sym("let"),
              [
                [
                  sym("va"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("oa"), sym("i"), 4n, 16n]]
                ],
                [
                  sym("vb"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("loadx"), sym("i32"), sym("ob"), sym("i"), 4n, 16n]]
                ]
              ],
              [sym("if"), [sym("<"), sym("va"), sym("vb")], [sym("ret"), -1n]],
              [sym("if"), [sym(">"), sym("va"), sym("vb")], [sym("ret"), 1n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("ra"), 14n],
      [
        sym("let*"),
        [
          [sym("oa"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("a")], 5n]]],
          [sym("ob"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("b")], 5n]]],
          [sym("la"), sym("i64"), [sym("load"), sym("i64"), sym("oa"), 8n]],
          [sym("lb"), sym("i64"), [sym("load"), sym("i64"), sym("ob"), 8n]]
        ],
        [sym("if"), [sym("<"), sym("la"), sym("lb")], [sym("ret"), -1n]],
        [sym("if"), [sym(">"), sym("la"), sym("lb")], [sym("ret"), 1n]],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("la")],
            [
              sym("let"),
              [
                [
                  sym("va"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("oa"), sym("i"), 1n, 16n]]
                ],
                [
                  sym("vb"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("loadx"), sym("i8"), sym("ob"), sym("i"), 1n, 16n]]
                ]
              ],
              [sym("if"), [sym("<"), sym("va"), sym("vb")], [sym("ret"), -1n]],
              [sym("if"), [sym(">"), sym("va"), sym("vb")], [sym("ret"), 1n]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("let*"),
      [
        [sym("sa"), sym("val"), [sym("call"), "rt_b_str", sym("a")]],
        [sym("sb"), sym("val"), [sym("call"), "rt_b_str", sym("b")]]
      ],
      [sym("tailcall"), "rt_w1d_cmp_str", sym("sa"), sym("sb")]
    ]
  ], [
    sym("routine"),
    "rt_w1d_alloc_nil_vec",
    [[sym("n"), sym("i64")]],
    sym("->"),
    [sym("val")],
    [
      sym("let*"),
      [
        [sym("totb"), sym("i64"), [sym("+"), 16n, [sym("*"), sym("n"), 8n]]],
        [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
        [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
        [sym("i"), sym("i64"), 0n]
      ],
      [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 104n]],
      [sym("store"), sym("i64"), sym("pp"), 8n, sym("n")],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("n")],
        [sym("storex"), sym("val"), sym("pp"), sym("i"), 8n, 16n, [null]],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ],
      [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
    ]
  ]];
}

/** Part 34a of the Group B HAMT map routine bundle: `rt_w1d_hnode_fill_keys`, `rt_w1d_sort_keys_vec`, `rt_w1d_sort_keys`. */
// local
function xaAirRtW1dHamtPart34a(): unknown {
  return [[
    sym("routine"),
    "rt_w1d_hnode_fill_keys",
    [[sym("hn"), sym("val")], [sym("dst"), sym("val")], [sym("idx"), sym("i64")]],
    sym("->"),
    [sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("let*"),
      [
        [sym("hp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]]],
        [
          sym("ns"),
          sym("i64"),
          [sym("shr"), [sym("-"), [sym("shr"), [sym("load"), sym("i64"), sym("hp"), 0n], 8n], 16n], 3n]
        ],
        [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]]],
        [sym("lim"), sym("i64"), [sym("load"), sym("i64"), sym("dp"), 8n]],
        [sym("pos"), sym("i64"), sym("idx")],
        [sym("i"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("<"), sym("i"), sym("ns")],
        [
          sym("let*"),
          [
            [sym("el"), sym("val"), [sym("loadx"), sym("val"), sym("hp"), sym("i"), 8n, 16n]],
            [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
            [
              sym("if"),
              [sym("<"), sym("pos"), sym("lim")],
              [
                sym("progn"),
                [
                  sym("storex"),
                  sym("val"),
                  sym("dp"),
                  sym("pos"),
                  8n,
                  16n,
                  [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]
                ],
                [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
              ]
            ],
            [
              sym("set!"),
              sym("pos"),
              [sym("call"), "rt_w1d_hnode_fill_keys", sym("el"), sym("dst"), sym("pos")]
            ]
          ]
        ],
        [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
      ],
      [sym("ret"), sym("pos")]
    ]
  ], [sym("routine"), "rt_w1d_sort_keys_vec", [
    [sym("v0"), sym("val")],
    [sym("v1"), sym("val")],
    [sym("n"), sym("i64")],
    [sym("cache"), sym("val")]
  ], sym("->"), [sym("val")], [
    sym("let"),
    [
      [sym("src"), sym("val"), sym("v0")],
      [sym("dst"), sym("val"), sym("v1")],
      [sym("width"), sym("i64"), 1n],
      [sym("is_sb"), sym("b1"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n]]
    ],
    [
      sym("while"),
      [sym("<"), sym("width"), sym("n")],
      [
        sym("let"),
        [[sym("lo"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("lo"), sym("n")],
          [
            sym("let*"),
            [
              [sym("mid"), sym("i64"), [sym("+"), sym("lo"), sym("width")]],
              [sym("hi"), sym("i64"), [sym("+"), sym("mid"), sym("width")]]
            ],
            [sym("if"), [sym(">"), sym("mid"), sym("n")], [sym("set!"), sym("mid"), sym("n")]],
            [sym("if"), [sym(">"), sym("hi"), sym("n")], [sym("set!"), sym("hi"), sym("n")]],
            [sym("if"), sym("is_sb"), [sym("call-void"), "rt_w1d_sb_charge", [sym("-"), sym("hi"), sym("lo")]]],
            [
              sym("let"),
              [
                [sym("il"), sym("i64"), sym("lo")],
                [sym("ir"), sym("i64"), sym("mid")],
                [sym("ok"), sym("i64"), sym("lo")]
              ],
              [
                sym("while"),
                [sym("and"), [sym("<"), sym("il"), sym("mid")], [sym("<"), sym("ir"), sym("hi")]],
                [
                  sym("let*"),
                  [
                    [
                      sym("el"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("src")], 5n]],
                        sym("il"),
                        8n,
                        16n
                      ]
                    ],
                    [
                      sym("er"),
                      sym("val"),
                      [
                        sym("loadx"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("src")], 5n]],
                        sym("ir"),
                        8n,
                        16n
                      ]
                    ],
                    [sym("wl"), sym("i64"), [sym("val->i64"), sym("el")]],
                    [sym("wr"), sym("i64"), [sym("val->i64"), sym("er")]],
                    [sym("c"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    sym("is_sb"),
                    [sym("set!"), sym("c"), [sym("call"), "rt_w1d_key_cmp", sym("el"), sym("er"), sym("cache")]],
                    [
                      sym("if"),
                      [sym("=="), [sym("and"), [sym("or"), sym("wl"), sym("wr")], 7n], 0n],
                      [sym("set!"), sym("c"), [sym("if"), [sym("<="), sym("wl"), sym("wr")], 0n, 1n]],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym("=="), [sym("and"), sym("wl"), 7n], 2n],
                          [sym("=="), [sym("and"), sym("wr"), 7n], 2n]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("wl"), sym("wr")],
                          [
                            sym("set!"),
                            sym("c"),
                            [
                              sym("call"),
                              "rt_w1d_cmp_bytes",
                              [sym("+"), sym("wl"), 14n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wl")], 6n],
                              [sym("+"), sym("wr"), 14n],
                              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wr")], 6n]
                            ]
                          ]
                        ],
                        [sym("set!"), sym("c"), [sym("call"), "rt_w1d_key_cmp", sym("el"), sym("er"), sym("cache")]]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("<="), sym("c"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("storex"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]],
                        sym("ok"),
                        8n,
                        16n,
                        sym("el")
                      ],
                      [sym("set!"), sym("il"), [sym("+"), sym("il"), 1n]]
                    ],
                    [
                      sym("progn"),
                      [
                        sym("storex"),
                        sym("val"),
                        [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]],
                        sym("ok"),
                        8n,
                        16n,
                        sym("er")
                      ],
                      [sym("set!"), sym("ir"), [sym("+"), sym("ir"), 1n]]
                    ]
                  ],
                  [sym("set!"), sym("ok"), [sym("+"), sym("ok"), 1n]]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("src")], 5n]]],
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("dst")], 5n]]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("il"), sym("mid")],
                  [
                    sym("storex"),
                    sym("val"),
                    sym("dp"),
                    sym("ok"),
                    8n,
                    16n,
                    [sym("loadx"), sym("val"), sym("sp"), sym("il"), 8n, 16n]
                  ],
                  [sym("set!"), sym("il"), [sym("+"), sym("il"), 1n]],
                  [sym("set!"), sym("ok"), [sym("+"), sym("ok"), 1n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("ir"), sym("hi")],
                  [
                    sym("storex"),
                    sym("val"),
                    sym("dp"),
                    sym("ok"),
                    8n,
                    16n,
                    [sym("loadx"), sym("val"), sym("sp"), sym("ir"), 8n, 16n]
                  ],
                  [sym("set!"), sym("ir"), [sym("+"), sym("ir"), 1n]],
                  [sym("set!"), sym("ok"), [sym("+"), sym("ok"), 1n]]
                ]
              ]
            ],
            [sym("set!"), sym("lo"), [sym("+"), sym("lo"), [sym("shl"), sym("width"), 1n]]]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("tmp"), sym("val"), sym("src")]],
        [sym("set!"), sym("src"), sym("dst")],
        [sym("set!"), sym("dst"), sym("tmp")]
      ],
      [sym("set!"), sym("width"), [sym("shl"), sym("width"), 1n]]
    ],
    [
      sym("let*"),
      [
        [sym("totc"), sym("i64"), [sym("+"), [sym("shl"), sym("n"), 4n], [sym("shl"), sym("n"), 3n]]],
        [sym("cur"), sym("i64"), [sym("hp-get")]],
        [sym("nxt"), sym("i64"), [sym("+"), sym("cur"), sym("totc")]]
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
              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("src")], 5n]]],
              [sym("out"), sym("val"), [null]],
              [sym("p"), sym("i64"), sym("cur")],
              [sym("j"), sym("i64"), [sym("-"), sym("n"), 1n]]
            ],
            [
              sym("while"),
              [sym(">="), sym("j"), 0n],
              [
                sym("let"),
                [[sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]],
                [sym("store"), sym("i64"), sym("cp"), 0n, 6152n],
                [sym("store"), sym("val"), sym("cp"), 8n, [sym("loadx"), sym("val"), sym("sp"), sym("j"), 8n, 16n]],
                [sym("store"), sym("val"), sym("cp"), 16n, sym("out")],
                [sym("set!"), sym("out"), [sym("i64->val"), [sym("or"), sym("p"), 1n]]],
                [sym("set!"), sym("p"), [sym("+"), sym("p"), 24n]],
                [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]]
              ]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("out"), sym("val"), [null]], [sym("j"), sym("i64"), [sym("-"), sym("n"), 1n]]],
        [
          sym("while"),
          [sym(">="), sym("j"), 0n],
          [
            sym("set!"),
            sym("out"),
            [
              sym("call"),
              "rt_b_cons",
              [
                sym("loadx"),
                sym("val"),
                [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("src")], 5n]],
                sym("j"),
                8n,
                16n
              ],
              sym("out")
            ]
          ],
          [sym("set!"), sym("j"), [sym("-"), sym("j"), 1n]]
        ],
        [sym("ret"), sym("out")]
      ]
    ]
  ]], [
    sym("routine"),
    "rt_w1d_sort_keys",
    [[sym("ks"), sym("val")], [sym("n"), sym("i64")], [sym("cache"), sym("val")]],
    sym("->"),
    [sym("val")],
    [sym("if"), [sym("<="), sym("n"), 1n], [sym("ret"), sym("ks")]],
    [
      sym("let*"),
      [
        [sym("v0"), sym("val"), [sym("call"), "rt_w1d_alloc_nil_vec", sym("n")]],
        [sym("v1"), sym("val"), [sym("call"), "rt_w1d_alloc_nil_vec", sym("n")]],
        [sym("cur"), sym("val"), sym("ks")],
        [sym("idx"), sym("i64"), 0n]
      ],
      [
        sym("while"),
        [sym("<"), sym("idx"), sym("n")],
        [
          sym("let"),
          [
            [
              sym("k"),
              sym("val"),
              [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 8n]
            ]
          ],
          [
            sym("storex"),
            sym("val"),
            [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v0")], 5n]],
            sym("idx"),
            8n,
            16n,
            sym("k")
          ],
          [
            sym("set!"),
            sym("cur"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]], 16n]
          ],
          [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]]
        ]
      ],
      [sym("tailcall"), "rt_w1d_sort_keys_vec", sym("v0"), sym("v1"), sym("n"), sym("cache")]
    ]
  ]];
}

/**
 * Part 34 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_hnode_keys` .. `rt_w1d_hnode_merge_into` (6 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart34(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hnode_keys",
      [[sym("hn"), sym("val")], [sym("acc"), sym("val")]],
      sym("->"),
      [sym("val")],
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
          [sym("cur"), sym("val"), sym("acc")],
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
                sym("let"),
                [[sym("k"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1n]], 8n]]],
                [sym("set!"), sym("cur"), [sym("call"), "rt_b_cons", sym("k"), sym("cur")]]
              ],
              [sym("set!"), sym("cur"), [sym("call"), "rt_w1d_hnode_keys", sym("el"), sym("cur")]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("cur")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_map_keys_raw",
      [[sym("m"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [
            sym("root"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 16n]
          ]
        ],
        [sym("if"), [sym("=="), [sym("val->i64"), sym("root")], 7n], [sym("ret"), [null]]],
        [sym("tailcall"), "rt_w1d_hnode_keys", sym("root"), [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_b_map_keys",
      [[sym("m"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("m")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_not_map"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], -5n], 6312n],
          [sym("progn"), [sym("call-void"), "rt_err_not_map"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 3n]]],
          [sym("if"), [sym("<="), sym("cnt"), 1n], [sym("tailcall"), "rt_w1d_map_keys_raw", sym("m")]],
          [
            sym("let*"),
            [
              [sym("v0"), sym("val"), [sym("call"), "rt_w1d_alloc_nil_vec", sym("cnt")]],
              [sym("v1"), sym("val"), [sym("call"), "rt_w1d_alloc_nil_vec", sym("cnt")]],
              [
                sym("root"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("m")], 5n]], 16n]
              ],
              [sym("_n"), sym("i64"), [sym("call"), "rt_w1d_hnode_fill_keys", sym("root"), sym("v0"), 0n]]
            ],
            [sym("tailcall"), "rt_w1d_sort_keys_vec", sym("v0"), sym("v1"), sym("cnt"), [null]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_b_map_new",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("ptr")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("!="), [sym("and"), sym("argc"), 1n], 0n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_msg_map_odd"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let"),
        [
          [sym("av"), sym("i64"), [sym("ptr->i64"), sym("argv")]],
          [sym("acc"), sym("val"), [sym("call"), "rt_b_make_map"]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("argc")],
          [
            sym("let"),
            [
              [sym("k"), sym("val"), [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], sym("i"), 8n, 0n]],
              [
                sym("v"),
                sym("val"),
                [sym("loadx"), sym("val"), [sym("i64->ptr"), sym("av")], [sym("+"), sym("i"), 1n], 8n, 0n]
              ]
            ],
            [sym("set!"), sym("acc"), [sym("call"), "rt_fbip_map_put", sym("acc"), sym("k"), sym("v")]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 2n]]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_map_from_pairs",
      [[sym("pairs"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [[sym("cur"), sym("val"), sym("pairs")], [sym("acc"), sym("val"), [sym("call"), "rt_b_make_map"]]],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("let*"),
            [
              [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]]],
              [sym("pr"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
              [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
              [sym("pw"), sym("i64"), [sym("val->i64"), sym("pr")]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("pw"), 7n], 1n],
              [sym("progn"), [sym("call-void"), "rt_err_pair"], [sym("ret"), [null]]]
            ],
            [
              sym("let"),
              [
                [sym("pk"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("pw"), 1n]], 8n]],
                [
                  sym("pv"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("pw"), 1n]], 16n]
                ]
              ],
              [sym("set!"), sym("acc"), [sym("call"), "rt_fbip_map_put", sym("acc"), sym("pk"), sym("pv")]],
              [sym("set!"), sym("cur"), sym("tl")]
            ]
          ]
        ],
        [sym("ret"), sym("acc")]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_hnode_merge_into",
      [[sym("hn"), sym("val")], [sym("m"), sym("val")]],
      sym("->"),
      [sym("val")],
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
          [sym("acc"), sym("val"), sym("m")],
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
              [sym("=="), [sym("and"), sym("ew"), 4n], 0n],
              [
                sym("let"),
                [
                  [sym("pk"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 7n]],
                  [sym("pv"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("ew")], 15n]]
                ],
                [sym("set!"), sym("acc"), [sym("call"), "rt_fbip_map_put", sym("acc"), sym("pk"), sym("pv")]]
              ],
              [sym("set!"), sym("acc"), [sym("call"), "rt_w1d_hnode_merge_into", sym("el"), sym("acc")]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("acc")]
      ]
    ]
  ];
}

/**
 * Part 35 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_b_map_merge` .. `rt_map_get_str_range` (3 routines), verbatim in template order.
 */
// local
function xaAirRtW1dHamtPart35(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_map_merge",
      [[sym("m1"), sym("val")], [sym("m2"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("w1"), sym("i64"), [sym("val->i64"), sym("m1")]],
          [sym("w2"), sym("i64"), [sym("val->i64"), sym("m2")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w1"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_not_map"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w1")], -5n], 6312n],
          [sym("progn"), [sym("call-void"), "rt_err_not_map"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("w2"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_not_map"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w2")], -5n], 6312n],
          [sym("progn"), [sym("call-void"), "rt_err_not_map"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("r1"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("w1")], 11n]]],
          [sym("if"), [sym("=="), [sym("val->i64"), sym("r1")], 7n], [sym("ret"), sym("m2")]],
          [
            sym("let"),
            [
              [
                sym("r2"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m2")]], 11n]
              ]
            ],
            [sym("if"), [sym("=="), [sym("val->i64"), sym("r2")], 7n], [sym("ret"), sym("m1")]],
            [
              sym("let*"),
              [
                [
                  sym("cnt1"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("val->i64"), sym("m1")]], 3n]
                ],
                [sym("acc"), sym("val"), [sym("call"), "rt_w1d_map_alloc", sym("cnt1"), sym("r1")]],
                [
                  sym("r2b"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("val->i64"), sym("m2")]], 11n]
                ]
              ],
              [sym("tailcall"), "rt_w1d_hnode_merge_into", sym("r2b"), sym("acc")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w1d_slice_eq_range",
      [[sym("sl"), sym("val")], [sym("b2"), sym("i64")], [sym("len2"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("sw"), sym("i64"), [sym("val->i64"), sym("sl")]]],
        [sym("if"), [sym("!="), [sym("and"), sym("sw"), 7n], 5n], [sym("ret"), 0n]],
        [
          sym("let"),
          [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("sw"), 5n]]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("sp"), 0n], 248n], 200n],
            [sym("ret"), 0n]
          ],
          [sym("if"), [sym("!="), [sym("load"), sym("i64"), sym("sp"), 24n], sym("len2")], [sym("ret"), 0n]],
          [
            sym("let*"),
            [
              [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]],
              [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]],
              [
                sym("b1"),
                sym("i64"),
                [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], 16n], sym("off")]
              ]
            ],
            [sym("if"), [sym("=="), sym("b1"), sym("b2")], [sym("ret"), 1n]],
            [sym("tailcall"), "rt_w1d_eq_bytes_raw", sym("b1"), sym("len2"), sym("b2"), sym("len2")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_map_get_str_range",
      [[sym("m"), sym("val")], [sym("s"), sym("val")], [sym("i"), sym("val")], [sym("j"), sym("val")]],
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
            [sym("base"), sym("i64"), 0n],
            [sym("slen"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), sym("ts"), 2n],
            [
              sym("let"),
              [[sym("os"), sym("i64"), [sym("-"), sym("ws"), 2n]]],
              [sym("set!"), sym("slen"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("os")], 8n]],
              [sym("set!"), sym("base"), [sym("+"), sym("os"), 16n]]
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
                  [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("sp"), 8n]],
                  [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("sp"), 16n]]
                ],
                [sym("set!"), sym("slen"), [sym("load"), sym("i64"), sym("sp"), 24n]],
                [
                  sym("set!"),
                  sym("base"),
                  [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], 16n], sym("off")]
                ]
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
          [
            sym("let"),
            [[sym("wm"), sym("i64"), [sym("val->i64"), sym("m")]]],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("wm"), 7n], 5n],
              [sym("tailcall"), "rt_w1d_err_not_map_val"]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("wm"), 5n]], 0n], 248n],
                168n
              ],
              [sym("tailcall"), "rt_w1d_err_not_map_val"]
            ],
            [
              sym("let"),
              [
                [
                  sym("cur"),
                  sym("val"),
                  [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("wm"), 5n]], 16n]
                ]
              ],
              [sym("if"), [sym("=="), [sym("val->i64"), sym("cur")], 7n], [sym("ret"), [null]]],
              [
                sym("let*"),
                [
                  [sym("rptr"), sym("i64"), [sym("+"), sym("base"), sym("si")]],
                  [sym("rlen"), sym("i64"), [sym("-"), sym("sj"), sym("si")]],
                  [sym("h"), sym("i64"), [sym("call"), "rt_w1d_hash_bytes", sym("rptr"), sym("rlen")]]
                ],
                [sym("call-void"), "rt_w1d_sb_fuel_chk"],
                [
                  sym("while"),
                  [sym("=="), 1n, 1n],
                  [
                    sym("let*"),
                    [
                      [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 5n]]],
                      [sym("bm"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("shr"), sym("bm"), 32n], 0n],
                      [
                        sym("let*"),
                        [
                          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 0n]],
                          [sym("ns"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]],
                          [sym("idx"), sym("i64"), 0n]
                        ],
                        [
                          sym("while"),
                          [sym("<"), sym("idx"), sym("ns")],
                          [
                            sym("let*"),
                            [
                              [sym("pr"), sym("val"), [sym("loadx"), sym("val"), sym("cp"), sym("idx"), 8n, 16n]],
                              [
                                sym("pk"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]], 8n]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("!="), [sym("call"), "rt_w1d_slice_eq_range", sym("pk"), sym("rptr"), sym("rlen")], 0n],
                              [
                                sym("ret"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("pr")], 1n]], 16n]
                              ]
                            ]
                          ],
                          [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]]
                        ],
                        [sym("ret"), [null]]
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
                      [sym("if"), [sym("=="), [sym("and"), sym("bm"), sym("bit")], 0n], [sym("ret"), [null]]],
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
                            sym("let"),
                            [[sym("pk"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1n]], 8n]]],
                            [
                              sym("if"),
                              [sym("!="), [sym("call"), "rt_w1d_slice_eq_range", sym("pk"), sym("rptr"), sym("rlen")], 0n],
                              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ew"), 1n]], 16n]],
                              [sym("ret"), [null]]
                            ]
                          ]
                        ],
                        [sym("set!"), sym("cur"), sym("el")],
                        [sym("set!"), sym("h"), [sym("shr"), sym("h"), 5n]]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), [null]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Part 36 of the Group B HAMT map routine bundle assembled by xa-air-rt-w1d-map-routines:
 * `rt_w1d_hnode_fold` and `rt_b_map_fold` (unordered zero-allocation HAMT traversal).
 */
// local
function xaAirRtW1dHamtPart36(): unknown {
  return [
    [
      sym("routine"),
      "rt_w1d_hnode_fold",
      [[sym("hn"), sym("val")], [sym("fn"), sym("val")], [sym("acc"), sym("val")]],
      sym("->"),
      [sym("val")],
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
          [sym("cur"), sym("val"), sym("acc")],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
          [sym("call-void"), "rt_w1d_sb_charge", [sym("+"), sym("ns"), 1n]]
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
                  [sym("k"), sym("val"), [sym("load"), sym("val"), sym("pp"), 8n]],
                  [sym("v"), sym("val"), [sym("load"), sym("val"), sym("pp"), 16n]]
                ],
                [sym("set!"), sym("cur"), [sym("call-clo"), sym("fn"), sym("cur"), sym("k"), sym("v")]]
              ],
              [sym("set!"), sym("cur"), [sym("call"), "rt_w1d_hnode_fold", sym("el"), sym("fn"), sym("cur")]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("cur")]
      ]
    ],
    [
      sym("routine"),
      "rt_b_map_fold",
      [[sym("fn"), sym("val")], [sym("init"), sym("val")], [sym("m"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("!="), [sym("and"), [sym("val->i64"), sym("fn")], 7n], 4n],
        [sym("progn"), [sym("call-void"), "rt_err_notfn"], [sym("ret"), [null]]]
      ],
      [
        sym("let"),
        [[sym("wm"), sym("i64"), [sym("val->i64"), sym("m")]]],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wm"), 7n], 5n],
          [sym("progn"), [sym("call-void"), "rt_err_not_map"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [[sym("mp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("wm"), 5n]]]],
          [
            sym("if"),
            [sym("!="), [sym("and"), [sym("load"), sym("i64"), sym("mp"), 0n], 248n], 168n],
            [sym("progn"), [sym("call-void"), "rt_err_not_map"], [sym("ret"), [null]]]
          ],
          [
            sym("let"),
            [[sym("root"), sym("val"), [sym("load"), sym("val"), sym("mp"), 16n]]],
            [sym("if"), [sym("=="), [sym("val->i64"), sym("root")], 7n], [sym("ret"), sym("init")]],
            [sym("tailcall"), "rt_w1d_hnode_fold", sym("root"), sym("fn"), sym("init")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Returns Wave 1 Data persistent 32-way HAMT map routines, structural hashing,
 * FBIP in-place map updates, and total-order key sorting/range-lookup primitives.
 */
export function xaAirRtW1dMapRoutines(): unknown {
  return xaAirRtW1dConcat(
    [
      xaAirRtW1dHamtARoutines(),
      xaAirRtW1dHamtPart17(),
      xaAirRtW1dHamtPart18(),
      xaAirRtW1dHamtPart19(),
      xaAirRtW1dHamtPart20(),
      xaAirRtW1dHamtPart21(),
      xaAirRtW1dHamtPart22(),
      xaAirRtW1dHamtPart23(),
      xaAirRtW1dHamtPart24(),
      [xaAirRtW1dFbipHnodePutCollForm(), xaAirRtW1dFbipHnodePutForm()],
      xaAirRtW1dHamtPart25a(),
      xaAirRtW1dHamtPart25b(),
      xaAirRtW1dHamtPart25c(),
      xaAirRtW1dHamtPart25(),
      xaAirRtW1dHamtPart26a(),
      xaAirRtW1dHamtPart26(),
      xaAirRtW1dHamtPart27(),
      xaAirRtW1dHamtPart28(),
      [xaAirRtW1dCmpBytesRoutine(), xaAirRtW1dEqBytesRawRoutine()],
      xaAirRtW1dHamtPart29(),
      xaAirRtW1dHamtPart30(),
      xaAirRtW1dHamtPart31(),
      xaAirRtW1dHamtPart32(),
      xaAirRtW1dHamtPart33(),
      xaAirRtW1dHamtPart34a(),
      xaAirRtW1dHamtPart34(),
      xaAirRtW1dHamtPart35(),
      xaAirRtW1dHamtPart36()
    ]
  );
}

