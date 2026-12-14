// [Alien pure view (ts) | 28 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Part 1 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_spin_lock .. rt_w2p_tc_lock_clr (4 routines). */
// local
function xaAirRtW2pLockPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_spin_lock",
      [[sym("lock_ptr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("lp"), sym("ptr"), [sym("i64->ptr"), sym("lock_ptr")]]],
        [sym("if"), [sym("=="), [sym("xchg"), sym("i64"), sym("lp"), 0n, 1n], 0n], [sym("ret")]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [sym("while"), [sym("!="), [sym("load-acq"), sym("i64"), sym("lp"), 0n], 0n], [sym("spin-hint")]],
          [sym("if"), [sym("=="), [sym("xchg"), sym("i64"), sym("lp"), 0n, 1n], 0n], [sym("ret")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_spin_unlock",
      [[sym("lock_ptr"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lock_ptr")], 0n, 0n]
    ],
    [
      sym("routine"),
      "rt_w2p_tc_lock_set",
      [[sym("bit"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 432n]]]],
        [
          sym("store"),
          sym("i64"),
          sym("lp"),
          0n,
          [sym("or"), [sym("load"), sym("i64"), sym("lp"), 0n], sym("bit")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_tc_lock_clr",
      [[sym("bit"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 432n]]]],
        [
          sym("store"),
          sym("i64"),
          sym("lp"),
          0n,
          [sym("and"), [sym("load"), sym("i64"), sym("lp"), 0n], [sym("xor"), -1n, sym("bit")]]
        ]
      ]
    ]
  ];
}

/** Part 2 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_perm_alloc_try .. rt_perm_alloc (2 routines). */
// local
function xaAirRtW2pLockPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_perm_alloc_try",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("u>"), sym("nbytes"), 536870912n], [sym("ret"), 0n]],
      [
        sym("let*"),
        [
          [
            sym("sz"),
            sym("i64"),
            [sym("if"), [sym("<="), sym("nbytes"), 0n], 8n, [sym("and"), [sym("+"), sym("nbytes"), 7n], -8n]]
          ],
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("sb"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("sb"), 2n], [sym("u<="), sym("sz"), 4096n]],
          [
            sym("let"),
            [
              [
                sym("tp"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69936n]], 0n]
              ],
              [
                sym("te"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69944n]], 0n]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("u<="), sym("tp"), sym("te")],
                [sym("u<="), sym("sz"), [sym("-"), sym("te"), sym("tp")]]
              ],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("tc"), 69936n]],
                  0n,
                  [sym("+"), sym("tp"), sym("sz")]
                ],
                [sym("ret"), sym("tp")]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("laddr"), sym("i64"), [sym("sym-addr"), "rt_perm_lock"]],
                [sym("lp"), sym("ptr"), [sym("i64->ptr"), sym("laddr")]],
                [sym("tlp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432n]]]
              ],
              [
                sym("if"),
                [sym("!="), [sym("xchg"), sym("i64"), sym("lp"), 0n, 1n], 0n],
                [sym("call-void"), "rt_spin_lock", sym("laddr")]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("tlp"),
                0n,
                [sym("or"), [sym("load"), sym("i64"), sym("tlp"), 0n], 1n]
              ],
              [
                sym("let*"),
                [
                  [sym("pp_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_ptr"]]],
                  [sym("pe_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_end"]]],
                  [sym("p"), sym("i64"), [sym("load"), sym("i64"), sym("pp_addr"), 0n]],
                  [sym("pend"), sym("i64"), [sym("load"), sym("i64"), sym("pe_addr"), 0n]]
                ],
                [
                  sym("if"),
                  [sym("u>"), [sym("+"), sym("p"), 32768n], sym("pend")],
                  [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 8388608n, 3n, 34n, -1n, 0n]]],
                    [
                      sym("if"),
                      [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
                      [
                        sym("progn"),
                        [
                          sym("store"),
                          sym("i64"),
                          sym("tlp"),
                          0n,
                          [sym("and"), [sym("load"), sym("i64"), sym("tlp"), 0n], -2n]
                        ],
                        [sym("store-rel"), sym("i64"), sym("lp"), 0n, 0n],
                        [sym("ret"), 0n]
                      ]
                    ],
                    [
                      sym("impl"),
                      [
                        sym("static"),
                        [sym("set!"), sym("p"), sym("m")],
                        [sym("set!"), sym("pend"), [sym("+"), sym("m"), 8388608n]],
                        [sym("store"), sym("i64"), sym("pe_addr"), 0n, sym("pend")]
                      ],
                      [
                        sym("portable"),
                        [
                          sym("let"),
                          [[sym("hp_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_chunk_head"]]]],
                          [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("m")],
                            0n,
                            [sym("load"), sym("i64"), sym("hp_addr"), 0n]
                          ],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, 8388608n],
                          [sym("store"), sym("i64"), sym("hp_addr"), 0n, sym("m")]
                        ],
                        [sym("set!"), sym("p"), [sym("+"), sym("m"), 16n]],
                        [sym("set!"), sym("pend"), [sym("+"), sym("m"), 8388608n]],
                        [sym("store"), sym("i64"), sym("pe_addr"), 0n, sym("pend")]
                      ]
                    ]
                  ]
                ],
                [sym("store"), sym("i64"), sym("pp_addr"), 0n, [sym("+"), sym("p"), 32768n]],
                [
                  sym("store"),
                  sym("i64"),
                  sym("tlp"),
                  0n,
                  [sym("and"), [sym("load"), sym("i64"), sym("tlp"), 0n], -2n]
                ],
                [sym("store-rel"), sym("i64"), sym("lp"), 0n, 0n],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("tc"), 69936n]],
                  0n,
                  [sym("+"), sym("p"), sym("sz")]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("tc"), 69944n]],
                  0n,
                  [sym("+"), sym("p"), 32768n]
                ],
                [sym("ret"), sym("p")]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("sb"), 2n],
          [
            sym("let*"),
            [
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
                [sym("u>"), sym("used"), sym("mlft")],
                [sym("u>"), sym("sz"), [sym("-"), sym("mlft"), sym("used")]]
              ],
              [sym("progn"), [sym("call-void"), "rt_sandbox_mem_err"], [sym("ret"), 0n]]
            ],
            [
              sym("let*"),
              [
                [sym("nrem"), sym("i64"), [sym("-"), [sym("-"), sym("mlft"), sym("used")], sym("sz")]],
                [
                  sym("orig_hl"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 368n]], 0n]
                ],
                [
                  sym("avail"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("u>="), sym("orig_hl"), sym("cur_hp")],
                    [sym("-"), sym("orig_hl"), sym("cur_hp")],
                    0n
                  ]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 336n]], 0n, sym("nrem")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 408n]], 0n, sym("cur_hp")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 416n]], 0n, sym("cur_hp")],
              [
                sym("hl-set"),
                [
                  sym("if"),
                  [sym("u<"), sym("nrem"), sym("avail")],
                  [sym("+"), sym("cur_hp"), sym("nrem")],
                  sym("orig_hl")
                ]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("laddr"), sym("i64"), [sym("sym-addr"), "rt_perm_lock"]],
            [sym("lp"), sym("ptr"), [sym("i64->ptr"), sym("laddr")]],
            [sym("tlp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tc"), 432n]]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("xchg"), sym("i64"), sym("lp"), 0n, 1n], 0n],
            [sym("call-void"), "rt_spin_lock", sym("laddr")]
          ],
          [
            sym("store"),
            sym("i64"),
            sym("tlp"),
            0n,
            [sym("or"), [sym("load"), sym("i64"), sym("tlp"), 0n], 1n]
          ],
          [
            sym("let*"),
            [
              [sym("pp_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_ptr"]]],
              [sym("pe_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_end"]]],
              [sym("p"), sym("i64"), [sym("load"), sym("i64"), sym("pp_addr"), 0n]],
              [sym("pend"), sym("i64"), [sym("load"), sym("i64"), sym("pe_addr"), 0n]]
            ],
            [
              sym("if"),
              [sym("u>"), [sym("+"), sym("p"), sym("sz")], sym("pend")],
              [
                sym("let*"),
                [
                  [sym("need"), sym("i64"), [sym("+"), sym("sz"), 16n]],
                  [
                    sym("chunk"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("u<"), sym("need"), 8388608n],
                      8388608n,
                      [sym("and"), [sym("+"), sym("need"), 4095n], -4096n]
                    ]
                  ],
                  [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("chunk"), 3n, 34n, -1n, 0n]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i64"),
                      sym("tlp"),
                      0n,
                      [sym("and"), [sym("load"), sym("i64"), sym("tlp"), 0n], -2n]
                    ],
                    [sym("store-rel"), sym("i64"), sym("lp"), 0n, 0n],
                    [sym("ret"), 0n]
                  ]
                ],
                [
                  sym("impl"),
                  [
                    sym("static"),
                    [sym("set!"), sym("p"), sym("m")],
                    [sym("set!"), sym("pend"), [sym("+"), sym("m"), sym("chunk")]],
                    [sym("store"), sym("i64"), sym("pe_addr"), 0n, sym("pend")]
                  ],
                  [
                    sym("portable"),
                    [
                      sym("let"),
                      [[sym("hp_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_chunk_head"]]]],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("m")],
                        0n,
                        [sym("load"), sym("i64"), sym("hp_addr"), 0n]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, sym("chunk")],
                      [sym("store"), sym("i64"), sym("hp_addr"), 0n, sym("m")]
                    ],
                    [sym("set!"), sym("p"), [sym("+"), sym("m"), 16n]],
                    [sym("set!"), sym("pend"), [sym("+"), sym("m"), sym("chunk")]],
                    [sym("store"), sym("i64"), sym("pe_addr"), 0n, sym("pend")]
                  ]
                ]
              ]
            ],
            [sym("store"), sym("i64"), sym("pp_addr"), 0n, [sym("+"), sym("p"), sym("sz")]],
            [
              sym("store"),
              sym("i64"),
              sym("tlp"),
              0n,
              [sym("and"), [sym("load"), sym("i64"), sym("tlp"), 0n], -2n]
            ],
            [sym("store-rel"), sym("i64"), sym("lp"), 0n, 0n],
            [sym("ret"), sym("p")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_perm_alloc",
      [[sym("nbytes"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), sym("nbytes"), 536870912n],
        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
      ],
      [
        sym("let"),
        [[sym("p"), sym("i64"), [sym("call"), "rt_perm_alloc_try", sym("nbytes")]]],
        [
          sym("if"),
          [sym("=="), sym("p"), 0n],
          [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]
        ],
        [sym("ret"), sym("p")]
      ]
    ]
  ];
}

/** Part 3 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_alloc_local_id .. rt_w2p_perm_alloc_sym (8 routines). */
// local
function xaAirRtW2pLockPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_alloc_local_id",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("ap"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_next_local_id"]]]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let*"),
            [
              [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("ap"), 0n]],
              [sym("base"), sym("i64"), [sym("if"), [sym("<"), sym("cur"), 2n], 2n, sym("cur")]],
              [sym("nxt"), sym("i64"), [sym("+"), sym("base"), 1n]]
            ],
            [
              sym("let-mv"),
              [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), sym("ap"), 0n, sym("cur"), sym("nxt")],
              [sym("if"), sym("ok"), [sym("ret"), sym("base")]]
            ]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_semi_sz",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("s"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_semi_size"]], 0n]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("<="), sym("s"), 0n], 33554432n, sym("s")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sym_find_range",
      [
        [sym("cur_in"), sym("i64")],
        [sym("stop"), sym("i64")],
        [sym("src_bytes"), sym("i64")],
        [sym("slen"), sym("i64")],
        [sym("h"), sym("i64")],
        [sym("downcase_src"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("m80"), sym("i64"), -9187201950435737472n],
          [sym("c3f"), sym("i64"), 4557430888798830399n],
          [sym("c25"), sym("i64"), 2676586395008836901n],
          [sym("cur"), sym("i64"), sym("cur_in")]
        ],
        [
          sym("while"),
          [sym("and"), [sym("!="), sym("cur"), 0n], [sym("!="), sym("cur"), sym("stop")]],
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
                  [
                    [sym("sb"), sym("i64"), [sym("+"), sym("no"), 16n]],
                    [sym("k"), sym("i64"), 0n],
                    [sym("ok"), sym("i64"), 1n]
                  ],
                  [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("k"), 8n], sym("slen")],
                    [
                      sym("let"),
                      [
                        [
                          sym("q1"),
                          sym("i64"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("src_bytes"), sym("k")]], 0n]
                        ],
                        [
                          sym("q2"),
                          sym("i64"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sb"), sym("k")]], 0n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("q1"), sym("q2")],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("!="), sym("downcase_src"), 0n],
                            [sym("=="), [sym("and"), sym("q1"), sym("m80")], 0n]
                          ],
                          [
                            sym("let"),
                            [
                              [
                                sym("up"),
                                sym("i64"),
                                [
                                  sym("and"),
                                  [sym("xor"), [sym("+"), sym("q1"), sym("c3f")], [sym("+"), sym("q1"), sym("c25")]],
                                  sym("m80")
                                ]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("!="), [sym("or"), sym("q1"), [sym("shr"), sym("up"), 2n]], sym("q2")],
                              [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("downcase_src"), 0n],
                            [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]],
                            [sym("break")]
                          ]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("ok"), 0n],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), sym("slen")],
                      [
                        sym("let"),
                        [
                          [
                            sym("c1"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("src_bytes")], sym("k")]]
                          ],
                          [
                            sym("c2"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("sb")], sym("k")]]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("c1"), sym("c2")],
                          [
                            sym("if"),
                            [
                              sym("or"),
                              [sym("=="), sym("downcase_src"), 0n],
                              [sym("u>="), [sym("-"), sym("c1"), 65n], 26n],
                              [sym("!="), [sym("+"), sym("c1"), 32n], sym("c2")]
                            ],
                            [sym("progn"), [sym("set!"), sym("ok"), 0n], [sym("break")]]
                          ]
                        ],
                        [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("ok"), 0n],
                    [sym("ret"), [sym("i64->val"), [sym("or"), sym("cur"), 3n]]]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
        ],
        [sym("ret"), [null]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sym_find_bucket",
      [
        [sym("bkt"), sym("i64")],
        [sym("src_bytes"), sym("i64")],
        [sym("slen"), sym("i64")],
        [sym("h"), sym("i64")],
        [sym("downcase_src"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("bkts"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
          ],
          [
            sym("cur"),
            sym("i64"),
            [
              sym("load-acq"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("bkts"), [sym("shl"), sym("bkt"), 3n]]],
              0n
            ]
          ]
        ],
        [
          sym("tailcall"),
          "rt_w2p_sym_find_range",
          sym("cur"),
          0n,
          sym("src_bytes"),
          sym("slen"),
          sym("h"),
          sym("downcase_src")
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_copy_lower",
      [[sym("dst"), sym("i64")], [sym("buf"), sym("i64")], [sym("slen"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("m80"), sym("i64"), -9187201950435737472n],
          [sym("c3f"), sym("i64"), 4557430888798830399n],
          [sym("c25"), sym("i64"), 2676586395008836901n],
          [sym("j"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<="), [sym("+"), sym("j"), 8n], sym("slen")],
          [
            sym("let"),
            [
              [
                sym("w"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("buf"), sym("j")]], 0n]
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
                  [sym("i64->ptr"), [sym("+"), sym("dst"), sym("j")]],
                  0n,
                  [sym("or"), sym("w"), [sym("shr"), sym("up"), 2n]]
                ]
              ],
              [
                sym("let"),
                [[sym("e8"), sym("i64"), [sym("+"), sym("j"), 8n]], [sym("k"), sym("i64"), sym("j")]],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("e8")],
                  [
                    sym("let"),
                    [
                      [
                        sym("c"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("k")]]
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
                      [sym("i64->ptr"), sym("dst")],
                      sym("k"),
                      [sym("trunc"), sym("i8"), sym("c")]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("j"), [sym("+"), sym("j"), 8n]]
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
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("buf")], sym("j")]]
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
              [sym("i64->ptr"), sym("dst")],
              sym("j"),
              [sym("trunc"), sym("i8"), sym("c")]
            ],
            [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_perm_sym_str_ptr",
      [[sym("buf"), sym("i64")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("stot"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("slen")], 8n], -8n]],
          [sym("sp"), sym("i64"), [sym("call"), "rt_perm_alloc", sym("stot")]],
          [sym("spp"), sym("ptr"), [sym("i64->ptr"), sym("sp")]]
        ],
        [sym("if"), [sym("=="), sym("sp"), 0n], [sym("ret"), 0n]],
        [sym("store"), sym("i64"), sym("spp"), 0n, [sym("or"), [sym("shl"), sym("stot"), 8n], 16n]],
        [sym("store"), sym("i64"), sym("spp"), 8n, sym("slen")],
        [sym("call-void"), "rt_w2p_copy_lower", [sym("+"), sym("sp"), 16n], sym("buf"), sym("slen")],
        [
          sym("store"),
          sym("i8"),
          [sym("i64->ptr"), [sym("+"), sym("sp"), 16n]],
          sym("slen"),
          [sym("trunc"), sym("i8"), 0n]
        ],
        [sym("ret"), sym("sp")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_perm_sym_str",
      [[sym("s"), sym("val")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("os3"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]]],
        [sym("tailcall"), "rt_w2p_perm_sym_str_ptr", [sym("+"), sym("os3"), 16n], sym("slen")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_perm_alloc_sym",
      [[sym("tot"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u<="), sym("tot"), 64n],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [
              sym("sb"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("sb"), 2n],
            [
              sym("let*"),
              [
                [
                  sym("tp"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69936n]], 0n]
                ],
                [
                  sym("te"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69944n]], 0n]
                ],
                [sym("ap"), sym("i64"), [sym("and"), [sym("+"), sym("tp"), 63n], -64n]]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("u>="), sym("ap"), sym("tp")],
                  [sym("u<="), [sym("+"), sym("ap"), 64n], sym("te")]
                ],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 69936n]],
                    0n,
                    [sym("+"), sym("ap"), 64n]
                  ],
                  [sym("ret"), sym("ap")]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("tailcall"), "rt_perm_alloc", sym("tot")]
    ]
  ];
}

/** Part 4 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_intern_buf_miss (1 routine). */
// local
function xaAirRtW2pLockPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_intern_buf_miss",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")], [sym("bkt"), sym("i64")], [sym("h"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
          0n
        ],
        [
          sym("let*"),
          [
            [
              sym("bkts"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
            ],
            [sym("slot_a"), sym("i64"), [sym("+"), sym("bkts"), [sym("shl"), sym("bkt"), 3n]]],
            [sym("head0"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0n]]
          ],
          [
            sym("if"),
            [sym("!="), sym("head0"), 0n],
            [
              sym("let"),
              [
                [
                  sym("found"),
                  sym("val"),
                  [sym("call"), "rt_w2p_sym_find_range", sym("head0"), 0n, sym("buf"), sym("n"), sym("h"), 1n]
                ]
              ],
              [sym("if"), [sym("!="), [sym("val->i64"), sym("found")], 7n], [sym("ret"), sym("found")]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("stot"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("n")], 8n], -8n]],
              [sym("np"), sym("i64"), [sym("call"), "rt_w2p_perm_alloc_sym", [sym("+"), 32n, sym("stot")]]]
            ],
            [sym("if"), [sym("=="), sym("np"), 0n], [sym("ret"), [null]]],
            [
              sym("let"),
              [[sym("sp"), sym("i64"), [sym("+"), sym("np"), 32n]]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("sp")],
                0n,
                [sym("or"), [sym("shl"), sym("stot"), 8n], 16n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 8n, sym("n")],
              [sym("call-void"), "rt_w2p_copy_lower", [sym("+"), sym("sp"), 16n], sym("buf"), sym("n")],
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("sp"), 16n]],
                sym("n"),
                [sym("trunc"), sym("i8"), 0n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("np")], 0n, 8216n],
              [
                sym("store"),
                sym("val"),
                [sym("i64->ptr"), sym("np")],
                8n,
                [sym("i64->val"), [sym("or"), sym("sp"), 2n]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("np")], 16n, sym("h")],
              [
                sym("let"),
                [[sym("head"), sym("i64"), sym("head0")], [sym("checked"), sym("i64"), sym("head0")]],
                [
                  sym("while"),
                  [sym("=="), 1n, 1n],
                  [
                    sym("if"),
                    [sym("!="), sym("head"), sym("checked")],
                    [
                      sym("let"),
                      [
                        [
                          sym("f2"),
                          sym("val"),
                          [
                            sym("call"),
                            "rt_w2p_sym_find_range",
                            sym("head"),
                            sym("checked"),
                            sym("buf"),
                            sym("n"),
                            sym("h"),
                            1n
                          ]
                        ]
                      ],
                      [sym("if"), [sym("!="), [sym("val->i64"), sym("f2")], 7n], [sym("ret"), sym("f2")]],
                      [sym("set!"), sym("checked"), sym("head")]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("np")], 24n, sym("head")],
                  [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0n, sym("head"), sym("np")],
                    [sym("if"), sym("ok"), [sym("ret"), [sym("i64->val"), [sym("or"), sym("np"), 3n]]]],
                    [sym("set!"), sym("head"), sym("old")]
                  ]
                ]
              ],
              [sym("ret"), [null]]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym(">"), [sym("tc-load"), sym("arena-depth")], 0n],
        [
          sym("let*"),
          [
            [sym("stot"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("n")], 8n], -8n]],
            [sym("np"), sym("i64"), [sym("call"), "rt_w2p_perm_alloc_sym", [sym("+"), 32n, sym("stot")]]]
          ],
          [sym("if"), [sym("=="), sym("np"), 0n], [sym("ret"), [null]]],
          [
            sym("let*"),
            [
              [sym("sp"), sym("i64"), [sym("+"), sym("np"), 32n]],
              [sym("spp"), sym("ptr"), [sym("i64->ptr"), sym("sp")]],
              [sym("npp"), sym("ptr"), [sym("i64->ptr"), sym("np")]],
              [
                sym("bkts"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
              ],
              [sym("slot_a"), sym("i64"), [sym("+"), sym("bkts"), [sym("shl"), sym("bkt"), 3n]]],
              [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0n]]
            ],
            [sym("store"), sym("i64"), sym("spp"), 0n, [sym("or"), [sym("shl"), sym("stot"), 8n], 16n]],
            [sym("store"), sym("i64"), sym("spp"), 8n, sym("n")],
            [sym("call-void"), "rt_w2p_copy_lower", [sym("+"), sym("sp"), 16n], sym("buf"), sym("n")],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), [sym("+"), sym("sp"), 16n]],
              sym("n"),
              [sym("trunc"), sym("i8"), 0n]
            ],
            [sym("store"), sym("i64"), sym("npp"), 0n, 8216n],
            [sym("store"), sym("val"), sym("npp"), 8n, [sym("i64->val"), [sym("or"), sym("sp"), 2n]]],
            [sym("store"), sym("i64"), sym("npp"), 16n, sym("h")],
            [sym("store"), sym("i64"), sym("npp"), 24n, sym("head")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0n, sym("np")],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("np"), 3n]]]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("nm"), sym("val"), [sym("data"), "rt_d_empty"]]],
        [
          sym("if"),
          [sym(">"), sym("n"), 0n],
          [
            sym("if"),
            [sym("<="), sym("n"), 512n],
            [
              sym("let"),
              [[sym("tmp_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]]],
              [sym("call-void"), "rt_w2p_copy_lower", sym("tmp_i"), sym("buf"), sym("n")],
              [sym("set!"), sym("nm"), [sym("call"), "rt_str_alloc", sym("n")]],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), [sym("-"), [sym("val->i64"), sym("nm")], 2n], 16n]],
                [sym("i64->ptr"), sym("tmp_i")],
                sym("n")
              ]
            ],
            [
              sym("progn"),
              [
                sym("let"),
                [
                  [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                  [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
                  [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
                  [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [
                      sym("and"),
                      [sym("!="), sym("ns"), 0n],
                      [sym("u>="), sym("buf"), sym("ns")],
                      [sym("u<"), sym("buf"), sym("ne")]
                    ],
                    [
                      sym("and"),
                      [sym("!="), sym("os"), 0n],
                      [sym("u>="), sym("buf"), sym("os")],
                      [sym("u<"), sym("buf"), sym("oe")]
                    ]
                  ],
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_intern_heap"]]
                ]
              ],
              [sym("set!"), sym("nm"), [sym("call"), "rt_str_alloc", sym("n")]],
              [
                sym("call-void"),
                "rt_w2p_copy_lower",
                [sym("+"), [sym("-"), [sym("val->i64"), sym("nm")], 2n], 16n],
                sym("buf"),
                sym("n")
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("p"), sym("i64"), [sym("call"), "rt_alloc", 32n]],
            [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
            [
              sym("slot_a"),
              sym("i64"),
              [
                sym("+"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n],
                [sym("shl"), sym("bkt"), 3n]
              ]
            ],
            [sym("head"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0n]]
          ],
          [sym("store"), sym("i64"), sym("pp"), 0n, 8216n],
          [sym("store"), sym("val"), sym("pp"), 8n, sym("nm")],
          [sym("store"), sym("i64"), sym("pp"), 16n, sym("h")],
          [sym("store"), sym("i64"), sym("pp"), 24n, sym("head")],
          [sym("call-void"), "rt_rem_slot", [sym("+"), sym("p"), 8n], [sym("val->i64"), sym("nm")]],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("slot_a")], 0n, sym("p")],
          [sym("call-void"), "rt_w2p_sym_young", sym("bkt")],
          [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 3n]]]
        ]
      ]
    ]
  ];
}

/** Part 5 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enter_multicore (1 routine). */
// local
function xaAirRtW2pLockPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_enter_multicore",
      null,
      sym("->"),
      null,
      [
        sym("if"),
        [
          sym("!="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
          0n
        ],
        [sym("ret")]
      ],
      [
        sym("let"),
        [
          [sym("slk"), sym("i64"), [sym("sym-addr"), "rt_sym_lock"]],
          [sym("sb_mc"), sym("i64"), [sym("call"), "rt_w2s_freeze_enter"]]
        ],
        [sym("call-void"), "rt_spin_lock", sym("slk")],
        [sym("call-void"), "rt_w2p_tc_lock_set", 2n],
        [
          sym("if"),
          [
            sym("!="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n],
            0n
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2p_tc_lock_clr", 2n],
            [sym("call-void"), "rt_spin_unlock", sym("slk")],
            [sym("tailcall"), "rt_w2s_freeze_leave", sym("sb_mc"), 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("tc-load"), sym("weak-sym-dirty")], 0n],
            [sym("=="), [sym("tc-load"), sym("weak-sym-head")], 0n]
          ],
          [
            sym("progn"),
            [
              sym("let"),
              [
                [
                  sym("bkts0"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
                ],
                [sym("poff"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("poff"), 131072n],
                [
                  sym("let"),
                  [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bkts0"), sym("poff")]]]],
                  [sym("store"), sym("i64"), sym("p"), 0n, [sym("load"), sym("i64"), sym("p"), 0n]]
                ],
                [sym("set!"), sym("poff"), [sym("+"), sym("poff"), 4096n]]
              ]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n, 1n],
            [sym("call-void"), "rt_w2p_tc_lock_clr", 2n],
            [sym("call-void"), "rt_spin_unlock", sym("slk")],
            [sym("tailcall"), "rt_w2s_freeze_leave", sym("sb_mc"), [sym("call"), "rt_w2s_freeze_chain_gc"]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("bkts"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
            ],
            [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
            [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
            [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
            [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
            [sym("need_gc"), sym("i64"), 0n],
            [sym("bkt"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("bkt"), 16384n],
            [
              sym("let*"),
              [
                [sym("pa"), sym("i64"), [sym("+"), sym("bkts"), [sym("shl"), sym("bkt"), 3n]]],
                [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0n]]
              ],
              [
                sym("while"),
                [sym("!="), sym("cur"), 0n],
                [
                  sym("let*"),
                  [
                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]],
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]],
                    [
                      sym("in_n"),
                      sym("b1"),
                      [
                        sym("and"),
                        [sym("!="), sym("ns"), 0n],
                        [sym("u>="), sym("cur"), sym("ns")],
                        [sym("u<"), sym("cur"), sym("ne")]
                      ]
                    ],
                    [
                      sym("in_o"),
                      sym("b1"),
                      [
                        sym("and"),
                        [sym("!="), sym("os"), 0n],
                        [sym("u>="), sym("cur"), sym("os")],
                        [sym("u<"), sym("cur"), sym("oe")]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), sym("in_n"), sym("in_o")],
                    [
                      sym("let*"),
                      [
                        [sym("nv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
                        [sym("fnv"), sym("i64"), [sym("call"), "rt_w1s_freeze_val", sym("nv")]],
                        [sym("np"), sym("i64"), [sym("call"), "rt_perm_alloc", 32n]],
                        [sym("npp"), sym("ptr"), [sym("i64->ptr"), sym("np")]]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("np"), 0n],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), sym("npp"), 0n, 8216n],
                          [sym("store"), sym("i64"), sym("npp"), 8n, sym("fnv")],
                          [sym("store"), sym("i64"), sym("npp"), 16n, sym("h")],
                          [sym("store"), sym("i64"), sym("npp"), 24n, sym("nxt")],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pa")], 0n, sym("np")],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, [sym("or"), sym("np"), 1n]],
                          [sym("set!"), sym("pa"), [sym("+"), sym("np"), 24n]],
                          [sym("set!"), sym("need_gc"), 1n]
                        ],
                        [sym("set!"), sym("pa"), [sym("+"), sym("cur"), 24n]]
                      ]
                    ],
                    [
                      sym("let*"),
                      [
                        [sym("nv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
                        [sym("fnv"), sym("i64"), [sym("call"), "rt_w1s_freeze_val", sym("nv")]]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("fnv"), sym("nv")],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("fnv")],
                          [sym("set!"), sym("need_gc"), 1n]
                        ]
                      ],
                      [sym("set!"), sym("pa"), [sym("+"), sym("cur"), 24n]]
                    ]
                  ],
                  [sym("set!"), sym("cur"), sym("nxt")]
                ]
              ]
            ],
            [sym("set!"), sym("bkt"), [sym("+"), sym("bkt"), 1n]]
          ],
          [
            sym("let"),
            [[sym("wcur"), sym("i64"), [sym("tc-load"), sym("weak-sym-head")]]],
            [
              sym("while"),
              [sym("!="), sym("wcur"), 0n],
              [
                sym("let*"),
                [
                  [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wcur")], 24n]],
                  [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wcur")], 16n]],
                  [sym("wbkt"), sym("i64"), [sym("and"), sym("h"), 16383n]],
                  [
                    sym("in_n"),
                    sym("b1"),
                    [
                      sym("and"),
                      [sym("!="), sym("ns"), 0n],
                      [sym("u>="), sym("wcur"), sym("ns")],
                      [sym("u<"), sym("wcur"), sym("ne")]
                    ]
                  ],
                  [
                    sym("in_o"),
                    sym("b1"),
                    [
                      sym("and"),
                      [sym("!="), sym("os"), 0n],
                      [sym("u>="), sym("wcur"), sym("os")],
                      [sym("u<"), sym("wcur"), sym("oe")]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), sym("in_n"), sym("in_o")],
                  [
                    sym("let*"),
                    [
                      [sym("nv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wcur")], 8n]],
                      [sym("fnv"), sym("i64"), [sym("call"), "rt_w1s_freeze_val", sym("nv")]],
                      [sym("np"), sym("i64"), [sym("call"), "rt_perm_alloc", 32n]],
                      [sym("npp"), sym("ptr"), [sym("i64->ptr"), sym("np")]],
                      [
                        sym("head"),
                        sym("i64"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("bkts")], sym("wbkt"), 8n, 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("np"), 0n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), sym("npp"), 0n, 8216n],
                        [sym("store"), sym("i64"), sym("npp"), 8n, sym("fnv")],
                        [sym("store"), sym("i64"), sym("npp"), 16n, sym("h")],
                        [sym("store"), sym("i64"), sym("npp"), 24n, sym("head")],
                        [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("bkts")], sym("wbkt"), 8n, 0n, sym("np")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wcur")], 0n, [sym("or"), sym("np"), 1n]],
                        [sym("set!"), sym("need_gc"), 1n]
                      ]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("nv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wcur")], 8n]],
                      [sym("fnv"), sym("i64"), [sym("call"), "rt_w1s_freeze_val", sym("nv")]],
                      [
                        sym("head"),
                        sym("i64"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("bkts")], sym("wbkt"), 8n, 0n]
                      ]
                    ],
                    [sym("if"), [sym("!="), sym("fnv"), sym("nv")], [sym("set!"), sym("need_gc"), 1n]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wcur")], 8n, sym("fnv")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("wcur")], 24n, sym("head")],
                    [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("bkts")], sym("wbkt"), 8n, 0n, sym("wcur")]
                  ]
                ],
                [sym("set!"), sym("wcur"), sym("nxt")]
              ]
            ],
            [sym("tc-store"), sym("weak-sym-head"), 0n],
            [sym("call-void"), "rt_w2p_sym_young_clear"]
          ],
          [
            sym("let"),
            [[sym("poff"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("poff"), 131072n],
              [
                sym("let"),
                [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bkts"), sym("poff")]]]],
                [sym("store"), sym("i64"), sym("p"), 0n, [sym("load"), sym("i64"), sym("p"), 0n]]
              ],
              [sym("set!"), sym("poff"), [sym("+"), sym("poff"), 4096n]]
            ]
          ],
          [
            sym("let"),
            [[sym("tc_mc"), sym("i64"), [sym("tc-load"), sym("base")]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc_mc"), 73712n]], 0n, -1n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc_mc"), 73720n]], 0n, -1n]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n, 1n],
          [sym("call-void"), "rt_w2p_tc_lock_clr", 2n],
          [sym("call-void"), "rt_spin_unlock", sym("slk")],
          [
            sym("let"),
            [[sym("gc_mc"), sym("i64"), [sym("or"), [sym("call"), "rt_w2s_freeze_chain_roots"], sym("need_gc")]]],
            [
              sym("if"),
              [sym("!="), sym("gc_mc"), 0n],
              [sym("progn"), [sym("tc-store"), sym("is-major"), 1n], [sym("call-void"), "rt_gc_entry"]]
            ],
            [sym("tailcall"), "rt_w2s_freeze_leave", sym("sb_mc"), sym("gc_mc")]
          ]
        ]
      ]
    ]
  ];
}

/** Part 6 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_alloc_thread_tc .. rt_w2p_dead_push (2 routines). */
// local
function xaAirRtW2pLockPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_alloc_thread_tc",
      [
        [sym("local_id"), sym("i64")],
        [sym("kind"), sym("i64")],
        [sym("nursery_sz"), sym("i64")],
        [sym("stack_guard"), sym("i64")],
        [sym("cap_base"), sym("i64")],
        [sym("cap_bump"), sym("i64")],
        [sym("cap_end"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 131072n, 3n, 34n, -1n, 0n]]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("tc"), 0n], [sym("u>"), sym("tc"), -4096n]],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [sym("ns"), sym("i64"), 0n],
            [sym("ne"), sym("i64"), 0n],
            [sym("os"), sym("i64"), sym("cap_base")],
            [sym("oe"), sym("i64"), sym("cap_end")],
            [sym("ob"), sym("i64"), sym("cap_bump")],
            [sym("rb"), sym("i64"), 0n],
            [sym("rcap"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym(">"), sym("nursery_sz"), 0n],
            [
              sym("progn"),
              [sym("set!"), sym("ns"), [sym("sys"), sym("mmap"), 0n, sym("nursery_sz"), 3n, 34n, -1n, 0n]],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("ns"), 0n], [sym("u>"), sym("ns"), -4096n]],
                [sym("progn"), [sym("sys-void"), sym("munmap"), sym("tc"), 131072n], [sym("ret"), 0n]]
              ],
              [sym("set!"), sym("ne"), [sym("+"), sym("ns"), sym("nursery_sz")]],
              [
                sym("let"),
                [[sym("rbytes"), sym("i64"), [sym("if"), [sym("=="), sym("kind"), 2n], 16384n, 4096n]]],
                [sym("set!"), sym("rcap"), [sym("shr"), sym("rbytes"), 3n]],
                [sym("set!"), sym("rb"), [sym("sys"), sym("mmap"), 0n, sym("rbytes"), 3n, 34n, -1n, 0n]],
                [
                  sym("if"),
                  [sym("or"), [sym("<="), sym("rb"), 0n], [sym("u>"), sym("rb"), -4096n]],
                  [
                    sym("progn"),
                    [sym("sys-void"), sym("munmap"), sym("ns"), sym("nursery_sz")],
                    [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                    [sym("ret"), 0n]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]],
              [
                sym("nid"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
              ]
            ],
            [sym("store"), sym("i64"), sym("tp"), 0n, sym("tc")],
            [
              sym("store"),
              sym("i64"),
              sym("tp"),
              8n,
              [sym("or"), [sym("shl"), sym("nid"), 32n], [sym("and"), sym("local_id"), 4294967295n]]
            ],
            [sym("store"), sym("i64"), sym("tp"), 16n, sym("ns")],
            [sym("store"), sym("i64"), sym("tp"), 24n, sym("ne")],
            [sym("store"), sym("i64"), sym("tp"), 32n, sym("nursery_sz")],
            [sym("store"), sym("i64"), sym("tp"), 40n, sym("os")],
            [sym("store"), sym("i64"), sym("tp"), 48n, sym("oe")],
            [sym("store"), sym("i64"), sym("tp"), 56n, sym("ob")],
            [sym("store"), sym("i64"), sym("tp"), 64n, 0n],
            [sym("store"), sym("i64"), sym("tp"), 72n, 0n],
            [
              sym("let"),
              [[sym("fb_nsz"), sym("i64"), sym("nursery_sz")]],
              [
                sym("if"),
                [sym("<="), sym("fb_nsz"), 0n],
                [
                  sym("let"),
                  [[sym("s"), sym("i64"), [sym("call"), "rt_w2p_semi_sz"]]],
                  [sym("set!"), sym("fb_nsz"), [sym("if"), [sym("u>"), sym("s"), 2097152n], 2097152n, sym("s")]]
                ]
              ],
              [sym("store"), sym("i64"), sym("tp"), 80n, sym("fb_nsz")]
            ],
            [sym("store"), sym("i64"), sym("tp"), 120n, sym("rb")],
            [sym("store"), sym("i64"), sym("tp"), 136n, sym("rcap")],
            [sym("store"), sym("val"), sym("tp"), 232n, [null]],
            [sym("store"), sym("val"), sym("tp"), 240n, [null]],
            [sym("store"), sym("val"), sym("tp"), 248n, [null]],
            [sym("store"), sym("val"), sym("tp"), 256n, [null]],
            [sym("store"), sym("i64"), sym("tp"), 272n, sym("kind")],
            [sym("store"), sym("i64"), sym("tp"), 504n, sym("stack_guard")],
            [sym("store"), sym("val"), sym("tp"), 65480n, [null]],
            [sym("store"), sym("i64"), sym("tp"), 69648n, 0n],
            [sym("ret"), sym("tc")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_dead_push",
      [
        [sym("sbase"), sym("i64")],
        [sym("ssz"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("tid"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("node"), sym("i64"), [sym("call"), "rt_perm_alloc_try", 40n]]],
        [
          sym("if"),
          [sym("!="), sym("node"), 0n],
          [
            sym("let"),
            [
              [sym("np"), sym("ptr"), [sym("i64->ptr"), sym("node")]],
              [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_dead_thr_lock"]],
              [sym("hd_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_head"]]]
            ],
            [sym("store"), sym("i64"), sym("np"), 0n, sym("sbase")],
            [sym("store"), sym("i64"), sym("np"), 8n, sym("ssz")],
            [sym("store"), sym("i64"), sym("np"), 16n, sym("tc")],
            [sym("store"), sym("i64"), sym("np"), 24n, sym("tid")],
            [sym("call-void"), "rt_spin_lock", sym("lk")],
            [sym("store"), sym("i64"), sym("np"), 32n, [sym("load"), sym("i64"), sym("hd_addr"), 0n]],
            [sym("store"), sym("i64"), sym("hd_addr"), 0n, sym("node")],
            [sym("call-void"), "rt_spin_unlock", sym("lk")]
          ]
        ]
      ],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("linux"),
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n, -1n],
          [sym("ret")]
        ],
        [
          sym("apple"),
          [
            sym("if"),
            [sym("<"), sym("tid"), 0n],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n, -1n]
          ],
          [sym("ret")]
        ],
        [
          sym("android"),
          [
            sym("if"),
            [sym("<"), sym("tid"), 0n],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n, -1n]
          ],
          [sym("ret")]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ]
  ];
}

/** Part 7 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_tid_dead_p .. rt_w2p_reap_dead_threads (2 routines). */
// local
function xaAirRtW2pLockPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_tid_dead_p",
      [[sym("tid"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("tid"), 0n], [sym("ret"), 0n]],
      [
        sym("impl"),
        [sym("static"), [sym("progn")]],
        [sym("linux"), [sym("ret"), [sym("call"), "rt_pal_thread_tryjoin", sym("tid")]]]
      ],
      [
        sym("let"),
        [
          [sym("pbuf"), sym("ptr"), [sym("alloca"), 64n]],
          [sym("pfx"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w2p_proc_task"]]]]
        ],
        [sym("memcpy"), sym("pbuf"), sym("pfx"), 16n],
        [
          sym("let"),
          [
            [sym("tmp"), sym("ptr"), [sym("alloca"), 32n]],
            [sym("u"), sym("i64"), sym("tid")],
            [sym("len_d"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym(">"), sym("u"), 0n],
            [
              sym("store"),
              sym("i8"),
              sym("tmp"),
              sym("len_d"),
              [sym("trunc"), sym("i8"), [sym("+"), [sym("urem"), sym("u"), 10n], 48n]]
            ],
            [sym("set!"), sym("u"), [sym("udiv"), sym("u"), 10n]],
            [sym("set!"), sym("len_d"), [sym("+"), sym("len_d"), 1n]]
          ],
          [
            sym("let"),
            [[sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("len_d")],
              [
                sym("store"),
                sym("i8"),
                sym("pbuf"),
                [sym("+"), 16n, sym("i")],
                [sym("load"), sym("i8"), sym("tmp"), [sym("-"), [sym("-"), sym("len_d"), 1n], sym("i")]]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("store"), sym("i8"), sym("pbuf"), [sym("+"), 16n, sym("len_d")], [sym("trunc"), sym("i8"), 0n]],
          [
            sym("let"),
            [[sym("fd"), sym("i64"), [sym("sys"), sym("openat"), -100n, [sym("ptr->i64"), sym("pbuf")], 0n, 0n]]],
            [
              sym("if"),
              [sym(">="), sym("fd"), 0n],
              [sym("progn"), [sym("sys-void"), sym("close"), sym("fd")], [sym("ret"), 0n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("fd"), -2n],
              [
                sym("let"),
                [
                  [
                    sym("dfd"),
                    sym("i64"),
                    [sym("sys"), sym("openat"), -100n, [sym("val->i64"), [sym("data"), "rt_d_w2p_proc_task"]], 0n, 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("dfd"), 0n],
                  [sym("progn"), [sym("sys-void"), sym("close"), sym("dfd")], [sym("ret"), 1n]]
                ]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_reap_dead_threads",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("static"), [sym("progn")]],
        [sym("portable"), [sym("call-void"), "rt_lib_drain_orphans"]]
      ],
      [
        sym("let"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_dead_thr_lock"]],
          [sym("hd_addr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_head"]]]
        ],
        [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), sym("hd_addr"), 0n], 0n], [sym("ret")]],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("let"),
          [[sym("list"), sym("i64"), [sym("load"), sym("i64"), sym("hd_addr"), 0n]]],
          [sym("store"), sym("i64"), sym("hd_addr"), 0n, 0n],
          [sym("call-void"), "rt_spin_unlock", sym("lk")],
          [
            sym("let"),
            [[sym("keep"), sym("i64"), 0n], [sym("cur"), sym("i64"), sym("list")]],
            [
              sym("while"),
              [sym("!="), sym("cur"), 0n],
              [
                sym("let"),
                [
                  [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n]],
                  [sym("tid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
                ],
                [
                  sym("impl"),
                  [
                    sym("apple"),
                    [
                      sym("if"),
                      [
                        sym("!="),
                        [
                          sym("load-acq"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n], 192n]],
                          0n
                        ],
                        0n
                      ],
                      [
                        sym("let"),
                        [
                          [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                          [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
                          [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]]
                        ],
                        [sym("call-void"), "rt_pal_thread_join", sym("tid")],
                        [
                          sym("if"),
                          [sym("and"), [sym("!="), sym("sb"), 0n], [sym(">"), sym("ssz"), 0n]],
                          [sym("sys-void"), sym("munmap"), sym("sb"), sym("ssz")]
                        ],
                        [sym("if"), [sym("!="), sym("tc"), 0n], [sym("sys-void"), sym("munmap"), sym("tc"), 131072n]]
                      ],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n, sym("keep")],
                        [sym("set!"), sym("keep"), sym("cur")]
                      ]
                    ]
                  ],
                  [
                    sym("android"),
                    [
                      sym("if"),
                      [
                        sym("!="),
                        [
                          sym("load-acq"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n], 192n]],
                          0n
                        ],
                        0n
                      ],
                      [
                        sym("let"),
                        [
                          [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                          [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
                          [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]]
                        ],
                        [sym("if"), [sym("<"), sym("tid"), 0n], [sym("call-void"), "rt_pal_thread_join", sym("tid")]],
                        [
                          sym("if"),
                          [sym("and"), [sym("!="), sym("sb"), 0n], [sym(">"), sym("ssz"), 0n]],
                          [sym("sys-void"), sym("munmap"), sym("sb"), sym("ssz")]
                        ],
                        [sym("if"), [sym("!="), sym("tc"), 0n], [sym("sys-void"), sym("munmap"), sym("tc"), 131072n]]
                      ],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n, sym("keep")],
                        [sym("set!"), sym("keep"), sym("cur")]
                      ]
                    ]
                  ],
                  [
                    sym("portable"),
                    [
                      sym("if"),
                      [sym("!="), [sym("call"), "rt_w2p_tid_dead_p", sym("tid")], 0n],
                      [
                        sym("let"),
                        [
                          [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                          [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
                          [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]]
                        ],
                        [
                          sym("if"),
                          [sym("and"), [sym("!="), sym("sb"), 0n], [sym(">"), sym("ssz"), 0n]],
                          [sym("sys-void"), sym("munmap"), sym("sb"), sym("ssz")]
                        ],
                        [sym("if"), [sym("!="), sym("tc"), 0n], [sym("sys-void"), sym("munmap"), sym("tc"), 131072n]]
                      ],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n, sym("keep")],
                        [sym("set!"), sym("keep"), sym("cur")]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("cur"), sym("nxt")]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("keep"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_lock", sym("lk")],
                [
                  sym("let"),
                  [[sym("tail"), sym("i64"), sym("keep")]],
                  [
                    sym("while"),
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tail")], 32n], 0n],
                    [sym("set!"), sym("tail"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tail")], 32n]]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("tail")],
                    32n,
                    [sym("load"), sym("i64"), sym("hd_addr"), 0n]
                  ],
                  [sym("store"), sym("i64"), sym("hd_addr"), 0n, sym("keep")]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 8 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_alloc (1 routine). */
// local
function xaAirRtW2pLockPart08(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_msg_alloc",
      [[sym("cap_hint"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("u>"), sym("cap_hint"), 67108864n],
        [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), 0n]]
      ],
      [
        sym("let"),
        [
          [sym("need"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), sym("cap_hint"), 24n], 4095n], -4096n]],
          [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
          [sym("nsh"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 14n, 12n]],
          [sym("ncap"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 64n, 256n]]
        ],
        [
          sym("if"),
          [sym("<="), sym("need"), sym("nsz")],
          [
            sym("let*"),
            [
              [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_msg_slab_lock"]],
              [sym("lkp"), sym("ptr"), [sym("i64->ptr"), sym("lk")]],
              [sym("hd_a"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_msg_slab_head"]]],
              [sym("cnt_a"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_msg_slab_cnt"]]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("xchg"), sym("i64"), sym("lkp"), 0n, 1n], 0n],
              [sym("call-void"), "rt_spin_lock", sym("lk")]
            ],
            [
              sym("let"),
              [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("hd_a"), 0n]]],
              [
                sym("if"),
                [sym("!="), sym("n"), 0n],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i64"),
                    sym("hd_a"),
                    0n,
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("n")], 0n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("cnt_a"),
                    0n,
                    [sym("-"), [sym("load"), sym("i64"), sym("cnt_a"), 0n], 1n]
                  ],
                  [sym("store-rel"), sym("i64"), sym("lkp"), 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 8n, sym("nsz")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 16n, 0n],
                  [sym("ret"), sym("n")]
                ]
              ]
            ],
            [sym("store-rel"), sym("i64"), sym("lkp"), 0n, 0n],
            [
              sym("let"),
              [
                [sym("bm"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 65536n, 3n, 34n, -1n, 0n]],
                [sym("nper"), sym("i64"), [sym("shr"), 65536n, sym("nsh")]]
              ],
              [
                sym("if"),
                [sym("and"), [sym(">"), sym("bm"), 0n], [sym("u<="), sym("bm"), -4096n]],
                [
                  sym("progn"),
                  [
                    sym("let"),
                    [[sym("k"), sym("i64"), 1n]],
                    [
                      sym("while"),
                      [sym("<"), sym("k"), [sym("-"), sym("nper"), 1n]],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("bm"), [sym("shl"), sym("k"), sym("nsh")]]],
                        0n,
                        [sym("+"), sym("bm"), [sym("shl"), [sym("+"), sym("k"), 1n], sym("nsh")]]
                      ],
                      [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("xchg"), sym("i64"), sym("lkp"), 0n, 1n], 0n],
                    [sym("call-void"), "rt_spin_lock", sym("lk")]
                  ],
                  [
                    sym("let"),
                    [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("cnt_a"), 0n]]],
                    [
                      sym("if"),
                      [sym("<"), [sym("+"), sym("cnt"), [sym("-"), sym("nper"), 1n]], sym("ncap")],
                      [
                        sym("progn"),
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("+"), sym("bm"), [sym("-"), 65536n, sym("nsz")]]],
                          0n,
                          [sym("load"), sym("i64"), sym("hd_a"), 0n]
                        ],
                        [sym("store"), sym("i64"), sym("hd_a"), 0n, [sym("+"), sym("bm"), sym("nsz")]],
                        [sym("store"), sym("i64"), sym("cnt_a"), 0n, [sym("+"), sym("cnt"), [sym("-"), sym("nper"), 1n]]],
                        [sym("store-rel"), sym("i64"), sym("lkp"), 0n, 0n]
                      ],
                      [
                        sym("progn"),
                        [sym("store-rel"), sym("i64"), sym("lkp"), 0n, 0n],
                        [sym("sys-void"), sym("munmap"), [sym("+"), sym("bm"), sym("nsz")], [sym("-"), 65536n, sym("nsz")]]
                      ]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bm")], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bm")], 8n, sym("nsz")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bm")], 16n, 0n],
                  [sym("ret"), sym("bm")]
                ]
              ]
            ],
            [sym("set!"), sym("need"), sym("nsz")]
          ]
        ],
        [
          sym("let"),
          [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("need"), 3n, 34n, -1n, 0n]]],
          [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, sym("need")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 16n, 0n],
          [sym("ret"), sym("m")]
        ]
      ]
    ]
  ];
}

/** Part 9 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_free_sbins (1 routine). */
// local
function xaAirRtW2pLockPart09(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_msg_free_sbins",
      [[sym("cur_in"), sym("i64")], [sym("end"), sym("i64")], [sym("depth"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym(">="), sym("depth"), 260n], [sym("u>="), sym("cur_in"), sym("end")]],
        [sym("ret"), 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("op"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cur_in")], 0n]]
          ],
          [sym("cur"), sym("i64"), [sym("+"), sym("cur_in"), 1n]]
        ],
        [sym("if"), [sym("=="), sym("op"), 0n], [sym("ret"), sym("cur")]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("op"), 1n], [sym("=="), sym("op"), 8n], [sym("=="), sym("op"), 11n]],
          [
            sym("ret"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 8n], sym("end")], 0n, [sym("+"), sym("cur"), 8n]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 10n],
          [
            sym("progn"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 8n], sym("end")], [sym("ret"), 0n]],
            [
              sym("let*"),
              [
                [sym("sv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                [sym("m"), sym("i64"), [sym("-"), [sym("-"), sym("sv"), 2n], 16n]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, -1n], 1n],
                [
                  sym("sys-void"),
                  sym("munmap"),
                  sym("m"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 0n]
                ]
              ]
            ],
            [sym("ret"), [sym("+"), sym("cur"), 8n]]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("op"), 3n], [sym("=="), sym("op"), 4n], [sym("=="), sym("op"), 15n]],
          [
            sym("progn"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")], [sym("ret"), 0n]],
            [
              sym("let"),
              [
                [
                  sym("n"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
                ],
                [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4n]]
              ],
              [
                sym("ret"),
                [
                  sym("if"),
                  [sym("u>"), sym("n"), [sym("-"), sym("end"), sym("p0")]],
                  0n,
                  [sym("+"), sym("p0"), sym("n")]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 2n],
          [
            sym("progn"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 12n], sym("end")], [sym("ret"), 0n]],
            [
              sym("let*"),
              [
                [
                  sym("nl"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 8n]]
                ],
                [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 12n]],
                [sym("lb"), sym("i64"), [sym("shl"), sym("nl"), 2n]]
              ],
              [
                sym("ret"),
                [
                  sym("if"),
                  [sym("u>"), sym("lb"), [sym("-"), sym("end"), sym("p0")]],
                  0n,
                  [sym("+"), sym("p0"), sym("lb")]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 5n],
          [
            sym("let"),
            [[sym("c"), sym("i64"), sym("cur")]],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("set!"),
                sym("c"),
                [sym("call"), "rt_w2p_msg_free_sbins", sym("c"), sym("end"), [sym("+"), sym("depth"), 1n]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("c"), 0n], [sym("u>="), sym("c"), sym("end")]],
                [sym("ret"), 0n]
              ],
              [
                sym("if"),
                [
                  sym("=="),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c")], 0n]],
                  5n
                ],
                [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]],
                [
                  sym("ret"),
                  [sym("call"), "rt_w2p_msg_free_sbins", sym("c"), sym("end"), [sym("+"), sym("depth"), 1n]]
                ]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("op"), 6n], [sym("=="), sym("op"), 7n]],
          [
            sym("progn"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")], [sym("ret"), 0n]],
            [
              sym("let"),
              [
                [
                  sym("cnt"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
                ],
                [sym("c"), sym("i64"), [sym("+"), sym("cur"), 4n]],
                [sym("i"), sym("i64"), 0n]
              ],
              [sym("if"), [sym("=="), sym("op"), 7n], [sym("set!"), sym("cnt"), [sym("shl"), sym("cnt"), 1n]]],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                  sym("set!"),
                  sym("c"),
                  [sym("call"), "rt_w2p_msg_free_sbins", sym("c"), sym("end"), [sym("+"), sym("depth"), 1n]]
                ],
                [sym("if"), [sym("=="), sym("c"), 0n], [sym("ret"), 0n]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("ret"), sym("c")]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("op"), 12n],
            [sym("=="), sym("op"), 21n],
            [sym("=="), sym("op"), 16n],
            [sym("=="), sym("op"), 17n],
            [sym("=="), sym("op"), 18n]
          ],
          [
            sym("progn"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")], [sym("ret"), 0n]],
            [
              sym("let*"),
              [
                [
                  sym("cnt"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
                ],
                [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4n]],
                [
                  sym("eb"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("op"), 12n], [sym("=="), sym("op"), 21n]],
                    8n,
                    [sym("if"), [sym("or"), [sym("=="), sym("op"), 16n], [sym("=="), sym("op"), 17n]], 4n, 1n]
                  ]
                ],
                [sym("db"), sym("i64"), [sym("*"), sym("cnt"), sym("eb")]]
              ],
              [
                sym("ret"),
                [
                  sym("if"),
                  [sym("u>"), sym("db"), [sym("-"), sym("end"), sym("p0")]],
                  0n,
                  [sym("+"), sym("p0"), sym("db")]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("op"), 13n], [sym("=="), sym("op"), 14n]],
          [
            sym("progn"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")], [sym("ret"), 0n]],
            [
              sym("let*"),
              [
                [
                  sym("nf"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
                ],
                [
                  sym("c"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_w2p_msg_free_sbins",
                    [sym("+"), sym("cur"), 4n],
                    sym("end"),
                    [sym("+"), sym("depth"), 1n]
                  ]
                ],
                [sym("db"), sym("i64"), [sym("shl"), sym("nf"), 3n]]
              ],
              [
                sym("ret"),
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("c"), 0n], [sym("u>"), sym("db"), [sym("-"), sym("end"), sym("c")]]],
                  0n,
                  [sym("+"), sym("c"), sym("db")]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 19n],
          [
            sym("progn"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 8n], sym("end")], [sym("ret"), 0n]],
            [
              sym("let"),
              [[sym("pend"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("pend"), 0n],
                  [sym("!="), sym("pend"), 1n],
                  [sym("!="), sym("pend"), 2n]
                ],
                [sym("call-void"), "rt_w2p_fut_release_blk", sym("pend")]
              ]
            ],
            [
              sym("ret"),
              [
                sym("call"),
                "rt_w2p_msg_free_sbins",
                [sym("+"), sym("cur"), 8n],
                sym("end"),
                [sym("+"), sym("depth"), 1n]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("op"), 20n],
          [
            sym("progn"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 20n], sym("end")], [sym("ret"), 0n]],
            [
              sym("let"),
              [
                [
                  sym("cnt"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 16n]],
                    1n
                  ]
                ],
                [sym("c"), sym("i64"), [sym("+"), sym("cur"), 20n]],
                [sym("i"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("cnt")],
                [
                  sym("set!"),
                  sym("c"),
                  [sym("call"), "rt_w2p_msg_free_sbins", sym("c"), sym("end"), [sym("+"), sym("depth"), 1n]]
                ],
                [sym("if"), [sym("=="), sym("c"), 0n], [sym("ret"), 0n]],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("ret"), sym("c")]
            ]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Part 10 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_msg_free .. rt_w2p_sbin_register (4 routines). */
// local
function xaAirRtW2pLockPart10(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_msg_free",
      [[sym("msg"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("msg"), 0n], [sym("ret")]],
      [
        sym("let*"),
        [
          [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]],
          [sym("fl"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 16n]],
          [sym("ab"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 8n]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("fl"), 3746994889972252672n], 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("shr"), sym("fl"), 58n], 1n], 0n],
              [
                sym("call-void"),
                "rt_w2p_xf_release_refs",
                [sym("+"), [sym("+"), sym("msg"), 48n], [sym("load"), sym("i64"), sym("mp"), 32n]],
                [sym("load"), sym("i64"), sym("mp"), 40n]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("and"), [sym("shr"), sym("fl"), 62n], 1n], 0n],
                [sym("!="), [sym("and"), [sym("shr"), sym("fl"), 60n], 1n], 0n]
              ],
              [
                sym("let"),
                [[sym("plen"), sym("i64"), [sym("and"), sym("fl"), 4294967295n]]],
                [
                  sym("if"),
                  [sym(">"), sym("plen"), 0n],
                  [
                    sym("call"),
                    "rt_w2p_msg_free_sbins",
                    [sym("+"), sym("msg"), 24n],
                    [sym("+"), [sym("+"), sym("msg"), 24n], sym("plen")],
                    0n
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("shr"), sym("fl"), 61n], 1n], 0n],
              [
                sym("let"),
                [
                  [sym("tok"), sym("i64"), [sym("and"), [sym("shr"), sym("fl"), 32n], 2097151n]],
                  [sym("gen"), sym("i64"), 0n],
                  [sym("idx"), sym("i64"), 0n]
                ],
                [
                  sym("xadd"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("sym-addr"), "rt_remote_pend"]],
                  0n,
                  [sym("-"), 0n, sym("ab")]
                ],
                [sym("set!"), sym("gen"), [sym("shr"), sym("tok"), 8n]],
                [sym("set!"), sym("idx"), [sym("and"), sym("tok"), 255n]],
                [
                  sym("let"),
                  [
                    [
                      sym("slot_p"),
                      sym("ptr"),
                      [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("idx"), 3n]]]
                    ]
                  ],
                  [
                    sym("while"),
                    [sym("=="), 1n, 1n],
                    [
                      sym("let*"),
                      [
                        [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("slot_p"), 0n]],
                        [sym("cgen"), sym("i64"), [sym("and"), [sym("shr"), sym("cur"), 48n], 8191n]],
                        [sym("cnt"), sym("i64"), [sym("and"), sym("cur"), 1099511627775n]]
                      ],
                      [
                        sym("if"),
                        [sym("or"), [sym("!="), sym("cgen"), sym("gen")], [sym("u<"), sym("cnt"), sym("ab")]],
                        [sym("break")]
                      ],
                      [
                        sym("let-mv"),
                        [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                        [sym("cas"), sym("i64"), sym("slot_p"), 0n, sym("cur"), [sym("-"), sym("cur"), sym("ab")]],
                        [sym("if"), sym("ok"), [sym("break")]]
                      ]
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("ab"), 1n],
          [sym("tailcall"), "rt_w2p_poa_unref", [sym("load"), sym("i64"), sym("mp"), 0n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("ab"), 256n],
          [
            sym("let"),
            [
              [
                sym("sc"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("sc"), 0n],
              [
                sym("let*"),
                [
                  [sym("slk"), sym("i64"), [sym("+"), sym("sc"), 2128n]],
                  [sym("slkp"), sym("ptr"), [sym("i64->ptr"), sym("slk")]],
                  [sym("shd_a"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2136n]]]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("xchg"), sym("i64"), sym("slkp"), 0n, 1n], 0n],
                  [sym("call-void"), "rt_spin_lock", sym("slk")]
                ],
                [sym("store"), sym("i64"), sym("mp"), 0n, [sym("load"), sym("i64"), sym("shd_a"), 0n]],
                [sym("store"), sym("i64"), sym("shd_a"), 0n, sym("msg")],
                [sym("store-rel"), sym("i64"), sym("slkp"), 0n, 0n],
                [sym("ret")]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("ab"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
          [
            sym("let*"),
            [
              [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_msg_slab_lock"]],
              [sym("lkp"), sym("ptr"), [sym("i64->ptr"), sym("lk")]],
              [sym("hd_a"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_msg_slab_head"]]],
              [sym("cnt_a"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_msg_slab_cnt"]]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("xchg"), sym("i64"), sym("lkp"), 0n, 1n], 0n],
              [sym("call-void"), "rt_spin_lock", sym("lk")]
            ],
            [
              sym("let"),
              [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("cnt_a"), 0n]]],
              [
                sym("if"),
                [sym("<"), sym("cnt"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 64n, 256n]],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("mp"), 0n, [sym("load"), sym("i64"), sym("hd_a"), 0n]],
                  [sym("store"), sym("i64"), sym("hd_a"), 0n, sym("msg")],
                  [sym("store"), sym("i64"), sym("cnt_a"), 0n, [sym("+"), sym("cnt"), 1n]],
                  [sym("store-rel"), sym("i64"), sym("lkp"), 0n, 0n],
                  [sym("ret")]
                ]
              ]
            ],
            [sym("store-rel"), sym("i64"), sym("lkp"), 0n, 0n]
          ]
        ],
        [sym("tailcall"), "rt_w2p_xf_blk_release", sym("msg"), sym("ab")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_fut_drain_dead",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69720n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tab"), 0n], [sym("ret")]],
        [
          sym("let"),
          [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 16n]]],
          [sym("if"), [sym("=="), sym("cur"), 0n], [sym("ret")]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 16n, 0n],
          [
            sym("while"),
            [sym("!="), sym("cur"), 0n],
            [
              sym("let*"),
              [
                [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                [
                  sym("enc"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 40n]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym("!="), [sym("and"), sym("enc"), 7n], 0n], [sym("!="), sym("enc"), 7n]],
                [sym("call-void"), "rt_w2p_msg_free", [sym("and"), sym("enc"), -8n]]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("cur")],
                8n,
                [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n, 0n],
              [sym("call-void"), "rt_w2p_msg_free", sym("cur")],
              [sym("set!"), sym("cur"), sym("nxt")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sbin_drop",
      [[sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w1s_slab_drop_tc", [sym("tc-load"), sym("base")], sym("m")]
    ]
  ];
}

/** Grow the shared slab table without mutating the original on mapping failure. */
// local
function xaAirRtW2pSbinRegisterRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_sbin_grow",
      [[sym("tc"), sym("i64")], [sym("tab"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("cap"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("tab"), 0n],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]
            ]
          ],
          [
            sym("len"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("tab"), 0n],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]
            ]
          ],
          [
            sym("ncap"),
            sym("i64"),
            [sym("if"), [sym("=="), sym("cap"), 0n], 128n, [sym("shl"), sym("cap"), 1n]]
          ],
          [sym("sz"), sym("i64"), [sym("call"), "rt_w1s_sbin_bytes", sym("ncap")]],
          [sym("ntab"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("sz"), 3n, 34n, -1n, 0n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("ntab"), 0n], [sym("u>"), sym("ntab"), -4096n]],
          [sym("ret"), 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ntab")], 0n, sym("ncap")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ntab")], 8n, sym("len")],
        [
          sym("if"),
          [sym("!="), sym("tab"), 0n],
          [
            sym("progn"),
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("ntab"), 16n]],
              [sym("i64->ptr"), [sym("+"), sym("tab"), 16n]],
              [sym("shl"), sym("len"), 3n]
            ],
            [sym("call-void"), "rt_w1s_sbin_reindex", sym("ntab"), sym("len")],
            [sym("sys-void"), sym("munmap"), sym("tab"), [sym("call"), "rt_w1s_sbin_bytes", sym("cap")]]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n, sym("ntab")],
        [sym("ret"), sym("ntab")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sbin_register_tc",
      [[sym("tc"), sym("i64")], [sym("m"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n]
          ],
          [sym("slot"), sym("i64"), 0n],
          [sym("len"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), sym("tab"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("slot"), [sym("call"), "rt_w1s_sbin_slot", sym("tab"), sym("m")]],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n], 0n],
              [sym("ret"), 1n]
            ],
            [sym("set!"), sym("len"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("tab"), 0n],
            [sym(">="), sym("len"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]]
          ],
          [
            sym("progn"),
            [sym("set!"), sym("tab"), [sym("call"), "rt_w2p_sbin_grow", sym("tc"), sym("tab")]],
            [sym("if"), [sym("=="), sym("tab"), 0n], [sym("ret"), 0n]],
            [sym("set!"), sym("slot"), [sym("call"), "rt_w1s_sbin_slot", sym("tab"), sym("m")]]
          ]
        ],
        [
          sym("storex"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tab"), 16n]],
          sym("len"),
          8n,
          0n,
          sym("m")
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n, [sym("+"), sym("len"), 1n]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n, [sym("+"), sym("len"), 1n]],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, 1n],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]],
          0n,
          [
            sym("+"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]], 0n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 0n]
          ]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]],
          0n,
          [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]], 0n], 1n]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sbin_register",
      [[sym("m"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w2p_sbin_register_tc", [sym("tc-load"), sym("base")], sym("m")]
    ]
  ];
}

/** Part 11 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_sbin_release_all_tc .. rt_w2p_enc_u64 (7 routines). */
// local
function xaAirRtW2pLockPart11(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_sbin_release_all_tc",
      [[sym("tc"), sym("i64")], [sym("unmap_tab"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69704n]], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69712n]], 0n, 0n],
      [
        sym("let"),
        [
          [
            sym("tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tab"), 0n], [sym("ret")]],
        [
          sym("let"),
          [
            [sym("len"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n]],
            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tab")], 0n]],
            [sym("ep"), sym("i64"), [sym("+"), sym("tab"), 16n]],
            [
              sym("direct"),
              sym("b1"),
              [
                sym("or"),
                [sym("!="), sym("unmap_tab"), 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n]
              ]
            ],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("len")],
            [
              sym("let"),
              [
                [
                  sym("m"),
                  sym("i64"),
                  [sym("and"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("ep")], sym("i"), 8n, 0n], -2n]
                ]
              ],
              [
                sym("if"),
                sym("direct"),
                [sym("call-void"), "rt_w1s_los_drop", sym("m")],
                [sym("call-void"), "rt_w1s_slab_drop_tc", sym("tc"), sym("m")]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tab")], 8n, 0n],
          [
            sym("if"),
            [sym("!="), sym("unmap_tab"), 0n],
            [
              sym("let"),
              [[sym("bytes"), sym("i64"), [sym("call"), "rt_w1s_sbin_bytes", sym("cap")]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69648n]], 0n, 0n],
              [
                sym("impl"),
                [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("tab"), sym("bytes")]],
                [sym("portable"), [sym("sys-void"), sym("munmap"), sym("tab"), sym("bytes")]]
              ]
            ],
            [sym("if"), [sym("!="), sym("len"), 0n], [sym("call-void"), "rt_w1s_sbin_reindex", sym("tab"), 0n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_sbin_release_all",
      [[sym("unmap_tab"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w2p_sbin_release_all_tc", [sym("tc-load"), sym("base")], sym("unmap_tab")]
    ],
    [
      sym("routine"),
      "rt_w2p_enc_abort",
      [[sym("est"), sym("i64")], [sym("err_kind"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
          [sym("used"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]],
          [sym("no_throw"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 32n]]
        ],
        [sym("store"), sym("i64"), sym("ep"), 40n, sym("err_kind")],
        [
          sym("if"),
          [sym("!="), sym("m"), 0n],
          [
            sym("let"),
            [[sym("old_fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16n]]],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("m")],
              16n,
              [sym("or"), [sym("and"), sym("old_fl"), [sym("shl"), 1n, 60n]], sym("used")]
            ],
            [sym("store"), sym("i64"), sym("ep"), 0n, 0n],
            [sym("call-void"), "rt_w2p_msg_free", sym("m")]
          ]
        ],
        [sym("if"), [sym("!="), sym("no_throw"), 0n], [sym("ret")]],
        [
          sym("if"),
          [sym("=="), sym("err_kind"), 1n],
          [sym("call-void"), "rt_prim_oob"],
          [
            sym("if"),
            [sym("=="), sym("err_kind"), 2n],
            [sym("call-void"), "rt_gc_oom"],
            [
              sym("if"),
              [sym("=="), sym("err_kind"), 3n],
              [sym("call-void"), "rt_sb_stack_err"],
              [
                sym("if"),
                [sym("=="), sym("err_kind"), 4n],
                [sym("call-void"), "rt_sandbox_fuel_err"],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_unser"]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_enc_reserve",
      [[sym("est"), sym("i64")], [sym("need"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
          [sym("old_msg"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]]
        ],
        [sym("if"), [sym("=="), sym("old_msg"), 0n], [sym("ret")]],
        [
          sym("let*"),
          [
            [sym("used"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]],
            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 16n]],
            [sym("rem"), sym("i64"), [sym("-"), sym("cap"), sym("used")]]
          ],
          [sym("if"), [sym("u>="), sym("rem"), sym("need")], [sym("ret")]],
          [
            sym("let*"),
            [
              [sym("is_rem"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 24n]],
              [sym("lim"), sym("i64"), [sym("if"), [sym("=="), sym("is_rem"), 1n], 16781312n, 67108864n]],
              [sym("old_ab"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("old_msg")], 8n]],
              [sym("req"), sym("i64"), [sym("+"), [sym("+"), 24n, sym("used")], sym("need")]],
              [sym("new_ab"), sym("i64"), [sym("shl"), sym("old_ab"), 1n]]
            ],
            [
              sym("while"),
              [sym("u<"), sym("new_ab"), sym("req")],
              [sym("set!"), sym("new_ab"), [sym("shl"), sym("new_ab"), 1n]]
            ],
            [sym("set!"), sym("new_ab"), [sym("and"), [sym("+"), sym("new_ab"), 4095n], -4096n]],
            [
              sym("if"),
              [sym("u>"), sym("new_ab"), sym("lim")],
              [sym("progn"), [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0n], [sym("ret")]]
            ],
            [
              sym("let"),
              [[sym("nm"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", [sym("-"), sym("new_ab"), 24n]]]],
              [
                sym("if"),
                [sym("=="), sym("nm"), 0n],
                [sym("progn"), [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 2n], [sym("ret")]]
              ],
              [
                sym("memcpy"),
                [sym("i64->ptr"), sym("nm")],
                [sym("i64->ptr"), sym("old_msg")],
                [sym("+"), 24n, sym("used")]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nm")], 8n, sym("new_ab")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("old_msg")], 16n, 0n],
              [sym("call-void"), "rt_w2p_msg_free", sym("old_msg")],
              [
                sym("let"),
                [[sym("ep2"), sym("ptr"), [sym("i64->ptr"), sym("est")]]],
                [sym("store"), sym("i64"), sym("ep2"), 0n, sym("nm")],
                [sym("store"), sym("i64"), sym("ep2"), 16n, [sym("-"), sym("new_ab"), 24n]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_enc_u8",
      [[sym("est"), sym("i64")], [sym("b"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]],
          [sym("u"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 8n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("m"), 0n],
            [sym("u>="), sym("u"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 16n]]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 1n],
            [sym("set!"), sym("m"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]],
            [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]]
          ]
        ],
        [
          sym("store"),
          sym("i8"),
          [sym("i64->ptr"), [sym("+"), sym("m"), 24n]],
          sym("u"),
          [sym("trunc"), sym("i8"), sym("b")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("est")], 8n, [sym("+"), sym("u"), 1n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_enc_u32",
      [[sym("est"), sym("i64")], [sym("v"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]],
          [sym("u"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 8n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("m"), 0n],
            [sym("u>"), [sym("+"), sym("u"), 4n], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 16n]]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 4n],
            [sym("set!"), sym("m"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]],
            [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]]
          ]
        ],
        [
          sym("store"),
          sym("i32"),
          [sym("i64->ptr"), [sym("+"), sym("m"), 24n]],
          sym("u"),
          [sym("trunc"), sym("i32"), sym("v")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("est")], 8n, [sym("+"), sym("u"), 4n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_enc_u64",
      [[sym("est"), sym("i64")], [sym("v"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]],
          [sym("u"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 8n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("m"), 0n],
            [sym("u>"), [sym("+"), sym("u"), 8n], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 16n]]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 8n],
            [sym("set!"), sym("m"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]],
            [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("m"), 24n]], sym("u"), sym("v")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("est")], 8n, [sym("+"), sym("u"), 8n]]
      ]
    ]
  ];
}

/** Part 12 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enc_bytes .. rt_w2p_enc_str (2 routines). */
// local
function xaAirRtW2pLockPart12(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_enc_bytes",
      [[sym("est"), sym("i64")], [sym("src"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("n"), 0n], [sym("ret")]],
      [
        sym("let*"),
        [
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
          [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("m"), 0n],
            [sym("u>"), [sym("+"), sym("u"), sym("n")], [sym("load"), sym("i64"), sym("ep"), 16n]]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2p_enc_reserve", sym("est"), sym("n")],
            [sym("set!"), sym("m"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]],
            [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]]
          ]
        ],
        [
          sym("let"),
          [[sym("dst"), sym("i64"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]],
          [
            sym("if"),
            [sym("<"), sym("n"), 64n],
            [
              sym("let"),
              [
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), sym("dst")]],
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]],
                [sym("k"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<="), [sym("+"), sym("k"), 8n], sym("n")],
                [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
              ],
              [
                sym("while"),
                [sym("<"), sym("k"), sym("n")],
                [sym("store"), sym("i8"), sym("dp"), sym("k"), [sym("load"), sym("i8"), sym("sp"), sym("k")]],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
              ]
            ],
            [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("src")], sym("n")]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("est")], 8n, [sym("+"), sym("u"), sym("n")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_enc_str",
      [[sym("est"), sym("i64")], [sym("s"), sym("val")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("w"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("obj"), sym("i64"), [sym("-"), sym("w"), 2n]],
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
          [sym("is_rem"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 24n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("=="), sym("is_rem"), 0n], [sym("u>="), sym("slen"), 4096n]],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("hdr"), 248n], 144n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 9n],
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
                  [sym("ret")]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("obj"), 16n]], 8n, 1n],
                [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 10n],
                [sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("w")],
                [
                  sym("let"),
                  [[sym("m_cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]]],
                  [
                    sym("if"),
                    [sym("!="), sym("m_cur"), 0n],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("m_cur")],
                      16n,
                      [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m_cur")], 16n], [sym("shl"), 1n, 60n]]
                    ]
                  ]
                ],
                [sym("ret")]
              ]
            ],
            [
              sym("if"),
              [sym("u>"), sym("slen"), 67108864n],
              [sym("progn"), [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 1n], [sym("ret")]]
            ],
            [sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 9n],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
              [sym("ret")]
            ],
            [
              sym("let*"),
              [
                [sym("mbytes"), sym("i64"), [sym("and"), [sym("+"), sym("slen"), 4128n], -4096n]],
                [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("mbytes"), 3n, 34n, -1n, 0n]]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
                [sym("progn"), [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 2n], [sym("ret")]]
              ],
              [
                sym("let*"),
                [
                  [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("m")]],
                  [sym("atotb"), sym("i64"), [sym("and"), [sym("+"), sym("slen"), 24n], -8n]],
                  [sym("shdr"), sym("i64"), [sym("or"), [sym("shl"), sym("atotb"), 8n], 144n]],
                  [sym("obj2"), sym("i64"), [sym("-"), [sym("val->i64"), sym("s")], 2n]]
                ],
                [sym("store"), sym("i64"), sym("mp"), 0n, sym("mbytes")],
                [sym("store"), sym("i64"), sym("mp"), 8n, 1n],
                [sym("store"), sym("i64"), sym("mp"), 16n, sym("shdr")],
                [sym("store"), sym("i64"), sym("mp"), 24n, sym("slen")],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), sym("m"), 32n]],
                  [sym("i64->ptr"), [sym("+"), sym("obj2"), 16n]],
                  sym("slen")
                ],
                [
                  sym("store"),
                  sym("i8"),
                  [sym("i64->ptr"), [sym("+"), sym("m"), 32n]],
                  sym("slen"),
                  [sym("trunc"), sym("i8"), 0n]
                ],
                [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 10n],
                [sym("call-void"), "rt_w2p_enc_u64", sym("est"), [sym("or"), [sym("+"), sym("m"), 16n], 2n]],
                [
                  sym("let"),
                  [[sym("m_cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]]],
                  [
                    sym("if"),
                    [sym("!="), sym("m_cur"), 0n],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("m_cur")],
                      16n,
                      [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m_cur")], 16n], [sym("shl"), 1n, 60n]]
                    ]
                  ]
                ],
                [sym("ret")]
              ]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
            [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
            [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]],
            [sym("need"), sym("i64"), [sym("+"), 5n, sym("slen")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("m"), 0n],
              [sym("u>"), [sym("+"), sym("u"), sym("need")], [sym("load"), sym("i64"), sym("ep"), 16n]]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w2p_enc_reserve", sym("est"), sym("need")],
              [sym("set!"), sym("m"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]],
              [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("bp"), sym("i64"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]],
              [sym("src"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n]]
            ],
            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0n, [sym("trunc"), sym("i8"), 3n]],
            [
              sym("store"),
              sym("i32"),
              [sym("i64->ptr"), sym("bp")],
              1n,
              [sym("trunc"), sym("i32"), sym("slen")]
            ],
            [
              sym("if"),
              [sym("<"), sym("slen"), 64n],
              [
                sym("let"),
                [
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), 5n]]],
                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<="), [sym("+"), sym("k"), 8n], sym("slen")],
                  [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("slen")],
                  [sym("store"), sym("i8"), sym("dp"), sym("k"), [sym("load"), sym("i8"), sym("sp"), sym("k")]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                ]
              ],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("bp"), 5n]],
                [sym("i64->ptr"), sym("src")],
                sym("slen")
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("est")], 8n, [sym("+"), sym("u"), sym("need")]]
          ]
        ]
      ]
    ]
  ];
}

/** Part 13 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_enc_hnode (1 routine). */
// local
function xaAirRtW2pLockPart13(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_enc_hnode",
      [[sym("est"), sym("i64")], [sym("hn"), sym("val")], [sym("depth"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("w"), sym("i64"), [sym("val->i64"), sym("hn")]]],
        [sym("if"), [sym("=="), sym("w"), 7n], [sym("ret")]],
        [
          sym("let"),
          [
            [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]],
            [
              sym("sb_fast"),
              sym("b1"),
              [sym("and"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2n], [sym("<="), sym("depth"), 256n]]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("tg"), 1n],
            [
              sym("let*"),
              [
                [sym("pp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 1n]]],
                [sym("pk"), sym("val"), [sym("load"), sym("val"), sym("pp"), 8n]],
                [sym("pv"), sym("val"), [sym("load"), sym("val"), sym("pp"), 16n]]
              ],
              [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("pk"), sym("depth")],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
                [sym("ret")]
              ],
              [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("pv"), sym("depth")],
              [sym("ret")]
            ]
          ],
          [sym("if"), [sym("!="), sym("tg"), 5n], [sym("ret")]],
          [
            sym("let*"),
            [
              [
                sym("totb"),
                sym("i64"),
                [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n], 8n]
              ],
              [sym("off"), sym("i64"), 16n]
            ],
            [
              sym("while"),
              [sym("u<"), sym("off"), sym("totb")],
              [
                sym("let*"),
                [
                  [
                    sym("el"),
                    sym("val"),
                    [
                      sym("load"),
                      sym("val"),
                      [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("hn")], 5n]],
                      sym("off")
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
                      [sym("pk"), sym("val"), [sym("load"), sym("val"), sym("pp"), 8n]],
                      [sym("pv"), sym("val"), [sym("load"), sym("val"), sym("pp"), 16n]],
                      [sym("pkw"), sym("i64"), [sym("val->i64"), sym("pk")]],
                      [sym("kdone"), sym("i64"), 0n]
                    ],
                    [
                      sym("if"),
                      sym("sb_fast"),
                      [
                        sym("let*"),
                        [
                          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
                          [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
                          [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]],
                          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 16n]]
                        ],
                        [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]],
                        [
                          sym("if"),
                          [sym("=="), [sym("and"), sym("pkw"), 7n], 3n],
                          [
                            sym("let*"),
                            [
                              [
                                sym("ns"),
                                sym("val"),
                                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("pkw"), 3n]], 8n]
                              ],
                              [sym("no"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ns")], 2n]],
                              [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("no")], 8n]]
                            ],
                            [
                              sym("if"),
                              [
                                sym("and"),
                                [sym("u<="), sym("nl"), 56n],
                                [sym("u<="), [sym("+"), [sym("+"), sym("u"), 13n], sym("nl")], sym("cap")]
                              ],
                              [
                                sym("let"),
                                [[sym("bp"), sym("i64"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]],
                                [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0n, [sym("trunc"), sym("i8"), 4n]],
                                [sym("store"), sym("i32"), [sym("i64->ptr"), sym("bp")], 1n, [sym("trunc"), sym("i32"), sym("nl")]],
                                [
                                  sym("let"),
                                  [
                                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), 5n]]],
                                    [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("no"), 16n]]],
                                    [sym("k"), sym("i64"), 0n]
                                  ],
                                  [
                                    sym("while"),
                                    [sym("<"), sym("k"), sym("nl")],
                                    [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                                  ]
                                ],
                                [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), [sym("+"), sym("u"), 5n], sym("nl")]],
                                [sym("set!"), sym("kdone"), 1n]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym("=="), [sym("and"), sym("pkw"), 7n], 0n],
                              [sym("u<="), [sym("+"), sym("u"), 9n], sym("cap")]
                            ],
                            [
                              sym("let"),
                              [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]]],
                              [sym("store"), sym("i8"), sym("bp"), 0n, [sym("trunc"), sym("i8"), 1n]],
                              [sym("store"), sym("i64"), sym("bp"), 1n, [sym("sar"), sym("pkw"), 3n]],
                              [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 9n]],
                              [sym("set!"), sym("kdone"), 1n]
                            ]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("kdone"), 0n],
                      [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("pk"), sym("depth")]
                    ],
                    [
                      sym("let*"),
                      [
                        [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
                        [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
                        [sym("vdone"), sym("i64"), 0n]
                      ],
                      [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]],
                      [
                        sym("if"),
                        sym("sb_fast"),
                        [
                          sym("let"),
                          [
                            [sym("pvw"), sym("i64"), [sym("val->i64"), sym("pv")]],
                            [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]],
                            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 16n]]
                          ],
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym("=="), [sym("and"), sym("pvw"), 7n], 0n],
                              [sym("u<="), [sym("+"), sym("u"), 9n], sym("cap")]
                            ],
                            [
                              sym("let"),
                              [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]]],
                              [sym("store"), sym("i8"), sym("bp"), 0n, [sym("trunc"), sym("i8"), 1n]],
                              [sym("store"), sym("i64"), sym("bp"), 1n, [sym("sar"), sym("pvw"), 3n]],
                              [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 9n]],
                              [sym("set!"), sym("vdone"), 1n]
                            ],
                            [
                              sym("if"),
                              [sym("and"), [sym("=="), sym("pvw"), 7n], [sym("u<"), sym("u"), sym("cap")]],
                              [
                                sym("progn"),
                                [
                                  sym("store"),
                                  sym("i8"),
                                  [sym("i64->ptr"), [sym("+"), sym("m"), 24n]],
                                  sym("u"),
                                  [sym("trunc"), sym("i8"), 0n]
                                ],
                                [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 1n]],
                                [sym("set!"), sym("vdone"), 1n]
                              ],
                              [
                                sym("if"),
                                [sym("=="), [sym("and"), sym("pvw"), 7n], 2n],
                                [
                                  sym("let*"),
                                  [
                                    [sym("so"), sym("i64"), [sym("-"), sym("pvw"), 2n]],
                                    [sym("sl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]]
                                  ],
                                  [
                                    sym("if"),
                                    [
                                      sym("and"),
                                      [sym("u<="), sym("sl"), 56n],
                                      [sym("u<="), [sym("+"), [sym("+"), sym("u"), 13n], sym("sl")], sym("cap")]
                                    ],
                                    [
                                      sym("let"),
                                      [[sym("bp"), sym("i64"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]],
                                      [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0n, [sym("trunc"), sym("i8"), 3n]],
                                      [sym("store"), sym("i32"), [sym("i64->ptr"), sym("bp")], 1n, [sym("trunc"), sym("i32"), sym("sl")]],
                                      [
                                        sym("let"),
                                        [
                                          [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), 5n]]],
                                          [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("so"), 16n]]],
                                          [sym("k"), sym("i64"), 0n]
                                        ],
                                        [
                                          sym("while"),
                                          [sym("<"), sym("k"), sym("sl")],
                                          [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                                          [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                                        ]
                                      ],
                                      [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), [sym("+"), sym("u"), 5n], sym("sl")]],
                                      [sym("set!"), sym("vdone"), 1n]
                                    ]
                                  ]
                                ],
                                [
                                  sym("if"),
                                  [sym("=="), [sym("and"), sym("pvw"), 7n], 3n],
                                  [
                                    sym("let*"),
                                    [
                                      [
                                        sym("ns"),
                                        sym("val"),
                                        [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("pvw"), 3n]], 8n]
                                      ],
                                      [sym("no"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ns")], 2n]],
                                      [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("no")], 8n]]
                                    ],
                                    [
                                      sym("if"),
                                      [
                                        sym("and"),
                                        [sym("u<="), sym("nl"), 56n],
                                        [sym("u<="), [sym("+"), [sym("+"), sym("u"), 13n], sym("nl")], sym("cap")]
                                      ],
                                      [
                                        sym("let"),
                                        [[sym("bp"), sym("i64"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]],
                                        [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0n, [sym("trunc"), sym("i8"), 4n]],
                                        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("bp")], 1n, [sym("trunc"), sym("i32"), sym("nl")]],
                                        [
                                          sym("let"),
                                          [
                                            [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), 5n]]],
                                            [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("no"), 16n]]],
                                            [sym("k"), sym("i64"), 0n]
                                          ],
                                          [
                                            sym("while"),
                                            [sym("<"), sym("k"), sym("nl")],
                                            [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                                            [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                                          ]
                                        ],
                                        [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), [sym("+"), sym("u"), 5n], sym("nl")]],
                                        [sym("set!"), sym("vdone"), 1n]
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
                        sym("if"),
                        [sym("=="), sym("vdone"), 0n],
                        [
                          sym("progn"),
                          [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("pv"), sym("depth")],
                          [
                            sym("if"),
                            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
                            [sym("ret")]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("ew"), 7n], 5n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_w2p_enc_hnode", sym("est"), sym("el"), sym("depth")],
                      [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
                        [sym("ret")]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("off"), [sym("+"), sym("off"), 8n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Piece 1 of rt_w2p_enc_val: outer let* head, fixnum/nil/t/cons/sym/str branches. */
// local
function xaAirRtW2pEncValPiece1(): unknown {
  return [
    sym("let*"),
    [
      [sym("w"), sym("i64"), [sym("val->i64"), sym("v")]],
      [sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]
    ],
    [
      sym("if"),
      [sym("=="), sym("tg"), 0n],
      [
        sym("let*"),
        [
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
          [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]]
        ],
        [
          sym("if"),
          [sym("u<="), [sym("+"), sym("u"), 9n], [sym("load"), sym("i64"), sym("ep"), 16n]],
          [
            sym("let"),
            [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]]],
            [sym("store"), sym("i8"), sym("bp"), 0n, [sym("trunc"), sym("i8"), 1n]],
            [sym("store"), sym("i64"), sym("bp"), 1n, [sym("sar"), sym("w"), 3n]],
            [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 9n]],
            [sym("ret")]
          ]
        ],
        [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 1n],
        [sym("call-void"), "rt_w2p_enc_u64", sym("est"), [sym("sar"), sym("w"), 3n]],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("w"), 7n],
      [
        sym("let*"),
        [
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
          [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]]
        ],
        [
          sym("if"),
          [sym("u<"), sym("u"), [sym("load"), sym("i64"), sym("ep"), 16n]],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), [sym("+"), sym("m"), 24n]],
              sym("u"),
              [sym("trunc"), sym("i8"), 0n]
            ],
            [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 1n]],
            [sym("ret")]
          ]
        ],
        [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 0n],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("tg"), 1n],
      [
        sym("let"),
        [
          [sym("cur"), sym("val"), sym("v")],
          [
            sym("sb_fast"),
            sym("b1"),
            [sym("and"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2n], [sym("<"), sym("depth"), 256n]]
          ]
        ],
        [
          sym("while"),
          [sym("=="), [sym("and"), [sym("val->i64"), sym("cur")], 7n], 1n],
          [
            sym("let*"),
            [
              [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("cur")], 1n]]],
              [sym("hd"), sym("val"), [sym("load"), sym("val"), sym("cp"), 8n]],
              [sym("tl"), sym("val"), [sym("load"), sym("val"), sym("cp"), 16n]],
              [sym("hw"), sym("i64"), [sym("val->i64"), sym("hd")]],
              [sym("htg"), sym("i64"), [sym("and"), sym("hw"), 7n]],
              [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
              [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
              [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]],
              [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 16n]],
              [sym("done"), sym("i64"), 0n]
            ],
            [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]],
            [
              sym("if"),
              sym("sb_fast"),
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("htg"), 0n], [sym("u<="), [sym("+"), sym("u"), 10n], sym("cap")]],
                [
                  sym("let"),
                  [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]]],
                  [sym("store"), sym("i8"), sym("bp"), 0n, [sym("trunc"), sym("i8"), 5n]],
                  [sym("store"), sym("i8"), sym("bp"), 1n, [sym("trunc"), sym("i8"), 1n]],
                  [sym("store"), sym("i64"), sym("bp"), 2n, [sym("sar"), sym("hw"), 3n]],
                  [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 10n]],
                  [sym("set!"), sym("done"), 1n]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("hw"), 7n], [sym("u<="), [sym("+"), sym("u"), 2n], sym("cap")]],
                  [
                    sym("let"),
                    [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]]],
                    [sym("store"), sym("i8"), sym("bp"), 0n, [sym("trunc"), sym("i8"), 5n]],
                    [sym("store"), sym("i8"), sym("bp"), 1n, [sym("trunc"), sym("i8"), 0n]],
                    [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 2n]],
                    [sym("set!"), sym("done"), 1n]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("htg"), 3n],
                    [
                      sym("let*"),
                      [
                        [sym("ns"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("hw"), 3n]], 8n]],
                        [sym("no"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ns")], 2n]],
                        [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("no")], 8n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym("u<="), sym("nl"), 56n],
                          [sym("u<="), [sym("+"), [sym("+"), sym("u"), 14n], sym("nl")], sym("cap")]
                        ],
                        [
                          sym("let"),
                          [[sym("bp"), sym("i64"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]],
                          [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0n, [sym("trunc"), sym("i8"), 5n]],
                          [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp")], 1n, [sym("trunc"), sym("i8"), 4n]],
                          [sym("store"), sym("i32"), [sym("i64->ptr"), sym("bp")], 2n, [sym("trunc"), sym("i32"), sym("nl")]],
                          [
                            sym("let"),
                            [
                              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), 6n]]],
                              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("no"), 16n]]],
                              [sym("k"), sym("i64"), 0n]
                            ],
                            [
                              sym("while"),
                              [sym("<"), sym("k"), sym("nl")],
                              [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                              [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                            ]
                          ],
                          [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), [sym("+"), sym("u"), 6n], sym("nl")]],
                          [sym("set!"), sym("done"), 1n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("htg"), 2n],
                      [
                        sym("let*"),
                        [
                          [sym("so"), sym("i64"), [sym("-"), sym("hw"), 2n]],
                          [sym("sl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("u<="), sym("sl"), 56n],
                            [sym("u<="), [sym("+"), [sym("+"), sym("u"), 14n], sym("sl")], sym("cap")]
                          ],
                          [
                            sym("let"),
                            [[sym("bp"), sym("i64"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]],
                            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0n, [sym("trunc"), sym("i8"), 5n]],
                            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp")], 1n, [sym("trunc"), sym("i8"), 3n]],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("bp")], 2n, [sym("trunc"), sym("i32"), sym("sl")]],
                            [
                              sym("let"),
                              [
                                [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), 6n]]],
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("so"), 16n]]],
                                [sym("k"), sym("i64"), 0n]
                              ],
                              [
                                sym("while"),
                                [sym("<"), sym("k"), sym("sl")],
                                [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                              ]
                            ],
                            [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), [sym("+"), sym("u"), 6n], sym("sl")]],
                            [sym("set!"), sym("done"), 1n]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("done"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("u<"), sym("u"), sym("cap")],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), [sym("+"), sym("m"), 24n]],
                      sym("u"),
                      [sym("trunc"), sym("i8"), 5n]
                    ],
                    [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 1n]]
                  ],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 5n],
                    [
                      sym("if"),
                      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
                      [sym("ret")]
                    ]
                  ]
                ],
                [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("hd"), [sym("+"), sym("depth"), 1n]],
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
                  [sym("ret")]
                ]
              ]
            ],
            [sym("set!"), sym("cur"), sym("tl")]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("cw"), sym("i64"), [sym("val->i64"), sym("cur")]],
            [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
            [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
            [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]]
          ],
          [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]],
          [
            sym("if"),
            [
              sym("and"),
              sym("sb_fast"),
              [sym("=="), sym("cw"), 7n],
              [sym("u<"), sym("u"), [sym("load"), sym("i64"), sym("ep"), 16n]]
            ],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i8"),
                [sym("i64->ptr"), [sym("+"), sym("m"), 24n]],
                sym("u"),
                [sym("trunc"), sym("i8"), 0n]
              ],
              [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 1n]],
              [sym("ret")]
            ]
          ]
        ],
        [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("cur"), [sym("+"), sym("depth"), 1n]],
        [sym("ret")]
      ]
    ]
  ];
}

/** Piece 2 of rt_w2p_enc_val: f64 and keyword/special immediate branches. */
// local
function xaAirRtW2pEncValPiece2(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("tg"), 3n],
      [
        sym("let*"),
        [
          [sym("ns"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 3n]], 8n]],
          [sym("no"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ns")], 2n]],
          [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("no")], 8n]],
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
          [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]],
          [sym("need"), sym("i64"), [sym("+"), 5n, sym("nl")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("m"), 0n],
            [sym("u>"), [sym("+"), sym("u"), sym("need")], [sym("load"), sym("i64"), sym("ep"), 16n]]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2p_enc_reserve", sym("est"), sym("need")],
            [sym("set!"), sym("m"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]],
            [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]]
          ]
        ],
        [
          sym("let"),
          [
            [sym("bp"), sym("i64"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]],
            [sym("cap2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 16n]]
          ],
          [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0n, [sym("trunc"), sym("i8"), 4n]],
          [sym("store"), sym("i32"), [sym("i64->ptr"), sym("bp")], 1n, [sym("trunc"), sym("i32"), sym("nl")]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("<"), sym("nl"), 64n],
              [sym("u<="), [sym("+"), [sym("+"), sym("u"), sym("need")], 8n], sym("cap2")]
            ],
            [
              sym("let"),
              [
                [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), 5n]]],
                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("no"), 16n]]],
                [sym("k"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("k"), sym("nl")],
                [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
              ]
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("bp"), 5n]],
              [sym("i64->ptr"), [sym("+"), sym("no"), 16n]],
              sym("nl")
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("est")], 8n, [sym("+"), sym("u"), sym("need")]],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("tg"), 2n],
      [
        sym("let*"),
        [
          [sym("obj"), sym("i64"), [sym("-"), sym("w"), 2n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n]],
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("load"), sym("i64"), sym("ep"), 24n], 0n],
            [sym("u>="), sym("slen"), 4096n]
          ],
          [sym("progn"), [sym("call-void"), "rt_w2p_enc_str", sym("est"), sym("v")], [sym("ret")]]
        ],
        [
          sym("let"),
          [
            [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
            [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]],
            [sym("need"), sym("i64"), [sym("+"), 5n, sym("slen")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("m"), 0n],
              [sym("u>"), [sym("+"), sym("u"), sym("need")], [sym("load"), sym("i64"), sym("ep"), 16n]]
            ],
            [
              sym("progn"),
              [sym("call-void"), "rt_w2p_enc_reserve", sym("est"), sym("need")],
              [sym("set!"), sym("m"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]],
              [sym("if"), [sym("=="), sym("m"), 0n], [sym("ret")]]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("bp"), sym("i64"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]],
              [sym("src"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 2n], 16n]],
              [sym("cap2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 16n]]
            ],
            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp")], 0n, [sym("trunc"), sym("i8"), 3n]],
            [
              sym("store"),
              sym("i32"),
              [sym("i64->ptr"), sym("bp")],
              1n,
              [sym("trunc"), sym("i32"), sym("slen")]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("<"), sym("slen"), 64n],
                [sym("u<="), [sym("+"), [sym("+"), sym("u"), sym("need")], 8n], sym("cap2")]
              ],
              [
                sym("let"),
                [
                  [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp"), 5n]]],
                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("src")]],
                  [sym("k"), sym("i64"), 0n]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("k"), sym("slen")],
                  [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                  [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                ]
              ],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("bp"), 5n]],
                [sym("i64->ptr"), sym("src")],
                sym("slen")
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("est")], 8n, [sym("+"), sym("u"), sym("need")]],
            [sym("ret")]
          ]
        ]
      ]
    ]
  ];
}

/** Piece 3 of rt_w2p_enc_val: heap tag-5 subtag dispatch (first half). */
// local
function xaAirRtW2pEncValPiece3(): unknown {
  return [
    sym("let*"),
    [
      [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 0n]],
      [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 104n],
      [
        sym("let*"),
        [
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]],
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
          [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]],
          [
            sym("sb_fast"),
            sym("b1"),
            [sym("and"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2n], [sym("<"), sym("depth"), 256n]]
          ],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("u<="), [sym("+"), sym("u"), 5n], [sym("load"), sym("i64"), sym("ep"), 16n]],
          [
            sym("let"),
            [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]]],
            [sym("store"), sym("i8"), sym("bp"), 0n, [sym("trunc"), sym("i8"), 6n]],
            [sym("store"), sym("i32"), sym("bp"), 1n, [sym("trunc"), sym("i32"), sym("n")]],
            [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 5n]]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 6n],
            [sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("n")],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
              [sym("ret")]
            ]
          ]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let*"),
            [
              [
                sym("el"),
                sym("val"),
                [
                  sym("loadx"),
                  sym("val"),
                  [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 5n]],
                  sym("i"),
                  8n,
                  16n
                ]
              ],
              [sym("ew"), sym("i64"), [sym("val->i64"), sym("el")]],
              [sym("etg"), sym("i64"), [sym("and"), sym("ew"), 7n]],
              [sym("ep2"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
              [sym("m2"), sym("i64"), [sym("load"), sym("i64"), sym("ep2"), 0n]],
              [sym("u2"), sym("i64"), [sym("load"), sym("i64"), sym("ep2"), 8n]],
              [sym("cap2"), sym("i64"), [sym("load"), sym("i64"), sym("ep2"), 16n]],
              [sym("done"), sym("i64"), 0n]
            ],
            [sym("if"), [sym("=="), sym("m2"), 0n], [sym("ret")]],
            [
              sym("if"),
              sym("sb_fast"),
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("etg"), 0n], [sym("u<="), [sym("+"), sym("u2"), 9n], sym("cap2")]],
                [
                  sym("let"),
                  [[sym("bp2"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m2"), 24n], sym("u2")]]]],
                  [sym("store"), sym("i8"), sym("bp2"), 0n, [sym("trunc"), sym("i8"), 1n]],
                  [sym("store"), sym("i64"), sym("bp2"), 1n, [sym("sar"), sym("ew"), 3n]],
                  [sym("store"), sym("i64"), sym("ep2"), 8n, [sym("+"), sym("u2"), 9n]],
                  [sym("set!"), sym("done"), 1n]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("ew"), 7n], [sym("u<"), sym("u2"), sym("cap2")]],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i8"),
                      [sym("i64->ptr"), [sym("+"), sym("m2"), 24n]],
                      sym("u2"),
                      [sym("trunc"), sym("i8"), 0n]
                    ],
                    [sym("store"), sym("i64"), sym("ep2"), 8n, [sym("+"), sym("u2"), 1n]],
                    [sym("set!"), sym("done"), 1n]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("etg"), 3n],
                    [
                      sym("let*"),
                      [
                        [sym("ns"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("ew"), 3n]], 8n]],
                        [sym("no"), sym("i64"), [sym("-"), [sym("val->i64"), sym("ns")], 2n]],
                        [sym("nl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("no")], 8n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym("u<="), sym("nl"), 56n],
                          [sym("u<="), [sym("+"), [sym("+"), sym("u2"), 13n], sym("nl")], sym("cap2")]
                        ],
                        [
                          sym("let"),
                          [[sym("bp2"), sym("i64"), [sym("+"), [sym("+"), sym("m2"), 24n], sym("u2")]]],
                          [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp2")], 0n, [sym("trunc"), sym("i8"), 4n]],
                          [sym("store"), sym("i32"), [sym("i64->ptr"), sym("bp2")], 1n, [sym("trunc"), sym("i32"), sym("nl")]],
                          [
                            sym("let"),
                            [
                              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp2"), 5n]]],
                              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("no"), 16n]]],
                              [sym("k"), sym("i64"), 0n]
                            ],
                            [
                              sym("while"),
                              [sym("<"), sym("k"), sym("nl")],
                              [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                              [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                            ]
                          ],
                          [sym("store"), sym("i64"), sym("ep2"), 8n, [sym("+"), [sym("+"), sym("u2"), 5n], sym("nl")]],
                          [sym("set!"), sym("done"), 1n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("etg"), 2n],
                      [
                        sym("let*"),
                        [
                          [sym("so"), sym("i64"), [sym("-"), sym("ew"), 2n]],
                          [sym("sl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("so")], 8n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("u<="), sym("sl"), 56n],
                            [sym("u<="), [sym("+"), [sym("+"), sym("u2"), 13n], sym("sl")], sym("cap2")]
                          ],
                          [
                            sym("let"),
                            [[sym("bp2"), sym("i64"), [sym("+"), [sym("+"), sym("m2"), 24n], sym("u2")]]],
                            [sym("store"), sym("i8"), [sym("i64->ptr"), sym("bp2")], 0n, [sym("trunc"), sym("i8"), 3n]],
                            [sym("store"), sym("i32"), [sym("i64->ptr"), sym("bp2")], 1n, [sym("trunc"), sym("i32"), sym("sl")]],
                            [
                              sym("let"),
                              [
                                [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("bp2"), 5n]]],
                                [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("so"), 16n]]],
                                [sym("k"), sym("i64"), 0n]
                              ],
                              [
                                sym("while"),
                                [sym("<"), sym("k"), sym("sl")],
                                [sym("store"), sym("i64"), sym("dp"), sym("k"), [sym("load"), sym("i64"), sym("sp"), sym("k")]],
                                [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                              ]
                            ],
                            [sym("store"), sym("i64"), sym("ep2"), 8n, [sym("+"), [sym("+"), sym("u2"), 5n], sym("sl")]],
                            [sym("set!"), sym("done"), 1n]
                          ]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("done"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("el"), [sym("+"), sym("depth"), 1n]],
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
                  [sym("ret")]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 168n],
      [
        sym("let*"),
        [
          [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]],
          [
            sym("root"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 16n]
          ],
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
          [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]]
        ],
        [
          sym("if"),
          [sym("u<="), [sym("+"), sym("u"), 5n], [sym("load"), sym("i64"), sym("ep"), 16n]],
          [
            sym("let"),
            [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]]],
            [sym("store"), sym("i8"), sym("bp"), 0n, [sym("trunc"), sym("i8"), 7n]],
            [sym("store"), sym("i32"), sym("bp"), 1n, [sym("trunc"), sym("i32"), sym("cnt")]],
            [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 5n]]
          ],
          [
            sym("progn"),
            [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 7n],
            [sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("cnt")],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
              [sym("ret")]
            ]
          ]
        ],
        [sym("call-void"), "rt_w2p_enc_hnode", sym("est"), sym("root"), [sym("+"), sym("depth"), 1n]],
        [sym("ret")]
      ]
    ]
  ];
}

/** Piece 4 of rt_w2p_enc_val: heap tag-5 subtag dispatch (second half). */
// local
function xaAirRtW2pEncValPiece4(): unknown {
  return [
    [
      sym("if"),
      [sym("or"), [sym("=="), sym("sub"), 72n], [sym("=="), sym("sub"), 216n]],
      [
        sym("let*"),
        [
          [
            sym("raw0"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]
          ],
          [sym("op"), sym("i64"), [sym("if"), [sym("=="), sym("sub"), 72n], 8n, 11n]],
          [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
          [
            sym("raw_v"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("sub"), 72n],
                [sym("=="), [sym("load"), sym("i64"), sym("ep"), 24n], 1n],
                [sym("=="), [sym("shr"), sym("raw0"), 32n], 0n]
              ],
              [
                sym("or"),
                sym("raw0"),
                [
                  sym("shl"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n],
                  32n
                ]
              ],
              sym("raw0")
            ]
          ],
          [sym("m"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 0n]],
          [sym("u"), sym("i64"), [sym("load"), sym("i64"), sym("ep"), 8n]]
        ],
        [
          sym("if"),
          [sym("u<="), [sym("+"), sym("u"), 9n], [sym("load"), sym("i64"), sym("ep"), 16n]],
          [
            sym("let"),
            [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), [sym("+"), sym("m"), 24n], sym("u")]]]],
            [sym("store"), sym("i8"), sym("bp"), 0n, [sym("trunc"), sym("i8"), sym("op")]],
            [sym("store"), sym("i64"), sym("bp"), 1n, sym("raw_v")],
            [sym("store"), sym("i64"), sym("ep"), 8n, [sym("+"), sym("u"), 9n]],
            [sym("ret")]
          ]
        ],
        [sym("call-void"), "rt_w2p_enc_u8", sym("est"), sym("op")],
        [sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("raw_v")],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("or"), [sym("=="), sym("sub"), 136n], [sym("=="), sym("sub"), 56n]],
      [
        sym("let"),
        [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]],
        [
          sym("call-void"),
          "rt_w2p_enc_u8",
          sym("est"),
          [sym("if"), [sym("=="), sym("sub"), 136n], 12n, 21n]
        ],
        [sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("n")],
        [
          sym("call-void"),
          "rt_w2p_enc_bytes",
          sym("est"),
          [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5n], 16n],
          [sym("shl"), sym("n"), 3n]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("or"), [sym("=="), sym("sub"), 88n], [sym("=="), sym("sub"), 184n]],
      [
        sym("let"),
        [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]],
        [sym("call-void"), "rt_w2p_enc_u8", sym("est"), [sym("if"), [sym("=="), sym("sub"), 88n], 16n, 17n]],
        [sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("n")],
        [
          sym("call-void"),
          "rt_w2p_enc_bytes",
          sym("est"),
          [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5n], 16n],
          [sym("shl"), sym("n"), 2n]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 248n],
      [
        sym("let"),
        [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]]],
        [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 18n],
        [sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("n")],
        [
          sym("call-void"),
          "rt_w2p_enc_bytes",
          sym("est"),
          [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5n], 16n],
          sym("n")
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("or"), [sym("=="), sym("sub"), 120n], [sym("=="), sym("sub"), 152n]],
      [
        sym("let"),
        [
          [sym("nf"), sym("i64"), [sym("shr"), [sym("-"), [sym("shr"), sym("hdr"), 8n], 16n], 3n]],
          [
            sym("tval"),
            sym("val"),
            [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]
          ]
        ],
        [
          sym("call-void"),
          "rt_w2p_enc_u8",
          sym("est"),
          [sym("if"), [sym("=="), sym("sub"), 120n], 13n, 14n]
        ],
        [sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("nf")],
        [
          sym("if"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
          [sym("ret")]
        ],
        [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("tval"), [sym("+"), sym("depth"), 1n]],
        [
          sym("if"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
          [sym("ret")]
        ],
        [
          sym("call-void"),
          "rt_w2p_enc_bytes",
          sym("est"),
          [sym("+"), [sym("-"), [sym("val->i64"), sym("v")], 5n], 16n],
          [sym("shl"), sym("nf"), 3n]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 64n],
      [sym("progn"), [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0n], [sym("ret")]]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 200n],
      [
        sym("let*"),
        [
          [sym("op2"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]]],
          [sym("bstr"), sym("val"), [sym("load"), sym("val"), sym("op2"), 8n]],
          [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("op2"), 16n]],
          [sym("slen"), sym("i64"), [sym("load"), sym("i64"), sym("op2"), 24n]]
        ],
        [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 15n],
        [sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("slen")],
        [
          sym("call-void"),
          "rt_w2p_enc_bytes",
          sym("est"),
          [sym("+"), [sym("+"), [sym("-"), [sym("val->i64"), sym("bstr")], 2n], 16n], sym("off")],
          sym("slen")
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("sub"), 176n],
      [
        sym("let"),
        [[sym("is_rem"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 24n]]],
        [
          sym("if"),
          [sym("=="), sym("is_rem"), 1n],
          [sym("progn"), [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0n], [sym("ret")]]
        ],
        [sym("call-void"), "rt_w2p_enc_reserve", sym("est"), 9n],
        [
          sym("if"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
          [sym("ret")]
        ],
        [
          sym("let"),
          [
            [
              sym("pend"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 16n]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("pend"), 0n],
              [sym("!="), sym("pend"), 1n],
              [sym("!="), sym("pend"), 2n]
            ],
            [
              sym("progn"),
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64n]], 0n, 1n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 56n]], 0n, 1n],
              [
                sym("let"),
                [[sym("m_cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n]]],
                [
                  sym("if"),
                  [sym("!="), sym("m_cur"), 0n],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("m_cur")],
                    16n,
                    [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m_cur")], 16n], [sym("shl"), 1n, 60n]]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("fslot"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("-"), sym("w"), 5n]], 8n]
              ]
            ],
            [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 19n],
            [sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("pend")],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
              [sym("ret")]
            ],
            [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("fslot"), [sym("+"), sym("depth"), 1n]],
            [sym("ret")]
          ]
        ]
      ]
    ]
  ];
}

/** Piece 5 of rt_w2p_enc_val: remaining immediate tags and unserializable fallback. */
// local
function xaAirRtW2pEncValPiece5(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("tg"), 6n],
      [
        sym("let*"),
        [
          [sym("op"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 6n]]],
          [sym("sign"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 8n]],
          [sym("nl"), sym("i64"), [sym("load"), sym("i64"), sym("op"), 16n]]
        ],
        [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 2n],
        [sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("sign")],
        [sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("nl")],
        [
          sym("call-void"),
          "rt_w2p_enc_bytes",
          sym("est"),
          [sym("+"), [sym("-"), sym("w"), 6n], 24n],
          [sym("shl"), sym("nl"), 2n]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("tg"), 4n],
      [
        sym("let"),
        [[sym("is_rem"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 24n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("is_rem"), 1n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 48n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0n], [sym("ret")]]
        ],
        [
          sym("let*"),
          [
            [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("-"), sym("w"), 4n]]],
            [sym("fn_p"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
            [sym("ar"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 16n]],
            [sym("nenv"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 24n]],
            [sym("sv"), sym("val"), [sym("load"), sym("val"), sym("cp"), 32n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [sym("call-void"), "rt_w2p_enc_u8", sym("est"), 20n],
          [sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("fn_p")],
          [sym("call-void"), "rt_w2p_enc_u64", sym("est"), sym("ar")],
          [sym("call-void"), "rt_w2p_enc_u32", sym("est"), sym("nenv")],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
            [sym("ret")]
          ],
          [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("sv"), [sym("+"), sym("depth"), 1n]],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
            [sym("ret")]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("nenv")],
            [
              sym("let"),
              [
                [
                  sym("ev"),
                  sym("val"),
                  [
                    sym("loadx"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("v")], 4n]],
                    sym("i"),
                    8n,
                    40n
                  ]
                ]
              ],
              [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("ev"), [sym("+"), sym("depth"), 1n]],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
                [sym("ret")]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret")]
        ]
      ]
    ],
    [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0n]
  ];
}

/** Rebuilds rt_w2p_enc_val from quoted pieces so every helper stays under the size cap. */
// local
function xaAirRtW2pEncValForm(): unknown {
  return xaAirRtW2pConcat(
    [
      [
        sym("routine"),
        "rt_w2p_enc_val",
        [[sym("est"), sym("i64")], [sym("v"), sym("val")], [sym("depth"), sym("i64")]],
        sym("->"),
        null,
        [sym("attrs"), sym("noguard")],
        [
          sym("let"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("slim"), sym("i64"), [sym("tc-load"), sym("stack-limit")]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
            [
              sym("let"),
              [
                [
                  sym("f"),
                  sym("i64"),
                  [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n], 1n]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 328n]], 0n, sym("f")],
              [
                sym("if"),
                [sym("<"), sym("f"), 0n],
                [sym("progn"), [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 4n], [sym("ret")]]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("!="), sym("slim"), 0n], [sym("u<="), [sym("fp-get")], sym("slim")]],
            [sym("progn"), [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 3n], [sym("ret")]]
          ]
        ],
        [
          sym("if"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("est")], 0n], 0n],
          [sym("ret")]
        ],
        [
          sym("if"),
          [sym(">"), sym("depth"), 256n],
          [sym("progn"), [sym("call-void"), "rt_w2p_enc_abort", sym("est"), 0n], [sym("ret")]]
        ]
      ],
      [
        xaAirRtW2pConcat(
          [
            xaAirRtW2pEncValPiece1(),
            xaAirRtW2pEncValPiece2(),
            [
              xaAirRtW2pConcat(
                [
                  [sym("if"), [sym("=="), sym("tg"), 5n]],
                  [xaAirRtW2pConcat([xaAirRtW2pEncValPiece3(), xaAirRtW2pEncValPiece4()])]
                ]
              )
            ],
            xaAirRtW2pEncValPiece5()
          ]
        )
      ]
    ]
  );
}

/** Part 14 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_w2p_encode_impl .. rt_w2p_dec_fail (4 routines). */
// local
function xaAirRtW2pLockPart14(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_encode_impl",
      [[sym("v"), sym("val")], [sym("is_remote"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("call"), "rt_ext_bytes_prescan_no_host_chk", [sym("val->i64"), sym("v")]], 0n],
        [sym("ret"), 0n, 1n]
      ],
      [
        sym("let"),
        [[sym("msg"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", 0n]]],
        [sym("if"), [sym("=="), sym("msg"), 0n], [sym("ret"), 0n, 2n]],
        [
          sym("let*"),
          [
            [sym("est"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 56n]]],
            [sym("ep"), sym("ptr"), [sym("i64->ptr"), sym("est")]]
          ],
          [sym("store"), sym("i64"), sym("ep"), 0n, sym("msg")],
          [sym("store"), sym("i64"), sym("ep"), 8n, 0n],
          [
            sym("store"),
            sym("i64"),
            sym("ep"),
            16n,
            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 8n], 24n]
          ],
          [sym("store"), sym("i64"), sym("ep"), 24n, [sym("and"), sym("is_remote"), 255n]],
          [sym("store"), sym("i64"), sym("ep"), 32n, 1n],
          [sym("store"), sym("i64"), sym("ep"), 40n, 0n],
          [sym("store"), sym("i64"), sym("ep"), 48n, [sym("shr"), sym("is_remote"), 8n]],
          [sym("call-void"), "rt_w2p_enc_val", sym("est"), sym("v"), 0n],
          [
            sym("let*"),
            [
              [sym("ep2"), sym("ptr"), [sym("i64->ptr"), sym("est")]],
              [sym("fmsg"), sym("i64"), [sym("load"), sym("i64"), sym("ep2"), 0n]],
              [sym("used"), sym("i64"), [sym("load"), sym("i64"), sym("ep2"), 8n]],
              [sym("ek"), sym("i64"), [sym("load"), sym("i64"), sym("ep2"), 40n]]
            ],
            [sym("if"), [sym("=="), sym("fmsg"), 0n], [sym("ret"), 0n, sym("ek")]],
            [
              sym("let"),
              [[sym("old_fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fmsg")], 16n]]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("fmsg")],
                16n,
                [sym("or"), [sym("and"), sym("old_fl"), [sym("shl"), 1n, 60n]], sym("used")]
              ],
              [sym("ret"), sym("fmsg"), 0n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_wire_encode_status",
      [[sym("v"), sym("val")], [sym("is_remote"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("fmsg"), sym("i64")], [sym("ek"), sym("i64")]],
        [sym("call"), "rt_w2p_encode_impl", sym("v"), sym("is_remote")],
        [sym("ret"), sym("fmsg"), [sym("if"), [sym("!="), sym("fmsg"), 0n], 1n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_wire_encode",
      [[sym("v"), sym("val")], [sym("is_remote"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("fmsg"), sym("i64")], [sym("ek"), sym("i64")]],
        [sym("call"), "rt_w2p_encode_impl", sym("v"), sym("is_remote")],
        [sym("if"), [sym("!="), sym("fmsg"), 0n], [sym("ret"), sym("fmsg")]],
        [
          sym("if"),
          [sym("=="), sym("ek"), 1n],
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_eb_escape"]],
          [
            sym("if"),
            [sym("=="), sym("ek"), 2n],
            [sym("call-void"), "rt_gc_oom"],
            [
              sym("if"),
              [sym("=="), sym("ek"), 3n],
              [sym("call-void"), "rt_sb_stack_err"],
              [
                sym("if"),
                [sym("=="), sym("ek"), 4n],
                [sym("call-void"), "rt_sandbox_fuel_err"],
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_unser"]]
              ]
            ]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_dec_fail",
      [[sym("cst"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cst")]]],
        [sym("store"), sym("i64"), sym("cp"), 16n, 0n],
        [
          sym("if"),
          [sym("=="), [sym("load"), sym("i64"), sym("cp"), 24n], 0n],
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_msg_err"]]
        ],
        [sym("ret"), [null]]
      ]
    ]
  ];
}

/** Piece 1 of rt_w2p_dec_val: wire tag fetch and primitive/string/symbol decoders. */
// local
function xaAirRtW2pDecValPiece1(): unknown {
  return [
    sym("let"),
    [
      [
        sym("op"),
        sym("i64"),
        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cur")], 0n]]
      ]
    ],
    [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1n]],
    [sym("store"), sym("i64"), sym("cp"), 0n, sym("cur")],
    [
      sym("if"),
      [sym("=="), sym("op"), 1n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u>"), [sym("+"), sym("cur"), 8n], sym("end")],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let"),
          [[sym("xv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
          [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), sym("cur"), 8n]],
          [
            sym("if"),
            [sym("!="), [sym("sar"), [sym("shl"), sym("xv"), 3n], 3n], sym("xv")],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("ret"), [sym("fix-word"), [sym("shl"), sym("xv"), 3n]]]
        ]
      ]
    ],
    [sym("if"), [sym("=="), sym("op"), 0n], [sym("ret"), [null]]],
    [
      sym("if"),
      [sym("=="), sym("op"), 5n],
      [
        sym("let"),
        [
          [sym("rlst"), sym("val"), [null]],
          [sym("cont"), sym("i64"), 1n],
          [
            sym("sb_fast"),
            sym("b1"),
            [sym("and"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2n], [sym("<"), sym("depth"), 256n]]
          ]
        ],
        [
          sym("while"),
          [sym("!="), sym("cont"), 0n],
          [
            sym("let"),
            [
              [sym("el"), sym("val"), [null]],
              [sym("c0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n]],
              [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 8n]],
              [sym("fast"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("and"), sym("sb_fast"), [sym("u<"), sym("c0"), sym("e0")]],
              [
                sym("let"),
                [
                  [
                    sym("eop"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c0")], 0n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("eop"), 0n],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("c0"), 1n]],
                    [sym("set!"), sym("fast"), 1n]
                  ],
                  [
                    sym("if"),
                    [sym("and"), [sym("=="), sym("eop"), 1n], [sym("u<="), [sym("+"), sym("c0"), 9n], sym("e0")]],
                    [
                      sym("let"),
                      [[sym("xv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c0")], 1n]]],
                      [
                        sym("if"),
                        [sym("=="), [sym("sar"), [sym("shl"), sym("xv"), 3n], 3n], sym("xv")],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("c0"), 9n]],
                          [sym("set!"), sym("el"), [sym("fix-word"), [sym("shl"), sym("xv"), 3n]]],
                          [sym("set!"), sym("fast"), 1n]
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("=="), sym("eop"), 4n], [sym("u<="), [sym("+"), sym("c0"), 5n], sym("e0")]],
                      [
                        sym("let"),
                        [
                          [
                            sym("slen"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("c0")], 1n]]
                          ],
                          [sym("p0"), sym("i64"), [sym("+"), sym("c0"), 5n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("u<="), sym("slen"), 4096n],
                            [sym("u<="), [sym("+"), sym("p0"), sym("slen")], sym("e0")]
                          ],
                          [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("p0"), sym("slen")]],
                            [sym("set!"), sym("el"), [sym("call"), "rt_intern_buf_ptr", sym("p0"), sym("slen")]],
                            [sym("set!"), sym("fast"), 1n]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("eop"), 3n], [sym("u<="), [sym("+"), sym("c0"), 5n], sym("e0")]],
                        [
                          sym("let"),
                          [
                            [
                              sym("slen"),
                              sym("i64"),
                              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("c0")], 1n]]
                            ],
                            [sym("p0"), sym("i64"), [sym("+"), sym("c0"), 5n]]
                          ],
                          [
                            sym("if"),
                            [
                              sym("and"),
                              [sym("u<="), sym("slen"), 67108864n],
                              [sym("u<="), [sym("+"), sym("p0"), sym("slen")], sym("e0")]
                            ],
                            [
                              sym("progn"),
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("p0"), sym("slen")]],
                              [sym("set!"), sym("el"), [sym("call"), "rt_w1s_str_from_buf", sym("p0"), sym("slen")]],
                              [sym("set!"), sym("fast"), 1n]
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
              sym("if"),
              [sym("=="), sym("fast"), 0n],
              [
                sym("progn"),
                [sym("set!"), sym("el"), [sym("call"), "rt_w2p_dec_val", sym("cst"), [sym("+"), sym("depth"), 1n]]],
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 16n], 0n],
                  [sym("ret"), [null]]
                ]
              ]
            ],
            [
              sym("let*"),
              [[sym("hp0"), sym("i64"), [sym("hp-get")]], [sym("nxt"), sym("i64"), [sym("+"), sym("hp0"), 24n]]],
              [
                sym("if"),
                [sym("and"), [sym("u>="), sym("nxt"), sym("hp0")], [sym("u<="), sym("nxt"), [sym("hl-get")]]],
                [
                  sym("let"),
                  [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("hp0")]]],
                  [sym("hp-set"), sym("nxt")],
                  [sym("store"), sym("i64"), sym("pp"), 0n, 6152n],
                  [sym("store"), sym("val"), sym("pp"), 8n, sym("el")],
                  [sym("store"), sym("val"), sym("pp"), 16n, sym("rlst")],
                  [sym("set!"), sym("rlst"), [sym("i64->val"), [sym("or"), sym("hp0"), 1n]]]
                ],
                [sym("set!"), sym("rlst"), [sym("call"), "rt_b_cons", sym("el"), sym("rlst")]]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("nc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n]],
              [sym("ne"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 8n]]
            ],
            [
              sym("if"),
              [sym("u>="), sym("nc"), sym("ne")],
              [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
            ],
            [
              sym("if"),
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("nc")], 0n]],
                5n
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("nc"), 1n]],
              [sym("set!"), sym("cont"), 0n]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [sym("tl"), sym("val"), [null]],
            [sym("c1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n]],
            [sym("e1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 8n]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              sym("sb_fast"),
              [sym("u<"), sym("c1"), sym("e1")],
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c1")], 0n]],
                0n
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("c1"), 1n]],
            [
              sym("progn"),
              [sym("set!"), sym("tl"), [sym("call"), "rt_w2p_dec_val", sym("cst"), [sym("+"), sym("depth"), 1n]]],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 16n], 0n],
                [sym("ret"), [null]]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [sym("acc"), sym("val"), sym("tl")],
              [sym("rc"), sym("val"), sym("rlst")],
              [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
              [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
            ],
            [
              sym("while"),
              [sym("=="), [sym("and"), [sym("val->i64"), sym("rc")], 7n], 1n],
              [
                sym("let*"),
                [
                  [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("rc")], 1n]],
                  [sym("nx"), sym("val"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("obj")], 16n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("u>="), sym("obj"), sym("ns")], [sym("u<"), sym("obj"), sym("ne")]],
                  [sym("store"), sym("val"), [sym("i64->ptr"), sym("obj")], 16n, sym("acc")],
                  [sym("call-void"), "rt_rem_slot", [sym("+"), sym("obj"), 16n], [sym("val->i64"), sym("acc")]]
                ],
                [sym("set!"), sym("acc"), sym("rc")],
                [sym("set!"), sym("rc"), sym("nx")]
              ]
            ],
            [sym("ret"), sym("acc")]
          ]
        ]
      ]
    ]
  ];
}

/** Piece 2 of rt_w2p_dec_val: f64, pid, and cons/list decoders. */
// local
function xaAirRtW2pDecValPiece2(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("op"), 3n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
            ],
            [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("slen"), 67108864n],
              [sym("u>"), [sym("+"), sym("p0"), sym("slen")], sym("end")]
            ],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), sym("p0"), sym("slen")]],
          [sym("ret"), [sym("call"), "rt_w1s_str_from_buf", sym("p0"), sym("slen")]]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 4n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
            ],
            [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("slen"), 4096n],
              [sym("u>"), [sym("+"), sym("p0"), sym("slen")], sym("end")]
            ],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), sym("p0"), sym("slen")]],
          [sym("ret"), [sym("call"), "rt_intern_buf_ptr", sym("p0"), sym("slen")]]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 6n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let"),
          [
            [
              sym("cnt"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
            ],
            [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("cnt"), 33554432n],
              [sym("u>"), sym("cnt"), [sym("-"), sym("end"), sym("p0")]]
            ],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, sym("p0")],
          [
            sym("let"),
            [
              [sym("out"), sym("val"), [sym("call"), "rt_w2p_alloc_vec_nil", sym("cnt")]],
              [
                sym("sb_fast"),
                sym("b1"),
                [sym("and"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2n], [sym("<"), sym("depth"), 256n]]
              ],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("cnt")],
              [
                sym("let"),
                [
                  [sym("el"), sym("val"), [null]],
                  [sym("c0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n]],
                  [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 8n]],
                  [sym("fast"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [sym("and"), sym("sb_fast"), [sym("u<"), sym("c0"), sym("e0")]],
                  [
                    sym("let"),
                    [
                      [
                        sym("eop"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c0")], 0n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("eop"), 0n],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("c0"), 1n]],
                        [sym("set!"), sym("fast"), 1n]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("eop"), 1n], [sym("u<="), [sym("+"), sym("c0"), 9n], sym("e0")]],
                        [
                          sym("let"),
                          [[sym("xv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c0")], 1n]]],
                          [
                            sym("if"),
                            [sym("=="), [sym("sar"), [sym("shl"), sym("xv"), 3n], 3n], sym("xv")],
                            [
                              sym("progn"),
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("c0"), 9n]],
                              [sym("set!"), sym("el"), [sym("fix-word"), [sym("shl"), sym("xv"), 3n]]],
                              [sym("set!"), sym("fast"), 1n]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("and"), [sym("=="), sym("eop"), 4n], [sym("u<="), [sym("+"), sym("c0"), 5n], sym("e0")]],
                          [
                            sym("let"),
                            [
                              [
                                sym("slen"),
                                sym("i64"),
                                [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("c0")], 1n]]
                              ],
                              [sym("sp0"), sym("i64"), [sym("+"), sym("c0"), 5n]]
                            ],
                            [
                              sym("if"),
                              [
                                sym("and"),
                                [sym("u<="), sym("slen"), 4096n],
                                [sym("u<="), [sym("+"), sym("sp0"), sym("slen")], sym("e0")]
                              ],
                              [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("sp0"), sym("slen")]],
                                [sym("set!"), sym("el"), [sym("call"), "rt_intern_buf_ptr", sym("sp0"), sym("slen")]],
                                [sym("set!"), sym("fast"), 2n]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("eop"), 3n], [sym("u<="), [sym("+"), sym("c0"), 5n], sym("e0")]],
                            [
                              sym("let"),
                              [
                                [
                                  sym("slen"),
                                  sym("i64"),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("c0")], 1n]]
                                ],
                                [sym("sp0"), sym("i64"), [sym("+"), sym("c0"), 5n]]
                              ],
                              [
                                sym("if"),
                                [
                                  sym("and"),
                                  [sym("u<="), sym("slen"), 67108864n],
                                  [sym("u<="), [sym("+"), sym("sp0"), sym("slen")], sym("e0")]
                                ],
                                [
                                  sym("progn"),
                                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("sp0"), sym("slen")]],
                                  [sym("set!"), sym("el"), [sym("call"), "rt_w1s_str_from_buf", sym("sp0"), sym("slen")]],
                                  [sym("set!"), sym("fast"), 2n]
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
                  sym("if"),
                  [sym("=="), sym("fast"), 1n],
                  [
                    sym("storex"),
                    sym("val"),
                    [sym("i64->ptr"), [sym("-"), [sym("val->i64"), sym("out")], 5n]],
                    sym("i"),
                    8n,
                    16n,
                    sym("el")
                  ],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("=="), sym("fast"), 0n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("el"), [sym("call"), "rt_w2p_dec_val", sym("cst"), [sym("+"), sym("depth"), 1n]]],
                        [
                          sym("if"),
                          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 16n], 0n],
                          [sym("ret"), [null]]
                        ]
                      ]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("vobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("out")], 5n]],
                        [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                        [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("u>="), sym("vobj"), sym("ns")], [sym("u<"), sym("vobj"), sym("ne")]],
                        [sym("storex"), sym("val"), [sym("i64->ptr"), sym("vobj")], sym("i"), 8n, 16n, sym("el")],
                        [
                          sym("call-void"),
                          "rt_rem_slot",
                          [sym("+"), sym("vobj"), [sym("+"), 16n, [sym("shl"), sym("i"), 3n]]],
                          [sym("val->i64"), sym("el")]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), sym("out")]
          ]
        ]
      ]
    ]
  ];
}

/** Piece 3 of rt_w2p_dec_val: map, vector, and packed-vector decoders. */
// local
function xaAirRtW2pDecValPiece3(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("op"), 7n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let"),
          [
            [
              sym("cnt"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
            ],
            [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("cnt"), 16777216n],
              [sym("u>"), [sym("shl"), sym("cnt"), 1n], [sym("-"), sym("end"), sym("p0")]]
            ],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, sym("p0")],
          [
            sym("let"),
            [
              [sym("m"), sym("val"), [sym("call"), "rt_b_make_map"]],
              [
                sym("sb_fast"),
                sym("b1"),
                [sym("and"), [sym("!="), [sym("tc-load"), sym("sandbox")], 2n], [sym("<"), sym("depth"), 256n]]
              ],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("cnt")],
              [
                sym("let"),
                [
                  [sym("mk"), sym("val"), [null]],
                  [sym("c0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n]],
                  [sym("e0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 8n]],
                  [sym("kfast"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [sym("and"), sym("sb_fast"), [sym("u<"), sym("c0"), sym("e0")]],
                  [
                    sym("let"),
                    [
                      [
                        sym("kop"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c0")], 0n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("=="), sym("kop"), 4n], [sym("u<="), [sym("+"), sym("c0"), 5n], sym("e0")]],
                      [
                        sym("let"),
                        [
                          [
                            sym("slen"),
                            sym("i64"),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("c0")], 1n]]
                          ],
                          [sym("kp0"), sym("i64"), [sym("+"), sym("c0"), 5n]]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym("u<="), sym("slen"), 4096n],
                            [sym("u<="), [sym("+"), sym("kp0"), sym("slen")], sym("e0")]
                          ],
                          [
                            sym("progn"),
                            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("kp0"), sym("slen")]],
                            [sym("set!"), sym("mk"), [sym("call"), "rt_intern_buf_ptr", sym("kp0"), sym("slen")]],
                            [sym("set!"), sym("kfast"), 1n]
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("kop"), 1n], [sym("u<="), [sym("+"), sym("c0"), 9n], sym("e0")]],
                        [
                          sym("let"),
                          [[sym("xv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c0")], 1n]]],
                          [
                            sym("if"),
                            [sym("=="), [sym("sar"), [sym("shl"), sym("xv"), 3n], 3n], sym("xv")],
                            [
                              sym("progn"),
                              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("c0"), 9n]],
                              [sym("set!"), sym("mk"), [sym("fix-word"), [sym("shl"), sym("xv"), 3n]]],
                              [sym("set!"), sym("kfast"), 1n]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("kfast"), 0n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("mk"), [sym("call"), "rt_w2p_dec_val", sym("cst"), [sym("+"), sym("depth"), 1n]]],
                    [
                      sym("if"),
                      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 16n], 0n],
                      [sym("ret"), [null]]
                    ]
                  ]
                ],
                [
                  sym("let"),
                  [
                    [sym("mv"), sym("val"), [null]],
                    [sym("c1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n]],
                    [sym("e1"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 8n]],
                    [sym("vfast"), sym("i64"), 0n]
                  ],
                  [
                    sym("if"),
                    [sym("and"), sym("sb_fast"), [sym("u<"), sym("c1"), sym("e1")]],
                    [
                      sym("let"),
                      [
                        [
                          sym("vop"),
                          sym("i64"),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c1")], 0n]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("vop"), 0n],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("c1"), 1n]],
                          [sym("set!"), sym("vfast"), 1n]
                        ],
                        [
                          sym("if"),
                          [sym("and"), [sym("=="), sym("vop"), 1n], [sym("u<="), [sym("+"), sym("c1"), 9n], sym("e1")]],
                          [
                            sym("let"),
                            [[sym("xv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c1")], 1n]]],
                            [
                              sym("if"),
                              [sym("=="), [sym("sar"), [sym("shl"), sym("xv"), 3n], 3n], sym("xv")],
                              [
                                sym("progn"),
                                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("c1"), 9n]],
                                [sym("set!"), sym("mv"), [sym("fix-word"), [sym("shl"), sym("xv"), 3n]]],
                                [sym("set!"), sym("vfast"), 1n]
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("and"), [sym("=="), sym("vop"), 3n], [sym("u<="), [sym("+"), sym("c1"), 5n], sym("e1")]],
                            [
                              sym("let"),
                              [
                                [
                                  sym("slen"),
                                  sym("i64"),
                                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("c1")], 1n]]
                                ],
                                [sym("vp0"), sym("i64"), [sym("+"), sym("c1"), 5n]]
                              ],
                              [
                                sym("if"),
                                [
                                  sym("and"),
                                  [sym("u<="), sym("slen"), 67108864n],
                                  [sym("u<="), [sym("+"), sym("vp0"), sym("slen")], sym("e1")]
                                ],
                                [
                                  sym("progn"),
                                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("vp0"), sym("slen")]],
                                  [sym("set!"), sym("mv"), [sym("call"), "rt_w1s_str_from_buf", sym("vp0"), sym("slen")]],
                                  [sym("set!"), sym("vfast"), 1n]
                                ]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("and"), [sym("=="), sym("vop"), 4n], [sym("u<="), [sym("+"), sym("c1"), 5n], sym("e1")]],
                              [
                                sym("let"),
                                [
                                  [
                                    sym("slen"),
                                    sym("i64"),
                                    [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("c1")], 1n]]
                                  ],
                                  [sym("vp0"), sym("i64"), [sym("+"), sym("c1"), 5n]]
                                ],
                                [
                                  sym("if"),
                                  [
                                    sym("and"),
                                    [sym("u<="), sym("slen"), 4096n],
                                    [sym("u<="), [sym("+"), sym("vp0"), sym("slen")], sym("e1")]
                                  ],
                                  [
                                    sym("progn"),
                                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("vp0"), sym("slen")]],
                                    [sym("set!"), sym("mv"), [sym("call"), "rt_intern_buf_ptr", sym("vp0"), sym("slen")]],
                                    [sym("set!"), sym("vfast"), 1n]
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
                    sym("if"),
                    [sym("=="), sym("vfast"), 0n],
                    [
                      sym("progn"),
                      [sym("set!"), sym("mv"), [sym("call"), "rt_w2p_dec_val", sym("cst"), [sym("+"), sym("depth"), 1n]]],
                      [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 16n], 0n],
                        [sym("ret"), [null]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("m"), [sym("call"), "rt_fbip_map_put", sym("m"), sym("mk"), sym("mv")]]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 10n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("or"), [sym("!="), sym("is_rem"), 0n], [sym("u>"), [sym("+"), sym("cur"), 8n], sym("end")]],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let*"),
          [
            [sym("sv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
            [sym("m"), sym("i64"), [sym("-"), [sym("-"), sym("sv"), 2n], 16n]]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), sym("cur"), 8n]],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_w2p_sbin_register", sym("m")], 0n],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("ret"), [sym("i64->val"), [sym("or"), [sym("+"), sym("m"), 16n], 2n]]]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("or"), [sym("=="), sym("op"), 8n], [sym("=="), sym("op"), 11n]],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u>"), [sym("+"), sym("cur"), 8n], sym("end")],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let*"),
          [
            [sym("raw0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
            [sym("hdr"), sym("i64"), [sym("if"), [sym("=="), sym("op"), 8n], 4168n, 4312n]],
            [
              sym("raw_v"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("op"), 8n],
                  [sym("!="), sym("is_rem"), 0n],
                  [sym("=="), [sym("shr"), sym("raw0"), 32n], 0n]
                ],
                [sym("or"), sym("raw0"), -4294967296n],
                sym("raw0")
              ]
            ]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), sym("cur"), 8n]],
          [
            sym("let"),
            [[sym("p"), sym("i64"), [sym("call"), "rt_alloc", 16n]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, sym("hdr")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n, sym("raw_v")],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
          ]
        ]
      ]
    ]
  ];
}

/** Piece 4 of rt_w2p_dec_val: remaining container, bigint, and fallback decoders. */
// local
function xaAirRtW2pDecValPiece4(): unknown {
  return [
    [
      sym("if"),
      [sym("=="), sym("op"), 2n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u>"), [sym("+"), sym("cur"), 12n], sym("end")],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let*"),
          [
            [sym("sign"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
            [
              sym("nl"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 8n]]
            ],
            [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 12n]],
            [sym("lbytes"), sym("i64"), [sym("shl"), sym("nl"), 2n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("and"), [sym("!="), sym("sign"), 1n], [sym("!="), sym("sign"), -1n]],
              [sym("=="), sym("nl"), 0n],
              [sym("u>"), sym("nl"), 65536n],
              [sym("u>"), [sym("+"), sym("p0"), sym("lbytes")], sym("end")]
            ],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("p0")], [sym("-"), sym("nl"), 1n], 4n, 0n],
              0n
            ],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), sym("p0"), sym("lbytes")]],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 24n, sym("lbytes")], 7n], -8n]],
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]],
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]
            ],
            [sym("store"), sym("i64"), sym("pp"), 0n, [sym("or"), [sym("shl"), sym("totb"), 8n], 48n]],
            [sym("store"), sym("i64"), sym("pp"), 8n, sym("sign")],
            [sym("store"), sym("i64"), sym("pp"), 16n, sym("nl")],
            [
              sym("if"),
              [sym(">"), sym("totb"), 24n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("totb")]], -8n, 0n]
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("p"), 24n]],
              [sym("i64->ptr"), sym("p0")],
              sym("lbytes")
            ],
            [sym("ret"), [sym("call"), "rt_big_norm", [sym("i64->val"), [sym("or"), sym("p"), 6n]]]]
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [
        sym("or"),
        [sym("=="), sym("op"), 12n],
        [sym("=="), sym("op"), 21n],
        [sym("=="), sym("op"), 16n],
        [sym("=="), sym("op"), 17n],
        [sym("=="), sym("op"), 18n]
      ],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let*"),
          [
            [
              sym("cnt"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
            ],
            [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4n]],
            [
              sym("eb"),
              sym("i64"),
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("op"), 12n], [sym("=="), sym("op"), 21n]],
                8n,
                [sym("if"), [sym("=="), sym("op"), 18n], 1n, 4n]
              ]
            ],
            [
              sym("maxc"),
              sym("i64"),
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("op"), 12n], [sym("=="), sym("op"), 21n]],
                33554430n,
                [sym("if"), [sym("=="), sym("op"), 18n], 268435456n, 134217724n]
              ]
            ],
            [
              sym("sub"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("op"), 12n],
                136n,
                [
                  sym("if"),
                  [sym("=="), sym("op"), 21n],
                  56n,
                  [sym("if"), [sym("=="), sym("op"), 16n], 88n, [sym("if"), [sym("=="), sym("op"), 17n], 184n, 248n]]
                ]
              ]
            ],
            [sym("dbytes"), sym("i64"), [sym("*"), sym("cnt"), sym("eb")]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("cnt"), sym("maxc")],
              [sym("u>"), [sym("+"), sym("p0"), sym("dbytes")], sym("end")]
            ],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), sym("p0"), sym("dbytes")]],
          [
            sym("let*"),
            [
              [sym("totb"), sym("i64"), [sym("and"), [sym("+"), [sym("+"), 16n, sym("dbytes")], 7n], -8n]],
              [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("p")],
              0n,
              [sym("or"), [sym("shl"), sym("totb"), 8n], sym("sub")]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 8n, sym("cnt")],
            [
              sym("if"),
              [sym(">"), sym("totb"), 16n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("totb")]], -8n, 0n]
            ],
            [
              sym("if"),
              [sym(">"), sym("dbytes"), 0n],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
                [sym("i64->ptr"), sym("p0")],
                sym("dbytes")
              ]
            ],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("or"), [sym("=="), sym("op"), 13n], [sym("=="), sym("op"), 14n]],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let"),
          [
            [
              sym("nf"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
            ],
            [sym("sub"), sym("i64"), [sym("if"), [sym("=="), sym("op"), 13n], 120n, 152n]]
          ],
          [
            sym("if"),
            [sym("u>"), sym("nf"), 33554432n],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), sym("cur"), 4n]],
          [
            sym("let"),
            [[sym("tval"), sym("val"), [sym("call"), "rt_w2p_dec_val", sym("cst"), [sym("+"), sym("depth"), 1n]]]],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 16n], 0n],
              [sym("ret"), [null]]
            ],
            [
              sym("if"),
              [sym("!="), [sym("and"), [sym("val->i64"), sym("tval")], 7n], 3n],
              [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
            ],
            [
              sym("let*"),
              [
                [sym("c2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n]],
                [sym("e2"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 8n]],
                [sym("dbytes"), sym("i64"), [sym("shl"), sym("nf"), 3n]]
              ],
              [
                sym("if"),
                [sym("u>"), [sym("+"), sym("c2"), sym("dbytes")], sym("e2")],
                [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cst")], 0n, [sym("+"), sym("c2"), sym("dbytes")]],
              [
                sym("let*"),
                [
                  [sym("totb"), sym("i64"), [sym("+"), 16n, sym("dbytes")]],
                  [sym("p"), sym("i64"), [sym("call"), "rt_alloc", sym("totb")]]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("p")],
                  0n,
                  [sym("or"), [sym("shl"), sym("totb"), 8n], sym("sub")]
                ],
                [sym("store"), sym("val"), [sym("i64->ptr"), sym("p")], 8n, sym("tval")],
                [
                  sym("if"),
                  [sym(">"), sym("dbytes"), 0n],
                  [
                    sym("memcpy"),
                    [sym("i64->ptr"), [sym("+"), sym("p"), 16n]],
                    [sym("i64->ptr"), sym("c2")],
                    sym("dbytes")
                  ]
                ],
                [sym("ret"), [sym("i64->val"), [sym("or"), sym("p"), 5n]]]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 15n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let"),
          [
            [
              sym("slen"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
            ],
            [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("slen"), 67108864n],
              [sym("u>"), [sym("+"), sym("p0"), sym("slen")], sym("end")]
            ],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), sym("p0"), sym("slen")]],
          [
            sym("let*"),
            [
              [sym("bstr"), sym("val"), [sym("call"), "rt_w1s_str_from_buf", sym("p0"), sym("slen")]],
              [sym("sp"), sym("i64"), [sym("call"), "rt_alloc", 32n]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n, 8392n],
            [sym("store"), sym("val"), [sym("i64->ptr"), sym("sp")], 8n, sym("bstr")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 16n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sp")], 24n, sym("slen")],
            [sym("ret"), [sym("i64->val"), [sym("or"), sym("sp"), 5n]]]
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 19n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("or"), [sym("!="), sym("is_rem"), 0n], [sym("u>"), [sym("+"), sym("cur"), 8n], sym("end")]],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let"),
          [[sym("pend"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
          [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), sym("cur"), 8n]],
          [
            sym("let"),
            [
              [
                sym("fslot"),
                sym("val"),
                [sym("call"), "rt_w2p_dec_val", sym("cst"), [sym("+"), sym("depth"), 1n]]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 16n], 0n],
              [sym("ret"), [null]]
            ],
            [
              sym("let"),
              [[sym("fp"), sym("i64"), [sym("call"), "rt_alloc", 24n]]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, 6320n],
              [sym("store"), sym("val"), [sym("i64->ptr"), sym("fp")], 8n, sym("fslot")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 16n, sym("pend")],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("pend"), 0n],
                  [sym("!="), sym("pend"), 1n],
                  [sym("!="), sym("pend"), 2n]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("call"), "rt_w1s_fut_weak_reg", sym("fp"), sym("pend"), 0n], 0n],
                  [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 56n]], 0n, 1n]
                ]
              ],
              [sym("ret"), [sym("i64->val"), [sym("or"), sym("fp"), 5n]]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("if"),
      [sym("=="), sym("op"), 20n],
      [
        sym("progn"),
        [
          sym("if"),
          [sym("or"), [sym("!="), sym("is_rem"), 0n], [sym("u>"), [sym("+"), sym("cur"), 20n], sym("end")]],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [
          sym("let"),
          [
            [sym("fn_p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
            [sym("ar"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
            [
              sym("nenv"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 16n]]
            ],
            [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 20n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("u>"), sym("nenv"), 65536n],
              [sym("u>"), sym("nenv"), [sym("-"), sym("end"), sym("p0")]]
            ],
            [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
          ],
          [sym("store"), sym("i64"), sym("cp"), 0n, sym("p0")],
          [
            sym("let"),
            [[sym("sv"), sym("val"), [sym("call"), "rt_w2p_dec_val", sym("cst"), [sym("+"), sym("depth"), 1n]]]],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 16n], 0n],
              [sym("ret"), [null]]
            ],
            [
              sym("let"),
              [
                [
                  sym("clo"),
                  sym("val"),
                  [sym("call"), "rt_alloc_clo", sym("fn_p"), sym("ar"), sym("nenv"), sym("sv")]
                ],
                [sym("i"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("nenv")],
                [
                  sym("let"),
                  [[sym("ev"), sym("val"), [sym("call"), "rt_w2p_dec_val", sym("cst"), [sym("+"), sym("depth"), 1n]]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cst")], 16n], 0n],
                    [sym("ret"), [null]]
                  ],
                  [
                    sym("let"),
                    [
                      [sym("cobj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("clo")], 4n]],
                      [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
                      [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]]
                    ],
                    [
                      sym("if"),
                      [sym("and"), [sym("u>="), sym("cobj"), sym("ns")], [sym("u<"), sym("cobj"), sym("ne")]],
                      [sym("storex"), sym("val"), [sym("i64->ptr"), sym("cobj")], sym("i"), 8n, 40n, sym("ev")],
                      [
                        sym("call-void"),
                        "rt_rem_slot",
                        [sym("+"), sym("cobj"), [sym("+"), 40n, [sym("shl"), sym("i"), 3n]]],
                        [sym("val->i64"), sym("ev")]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("ret"), sym("clo")]
            ]
          ]
        ]
      ]
    ],
    [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
  ];
}

/** Rebuilds rt_w2p_dec_val from quoted pieces so every helper stays under the size cap. */
// local
function xaAirRtW2pDecValForm(): unknown {
  return xaAirRtW2pConcat(
    [
      [
        sym("routine"),
        "rt_w2p_dec_val",
        [[sym("cst"), sym("i64")], [sym("depth"), sym("i64")]],
        sym("->"),
        [sym("val")],
        [
          sym("if"),
          [sym(">"), sym("depth"), 256n],
          [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
        ],
        [sym("if"), [sym("=="), [sym("tc-load"), sym("sandbox")], 2n], [sym("call-void"), "rt_w1s_sb_tick"]]
      ],
      [
        xaAirRtW2pConcat(
          [
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cst")]],
                [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 0n]],
                [sym("end"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 8n]],
                [sym("is_rem"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 24n]]
              ],
              [
                sym("if"),
                [sym("u>="), sym("cur"), sym("end")],
                [sym("ret"), [sym("call"), "rt_w2p_dec_fail", sym("cst")]]
              ]
            ],
            [
              xaAirRtW2pConcat(
                [
                  xaAirRtW2pDecValPiece1(),
                  xaAirRtW2pDecValPiece2(),
                  xaAirRtW2pDecValPiece3(),
                  xaAirRtW2pDecValPiece4()
                ]
              )
            ]
          ]
        )
      ]
    ]
  );
}

/** Part 15 of the lock and wire-codec routine bundle assembled by xa-air-rt-w2p-lock-codec-routines: rt_wire_decode .. rt_xheap_copy (2 routines). */
// local
function xaAirRtW2pLockPart15(): unknown {
  return [
    [
      sym("routine"),
      "rt_wire_decode",
      [[sym("msg"), sym("i64")]],
      sym("->"),
      [sym("val"), sym("i64")],
      [
        sym("let*"),
        [
          [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]],
          [sym("fl"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 16n]],
          [sym("is_rem"), sym("i64"), [sym("and"), [sym("shr"), sym("fl"), 62n], 1n]],
          [sym("plen"), sym("i64"), [sym("and"), sym("fl"), 4294967295n]],
          [sym("beg"), sym("i64"), [sym("+"), sym("msg"), 24n]],
          [sym("end"), sym("i64"), [sym("+"), sym("beg"), sym("plen")]],
          [sym("cst"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("is_rem"), 0n],
            [sym("!="), [sym("and"), sym("fl"), [sym("shl"), 1n, 60n]], 0n]
          ],
          [sym("call-void"), "rt_w2p_hold_gc_pressure"]
        ],
        [
          sym("let"),
          [[sym("cp"), sym("ptr"), [sym("i64->ptr"), sym("cst")]]],
          [sym("store"), sym("i64"), sym("cp"), 0n, sym("beg")],
          [sym("store"), sym("i64"), sym("cp"), 8n, sym("end")],
          [sym("store"), sym("i64"), sym("cp"), 16n, 1n],
          [sym("store"), sym("i64"), sym("cp"), 24n, sym("is_rem")]
        ],
        [
          sym("let*"),
          [
            [sym("v"), sym("val"), [sym("call"), "rt_w2p_dec_val", sym("cst"), 0n]],
            [sym("cp2"), sym("ptr"), [sym("i64->ptr"), sym("cst")]],
            [sym("ok"), sym("i64"), [sym("load"), sym("i64"), sym("cp2"), 16n]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("ok"), 0n],
              [sym("!="), sym("is_rem"), 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("cp2"), 0n], [sym("load"), sym("i64"), sym("cp2"), 8n]]
            ],
            [sym("set!"), sym("ok"), 0n]
          ],
          [sym("ret"), [sym("if"), [sym("!="), sym("ok"), 0n], sym("v"), [null]], sym("ok")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_xheap_copy",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [
        sym("let"),
        [
          [sym("msg"), sym("i64"), [sym("call"), "rt_wire_encode", sym("v"), 0n]],
          [sym("one"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
          [sym("tcr"), sym("i64"), [sym("tc-load"), sym("base")]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("one")], 0n, [sym("or"), sym("msg"), 1n]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69656n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69664n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69672n]], 0n, sym("one")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69680n]], 0n, 1n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tcr"), 69688n]], 0n, 0n],
        [
          sym("let-mv"),
          [[sym("out"), sym("val")], [sym("ok"), sym("i64")]],
          [sym("call"), "rt_wire_decode", sym("msg")],
          [sym("call"), "rt_w2p_pool_rec_clear"],
          [sym("call-void"), "rt_w2p_msg_free", sym("msg")],
          [
            sym("if"),
            [sym("=="), sym("ok"), 0n],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_msg_err"]]
          ],
          [sym("ret"), sym("out")]
        ]
      ]
    ]
  ];
}

/** Returns Wave 2 Parallel spinlocks, perm allocator, thread TC, msg/sbin, and wire codec routines. */
export function xaAirRtW2pLockCodecRoutines(): unknown {
  return xaAirRtW2pConcat(
    [
      xaAirRtW2pLockPart01(),
      xaAirRtW2pLockPart02(),
      xaAirRtW2pLockPart03(),
      xaAirRtW2pLockPart04(),
      xaAirRtW2pLockPart05(),
      xaAirRtW2pLockPart06(),
      xaAirRtW2pLockPart07(),
      xaAirRtW2pLockPart08(),
      xaAirRtW2pLockPart09(),
      xaAirRtW2pLockPart10(),
      xaAirRtW2pSbinRegisterRoutines(),
      xaAirRtW2pLockPart11(),
      xaAirRtW2pLockPart12(),
      xaAirRtW2pLockPart13(),
      [xaAirRtW2pEncValForm()],
      xaAirRtW2pLockPart14(),
      [xaAirRtW2pDecValForm()],
      xaAirRtW2pLockPart15()
    ]
  );
}

