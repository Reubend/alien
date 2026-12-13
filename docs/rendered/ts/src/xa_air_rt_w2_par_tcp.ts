// [Alien pure view (ts) | 28 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Part 1 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_zero_qwords .. rt_w2p_xf_blk_release (5 routines). */
// local
function xaAirRtW2pXferPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_zero_qwords",
      [[sym("base"), sym("i64")], [sym("nbytes"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("p"), sym("i64"), sym("base")],
          [sym("e"), sym("i64"), [sym("+"), sym("base"), sym("nbytes")]]
        ],
        [
          sym("impl"),
          [
            sym("x86-64"),
            [
              sym("let"),
              [[sym("z"), [sym("vec"), sym("i64"), 2n], [sym("vzero"), [sym("vec"), sym("i64"), 2n]]]],
              [
                sym("while"),
                [sym("u<"), sym("p"), sym("e")],
                [
                  sym("let"),
                  [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]],
                  [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("pp"), 0n, sym("z")],
                  [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("pp"), 16n, sym("z")],
                  [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("pp"), 32n, sym("z")],
                  [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("pp"), 48n, sym("z")]
                ],
                [sym("set!"), sym("p"), [sym("+"), sym("p"), 64n]]
              ]
            ]
          ],
          [
            sym("aarch64"),
            [
              sym("let"),
              [[sym("z"), [sym("vec"), sym("i64"), 2n], [sym("vzero"), [sym("vec"), sym("i64"), 2n]]]],
              [
                sym("while"),
                [sym("u<"), sym("p"), sym("e")],
                [
                  sym("let"),
                  [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]],
                  [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("pp"), 0n, sym("z")],
                  [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("pp"), 16n, sym("z")],
                  [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("pp"), 32n, sym("z")],
                  [sym("vstore"), [sym("vec"), sym("i64"), 2n], sym("pp"), 48n, sym("z")]
                ],
                [sym("set!"), sym("p"), [sym("+"), sym("p"), 64n]]
              ]
            ]
          ],
          [
            sym("portable"),
            [
              sym("while"),
              [sym("u<"), sym("p"), sym("e")],
              [
                sym("let"),
                [[sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]]],
                [sym("store"), sym("i64"), sym("pp"), 0n, 0n],
                [sym("store"), sym("i64"), sym("pp"), 8n, 0n],
                [sym("store"), sym("i64"), sym("pp"), 16n, 0n],
                [sym("store"), sym("i64"), sym("pp"), 24n, 0n],
                [sym("store"), sym("i64"), sym("pp"), 32n, 0n],
                [sym("store"), sym("i64"), sym("pp"), 40n, 0n],
                [sym("store"), sym("i64"), sym("pp"), 48n, 0n],
                [sym("store"), sym("i64"), sym("pp"), 56n, 0n]
              ],
              [sym("set!"), sym("p"), [sym("+"), sym("p"), 64n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_fields",
      [[sym("obj"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]],
          [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
          [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
          [sym("fs"), sym("i64"), 0n],
          [sym("fe"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("sub"), 8n],
          [sym("progn"), [sym("set!"), sym("fs"), 8n], [sym("set!"), sym("fe"), 24n]],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("sub"), 24n],
              [sym("=="), sym("sub"), 40n],
              [sym("=="), sym("sub"), 64n],
              [sym("=="), sym("sub"), 120n],
              [sym("=="), sym("sub"), 152n],
              [sym("=="), sym("sub"), 176n],
              [sym("=="), sym("sub"), 200n]
            ],
            [sym("progn"), [sym("set!"), sym("fs"), 8n], [sym("set!"), sym("fe"), 16n]],
            [
              sym("if"),
              [sym("=="), sym("sub"), 32n],
              [sym("progn"), [sym("set!"), sym("fs"), 32n], [sym("set!"), sym("fe"), sym("totb")]],
              [
                sym("if"),
                [sym("=="), sym("sub"), 104n],
                [
                  sym("progn"),
                  [sym("set!"), sym("fs"), 16n],
                  [
                    sym("set!"),
                    sym("fe"),
                    [sym("+"), 16n, [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n], 3n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 168n],
                  [sym("progn"), [sym("set!"), sym("fs"), 16n], [sym("set!"), sym("fe"), 24n]],
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 232n],
                    [sym("progn"), [sym("set!"), sym("fs"), 16n], [sym("set!"), sym("fe"), sym("totb")]]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("if"), [sym("u>"), sym("fe"), sym("totb")], [sym("set!"), sym("fe"), sym("totb")]],
        [sym("ret"), sym("fs"), sym("fe")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_blk_cls",
      [[sym("bytes"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("bytes"), 65536n], [sym("ret"), 0n]],
      [sym("if"), [sym("=="), sym("bytes"), 262144n], [sym("ret"), 1n]],
      [sym("if"), [sym("=="), sym("bytes"), 1048576n], [sym("ret"), 2n]],
      [sym("if"), [sym("=="), sym("bytes"), 4194304n], [sym("ret"), 3n]],
      [sym("if"), [sym("=="), sym("bytes"), 16777216n], [sym("ret"), 4n]],
      [sym("ret"), -1n]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_blk_get",
      [[sym("bytes"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("cls"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_cls", sym("bytes")]]],
        [sym("if"), [sym("<"), sym("cls"), 0n], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_xf_blk_lock"]],
            [sym("lkp"), sym("ptr"), [sym("i64->ptr"), sym("lk")]],
            [sym("off"), sym("i64"), [sym("shl"), sym("cls"), 3n]],
            [
              sym("hd_a"),
              sym("ptr"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_xf_blk_head"], sym("off")]]
            ],
            [
              sym("cnt_a"),
              sym("ptr"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_xf_blk_cnt"], sym("off")]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("xchg"), sym("i64"), sym("lkp"), 0n, 1n], 0n],
            [sym("call-void"), "rt_spin_lock", sym("lk")]
          ],
          [
            sym("let"),
            [[sym("b"), sym("i64"), [sym("load"), sym("i64"), sym("hd_a"), 0n]]],
            [
              sym("if"),
              [sym("!="), sym("b"), 0n],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i64"),
                  sym("hd_a"),
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 0n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("cnt_a"),
                  0n,
                  [sym("-"), [sym("load"), sym("i64"), sym("cnt_a"), 0n], 1n]
                ]
              ]
            ],
            [sym("store-rel"), sym("i64"), sym("lkp"), 0n, 0n],
            [sym("ret"), sym("b")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_blk_cap4m",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("impl"), [sym("static"), [sym("ret"), 24n]], [sym("portable"), [sym("ret"), 8n]]]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_blk_release",
      [[sym("m"), sym("i64")], [sym("bytes"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("cls"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_cls", sym("bytes")]]],
        [
          sym("if"),
          [sym(">="), sym("cls"), 0n],
          [
            sym("let*"),
            [
              [
                sym("cap"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("cls"), 0n],
                  32n,
                  [
                    sym("if"),
                    [sym("=="), sym("cls"), 3n],
                    [sym("call"), "rt_w2p_xf_blk_cap4m"],
                    [sym("if"), [sym("=="), sym("cls"), 4n], 4n, 16n]
                  ]
                ]
              ],
              [sym("lk"), sym("i64"), [sym("sym-addr"), "rt_xf_blk_lock"]],
              [sym("lkp"), sym("ptr"), [sym("i64->ptr"), sym("lk")]],
              [sym("off"), sym("i64"), [sym("shl"), sym("cls"), 3n]],
              [
                sym("hd_a"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_xf_blk_head"], sym("off")]]
              ],
              [
                sym("cnt_a"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_xf_blk_cnt"], sym("off")]]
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
                [sym("<"), sym("cnt"), sym("cap")],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("m")],
                    0n,
                    [sym("load"), sym("i64"), sym("hd_a"), 0n]
                  ],
                  [sym("store"), sym("i64"), sym("hd_a"), 0n, sym("m")],
                  [sym("store"), sym("i64"), sym("cnt_a"), 0n, [sym("+"), sym("cnt"), 1n]],
                  [sym("store-rel"), sym("i64"), sym("lkp"), 0n, 0n],
                  [sym("ret")]
                ]
              ]
            ],
            [sym("store-rel"), sym("i64"), sym("lkp"), 0n, 0n]
          ]
        ]
      ],
      [
        sym("impl"),
        [sym("apple"), [sym("call-void"), "rt_pal_munmap_raw", sym("m"), sym("bytes")]],
        [sym("portable"), [sym("sys-void"), sym("munmap"), sym("m"), sym("bytes")]]
      ]
    ]
  ];
}

/** Part 2 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_xf_reserve .. rt_w2p_xf_addref (3 routines). */
// local
function xaAirRtW2pXferPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_xf_reserve",
      [[sym("st"), sym("i64")], [sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("used"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 16n]],
          [sym("total"), sym("i64"), [sym("+"), sym("used"), sym("need")]],
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 8n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("total"), sym("used")],
            [
              sym("u>"),
              [sym("+"), sym("total"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 112n]],
              536870912n
            ]
          ],
          [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n, 3n], [sym("ret"), 0n]]
        ],
        [sym("if"), [sym("u<="), [sym("+"), sym("total"), 48n], sym("cap")], [sym("ret"), 1n]],
        [
          sym("let*"),
          [
            [sym("ncap0"), sym("i64"), [sym("and"), [sym("+"), sym("total"), 4143n], -4096n]],
            [
              sym("grown"),
              sym("i64"),
              [
                sym("if"),
                [sym("u<"), sym("cap"), 16777216n],
                [sym("shl"), sym("cap"), 2n],
                [sym("shl"), sym("cap"), 1n]
              ]
            ],
            [sym("ncap1"), sym("i64"), [sym("if"), [sym("u>"), sym("grown"), 65536n], sym("grown"), 65536n]],
            [
              sym("ncap2"),
              sym("i64"),
              [sym("if"), [sym("u>"), sym("ncap1"), 536875008n], 536875008n, sym("ncap1")]
            ],
            [
              sym("ncap"),
              sym("i64"),
              [sym("if"), [sym("u>"), sym("ncap2"), sym("ncap0")], sym("ncap2"), sym("ncap0")]
            ]
          ],
          [
            sym("if"),
            [sym("u<="), sym("ncap"), 16777216n],
            [
              sym("if"),
              [sym("u<="), sym("ncap"), 65536n],
              [sym("set!"), sym("ncap"), 65536n],
              [
                sym("if"),
                [sym("u<="), sym("ncap"), 262144n],
                [sym("set!"), sym("ncap"), 262144n],
                [
                  sym("if"),
                  [sym("u<="), sym("ncap"), 1048576n],
                  [sym("set!"), sym("ncap"), 1048576n],
                  [
                    sym("if"),
                    [sym("u<="), sym("ncap"), 4194304n],
                    [sym("set!"), sym("ncap"), 4194304n],
                    [sym("set!"), sym("ncap"), 16777216n]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("nb0"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_get", sym("ncap")]],
              [
                sym("nb"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("nb0"), 0n],
                  sym("nb0"),
                  [sym("sys"), sym("mmap"), 0n, sym("ncap"), 3n, 34n, -1n, 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("nb"), 0n], [sym("u>"), sym("nb"), -4096n]],
              [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n, 2n], [sym("ret"), 0n]]
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), sym("nb")],
              [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n]],
              [sym("+"), sym("used"), 48n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 56n], 0n],
              [
                sym("call-void"),
                "rt_w2p_xf_blk_release",
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n],
                sym("cap")
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n, sym("nb")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 8n, sym("ncap")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 56n, 1n],
            [sym("ret"), 1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_htgrow",
      [[sym("st"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("stp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
          [sym("ht"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 24n]],
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 32n]],
          [
            sym("old_vals"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), sym("ht"), [sym("shl"), sym("cap"), 3n]]]
          ],
          [sym("old_keys"), sym("ptr"), [sym("i64->ptr"), sym("ht")]],
          [sym("ncap"), sym("i64"), 0n],
          [sym("nt"), sym("i64"), 0n],
          [sym("nt_mmap"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("=="), sym("cap"), 32n],
          [
            sym("progn"),
            [sym("set!"), sym("ncap"), 512n],
            [sym("set!"), sym("nt"), [sym("load"), sym("i64"), sym("stp"), 104n]],
            [sym("call-void"), "rt_w2p_zero_qwords", sym("nt"), 4096n]
          ],
          [
            sym("let*"),
            [
              [
                sym("ncap0"),
                sym("i64"),
                [sym("if"), [sym("u>"), [sym("shl"), sym("cap"), 2n], 4096n], [sym("shl"), sym("cap"), 2n], 4096n]
              ],
              [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap0"), 4n]],
              [sym("kbytes"), sym("i64"), [sym("shl"), sym("ncap0"), 3n]],
              [sym("nt0"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_get", sym("nbytes")]],
              [
                sym("nt1"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("nt0"), 0n],
                  sym("nt0"),
                  [sym("sys"), sym("mmap"), 0n, sym("nbytes"), 3n, 34n, -1n, 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("nt1"), 0n], [sym("u>"), sym("nt1"), -4096n]],
              [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n, 2n], [sym("ret"), 0n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("nt0"), 0n],
              [sym("call-void"), "rt_w2p_zero_qwords", sym("nt1"), sym("kbytes")],
              [
                sym("let"),
                [[sym("poff"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("u<"), sym("poff"), sym("kbytes")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("nt1"), sym("poff")]], 0n, 0n],
                  [sym("set!"), sym("poff"), [sym("+"), sym("poff"), 4096n]]
                ]
              ]
            ],
            [sym("set!"), sym("ncap"), sym("ncap0")],
            [sym("set!"), sym("nt"), sym("nt1")],
            [sym("set!"), sym("nt_mmap"), 1n]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("mask"), sym("i64"), [sym("-"), sym("ncap"), 1n]],
            [sym("new_keys"), sym("ptr"), [sym("i64->ptr"), sym("nt")]],
            [
              sym("new_vals"),
              sym("ptr"),
              [sym("i64->ptr"), [sym("+"), sym("nt"), [sym("shl"), sym("ncap"), 3n]]]
            ],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("cap")],
            [
              sym("let"),
              [[sym("k"), sym("i64"), [sym("loadx"), sym("i64"), sym("old_keys"), sym("i"), 8n, 0n]]],
              [
                sym("if"),
                [sym("!="), sym("k"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("j"),
                      sym("i64"),
                      [
                        sym("and"),
                        [sym("shr"), [sym("*"), [sym("shr"), sym("k"), 3n], -7046029254386353131n], 32n],
                        sym("mask")
                      ]
                    ]
                  ],
                  [
                    sym("while"),
                    [sym("!="), [sym("loadx"), sym("i64"), sym("new_keys"), sym("j"), 8n, 0n], 0n],
                    [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1n], sym("mask")]]
                  ],
                  [sym("storex"), sym("i64"), sym("new_keys"), sym("j"), 8n, 0n, sym("k")],
                  [
                    sym("storex"),
                    sym("i64"),
                    sym("new_vals"),
                    sym("j"),
                    8n,
                    0n,
                    [sym("loadx"), sym("i64"), sym("old_vals"), sym("i"), 8n, 0n]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 64n], 0n],
          [sym("call-void"), "rt_w2p_xf_blk_release", sym("ht"), [sym("shl"), sym("cap"), 4n]]
        ],
        [
          sym("let"),
          [[sym("stp2"), sym("ptr"), [sym("i64->ptr"), sym("st")]]],
          [sym("store"), sym("i64"), sym("stp2"), 24n, sym("nt")],
          [sym("store"), sym("i64"), sym("stp2"), 32n, sym("ncap")],
          [sym("store"), sym("i64"), sym("stp2"), 64n, sym("nt_mmap")],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_addref",
      [[sym("st"), sym("i64")], [sym("r"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 88n]],
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 80n]]
        ],
        [
          sym("if"),
          [sym(">="), sym("n"), sym("cap")],
          [
            sym("let*"),
            [
              [
                sym("ncap"),
                sym("i64"),
                [sym("if"), [sym("u>"), [sym("shl"), sym("cap"), 1n], 512n], [sym("shl"), sym("cap"), 1n], 512n]
              ],
              [
                sym("nr"),
                sym("i64"),
                [sym("sys"), sym("mmap"), 0n, [sym("shl"), sym("ncap"), 3n], 3n, 34n, -1n, 0n]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("nr"), 0n], [sym("u>"), sym("nr"), -4096n]],
              [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n, 2n], [sym("ret"), 0n]]
            ],
            [
              sym("memcpy"),
              [sym("i64->ptr"), sym("nr")],
              [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72n]],
              [sym("shl"), sym("n"), 3n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 96n], 0n],
              [
                sym("sys-void"),
                sym("munmap"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72n],
                [sym("shl"), sym("cap"), 3n]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 72n, sym("nr")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 80n, sym("ncap")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 96n, 1n]
          ]
        ],
        [
          sym("storex"),
          sym("i64"),
          [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72n]],
          sym("n"),
          8n,
          0n,
          sym("r")
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 88n, [sym("+"), sym("n"), 1n]],
        [sym("ret"), 1n]
      ]
    ]
  ];
}

/** Shared references, leaf snapshots and the packing slow path. */
// local
function xaAirRtW2pXferPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_xf_release_refs",
      [[sym("refs"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let*"),
            [
              [sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("refs")], sym("i"), 8n, 0n]],
              [sym("k"), sym("i64"), [sym("and"), sym("e"), 7n]],
              [sym("p"), sym("i64"), [sym("-"), sym("e"), sym("k")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("k"), 1n], [sym("=="), sym("k"), 3n]],
              [sym("call-void"), "rt_w2p_sbin_drop", sym("p")],
              [sym("if"), [sym("=="), sym("k"), 2n], [sym("call-void"), "rt_w2p_fut_release_blk", sym("p")]]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_map_bytes",
      [[sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("bytes"), sym("i64"), 65536n]],
        [
          sym("while"),
          [sym("and"), [sym("u<"), sym("bytes"), sym("need")], [sym("u<"), sym("bytes"), 16777216n]],
          [sym("set!"), sym("bytes"), [sym("shl"), sym("bytes"), 2n]]
        ],
        [sym("if"), [sym("u>="), sym("bytes"), sym("need")], [sym("ret"), sym("bytes")]],
        [
          sym("let"),
          [[sym("mask"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16383n, 4095n]]],
          [sym("ret"), [sym("and"), [sym("+"), sym("need"), sym("mask")], [sym("xor"), sym("mask"), -1n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_leaf_snapshot",
      [[sym("st"), sym("i64")], [sym("obj"), sym("i64")], [sym("hdr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
          [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("totb"), 1048576n],
            [sym("u>"), sym("totb"), 536870912n],
            [sym("=="), sym("sb"), 1n],
            [sym("=="), sym("sb"), 2n],
            [
              sym("not"),
              [
                sym("or"),
                [sym("=="), sym("sub"), 16n],
                [sym("=="), sym("sub"), 56n],
                [sym("=="), sym("sub"), 88n],
                [sym("=="), sym("sub"), 136n],
                [sym("=="), sym("sub"), 184n],
                [sym("=="), sym("sub"), 248n]
              ]
            ]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let*"),
          [
            [sym("sp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
            [sym("total"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("sp"), 112n], sym("totb")]]
          ],
          [
            sym("if"),
            [sym("u>"), [sym("+"), sym("total"), [sym("load"), sym("i64"), sym("sp"), 16n]], 536870912n],
            [sym("ret"), 0n]
          ],
          [
            sym("let*"),
            [
              [sym("bytes"), sym("i64"), [sym("call"), "rt_w1s_slab_leaf_bytes", [sym("+"), sym("totb"), 24n]]],
              [sym("cached"), sym("i64"), [sym("call"), "rt_w1s_slab_pool_get", sym("bytes")]],
              [
                sym("m"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("cached"), 0n],
                  sym("cached"),
                  [sym("sys"), sym("mmap"), 0n, sym("bytes"), 3n, 34n, -1n, 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
              [
                sym("progn"),
                [sym("call-void"), "rt_w1s_slab_pool_drain"],
                [sym("set!"), sym("m"), [sym("sys"), sym("mmap"), 0n, sym("bytes"), 3n, 34n, -1n, 0n]]
              ]
            ],
            [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
            [
              sym("let"),
              [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("m")]]],
              [sym("store"), sym("i64"), sym("mp"), 0n, sym("bytes")],
              [sym("store"), sym("i64"), sym("mp"), 8n, 1n],
              [sym("store"), sym("i64"), sym("mp"), 16n, [sym("or"), sym("hdr"), 4n]],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("m"), 24n]],
                [sym("i64->ptr"), [sym("+"), sym("obj"), 8n]],
                [sym("-"), sym("totb"), 8n]
              ],
              [sym("store"), sym("i64"), sym("mp"), [sym("+"), sym("totb"), 16n], 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 112n, sym("total")],
              [sym("ret"), sym("m")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_leaf_valid",
      [[sym("obj"), sym("i64")], [sym("hdr"), sym("i64")]],
      sym("->"),
      [sym("b1")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("and"), sym("obj"), 4095n], 16n],
          [
            sym("u<"),
            [sym("-"), sym("obj"), [sym("tc-load"), sym("nursery-start")]],
            [sym("-"), [sym("hp-get")], [sym("tc-load"), sym("nursery-start")]]
          ],
          [
            sym("u<"),
            [sym("-"), sym("obj"), [sym("tc-load"), sym("old-start")]],
            [sym("-"), [sym("tc-load"), sym("old-bump")], [sym("tc-load"), sym("old-start")]]
          ]
        ],
        [sym("ret"), [sym("=="), 0n, 1n]]
      ],
      [
        sym("let*"),
        [
          [sym("got"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], -16n]],
          [sym("need"), sym("i64"), [sym("+"), [sym("shr"), sym("hdr"), 8n], 24n]],
          [sym("mask"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16383n, 4095n]],
          [
            sym("pg_bytes"),
            sym("i64"),
            [sym("and"), [sym("+"), sym("need"), sym("mask")], [sym("xor"), sym("mask"), -1n]]
          ]
        ],
        [
          sym("ret"),
          [
            sym("or"),
            [sym("=="), sym("got"), sym("pg_bytes")],
            [sym("=="), sym("got"), [sym("call"), "rt_w1s_slab_leaf_bytes", sym("need")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_val_slow",
      [[sym("st"), sym("i64")], [sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("tg"), 7n], [sym("=="), sym("tg"), 3n]],
          [sym("ret"), sym("w")]
        ],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]],
            [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]],
            [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
            [sym("is_leaf"), sym("b1"), [sym("!="), [sym("and"), sym("hdr"), 4n], 0n]],
            [
              sym("is_sbin"),
              sym("b1"),
              [sym("or"), sym("is_leaf"), [sym("and"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("sub"), 144n]]]
            ]
          ],
          [
            sym("if"),
            [
              sym("and"),
              sym("is_leaf"),
              [sym("not"), [sym("call"), "rt_w2p_xf_leaf_valid", sym("obj"), sym("hdr")]]
            ],
            [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n, 4n], [sym("ret"), 0n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("sub"), 40n],
            [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n, 1n], [sym("ret"), 0n]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("sub"), 64n],
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 8n], 7n]
            ],
            [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n, 1n], [sym("ret"), 0n]]
          ],
          [
            sym("if"),
            [sym("and"), [sym("not"), sym("is_sbin")], [sym("!="), [sym("and"), sym("hdr"), 1799n], 0n]],
            [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n, 4n], [sym("ret"), 0n]]
          ],
          [
            sym("while"),
            [sym("=="), 1n, 1n],
            [
              sym("let*"),
              [
                [sym("stp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
                [sym("ht"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 24n]],
                [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 32n]],
                [sym("keys"), sym("ptr"), [sym("i64->ptr"), sym("ht")]],
                [sym("vals"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("ht"), [sym("shl"), sym("cap"), 3n]]]],
                [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1n]],
                [
                  sym("j"),
                  sym("i64"),
                  [
                    sym("and"),
                    [sym("shr"), [sym("*"), [sym("shr"), sym("obj"), 3n], -7046029254386353131n], 32n],
                    sym("mask")
                  ]
                ],
                [sym("k"), sym("i64"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8n, 0n]]
              ],
              [
                sym("while"),
                [sym("and"), [sym("!="), sym("k"), 0n], [sym("!="), sym("k"), sym("obj")]],
                [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1n], sym("mask")]],
                [sym("set!"), sym("k"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8n, 0n]]
              ],
              [
                sym("if"),
                [sym("=="), sym("k"), sym("obj")],
                [sym("ret"), [sym("loadx"), sym("i64"), sym("vals"), sym("j"), 8n, 0n]]
              ],
              [
                sym("if"),
                [
                  sym("u<="),
                  [sym("shl"), [sym("+"), [sym("load"), sym("i64"), sym("stp"), 40n], 1n], 1n],
                  sym("cap")
                ],
                [
                  sym("let*"),
                  [
                    [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
                    [
                      sym("snap"),
                      sym("i64"),
                      [
                        sym("if"),
                        [sym("and"), [sym("not"), sym("is_sbin")], [sym("u>="), sym("totb"), 1048576n]],
                        [sym("call"), "rt_w2p_xf_leaf_snapshot", sym("st"), sym("obj"), sym("hdr")],
                        0n
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), sym("is_sbin"), [sym("!="), sym("snap"), 0n]],
                    [
                      sym("let*"),
                      [
                        [sym("m"), sym("i64"), [sym("if"), sym("is_sbin"), [sym("-"), sym("obj"), 16n], sym("snap")]],
                        [sym("xw"), sym("i64"), [sym("or"), [sym("+"), sym("m"), 16n], sym("tg")]],
                        [
                          sym("rk"),
                          sym("i64"),
                          [sym("if"), [sym("and"), sym("is_sbin"), [sym("not"), sym("is_leaf")]], 1n, 3n]
                        ]
                      ],
                      [
                        sym("if"),
                        sym("is_leaf"),
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("st")],
                          112n,
                          [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 112n], sym("totb")]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), [sym("call"), "rt_w2p_xf_addref", sym("st"), [sym("or"), sym("m"), sym("rk")]], 0n],
                        [
                          sym("progn"),
                          [sym("if"), [sym("!="), sym("snap"), 0n], [sym("call-void"), "rt_w2p_sbin_drop", sym("snap")]],
                          [sym("ret"), 0n]
                        ]
                      ],
                      [sym("if"), sym("is_sbin"), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, 1n]],
                      [sym("storex"), sym("i64"), sym("keys"), sym("j"), 8n, 0n, sym("obj")],
                      [sym("storex"), sym("i64"), sym("vals"), sym("j"), 8n, 0n, sym("xw")],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("st")],
                        40n,
                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 40n], 1n]
                      ],
                      [sym("ret"), sym("xw")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("u<"), sym("totb"), 16n],
                    [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n, 4n], [sym("ret"), 0n]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_w2p_xf_reserve", sym("st"), sym("totb")], 0n],
                    [sym("ret"), 0n]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("stp2"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
                      [sym("off"), sym("i64"), [sym("load"), sym("i64"), sym("stp2"), 16n]],
                      [sym("ref"), sym("i64"), [sym("or"), [sym("or"), sym("off"), sym("tg")], -9223372036854775808n]]
                    ],
                    [
                      sym("memcpy"),
                      [
                        sym("i64->ptr"),
                        [sym("+"), [sym("+"), [sym("load"), sym("i64"), sym("stp2"), 0n], 48n], sym("off")]
                      ],
                      [sym("i64->ptr"), sym("obj")],
                      sym("totb")
                    ],
                    [sym("store"), sym("i64"), sym("stp2"), 16n, [sym("+"), sym("off"), sym("totb")]],
                    [sym("storex"), sym("i64"), sym("keys"), sym("j"), 8n, 0n, sym("obj")],
                    [sym("storex"), sym("i64"), sym("vals"), sym("j"), 8n, 0n, sym("ref")],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("stp2"),
                      40n,
                      [sym("+"), [sym("load"), sym("i64"), sym("stp2"), 40n], 1n]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("sub"), 176n],
                      [
                        sym("let"),
                        [[sym("pend"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("obj")], 16n]]],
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
                            [
                              sym("if"),
                              [sym("=="), [sym("call"), "rt_w2p_xf_addref", sym("st"), [sym("or"), sym("pend"), 2n]], 0n],
                              [sym("ret"), 0n]
                            ],
                            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64n]], 0n, 1n],
                            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 56n]], 0n, 1n]
                          ]
                        ]
                      ]
                    ],
                    [sym("ret"), sym("ref")]
                  ]
                ]
              ],
              [sym("if"), [sym("=="), [sym("call"), "rt_w2p_xf_htgrow", sym("st")], 0n], [sym("ret"), 0n]]
            ]
          ],
          [sym("ret"), 0n]
        ]
      ]
    ]
  ];
}

/** Return the small-object packing fast path separately to keep the routine bundles bounded. */
// local
function xaAirRtW2pXferFastValue(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_xf_val",
      [[sym("st"), sym("i64")], [sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), [sym("and"), sym("w"), 7n], 0n],
          [sym("=="), [sym("and"), sym("w"), 3n], 3n]
        ],
        [sym("ret"), sym("w")]
      ],
      [
        sym("let*"),
        [
          [sym("obj"), sym("i64"), [sym("and"), sym("w"), -8n]],
          [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]],
          [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("sub"), 40n],
            [sym("=="), sym("sub"), 64n],
            [sym("=="), sym("sub"), 144n],
            [sym("=="), sym("sub"), 176n],
            [sym("!="), [sym("and"), sym("hdr"), 1799n], 0n]
          ],
          [sym("tailcall"), "rt_w2p_xf_val_slow", sym("st"), sym("w")]
        ],
        [
          sym("let*"),
          [
            [sym("stp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
            [sym("keys"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), sym("stp"), 24n]]],
            [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 32n]],
            [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1n]],
            [
              sym("j"),
              sym("i64"),
              [
                sym("and"),
                [sym("shr"), [sym("*"), [sym("shr"), sym("obj"), 3n], -7046029254386353131n], 32n],
                sym("mask")
              ]
            ],
            [sym("k"), sym("i64"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8n, 0n]]
          ],
          [
            sym("while"),
            [sym("and"), [sym("!="), sym("k"), 0n], [sym("!="), sym("k"), sym("obj")]],
            [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1n], sym("mask")]],
            [sym("set!"), sym("k"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8n, 0n]]
          ],
          [
            sym("if"),
            [sym("=="), sym("k"), sym("obj")],
            [sym("ret"), [sym("loadx"), sym("i64"), sym("keys"), [sym("+"), sym("j"), sym("cap")], 8n, 0n]]
          ],
          [
            sym("let*"),
            [
              [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 40n]],
              [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
              [sym("used"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 16n]],
              [sym("bcap"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 8n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("u>="), sym("cnt"), [sym("shr"), sym("cap"), 1n]],
                [sym("u<"), sym("totb"), 16n],
                [sym("u>"), sym("totb"), 64n],
                [sym("u>"), [sym("+"), [sym("+"), sym("used"), sym("totb")], 48n], sym("bcap")]
              ],
              [sym("tailcall"), "rt_w2p_xf_val_slow", sym("st"), sym("w")]
            ],
            [
              sym("let*"),
              [
                [
                  sym("dst"),
                  sym("ptr"),
                  [
                    sym("i64->ptr"),
                    [sym("+"), [sym("+"), [sym("load"), sym("i64"), sym("stp"), 0n], 48n], sym("used")]
                  ]
                ],
                [sym("src"), sym("ptr"), [sym("i64->ptr"), sym("obj")]],
                [
                  sym("ref"),
                  sym("i64"),
                  [sym("or"), [sym("or"), sym("used"), [sym("and"), sym("w"), 7n]], -9223372036854775808n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("totb"), 24n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("src"), 0n]],
                  [sym("store"), sym("i64"), sym("dst"), 8n, [sym("load"), sym("i64"), sym("src"), 8n]],
                  [sym("store"), sym("i64"), sym("dst"), 16n, [sym("load"), sym("i64"), sym("src"), 16n]]
                ],
                [
                  sym("let"),
                  [[sym("off"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [sym("u<"), sym("off"), sym("totb")],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("dst"),
                      sym("off"),
                      [sym("load"), sym("i64"), sym("src"), sym("off")]
                    ],
                    [sym("set!"), sym("off"), [sym("+"), sym("off"), 8n]]
                  ]
                ]
              ],
              [sym("store"), sym("i64"), sym("stp"), 16n, [sym("+"), sym("used"), sym("totb")]],
              [sym("storex"), sym("i64"), sym("keys"), sym("j"), 8n, 0n, sym("obj")],
              [sym("storex"), sym("i64"), sym("keys"), [sym("+"), sym("j"), sym("cap")], 8n, 0n, sym("ref")],
              [sym("store"), sym("i64"), sym("stp"), 40n, [sym("+"), sym("cnt"), 1n]],
              [sym("ret"), sym("ref")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 4 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_xf_pack_loop (1 routine). */
// local
function xaAirRtW2pXferPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_xf_pack_loop",
      [[sym("st"), sym("i64")], [sym("scan_in"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("stp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
          [sym("buf_base"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("stp"), 0n], 48n]],
          [sym("used"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 16n]],
          [sym("keys"), sym("ptr"), [sym("i64->ptr"), [sym("load"), sym("i64"), sym("stp"), 24n]]],
          [sym("cap"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 32n]],
          [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), sym("stp"), 40n]],
          [sym("mask"), sym("i64"), [sym("-"), sym("cap"), 1n]],
          [sym("scan"), sym("i64"), sym("scan_in")]
        ],
        [
          sym("while"),
          [sym("u<"), sym("scan"), sym("used")],
          [
            sym("let*"),
            [
              [sym("obj_p"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("buf_base"), sym("scan")]]],
              [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("obj_p"), 0n]],
              [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
              [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
              [sym("fs"), sym("i64"), 0n],
              [sym("fe"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 8n],
              [sym("progn"), [sym("set!"), sym("fs"), 8n], [sym("set!"), sym("fe"), 24n]],
              [
                sym("if"),
                [sym("=="), sym("sub"), 16n],
                [sym("progn"), [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]], [sym("continue")]],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 104n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("fs"), 16n],
                    [
                      sym("set!"),
                      sym("fe"),
                      [sym("+"), 16n, [sym("shl"), [sym("load"), sym("i64"), sym("obj_p"), 8n], 3n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 232n],
                    [sym("progn"), [sym("set!"), sym("fs"), 16n], [sym("set!"), sym("fe"), sym("totb")]],
                    [
                      sym("if"),
                      [sym("=="), sym("sub"), 168n],
                      [sym("progn"), [sym("set!"), sym("fs"), 16n], [sym("set!"), sym("fe"), 24n]],
                      [
                        sym("if"),
                        [sym("=="), sym("sub"), 32n],
                        [sym("progn"), [sym("set!"), sym("fs"), 32n], [sym("set!"), sym("fe"), sym("totb")]],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("=="), sym("sub"), 24n],
                            [sym("=="), sym("sub"), 40n],
                            [sym("=="), sym("sub"), 64n],
                            [sym("=="), sym("sub"), 120n],
                            [sym("=="), sym("sub"), 152n],
                            [sym("=="), sym("sub"), 176n],
                            [sym("=="), sym("sub"), 200n]
                          ],
                          [sym("progn"), [sym("set!"), sym("fs"), 8n], [sym("set!"), sym("fe"), 16n]],
                          [sym("progn"), [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]], [sym("continue")]]
                        ]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("u>"), sym("fe"), sym("totb")], [sym("set!"), sym("fe"), sym("totb")]],
            [
              sym("let"),
              [[sym("f"), sym("i64"), sym("fs")]],
              [
                sym("while"),
                [sym("u<"), sym("f"), sym("fe")],
                [
                  sym("let"),
                  [[sym("fw"), sym("i64"), [sym("load"), sym("i64"), sym("obj_p"), sym("f")]]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym(">"), sym("fw"), 0n],
                      [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
                      [sym("!="), [sym("and"), sym("fw"), 3n], 3n]
                    ],
                    [
                      sym("let*"),
                      [
                        [sym("cobj"), sym("i64"), [sym("and"), sym("fw"), -8n]],
                        [sym("chdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cobj")], 0n]],
                        [sym("csub"), sym("i64"), [sym("and"), sym("chdr"), 248n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("=="), sym("csub"), 40n],
                          [sym("=="), sym("csub"), 64n],
                          [sym("=="), sym("csub"), 144n],
                          [sym("=="), sym("csub"), 176n],
                          [sym("!="), [sym("and"), sym("chdr"), 1799n], 0n]
                        ],
                        [
                          sym("progn"),
                          [sym("store"), sym("i64"), sym("stp"), 16n, sym("used")],
                          [sym("store"), sym("i64"), sym("stp"), 40n, sym("cnt")],
                          [sym("ret"), sym("scan"), sym("f")]
                        ]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("j"),
                            sym("i64"),
                            [
                              sym("and"),
                              [sym("shr"), [sym("*"), [sym("shr"), sym("cobj"), 3n], -7046029254386353131n], 32n],
                              sym("mask")
                            ]
                          ],
                          [sym("k"), sym("i64"), 0n]
                        ],
                        [sym("set!"), sym("k"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8n, 0n]],
                        [
                          sym("while"),
                          [sym("and"), [sym("!="), sym("k"), 0n], [sym("!="), sym("k"), sym("cobj")]],
                          [sym("set!"), sym("j"), [sym("and"), [sym("+"), sym("j"), 1n], sym("mask")]],
                          [sym("set!"), sym("k"), [sym("loadx"), sym("i64"), sym("keys"), sym("j"), 8n, 0n]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("k"), sym("cobj")],
                          [
                            sym("store"),
                            sym("i64"),
                            sym("obj_p"),
                            sym("f"),
                            [sym("loadx"), sym("i64"), sym("keys"), [sym("+"), sym("j"), sym("cap")], 8n, 0n]
                          ],
                          [
                            sym("let"),
                            [[sym("ctotb"), sym("i64"), [sym("shr"), sym("chdr"), 8n]]],
                            [
                              sym("if"),
                              [
                                sym("or"),
                                [sym("u>="), sym("cnt"), [sym("shr"), sym("cap"), 1n]],
                                [sym("u<"), sym("ctotb"), 16n],
                                [sym("u>"), sym("ctotb"), 64n],
                                [
                                  sym("u>"),
                                  [sym("+"), [sym("+"), sym("used"), sym("ctotb")], 48n],
                                  [sym("load"), sym("i64"), sym("stp"), 8n]
                                ]
                              ],
                              [
                                sym("progn"),
                                [sym("store"), sym("i64"), sym("stp"), 16n, sym("used")],
                                [sym("store"), sym("i64"), sym("stp"), 40n, sym("cnt")],
                                [sym("ret"), sym("scan"), sym("f")]
                              ]
                            ],
                            [
                              sym("let*"),
                              [
                                [sym("dst"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("buf_base"), sym("used")]]],
                                [sym("src"), sym("ptr"), [sym("i64->ptr"), sym("cobj")]],
                                [
                                  sym("ref"),
                                  sym("i64"),
                                  [sym("or"), [sym("or"), sym("used"), [sym("and"), sym("fw"), 7n]], -9223372036854775808n]
                                ]
                              ],
                              [
                                sym("if"),
                                [sym("=="), sym("ctotb"), 24n],
                                [
                                  sym("progn"),
                                  [sym("store"), sym("i64"), sym("dst"), 0n, [sym("load"), sym("i64"), sym("src"), 0n]],
                                  [sym("store"), sym("i64"), sym("dst"), 8n, [sym("load"), sym("i64"), sym("src"), 8n]],
                                  [sym("store"), sym("i64"), sym("dst"), 16n, [sym("load"), sym("i64"), sym("src"), 16n]]
                                ],
                                [
                                  sym("let"),
                                  [[sym("off"), sym("i64"), 0n]],
                                  [
                                    sym("while"),
                                    [sym("u<"), sym("off"), sym("ctotb")],
                                    [
                                      sym("store"),
                                      sym("i64"),
                                      sym("dst"),
                                      sym("off"),
                                      [sym("load"), sym("i64"), sym("src"), sym("off")]
                                    ],
                                    [sym("set!"), sym("off"), [sym("+"), sym("off"), 8n]]
                                  ]
                                ]
                              ],
                              [sym("storex"), sym("i64"), sym("keys"), sym("j"), 8n, 0n, sym("cobj")],
                              [sym("storex"), sym("i64"), sym("keys"), [sym("+"), sym("j"), sym("cap")], 8n, 0n, sym("ref")],
                              [sym("store"), sym("i64"), sym("obj_p"), sym("f"), sym("ref")],
                              [sym("set!"), sym("used"), [sym("+"), sym("used"), sym("ctotb")]],
                              [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("set!"), sym("f"), [sym("+"), sym("f"), 8n]]
              ]
            ],
            [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]]
          ]
        ],
        [sym("store"), sym("i64"), sym("stp"), 16n, sym("used")],
        [sym("store"), sym("i64"), sym("stp"), 40n, sym("cnt")],
        [sym("ret"), sym("scan"), 0n]
      ]
    ]
  ];
}

/** Per-context pool output arenas: task result images bump-allocated from refcounted chunks of the block cache. */
// local
function xaAirRtW2pXferPoaRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_poa_state",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("!="), [sym("tc-load"), sym("non-main")], 2n], [sym("ret"), 0n]],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("sb"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69632n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("sb"), 0n], [sym("ret"), [sym("+"), sym("tc"), 69952n]]],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 2376n], 0n],
          [sym("ret"), 0n]
        ],
        [sym("ret"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 200n], 2672n]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_poa_unref",
      [[sym("ch"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [sym("=="), [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("ch")], 0n, -1n], 1n],
        [
          sym("tailcall"),
          "rt_w2p_xf_blk_release",
          sym("ch"),
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ch")], 8n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_poa_drop",
      [[sym("st"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n]]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 8n, 0n],
        [sym("if"), [sym("!="), sym("ch"), 0n], [sym("tailcall"), "rt_w2p_poa_unref", sym("ch")]]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_poa_alloc",
      [[sym("st"), sym("i64")], [sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("sz"), sym("i64"), [sym("and"), [sym("+"), sym("need"), 63n], -64n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("st"), 0n], [sym("u>"), sym("sz"), 1398080n]],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n]],
            [sym("top"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 8n]]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), sym("ch"), 0n],
              [
                sym("u>"),
                [sym("+"), sym("top"), sym("sz")],
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ch")], 8n]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("cb"), sym("i64"), [sym("if"), [sym("u<="), sym("sz"), 349504n], 1048576n, 4194304n]],
                [sym("c0"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_get", sym("cb")]],
                [
                  sym("c"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("!="), sym("c0"), 0n],
                    sym("c0"),
                    [sym("sys"), sym("mmap"), 0n, sym("cb"), 3n, 34n, -1n, 0n]
                  ]
                ]
              ],
              [sym("if"), [sym("or"), [sym("<="), sym("c"), 0n], [sym("u>"), sym("c"), -4096n]], [sym("ret"), 0n]],
              [sym("call-void"), "rt_w2p_poa_drop", sym("st")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 0n, 1n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 8n, sym("cb")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n, sym("c")],
              [sym("set!"), sym("ch"), sym("c")],
              [sym("set!"), sym("top"), 64n]
            ]
          ],
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("ch")], 0n, 1n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 8n, [sym("+"), sym("top"), sym("sz")]],
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("+"), sym("ch"), sym("top")]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 0n, sym("ch")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n, 1n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("m")], 16n, 0n],
            [sym("ret"), sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_small_msg",
      [[sym("poa"), sym("i64")], [sym("allow_small"), sym("i64")], [sym("plen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("am"), sym("i64"), [sym("call"), "rt_w2p_poa_alloc", sym("poa"), [sym("+"), 24n, sym("plen")]]]],
        [sym("if"), [sym("!="), sym("am"), 0n], [sym("ret"), sym("am")]]
      ],
      [
        sym("if"),
        [sym("and"), [sym("!="), sym("allow_small"), 0n], [sym("u<="), sym("plen"), 232n]],
        [sym("tailcall"), "rt_w2p_smsg_alloc"]
      ],
      [sym("tailcall"), "rt_w2p_msg_alloc", sym("plen")]
    ]
  ];
}

/** Part 5 of the transfer-pool routine bundle assembled by xa-air-rt-w2p-xfer-routines: rt_w2p_smsg_alloc (1 routine). */
// local
function xaAirRtW2pXferPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_smsg_alloc",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("sc"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("sc"), 0n], [sym("tailcall"), "rt_w2p_msg_alloc", 232n]],
        [
          sym("let*"),
          [
            [sym("slk"), sym("i64"), [sym("+"), sym("sc"), 2128n]],
            [sym("slkp"), sym("ptr"), [sym("i64->ptr"), sym("slk")]],
            [sym("shd_a"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2136n]]],
            [sym("stot_a"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2144n]]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("xchg"), sym("i64"), sym("slkp"), 0n, 1n], 0n],
            [sym("call-void"), "rt_spin_lock", sym("slk")]
          ],
          [
            sym("let"),
            [[sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("shd_a"), 0n]]],
            [
              sym("if"),
              [sym("!="), sym("n"), 0n],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i64"),
                  sym("shd_a"),
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("n")], 0n]
                ],
                [sym("store-rel"), sym("i64"), sym("slkp"), 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 8n, 256n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 16n, 0n],
                [sym("ret"), sym("n")]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("tot"), sym("i64"), [sym("load"), sym("i64"), sym("stot_a"), 0n]]],
            [
              sym("if"),
              [sym(">="), sym("tot"), 4096n],
              [
                sym("progn"),
                [sym("store-rel"), sym("i64"), sym("slkp"), 0n, 0n],
                [sym("tailcall"), "rt_w2p_msg_alloc", 232n]
              ]
            ],
            [sym("store"), sym("i64"), sym("stot_a"), 0n, [sym("+"), sym("tot"), 64n]],
            [sym("store-rel"), sym("i64"), sym("slkp"), 0n, 0n]
          ],
          [
            sym("let"),
            [[sym("bm"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 16384n, 3n, 34n, -1n, 0n]]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("bm"), 0n], [sym("u>"), sym("bm"), -4096n]],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("!="), [sym("xchg"), sym("i64"), sym("slkp"), 0n, 1n], 0n],
                  [sym("call-void"), "rt_spin_lock", sym("slk")]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("stot_a"),
                  0n,
                  [sym("-"), [sym("load"), sym("i64"), sym("stot_a"), 0n], 64n]
                ],
                [sym("store-rel"), sym("i64"), sym("slkp"), 0n, 0n],
                [sym("ret"), 0n]
              ]
            ],
            [
              sym("let"),
              [[sym("k"), sym("i64"), 1n]],
              [
                sym("while"),
                [sym("<"), sym("k"), 63n],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("bm"), [sym("shl"), sym("k"), 8n]]],
                  0n,
                  [sym("+"), sym("bm"), [sym("shl"), [sym("+"), sym("k"), 1n], 8n]]
                ],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("xchg"), sym("i64"), sym("slkp"), 0n, 1n], 0n],
              [sym("call-void"), "rt_spin_lock", sym("slk")]
            ],
            [
              sym("let"),
              [
                [
                  sym("ci"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2152n]], 0n]
                ]
              ],
              [
                sym("if"),
                [sym("<"), sym("ci"), 64n],
                [
                  sym("progn"),
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), [sym("+"), sym("sc"), 2160n], [sym("shl"), sym("ci"), 3n]]],
                    0n,
                    sym("bm")
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("sc"), 2152n]],
                    0n,
                    [sym("+"), sym("ci"), 1n]
                  ]
                ]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("bm"), 16128n]],
              0n,
              [sym("load"), sym("i64"), sym("shd_a"), 0n]
            ],
            [sym("store"), sym("i64"), sym("shd_a"), 0n, [sym("+"), sym("bm"), 256n]],
            [sym("store-rel"), sym("i64"), sym("slkp"), 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bm")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bm")], 8n, 256n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bm")], 16n, 0n],
            [sym("ret"), sym("bm")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_pack_medium",
      [
        [sym("obj"), sym("i64")],
        [sym("tg"), sym("i64")],
        [sym("totb"), sym("i64")],
        [sym("poa"), sym("i64")]
      ],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("am"), sym("i64"), [sym("call"), "rt_w2p_poa_alloc", sym("poa"), [sym("+"), 48n, sym("totb")]]]],
        [
          sym("if"),
          [sym("!="), sym("am"), 0n],
          [
            sym("let"),
            [[sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("am")]]],
            [sym("store"), sym("i64"), sym("ap"), 16n, [sym("+"), 24n, sym("totb")]],
            [sym("store"), sym("i64"), sym("ap"), 24n, [sym("or"), sym("tg"), -9223372036854775808n]],
            [sym("store"), sym("i64"), sym("ap"), 32n, sym("totb")],
            [sym("store"), sym("i64"), sym("ap"), 40n, 0n],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("am"), 48n]],
              [sym("i64->ptr"), sym("obj")],
              sym("totb")
            ],
            [sym("ret"), sym("am"), 0n]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("bytes"), sym("i64"), [sym("call"), "rt_w2p_xf_map_bytes", [sym("+"), 48n, sym("totb")]]],
          [sym("cached"), sym("i64"), [sym("call"), "rt_w2p_xf_blk_get", sym("bytes")]],
          [
            sym("msg"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("cached"), 0n],
              sym("cached"),
              [sym("sys"), sym("mmap"), 0n, sym("bytes"), 3n, 34n, -1n, 0n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("msg"), 0n], [sym("u>"), sym("msg"), -4096n]],
          [sym("ret"), 0n, 2n]
        ],
        [
          sym("let"),
          [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]]],
          [sym("store"), sym("i64"), sym("mp"), 0n, 0n],
          [sym("store"), sym("i64"), sym("mp"), 8n, sym("bytes")],
          [sym("store"), sym("i64"), sym("mp"), 16n, [sym("+"), 24n, sym("totb")]],
          [sym("store"), sym("i64"), sym("mp"), 24n, [sym("or"), sym("tg"), -9223372036854775808n]],
          [sym("store"), sym("i64"), sym("mp"), 32n, sym("totb")],
          [sym("store"), sym("i64"), sym("mp"), 40n, 0n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("msg"), 48n]],
            [sym("i64->ptr"), sym("obj")],
            sym("totb")
          ],
          [sym("ret"), sym("msg"), 0n]
        ]
      ]
    ]
  ];
}

/** Piece 1 of rt_w2p_xfer_pack_opt: header, attrs, and fast-path transfer check. */
// local
function xaAirRtW2pXferPackOptPiece1(): unknown {
  return [
    sym("routine"),
    "rt_w2p_xfer_pack_opt",
    [[sym("v"), sym("val")], [sym("allow_small"), sym("i64")]],
    sym("->"),
    [sym("i64"), sym("i64")],
    [sym("attrs"), sym("noguard")],
    [
      sym("if"),
      [sym("!="), [sym("call"), "rt_ext_bytes_prescan_no_host_chk", [sym("val->i64"), sym("v")]], 0n],
      [sym("ret"), 0n, 4n]
    ],
    [
      sym("let*"),
      [
        [sym("vw"), sym("i64"), [sym("val->i64"), sym("v")]],
        [sym("vtg"), sym("i64"), [sym("and"), sym("vw"), 7n]],
        [
          sym("poa"),
          sym("i64"),
          [sym("if"), [sym("!="), sym("allow_small"), 0n], [sym("call"), "rt_w2p_poa_state"], 0n]
        ]
      ],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("vtg"), 0n], [sym("=="), [sym("and"), sym("vtg"), 3n], 3n]],
        [
          sym("let"),
          [[sym("msg0"), sym("i64"), [sym("call"), "rt_w2p_xf_small_msg", sym("poa"), sym("allow_small"), 24n]]],
          [sym("if"), [sym("=="), sym("msg0"), 0n], [sym("ret"), 0n, 2n]],
          [
            sym("let"),
            [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg0")]]],
            [sym("store"), sym("i64"), sym("mp"), 16n, 24n],
            [sym("store"), sym("i64"), sym("mp"), 24n, sym("vw")],
            [sym("store"), sym("i64"), sym("mp"), 32n, 0n],
            [sym("store"), sym("i64"), sym("mp"), 40n, 0n],
            [sym("ret"), sym("msg0"), 0n]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("vobj"), sym("i64"), [sym("-"), sym("vw"), sym("vtg")]],
          [sym("vhdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 0n]],
          [sym("vsub"), sym("i64"), [sym("and"), sym("vhdr"), 248n]],
          [sym("vtotb"), sym("i64"), [sym("shr"), sym("vhdr"), 8n]]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("and"), sym("vhdr"), 1799n], 0n],
            [sym("u>="), sym("vtotb"), 16n],
            [sym("u<="), sym("vtotb"), 4048n],
            [
              sym("or"),
              [sym("=="), sym("vsub"), 16n],
              [sym("=="), sym("vsub"), 72n],
              [sym("=="), sym("vsub"), 216n],
              [sym("=="), sym("vsub"), 48n],
              [sym("=="), sym("vsub"), 56n],
              [sym("=="), sym("vsub"), 88n],
              [sym("=="), sym("vsub"), 136n],
              [sym("=="), sym("vsub"), 184n],
              [sym("=="), sym("vsub"), 248n]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("msg1"),
                sym("i64"),
                [sym("call"), "rt_w2p_xf_small_msg", sym("poa"), sym("allow_small"), [sym("+"), 24n, sym("vtotb")]]
              ]
            ],
            [sym("if"), [sym("=="), sym("msg1"), 0n], [sym("ret"), 0n, 2n]],
            [
              sym("let"),
              [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg1")]]],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), sym("msg1"), 48n]],
                [sym("i64->ptr"), sym("vobj")],
                sym("vtotb")
              ],
              [sym("store"), sym("i64"), sym("mp"), 16n, [sym("+"), 24n, sym("vtotb")]],
              [sym("store"), sym("i64"), sym("mp"), 24n, [sym("or"), sym("vtg"), -9223372036854775808n]],
              [sym("store"), sym("i64"), sym("mp"), 32n, sym("vtotb")],
              [sym("store"), sym("i64"), sym("mp"), 40n, 0n],
              [sym("ret"), sym("msg1"), 0n]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("and"), sym("vhdr"), 1799n], 0n],
            [sym("u>"), sym("vtotb"), 4048n],
            [sym("u<"), sym("vtotb"), 1048576n],
            [
              sym("or"),
              [sym("=="), sym("vsub"), 16n],
              [sym("=="), sym("vsub"), 56n],
              [sym("=="), sym("vsub"), 88n],
              [sym("=="), sym("vsub"), 136n],
              [sym("=="), sym("vsub"), 184n],
              [sym("=="), sym("vsub"), 248n]
            ]
          ],
          [sym("tailcall"), "rt_w2p_xf_pack_medium", sym("vobj"), sym("vtg"), sym("vtotb"), sym("poa")]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), sym("vtg"), 5n],
            [sym("=="), sym("vsub"), 104n],
            [sym("=="), [sym("and"), sym("vhdr"), 1799n], 0n],
            [sym("u>="), sym("vtotb"), 16n],
            [sym("u<="), sym("vtotb"), 4048n]
          ],
          [
            sym("let*"),
            [
              [sym("vlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], 8n]],
              [sym("fe"), sym("i64"), [sym("+"), 16n, [sym("shl"), sym("vlen"), 3n]]]
            ],
            [
              sym("if"),
              [sym("u<="), sym("fe"), sym("vtotb")],
              [
                sym("let"),
                [[sym("f"), sym("i64"), 16n], [sym("all_imm"), sym("i64"), 1n]],
                [
                  sym("while"),
                  [sym("u<"), sym("f"), sym("fe")],
                  [
                    sym("let"),
                    [[sym("el"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vobj")], sym("f")]]],
                    [
                      sym("if"),
                      [
                        sym("not"),
                        [
                          sym("or"),
                          [sym("=="), [sym("and"), sym("el"), 7n], 0n],
                          [sym("and"), [sym(">="), sym("el"), 0n], [sym("=="), [sym("and"), sym("el"), 3n], 3n]]
                        ]
                      ],
                      [sym("progn"), [sym("set!"), sym("all_imm"), 0n], [sym("break")]]
                    ]
                  ],
                  [sym("set!"), sym("f"), [sym("+"), sym("f"), 8n]]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("all_imm"), 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("msg2"),
                        sym("i64"),
                        [sym("call"), "rt_w2p_xf_small_msg", sym("poa"), sym("allow_small"), [sym("+"), 24n, sym("vtotb")]]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("msg2"), 0n], [sym("ret"), 0n, 2n]],
                    [
                      sym("let"),
                      [[sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg2")]]],
                      [
                        sym("memcpy"),
                        [sym("i64->ptr"), [sym("+"), sym("msg2"), 48n]],
                        [sym("i64->ptr"), sym("vobj")],
                        sym("vtotb")
                      ],
                      [sym("store"), sym("i64"), sym("mp"), 16n, [sym("+"), 24n, sym("vtotb")]],
                      [sym("store"), sym("i64"), sym("mp"), 24n, [sym("or"), sym("vtg"), -9223372036854775808n]],
                      [sym("store"), sym("i64"), sym("mp"), 32n, sym("vtotb")],
                      [sym("store"), sym("i64"), sym("mp"), 40n, 0n],
                      [sym("ret"), sym("msg2"), 0n]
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

/** Piece 2 of rt_w2p_xfer_pack_opt: full deep-copy transfer buffer pack loop. */
// local
function xaAirRtW2pXferPackOptPiece2(): unknown {
  return [
    [
      sym("let*"),
      [
        [sym("st"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 120n]]],
        [sym("sbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4096n]]],
        [sym("sht0"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]],
        [sym("sht1"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8192n]]],
        [sym("sref"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 256n]]],
        [sym("stp"), sym("ptr"), [sym("i64->ptr"), sym("st")]],
        [sym("root"), sym("i64"), 0n],
        [sym("scan"), sym("i64"), 0n]
      ],
      [sym("store"), sym("i64"), sym("stp"), 0n, sym("sbuf")],
      [sym("store"), sym("i64"), sym("stp"), 8n, 4096n],
      [sym("store"), sym("i64"), sym("stp"), 16n, 0n],
      [sym("store"), sym("i64"), sym("stp"), 24n, sym("sht0")],
      [sym("store"), sym("i64"), sym("stp"), 32n, 32n],
      [sym("store"), sym("i64"), sym("stp"), 40n, 0n],
      [sym("store"), sym("i64"), sym("stp"), 48n, 0n],
      [sym("store"), sym("i64"), sym("stp"), 56n, 0n],
      [sym("store"), sym("i64"), sym("stp"), 64n, 0n],
      [sym("store"), sym("i64"), sym("stp"), 72n, sym("sref")],
      [sym("store"), sym("i64"), sym("stp"), 80n, 32n],
      [sym("store"), sym("i64"), sym("stp"), 88n, 0n],
      [sym("store"), sym("i64"), sym("stp"), 96n, 0n],
      [sym("store"), sym("i64"), sym("stp"), 104n, sym("sht1")],
      [sym("store"), sym("i64"), sym("stp"), 112n, 0n],
      [sym("call-void"), "rt_w2p_zero_qwords", sym("sht0"), 256n],
      [sym("set!"), sym("root"), [sym("call"), "rt_w2p_xf_val", sym("st"), [sym("val->i64"), sym("v")]]],
      [
        sym("while"),
        [
          sym("and"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n], 0n],
          [sym("u<"), sym("scan"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 16n]]
        ],
        [
          sym("let-mv"),
          [[sym("next_scan"), sym("i64")], [sym("field"), sym("i64")]],
          [sym("call"), "rt_w2p_xf_pack_loop", sym("st"), sym("scan")],
          [sym("set!"), sym("scan"), sym("next_scan")],
          [
            sym("if"),
            [sym("!="), sym("field"), 0n],
            [
              sym("let*"),
              [
                [
                  sym("obj_p"),
                  sym("i64"),
                  [
                    sym("+"),
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n], 48n],
                    sym("scan")
                  ]
                ],
                [
                  sym("totb"),
                  sym("i64"),
                  [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj_p")], 0n], 8n]
                ]
              ],
              [
                sym("let-mv"),
                [[sym("fs"), sym("i64")], [sym("fe"), sym("i64")]],
                [sym("call"), "rt_w2p_xf_fields", sym("obj_p")],
                [
                  sym("let"),
                  [[sym("f"), sym("i64"), sym("field")]],
                  [
                    sym("while"),
                    [
                      sym("and"),
                      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n], 0n],
                      [sym("u<"), sym("f"), sym("fe")]
                    ],
                    [
                      sym("let*"),
                      [
                        [
                          sym("fa"),
                          sym("i64"),
                          [
                            sym("+"),
                            [
                              sym("+"),
                              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n], 48n],
                              sym("scan")
                            ],
                            sym("f")
                          ]
                        ],
                        [sym("fw"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fa")], 0n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [sym(">"), sym("fw"), 0n],
                          [sym("!="), [sym("and"), sym("fw"), 7n], 0n],
                          [sym("!="), [sym("and"), sym("fw"), 3n], 3n]
                        ],
                        [
                          sym("let"),
                          [[sym("nw"), sym("i64"), [sym("call"), "rt_w2p_xf_val", sym("st"), sym("fw")]]],
                          [
                            sym("store"),
                            sym("i64"),
                            [
                              sym("i64->ptr"),
                              [
                                sym("+"),
                                [
                                  sym("+"),
                                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n], 48n],
                                  sym("scan")
                                ],
                                sym("f")
                              ]
                            ],
                            0n,
                            sym("nw")
                          ]
                        ]
                      ]
                    ],
                    [sym("set!"), sym("f"), [sym("+"), sym("f"), 8n]]
                  ]
                ]
              ],
              [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [
          sym("and"),
          [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n], 0n],
          [
            sym("or"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 56n], 0n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 112n], 0n]
          ]
        ],
        [
          sym("call"),
          "rt_w2p_xf_reserve",
          sym("st"),
          [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 88n], 3n]
        ]
      ],
      [
        sym("let*"),
        [
          [sym("status"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 48n]],
          [sym("used"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 16n]],
          [sym("nref"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 88n]],
          [sym("plen"), sym("i64"), [sym("+"), [sym("+"), 24n, sym("used")], [sym("shl"), sym("nref"), 3n]]],
          [sym("need"), sym("i64"), [sym("and"), [sym("+"), sym("plen"), 4119n], -4096n]],
          [
            sym("msg"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("status"), 0n],
                [sym("=="), sym("nref"), 0n],
                [sym("!="), sym("allow_small"), 0n],
                [
                  sym("or"),
                  [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 56n], 0n],
                  [sym("u<="), sym("plen"), 262144n]
                ]
              ],
              [sym("call"), "rt_w2p_poa_alloc", [sym("call"), "rt_w2p_poa_state"], [sym("+"), 24n, sym("plen")]],
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("msg"), 0n],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("msg"), 48n]],
            [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n], 48n]],
            sym("used")
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym("=="), sym("status"), 0n],
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 56n], 0n]
            ],
            [
              sym("let"),
              [[sym("cap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 8n]]],
              [sym("set!"), sym("msg"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("st")], 56n, 0n],
              [
                sym("let"),
                [
                  [
                    sym("keep"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("=="), [sym("arch-id")], 1n],
                      [sym("and"), [sym("+"), sym("need"), 16383n], -16384n],
                      sym("need")
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("<"), [sym("call"), "rt_w2p_xf_blk_cls", sym("cap")], 0n],
                    [sym(">="), [sym("-"), sym("cap"), sym("keep")], 65536n]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("sys-void"),
                      sym("munmap"),
                      [sym("+"), sym("msg"), sym("keep")],
                      [sym("-"), sym("cap"), sym("keep")]
                    ],
                    [sym("set!"), sym("cap"), sym("keep")]
                  ]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 8n, sym("cap")]
            ],
            [
              sym("if"),
              [sym("=="), sym("status"), 0n],
              [
                sym("progn"),
                [
                  sym("set!"),
                  sym("msg"),
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("allow_small"), 0n], [sym("u<="), sym("plen"), 232n]],
                    [sym("call"), "rt_w2p_smsg_alloc"],
                    [sym("call"), "rt_w2p_msg_alloc", sym("plen")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("msg"), 0n],
                  [sym("set!"), sym("status"), 2n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym(">"), sym("need"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 0n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 8n, sym("need")]
                      ]
                    ],
                    [
                      sym("memcpy"),
                      [sym("i64->ptr"), [sym("+"), sym("msg"), 48n]],
                      [sym("i64->ptr"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n], 48n]],
                      sym("used")
                    ]
                  ]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("status"), 0n],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("msg")],
              16n,
              [sym("if"), [sym(">"), sym("nref"), 0n], [sym("or"), sym("plen"), 288230376151711744n], sym("plen")]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 24n, sym("root")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 32n, sym("used")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("msg")], 40n, sym("nref")],
            [
              sym("if"),
              [sym(">"), sym("nref"), 0n],
              [
                sym("memcpy"),
                [sym("i64->ptr"), [sym("+"), [sym("+"), sym("msg"), 48n], sym("used")]],
                [sym("i64->ptr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72n]],
                [sym("shl"), sym("nref"), 3n]
              ]
            ]
          ],
          [
            sym("call-void"),
            "rt_w2p_xf_release_refs",
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72n],
            sym("nref")
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 56n], 0n],
          [
            sym("call-void"),
            "rt_w2p_xf_blk_release",
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 8n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 64n], 0n],
          [
            sym("call-void"),
            "rt_w2p_xf_blk_release",
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 24n],
            [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 32n], 4n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 96n], 0n],
          [
            sym("sys-void"),
            sym("munmap"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 72n],
            [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("st")], 80n], 3n]
          ]
        ],
        [sym("ret"), sym("msg"), sym("status")]
      ]
    ]
  ];
}

/** Rebuilds rt_w2p_xfer_pack_opt from two quoted pieces under the function size cap. */
// local
function xaAirRtW2pXferPackOptForm(): unknown {
  return xaAirRtW2pConcat([xaAirRtW2pXferPackOptPiece1(), xaAirRtW2pXferPackOptPiece2()]);
}

/** Transfer wrapper, errors and the regular in-heap relocation scan. */
// local
function xaAirRtW2pXferPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_xfer_pack",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("tailcall"), "rt_w2p_xfer_pack_opt", sym("v"), 0n]
    ],
    [
      sym("routine"),
      "rt_w2p_xfer_fail_msg",
      [[sym("status"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("status"), 4n], [sym("ret"), [sym("data"), "rt_d_w2p_eb_escape"]]],
      [sym("if"), [sym("=="), sym("status"), 3n], [sym("ret"), [sym("data"), "rt_d_w2p_msg_xfer_big"]]],
      [sym("if"), [sym("=="), sym("status"), 1n], [sym("ret"), [sym("data"), "rt_d_w2p_msg_xfer_cell"]]],
      [sym("ret"), [sym("data"), "rt_d_w2p_msg_xfer_bad"]]
    ],
    [
      sym("routine"),
      "rt_w2p_xfer_raise",
      [[sym("status"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("noreturn")],
      [sym("if"), [sym("=="), sym("status"), 2n], [sym("call-void"), "rt_gc_oom"]],
      [
        sym("let"),
        [[sym("m"), sym("val"), [sym("call"), "rt_w2p_xfer_fail_msg", sym("status")]]],
        [sym("tailcall"), "rt_fatal_str", sym("m")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_reloc_range",
      [[sym("dst"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("p"), sym("i64"), sym("dst")],
          [sym("end"), sym("i64"), [sym("+"), sym("dst"), sym("n")]],
          [sym("bias"), sym("i64"), [sym("xor"), sym("dst"), -9223372036854775808n]],
          [sym("has_fut"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("u<"), sym("p"), sym("end")],
          [
            sym("let*"),
            [
              [sym("pp"), sym("ptr"), [sym("i64->ptr"), sym("p")]],
              [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 0n]],
              [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
              [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sub"), 8n],
              [
                sym("let"),
                [
                  [sym("w0"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8n]],
                  [sym("w1"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("<"), sym("w0"), 0n], [sym("!="), [sym("and"), sym("w0"), 7n], 0n]],
                  [sym("store"), sym("i64"), sym("pp"), 8n, [sym("+"), sym("w0"), sym("bias")]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("<"), sym("w1"), 0n], [sym("!="), [sym("and"), sym("w1"), 7n], 0n]],
                  [sym("store"), sym("i64"), sym("pp"), 16n, [sym("+"), sym("w1"), sym("bias")]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("sub"), 16n],
                [
                  sym("if"),
                  [sym("=="), sym("sub"), 104n],
                  [
                    sym("let*"),
                    [
                      [
                        sym("fe0"),
                        sym("i64"),
                        [sym("+"), 16n, [sym("shl"), [sym("load"), sym("i64"), sym("pp"), 8n], 3n]]
                      ],
                      [sym("fe"), sym("i64"), [sym("if"), [sym("u>"), sym("fe0"), sym("totb")], sym("totb"), sym("fe0")]],
                      [sym("f"), sym("i64"), 16n]
                    ],
                    [
                      sym("while"),
                      [sym("u<"), sym("f"), sym("fe")],
                      [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), sym("f")]]],
                        [
                          sym("if"),
                          [sym("and"), [sym("<"), sym("w"), 0n], [sym("!="), [sym("and"), sym("w"), 7n], 0n]],
                          [sym("store"), sym("i64"), sym("pp"), sym("f"), [sym("+"), sym("w"), sym("bias")]]
                        ]
                      ],
                      [sym("set!"), sym("f"), [sym("+"), sym("f"), 8n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("sub"), 232n],
                    [
                      sym("let"),
                      [[sym("f"), sym("i64"), 16n]],
                      [
                        sym("while"),
                        [sym("u<"), sym("f"), sym("totb")],
                        [
                          sym("let"),
                          [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), sym("f")]]],
                          [
                            sym("if"),
                            [sym("and"), [sym("<"), sym("w"), 0n], [sym("!="), [sym("and"), sym("w"), 7n], 0n]],
                            [sym("store"), sym("i64"), sym("pp"), sym("f"), [sym("+"), sym("w"), sym("bias")]]
                          ]
                        ],
                        [sym("set!"), sym("f"), [sym("+"), sym("f"), 8n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("sub"), 168n],
                      [
                        sym("let"),
                        [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16n]]],
                        [
                          sym("if"),
                          [sym("and"), [sym("<"), sym("w"), 0n], [sym("!="), [sym("and"), sym("w"), 7n], 0n]],
                          [sym("store"), sym("i64"), sym("pp"), 16n, [sym("+"), sym("w"), sym("bias")]]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("sub"), 32n],
                        [
                          sym("let"),
                          [[sym("f"), sym("i64"), 32n]],
                          [
                            sym("while"),
                            [sym("u<"), sym("f"), sym("totb")],
                            [
                              sym("let"),
                              [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), sym("f")]]],
                              [
                                sym("if"),
                                [sym("and"), [sym("<"), sym("w"), 0n], [sym("!="), [sym("and"), sym("w"), 7n], 0n]],
                                [sym("store"), sym("i64"), sym("pp"), sym("f"), [sym("+"), sym("w"), sym("bias")]]
                              ]
                            ],
                            [sym("set!"), sym("f"), [sym("+"), sym("f"), 8n]]
                          ]
                        ],
                        [
                          sym("if"),
                          [
                            sym("or"),
                            [sym("=="), sym("sub"), 24n],
                            [sym("=="), sym("sub"), 40n],
                            [sym("=="), sym("sub"), 64n],
                            [sym("=="), sym("sub"), 120n],
                            [sym("=="), sym("sub"), 152n],
                            [sym("=="), sym("sub"), 176n],
                            [sym("=="), sym("sub"), 200n]
                          ],
                          [
                            sym("progn"),
                            [
                              sym("let"),
                              [[sym("w"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 8n]]],
                              [
                                sym("if"),
                                [sym("and"), [sym("<"), sym("w"), 0n], [sym("!="), [sym("and"), sym("w"), 7n], 0n]],
                                [sym("store"), sym("i64"), sym("pp"), 8n, [sym("+"), sym("w"), sym("bias")]]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("=="), sym("sub"), 176n],
                              [
                                sym("let"),
                                [[sym("pend"), sym("i64"), [sym("load"), sym("i64"), sym("pp"), 16n]]],
                                [
                                  sym("if"),
                                  [
                                    sym("and"),
                                    [sym("!="), sym("pend"), 0n],
                                    [sym("!="), sym("pend"), 1n],
                                    [sym("!="), sym("pend"), 2n]
                                  ],
                                  [sym("set!"), sym("has_fut"), 1n]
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
            ],
            [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("totb")]]
          ]
        ],
        [sym("ret"), sym("has_fut")]
      ]
    ]
  ];
}

/** Unpack moving objects and retain shared leaves (or copy them into a capped heap). */
// local
function xaAirRtW2pXferUnpackRoutines(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_xf_leaf_sum",
      [[sym("refs"), sym("i64")], [sym("nref"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("sum"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("nref")],
          [
            sym("let"),
            [[sym("r"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("refs")], sym("i"), 8n, 0n]]],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("r"), 7n], 3n],
              [
                sym("set!"),
                sym("sum"),
                [
                  sym("+"),
                  sym("sum"),
                  [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("and"), sym("r"), -8n]], 16n], 8n]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("sum")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_leaf_rebase",
      [
        [sym("w"), sym("i64")],
        [sym("refs"), sym("i64")],
        [sym("nref"), sym("i64")],
        [sym("start"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("w"), 7n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<="), sym("w"), 0n],
            [sym("not"), [sym("or"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("tg"), 5n]]]
          ],
          [sym("ret"), sym("w")]
        ],
        [
          sym("let"),
          [[sym("obj"), sym("i64"), [sym("-"), sym("w"), sym("tg")]]],
          [
            sym("if"),
            [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n], 4n], 0n],
            [sym("ret"), sym("w")]
          ],
          [
            sym("let"),
            [[sym("i"), sym("i64"), 0n], [sym("p"), sym("i64"), sym("start")]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("nref")],
              [
                sym("let"),
                [[sym("r"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("refs")], sym("i"), 8n, 0n]]],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("r"), 7n], 3n],
                  [
                    sym("let"),
                    [[sym("m"), sym("i64"), [sym("-"), sym("r"), 3n]]],
                    [
                      sym("if"),
                      [sym("=="), [sym("+"), sym("m"), 16n], sym("obj")],
                      [sym("ret"), [sym("or"), sym("p"), sym("tg")]]
                    ],
                    [
                      sym("set!"),
                      sym("p"),
                      [sym("+"), sym("p"), [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16n], 8n]]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ]
        ],
        [sym("ret"), sym("w")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xf_leaf_copy",
      [
        [sym("dst"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("refs"), sym("i64")],
        [sym("nref"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("end"), sym("i64"), [sym("+"), sym("dst"), sym("n")]],
          [sym("p"), sym("i64"), sym("end")],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("nref")],
          [
            sym("let"),
            [[sym("r"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("refs")], sym("i"), 8n, 0n]]],
            [
              sym("if"),
              [sym("=="), [sym("and"), sym("r"), 7n], 3n],
              [
                sym("let*"),
                [
                  [sym("obj"), sym("i64"), [sym("+"), [sym("-"), sym("r"), 3n], 16n]],
                  [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]],
                  [sym("sz"), sym("i64"), [sym("shr"), sym("hdr"), 8n]]
                ],
                [sym("memcpy"), [sym("i64->ptr"), sym("p")], [sym("i64->ptr"), sym("obj")], sym("sz")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, [sym("and"), sym("hdr"), -5n]],
                [sym("set!"), sym("p"), [sym("+"), sym("p"), sym("sz")]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("set!"), sym("p"), sym("dst")],
        [
          sym("while"),
          [sym("u<"), sym("p"), sym("end")],
          [
            sym("let-mv"),
            [[sym("fs"), sym("i64")], [sym("fe"), sym("i64")]],
            [sym("call"), "rt_w2p_xf_fields", sym("p")],
            [
              sym("while"),
              [sym("u<"), sym("fs"), sym("fe")],
              [
                sym("let*"),
                [
                  [sym("slot"), sym("i64"), [sym("+"), sym("p"), sym("fs")]],
                  [sym("w"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("slot")],
                  0n,
                  [sym("call"), "rt_w2p_xf_leaf_rebase", sym("w"), sym("refs"), sym("nref"), sym("end")]
                ]
              ],
              [sym("set!"), sym("fs"), [sym("+"), sym("fs"), 8n]]
            ]
          ],
          [
            sym("set!"),
            sym("p"),
            [sym("+"), sym("p"), [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n], 8n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xfer_unpack",
      [[sym("msg"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("if"),
        [sym("=="), sym("msg"), 0n],
        [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), [null]]]
      ],
      [
        sym("let*"),
        [
          [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]],
          [sym("nref"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 40n]]
        ],
        [sym("if"), [sym("!="), sym("nref"), 0n], [sym("tailcall"), "rt_w2p_xfer_unpack_refs", sym("msg")]],
        [
          sym("let"),
          [
            [sym("root"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 24n]],
            [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 32n]]
          ],
          [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("i64->val"), sym("root")]]],
          [
            sym("let"),
            [[sym("dst"), sym("i64"), [sym("call"), "rt_alloc", sym("n")]]],
            [
              sym("memcpy"),
              [sym("i64->ptr"), sym("dst")],
              [sym("i64->ptr"), [sym("+"), sym("msg"), 48n]],
              sym("n")
            ],
            [sym("call"), "rt_w2p_xf_reloc_range", sym("dst"), sym("n")],
            [
              sym("if"),
              [sym("and"), [sym("<"), sym("root"), 0n], [sym("!="), [sym("and"), sym("root"), 7n], 0n]],
              [
                sym("ret"),
                [sym("i64->val"), [sym("+"), sym("root"), [sym("xor"), sym("dst"), -9223372036854775808n]]]
              ]
            ],
            [sym("ret"), [sym("i64->val"), sym("root")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_xfer_unpack_refs",
      [[sym("msg"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [
        sym("let*"),
        [
          [sym("mp"), sym("ptr"), [sym("i64->ptr"), sym("msg")]],
          [sym("root"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 24n]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 32n]],
          [sym("nref"), sym("i64"), [sym("load"), sym("i64"), sym("mp"), 40n]],
          [sym("refs"), sym("i64"), [sym("+"), [sym("+"), sym("msg"), 48n], sym("n")]],
          [sym("sb"), sym("i64"), [sym("tc-load"), sym("sandbox")]],
          [sym("capped"), sym("b1"), [sym("or"), [sym("=="), sym("sb"), 1n], [sym("=="), sym("sb"), 2n]]],
          [
            sym("extra"),
            sym("i64"),
            [
              sym("if"),
              [sym("and"), sym("capped"), [sym(">"), sym("nref"), 0n]],
              [sym("call"), "rt_w2p_xf_leaf_sum", sym("refs"), sym("nref")],
              0n
            ]
          ],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("and"), [sym(">"), sym("nref"), 0n], [sym("not"), sym("capped")]],
          [sym("call-void"), "rt_w2p_hold_gc_pressure"]
        ],
        [
          sym("let*"),
          [
            [sym("total"), sym("i64"), [sym("+"), sym("n"), sym("extra")]],
            [
              sym("dst"),
              sym("i64"),
              [sym("if"), [sym("=="), sym("total"), 0n], 0n, [sym("call"), "rt_alloc", sym("total")]]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("n"), 0n],
            [
              sym("memcpy"),
              [sym("i64->ptr"), sym("dst")],
              [sym("i64->ptr"), [sym("+"), sym("msg"), 48n]],
              sym("n")
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("extra"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_w2p_xf_leaf_copy", sym("dst"), sym("n"), sym("refs"), sym("nref")],
              [
                sym("set!"),
                sym("root"),
                [
                  sym("call"),
                  "rt_w2p_xf_leaf_rebase",
                  sym("root"),
                  sym("refs"),
                  sym("nref"),
                  [sym("+"), sym("dst"), sym("n")]
                ]
              ]
            ]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("nref")],
            [
              sym("let*"),
              [
                [sym("e"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("refs")], sym("i"), 8n, 0n]],
                [sym("k"), sym("i64"), [sym("and"), sym("e"), 7n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("k"), 1n],
                  [sym("and"), [sym("=="), sym("k"), 3n], [sym("not"), sym("capped")]]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("call"), "rt_w2p_sbin_register", [sym("-"), sym("e"), sym("k")]], 0n],
                  [sym("call-void"), "rt_gc_oom"]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), [sym("i64->val"), sym("root")]]],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_w2p_xf_reloc_range", sym("dst"), sym("n")], 0n],
            [
              sym("let"),
              [[sym("p"), sym("i64"), sym("dst")], [sym("end"), sym("i64"), [sym("+"), sym("dst"), sym("n")]]],
              [
                sym("while"),
                [sym("u<"), sym("p"), sym("end")],
                [
                  sym("let"),
                  [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n]]],
                  [
                    sym("if"),
                    [sym("=="), [sym("and"), sym("hdr"), 248n], 176n],
                    [
                      sym("let"),
                      [[sym("pend"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 16n]]],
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
                          [sym("=="), [sym("call"), "rt_w1s_fut_weak_reg", sym("p"), sym("pend"), 0n], 0n],
                          [sym("call-void"), "rt_gc_oom"],
                          [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 56n]], 0n, 1n]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("p"), [sym("+"), sym("p"), [sym("shr"), sym("hdr"), 8n]]]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("and"), [sym("<"), sym("root"), 0n], [sym("!="), [sym("and"), sym("root"), 7n], 0n]],
            [
              sym("ret"),
              [sym("i64->val"), [sym("+"), sym("root"), [sym("xor"), sym("dst"), -9223372036854775808n]]]
            ]
          ],
          [sym("ret"), [sym("i64->val"), sym("root")]]
        ]
      ]
    ]
  ];
}

/** Returns Wave 2 Parallel 5-class transfer block cache and cross-thread pack/unpack routines. */
export function xaAirRtW2pXferRoutines(): unknown {
  return xaAirRtW2pConcat(
    [
      xaAirRtW2pXferPart01(),
      xaAirRtW2pXferPart02(),
      xaAirRtW2pXferPart03(),
      xaAirRtW2pXferFastValue(),
      xaAirRtW2pXferPart04(),
      xaAirRtW2pXferPoaRoutines(),
      xaAirRtW2pXferPart05(),
      [xaAirRtW2pXferPackOptForm()],
      xaAirRtW2pXferPart06(),
      xaAirRtW2pXferUnpackRoutines()
    ]
  );
}

/** Part 1 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_env_get .. rt_w2p_ct_eq (7 routines). */
// local
function xaAirRtW2pTcpPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_env_get",
      [[sym("key_ptr"), sym("i64")], [sym("key_len"), sym("i64")]],
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("ep"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_envp"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("ep"), 0n], [sym("ret"), 0n, 0n]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("ent"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n]]],
            [sym("if"), [sym("=="), sym("ent"), 0n], [sym("ret"), 0n, 0n]],
            [
              sym("let"),
              [[sym("match"), sym("i64"), 1n], [sym("i"), sym("i64"), 0n]],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("key_len")],
                [
                  sym("let"),
                  [
                    [
                      sym("ce"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("ent")], sym("i")]]
                    ],
                    [
                      sym("ck"),
                      sym("i64"),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("key_ptr")], sym("i")]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("ce"), 0n], [sym("!="), sym("ce"), sym("ck")]],
                    [sym("progn"), [sym("set!"), sym("match"), 0n], [sym("break")]]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [
                sym("if"),
                [sym("!="), sym("match"), 0n],
                [
                  sym("let"),
                  [[sym("vptr"), sym("i64"), [sym("+"), sym("ent"), sym("key_len")]], [sym("vlen"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [
                      sym("!="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("vptr")], sym("vlen")]],
                      0n
                    ],
                    [sym("set!"), sym("vlen"), [sym("+"), sym("vlen"), 1n]]
                  ],
                  [sym("ret"), sym("vptr"), sym("vlen")]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("ep"), [sym("+"), sym("ep"), 8n]]
        ],
        [sym("ret"), 0n, 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_cookie_get",
      null,
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("vp"), sym("i64")], [sym("vl"), sym("i64")]],
        [sym("call"), "rt_w2p_env_get", [sym("val->i64"), [sym("data"), "rt_d_w2p_env_cookie"]], 18n],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("vp"), 0n], [sym("<"), sym("vl"), 16n], [sym(">"), sym("vl"), 256n]],
          [sym("ret"), 0n, 0n]
        ],
        [sym("ret"), sym("vp"), sym("vl")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_parse_ipv4",
      [[sym("s_ptr"), sym("i64")], [sym("slen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), sym("slen"), 9n],
        [
          sym("let"),
          [
            [sym("lc"), sym("i64"), [sym("val->i64"), [sym("data"), "rt_d_w2p_localhost"]]],
            [sym("eq_p"), sym("i64"), 1n],
            [sym("k"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("k"), 9n],
            [
              sym("if"),
              [
                sym("!="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("k")]],
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("lc")], sym("k")]]
              ],
              [sym("progn"), [sym("set!"), sym("eq_p"), 0n], [sym("break")]]
            ],
            [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
          ],
          [sym("if"), [sym("!="), sym("eq_p"), 0n], [sym("ret"), 16777343n]]
        ]
      ],
      [
        sym("let"),
        [
          [sym("out"), sym("i64"), 0n],
          [sym("shift"), sym("i64"), 0n],
          [sym("pos"), sym("i64"), 0n],
          [sym("oct"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("oct"), 4n],
          [sym("if"), [sym(">="), sym("pos"), sym("slen")], [sym("ret"), -1n]],
          [
            sym("let"),
            [
              [
                sym("d0"),
                sym("i64"),
                [
                  sym("-"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
                  48n
                ]
              ]
            ],
            [sym("if"), [sym("or"), [sym("<"), sym("d0"), 0n], [sym(">"), sym("d0"), 9n]], [sym("ret"), -1n]],
            [
              sym("let"),
              [[sym("val_o"), sym("i64"), sym("d0")]],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]],
              [
                sym("while"),
                [sym("<"), sym("pos"), sym("slen")],
                [
                  sym("let"),
                  [
                    [
                      sym("d"),
                      sym("i64"),
                      [
                        sym("-"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
                        48n
                      ]
                    ]
                  ],
                  [sym("if"), [sym("or"), [sym("<"), sym("d"), 0n], [sym(">"), sym("d"), 9n]], [sym("break")]],
                  [sym("set!"), sym("val_o"), [sym("+"), [sym("*"), sym("val_o"), 10n], sym("d")]],
                  [sym("if"), [sym(">"), sym("val_o"), 255n], [sym("ret"), -1n]],
                  [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
                ]
              ],
              [sym("set!"), sym("out"), [sym("or"), sym("out"), [sym("shl"), sym("val_o"), sym("shift")]]],
              [sym("set!"), sym("shift"), [sym("+"), sym("shift"), 8n]],
              [sym("set!"), sym("oct"), [sym("+"), sym("oct"), 1n]],
              [
                sym("if"),
                [sym("<"), sym("oct"), 4n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym(">="), sym("pos"), sym("slen")],
                      [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("s_ptr")], sym("pos")]],
                        46n
                      ]
                    ],
                    [sym("ret"), -1n]
                  ],
                  [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
                ]
              ]
            ]
          ]
        ],
        [sym("if"), [sym("!="), sym("pos"), sym("slen")], [sym("ret"), -1n]],
        [sym("ret"), sym("out")]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_bind_addr",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("vp"), sym("i64")], [sym("vl"), sym("i64")]],
        [sym("call"), "rt_w2p_env_get", [sym("val->i64"), [sym("data"), "rt_d_w2p_env_bind"]], 16n],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("vp"), 0n], [sym("=="), sym("vl"), 0n]],
          [sym("ret"), 16777343n]
        ],
        [
          sym("let"),
          [[sym("ip"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", sym("vp"), sym("vl")]]],
          [
            sym("if"),
            [sym("<"), sym("ip"), 0n],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_bind"]]
          ],
          [sym("ret"), sym("ip")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_hmac_sha256_raw",
      [
        [sym("k_ptr"), sym("i64")],
        [sym("k_len"), sym("i64")],
        [sym("m_ptr"), sym("i64")],
        [sym("m_len"), sym("i64")],
        [sym("out32"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("tailcall"),
        "rt_hmac_sha256_raw",
        sym("k_ptr"),
        sym("k_len"),
        sym("m_ptr"),
        sym("m_len"),
        sym("out32")
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_mac",
      [
        [sym("lbl8_ptr"), sym("i64")],
        [sym("n1_ptr"), sym("i64")],
        [sym("n2_ptr"), sym("i64")],
        [sym("out32"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
        [sym("call"), "rt_w2p_cookie_get"],
        [sym("if"), [sym("=="), sym("ck_p"), 0n], [sym("ret"), 0n]],
        [
          sym("let"),
          [[sym("buf"), sym("ptr"), [sym("alloca"), 72n]]],
          [sym("memcpy"), sym("buf"), [sym("i64->ptr"), sym("lbl8_ptr")], 8n],
          [sym("memcpy"), [sym("ptr+"), sym("buf"), 8n], [sym("i64->ptr"), sym("n1_ptr")], 32n],
          [sym("memcpy"), [sym("ptr+"), sym("buf"), 40n], [sym("i64->ptr"), sym("n2_ptr")], 32n],
          [
            sym("call-void"),
            "rt_w2p_hmac_sha256_raw",
            sym("ck_p"),
            sym("ck_l"),
            [sym("ptr->i64"), sym("buf")],
            72n,
            sym("out32")
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_ct_eq",
      [[sym("a"), sym("i64")], [sym("b"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("acc"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("set!"),
            sym("acc"),
            [
              sym("or"),
              sym("acc"),
              [
                sym("xor"),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("a")], sym("i")]],
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("b")], sym("i")]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), [sym("if"), [sym("=="), sym("acc"), 0n], 1n, 0n]]
      ]
    ]
  ];
}

/** Part 2 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_hs_reg .. rt_w2p_cpend_claim (3 routines). */
// local
function xaAirRtW2pTcpPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_hs_reg",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("slots"), sym("i64"), [sym("sym-addr"), "rt_hs_slots"]],
          [sym("v"), sym("i64"), [sym("+"), sym("fd"), 1n]],
          [sym("e_bit"), sym("i64"), [sym("shl"), 1n, 40n]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("i"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), 32n],
              [
                sym("let"),
                [[sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3n]]]]],
                [
                  sym("if"),
                  [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0n], 0n],
                  [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), sym("sp"), 0n, 0n, sym("v")],
                    [sym("if"), sym("ok"), [sym("ret"), 1n]]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("start"),
                sym("i64"),
                [
                  sym("and"),
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_hs_next"]], 0n, 1n],
                  31n
                ]
              ],
              [sym("d"), sym("i64"), 0n],
              [sym("ev_done"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("d"), 32n],
              [
                sym("let*"),
                [
                  [sym("idx"), sym("i64"), [sym("and"), [sym("+"), sym("start"), sym("d")], 31n]],
                  [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("slots"), [sym("shl"), sym("idx"), 3n]]]],
                  [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("cur"), 0n], [sym("u<"), sym("cur"), sym("e_bit")]],
                  [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), sym("sp"), 0n, sym("cur"), [sym("or"), sym("cur"), sym("e_bit")]],
                    [
                      sym("if"),
                      sym("ok"),
                      [
                        sym("progn"),
                        [sym("sys-void"), sym("shutdown"), [sym("-"), sym("cur"), 1n], 2n],
                        [sym("store-rel"), sym("i64"), sym("sp"), 0n, [sym("or"), sym("cur"), [sym("shl"), 1n, 41n]]],
                        [
                          sym("let"),
                          [[sym("wt"), sym("i64"), 0n]],
                          [
                            sym("while"),
                            [
                              sym("and"),
                              [sym("<"), sym("wt"), 100000n],
                              [sym("!="), [sym("load-acq"), sym("i64"), sym("sp"), 0n], 0n]
                            ],
                            [sym("sys-void"), sym("sched_yield")],
                            [sym("set!"), sym("wt"), [sym("+"), sym("wt"), 1n]]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), [sym("load-acq"), sym("i64"), sym("sp"), 0n], 0n],
                          [
                            sym("let-mv"),
                            [[sym("o2"), sym("i64")], [sym("ok2"), sym("b1")]],
                            [sym("cas"), sym("i64"), sym("sp"), 0n, 0n, sym("v")],
                            [sym("if"), sym("ok2"), [sym("ret"), 1n]]
                          ]
                        ],
                        [sym("set!"), sym("ev_done"), 1n],
                        [sym("break")]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("d"), [sym("+"), sym("d"), 1n]]
            ],
            [sym("if"), [sym("=="), sym("ev_done"), 0n], [sym("ret"), 0n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_hs_rel",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("slots"), sym("i64"), [sym("sym-addr"), "rt_hs_slots"]],
          [sym("v"), sym("i64"), [sym("+"), sym("fd"), 1n]],
          [sym("e_bit"), sym("i64"), [sym("shl"), 1n, 40n]],
          [sym("d_bit"), sym("i64"), [sym("shl"), 1n, 41n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), 32n],
          [
            sym("let*"),
            [
              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3n]]]],
              [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("cur"), sym("v")],
                [sym("=="), sym("cur"), [sym("or"), sym("v"), sym("e_bit")]],
                [sym("=="), sym("cur"), [sym("or"), sym("v"), sym("d_bit")]]
              ],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]],
                [
                  sym("if"),
                  [sym("=="), sym("cur"), sym("v")],
                  [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), sym("sp"), 0n, sym("v"), 0n],
                    [sym("if"), sym("ok"), [sym("ret"), 1n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("cur"), sym("e_bit")], 0n],
                  [sym("progn"), [sym("sys-void"), sym("sched_yield")], [sym("continue")]]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("cur"), sym("d_bit")], 0n],
                  [sym("progn"), [sym("store-rel"), sym("i64"), sym("sp"), 0n, 0n], [sym("ret"), 0n]]
                ],
                [sym("ret"), 0n]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_cpend_claim",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tbl"), sym("i64"), [sym("sym-addr"), "rt_conn_pend"]],
          [
            sym("s0"),
            sym("i64"),
            [
              sym("and"),
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cpend_next"]], 0n, 1n],
              255n
            ]
          ],
          [sym("idx"), sym("i64"), [sym("if"), [sym("=="), sym("s0"), 0n], 1n, sym("s0")]],
          [sym("d"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("d"), 255n],
          [
            sym("let*"),
            [
              [sym("sp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("idx"), 3n]]]],
              [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]]
            ],
            [
              sym("if"),
              [sym("=="), [sym("and"), [sym("shr"), sym("cur"), 62n], 1n], 0n],
              [
                sym("let*"),
                [
                  [sym("ng"), sym("i64"), [sym("and"), [sym("+"), [sym("shr"), sym("cur"), 48n], 1n], 8191n]],
                  [sym("nv"), sym("i64"), [sym("or"), [sym("shl"), sym("ng"), 48n], [sym("shl"), 1n, 62n]]]
                ],
                [
                  sym("let-mv"),
                  [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                  [sym("cas"), sym("i64"), sym("sp"), 0n, sym("cur"), sym("nv")],
                  [sym("if"), sym("ok"), [sym("ret"), [sym("or"), [sym("shl"), sym("ng"), 8n], sym("idx")]]]
                ]
              ]
            ]
          ],
          [sym("set!"), sym("idx"), [sym("+"), sym("idx"), 1n]],
          [sym("if"), [sym(">="), sym("idx"), 256n], [sym("set!"), sym("idx"), 1n]],
          [sym("set!"), sym("d"), [sym("+"), sym("d"), 1n]]
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Part 3 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_read_exact .. rt_w2p_tcp_lock_until (3 routines). */
// local
function xaAirRtW2pTcpPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_read_exact",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("off"), sym("i64"), 0n],
          [sym("pfd"), sym("ptr"), [sym("alloca"), 8n]],
          [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("apfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
          [sym("ats"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
        ],
        [
          sym("while"),
          [sym("<"), sym("off"), sym("n")],
          [
            sym("impl"),
            [sym("static"), [sym("progn")]],
            [
              sym("linux"),
              [
                sym("if"),
                [
                  sym("!="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n],
                  0n
                ],
                [sym("ret"), 0n]
              ],
              [sym("store"), sym("i32"), sym("pfd"), 0n, [sym("trunc"), sym("i32"), sym("fd")]],
              [sym("store"), sym("i16"), sym("pfd"), 4n, [sym("trunc"), sym("i16"), 1n]],
              [sym("store"), sym("i16"), sym("pfd"), 6n, [sym("trunc"), sym("i16"), 0n]],
              [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
              [sym("store"), sym("i64"), sym("ts"), 8n, 100000000n],
              [
                sym("let"),
                [
                  [
                    sym("prc"),
                    sym("i64"),
                    [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1n, [sym("ptr->i64"), sym("ts")], 0n, 8n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("prc"), 0n], [sym("=="), sym("prc"), -4n]],
                  [sym("continue")]
                ]
              ]
            ],
            [
              sym("android"),
              [
                sym("if"),
                [
                  sym("!="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n],
                  0n
                ],
                [sym("ret"), 0n]
              ],
              [sym("store"), sym("i32"), sym("pfd"), 0n, [sym("trunc"), sym("i32"), sym("fd")]],
              [sym("store"), sym("i16"), sym("pfd"), 4n, [sym("trunc"), sym("i16"), 1n]],
              [sym("store"), sym("i16"), sym("pfd"), 6n, [sym("trunc"), sym("i16"), 0n]],
              [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
              [sym("store"), sym("i64"), sym("ts"), 8n, 100000000n],
              [
                sym("let"),
                [
                  [
                    sym("prc"),
                    sym("i64"),
                    [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1n, [sym("ptr->i64"), sym("ts")], 0n, 8n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("prc"), 0n], [sym("=="), sym("prc"), -4n]],
                  [sym("continue")]
                ]
              ]
            ],
            [
              sym("apple"),
              [
                sym("if"),
                [
                  sym("!="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n],
                  0n
                ],
                [sym("ret"), 0n]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("apfd")],
                0n,
                [sym("trunc"), sym("i32"), sym("fd")]
              ],
              [sym("store"), sym("i16"), [sym("i64->ptr"), sym("apfd")], 4n, [sym("trunc"), sym("i16"), 1n]],
              [sym("store"), sym("i16"), [sym("i64->ptr"), sym("apfd")], 6n, [sym("trunc"), sym("i16"), 0n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ats")], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ats")], 8n, 100000000n],
              [
                sym("let"),
                [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("apfd"), 1n, sym("ats"), 0n, 8n]]],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("prc"), 0n], [sym("=="), sym("prc"), -4n]],
                  [sym("continue")]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sys"),
                  sym("read"),
                  sym("fd"),
                  [sym("+"), sym("buf"), sym("off")],
                  [sym("-"), sym("n"), sym("off")]
                ]
              ]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [sym("if"), [sym("<="), sym("rc"), 0n], [sym("ret"), 0n]],
            [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]]
          ]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_tcp_write_until",
      [
        [sym("fd"), sym("i64")],
        [sym("buf"), sym("i64")],
        [sym("cnt"), sym("i64")],
        [sym("dl_ns"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("off"), sym("i64"), 0n],
          [sym("pfd"), sym("ptr"), [sym("alloca"), 8n]],
          [sym("ts"), sym("ptr"), [sym("alloca"), 16n]]
        ],
        [
          sym("while"),
          [sym("<"), sym("off"), sym("cnt")],
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sys"),
                  sym("sendto"),
                  sym("fd"),
                  [sym("+"), sym("buf"), sym("off")],
                  [sym("-"), sym("cnt"), sym("off")],
                  16448n,
                  0n,
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym(">"), sym("rc"), 0n],
              [sym("progn"), [sym("set!"), sym("off"), [sym("+"), sym("off"), sym("rc")]], [sym("continue")]]
            ],
            [sym("if"), [sym("=="), sym("rc"), -4n], [sym("continue")]],
            [sym("if"), [sym("!="), sym("rc"), -11n], [sym("ret"), -1n]],
            [
              sym("let"),
              [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl_ns")]],
                [sym("ret"), -1n]
              ],
              [
                sym("let"),
                [[sym("rem"), sym("i64"), [sym("-"), sym("dl_ns"), sym("now")]]],
                [sym("store"), sym("i64"), sym("ts"), 0n, [sym("udiv"), sym("rem"), 1000000000n]],
                [sym("store"), sym("i64"), sym("ts"), 8n, [sym("urem"), sym("rem"), 1000000000n]],
                [sym("store"), sym("i32"), sym("pfd"), 0n, [sym("trunc"), sym("i32"), sym("fd")]],
                [sym("store"), sym("i16"), sym("pfd"), 4n, [sym("trunc"), sym("i16"), 4n]],
                [sym("store"), sym("i16"), sym("pfd"), 6n, [sym("trunc"), sym("i16"), 0n]],
                [
                  sym("let"),
                  [
                    [
                      sym("prc"),
                      sym("i64"),
                      [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1n, [sym("ptr->i64"), sym("ts")], 0n, 8n]
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("prc"), -4n], [sym("continue")]],
                  [sym("if"), [sym("<="), sym("prc"), 0n], [sym("ret"), -1n]],
                  [
                    sym("let"),
                    [
                      [
                        sym("rev"),
                        sym("i64"),
                        [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("pfd"), 6n]], 65535n]
                      ]
                    ],
                    [sym("if"), [sym("!="), [sym("and"), sym("rev"), 56n], 0n], [sym("ret"), -1n]]
                  ]
                ]
              ]
            ]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_tcp_lock_until",
      [[sym("lock_ptr"), sym("i64")], [sym("dl_ns"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("lp"), sym("ptr"), [sym("i64->ptr"), sym("lock_ptr")]],
          [sym("ts"), sym("ptr"), [sym("alloca"), 16n]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("if"),
            [sym("=="), [sym("load-acq"), sym("i64"), sym("lp"), 0n], 0n],
            [
              sym("let-mv"),
              [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), sym("lp"), 0n, 0n, 1n],
              [sym("if"), sym("ok"), [sym("ret"), 0n]]
            ]
          ],
          [
            sym("let"),
            [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl_ns")]],
              [sym("ret"), -1n]
            ],
            [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
            [sym("store"), sym("i64"), sym("ts"), 8n, 100000n],
            [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0n]
          ]
        ],
        [sym("ret"), -1n]
      ]
    ]
  ];
}

/** Part 4 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_nsec_server_hs .. rt_w2p_peer_lookup (3 routines). */
// local
function xaAirRtW2pTcpPart04(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_nsec_server_hs",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tv"), sym("ptr"), [sym("alloca"), 16n]]],
        [sym("store"), sym("i64"), sym("tv"), 0n, 5n],
        [sym("store"), sym("i64"), sym("tv"), 8n, 0n],
        [
          sym("if"),
          [
            sym("<"),
            [sym("sys"), sym("setsockopt"), sym("fd"), 1n, 20n, [sym("ptr->i64"), sym("tv")], 16n],
            0n
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let-mv"),
          [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
          [sym("call"), "rt_w2p_cookie_get"],
          [sym("if"), [sym("=="), sym("ck_p"), 0n], [sym("ret"), 0n]]
        ],
        [
          sym("let*"),
          [
            [sym("sbuf"), sym("ptr"), [sym("alloca"), 40n]],
            [sym("ns_p"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("sbuf")], 8n]],
            [sym("cbuf"), sym("ptr"), [sym("alloca"), 64n]],
            [sym("nc_p"), sym("i64"), [sym("ptr->i64"), sym("cbuf")]],
            [sym("cmac_p"), sym("i64"), [sym("+"), sym("nc_p"), 32n]],
            [sym("exp_p"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
            [sym("smac_p"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]]
          ],
          [
            sym("memcpy"),
            sym("sbuf"),
            [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_magic"]]],
            8n
          ],
          [
            sym("if"),
            [sym("!="), [sym("sys"), sym("getrandom"), sym("ns_p"), 32n, 0n], 32n],
            [sym("ret"), 0n]
          ],
          [
            sym("let"),
            [[sym("wn1"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
            [sym("if"), [sym("<"), sym("wn1"), 0n], [sym("ret"), 0n]],
            [
              sym("if"),
              [
                sym("<"),
                [
                  sym("call"),
                  "rt_w2p_tcp_write_until",
                  sym("fd"),
                  [sym("ptr->i64"), sym("sbuf")],
                  40n,
                  [sym("+"), sym("wn1"), 5000000000n]
                ],
                0n
              ],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("let"),
            [[sym("rrc"), sym("i64"), -4n]],
            [
              sym("while"),
              [sym("=="), sym("rrc"), -4n],
              [sym("set!"), sym("rrc"), [sym("sys"), sym("recvfrom"), sym("fd"), sym("nc_p"), 64n, 256n, 0n, 0n]]
            ],
            [sym("if"), [sym("!="), sym("rrc"), 64n], [sym("ret"), 0n]]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                "rt_w2p_mac",
                [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_lbl_c"]],
                sym("ns_p"),
                sym("nc_p"),
                sym("exp_p")
              ],
              0n
            ],
            [sym("ret"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_w2p_ct_eq", sym("exp_p"), sym("cmac_p"), 32n], 0n],
            [sym("ret"), 0n]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                "rt_w2p_mac",
                [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_lbl_s"]],
                sym("nc_p"),
                sym("ns_p"),
                sym("smac_p")
              ],
              0n
            ],
            [sym("ret"), 0n]
          ],
          [sym("if"), [sym("=="), [sym("call"), "rt_w2p_hs_rel", sym("fd")], 0n], [sym("ret"), 0n]],
          [
            sym("let*"),
            [
              [sym("cnt_p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_tcp_conn_cnt"]]],
              [sym("prev"), sym("i64"), [sym("xadd"), sym("i64"), sym("cnt_p"), 0n, 1n]]
            ],
            [
              sym("if"),
              [sym("u>="), sym("prev"), 128n],
              [
                sym("progn"),
                [sym("xadd"), sym("i64"), sym("cnt_p"), 0n, -1n],
                [
                  sym("let"),
                  [[sym("wn_c"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
                  [
                    sym("if"),
                    [sym(">="), sym("wn_c"), 0n],
                    [
                      sym("call"),
                      "rt_w2p_tcp_write_until",
                      sym("fd"),
                      [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_magic"]],
                      8n,
                      [sym("+"), sym("wn_c"), 5000000000n]
                    ]
                  ]
                ],
                [sym("ret"), 0n]
              ]
            ],
            [
              sym("let"),
              [[sym("wn2"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("<"), sym("wn2"), 0n],
                  [
                    sym("<"),
                    [
                      sym("call"),
                      "rt_w2p_tcp_write_until",
                      sym("fd"),
                      sym("smac_p"),
                      32n,
                      [sym("+"), sym("wn2"), 5000000000n]
                    ],
                    0n
                  ]
                ],
                [sym("progn"), [sym("xadd"), sym("i64"), sym("cnt_p"), 0n, -1n], [sym("ret"), 0n]]
              ]
            ],
            [sym("store"), sym("i64"), sym("tv"), 0n, 30n],
            [sym("store"), sym("i64"), sym("tv"), 8n, 0n],
            [
              sym("if"),
              [
                sym("<"),
                [sym("sys"), sym("setsockopt"), sym("fd"), 1n, 20n, [sym("ptr->i64"), sym("tv")], 16n],
                0n
              ],
              [sym("progn"), [sym("xadd"), sym("i64"), sym("cnt_p"), 0n, -1n], [sym("ret"), 0n]]
            ],
            [sym("ret"), 1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_nsec_client_hs",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tv"), sym("ptr"), [sym("alloca"), 16n]]],
        [sym("store"), sym("i64"), sym("tv"), 0n, 5n],
        [sym("store"), sym("i64"), sym("tv"), 8n, 0n],
        [
          sym("if"),
          [
            sym("<"),
            [sym("sys"), sym("setsockopt"), sym("fd"), 1n, 20n, [sym("ptr->i64"), sym("tv")], 16n],
            0n
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let-mv"),
          [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
          [sym("call"), "rt_w2p_cookie_get"],
          [sym("if"), [sym("=="), sym("ck_p"), 0n], [sym("ret"), 0n]]
        ],
        [
          sym("let*"),
          [
            [sym("sbuf"), sym("ptr"), [sym("alloca"), 40n]],
            [sym("ns_p"), sym("i64"), [sym("+"), [sym("ptr->i64"), sym("sbuf")], 8n]],
            [sym("cbuf"), sym("ptr"), [sym("alloca"), 64n]],
            [sym("nc_p"), sym("i64"), [sym("ptr->i64"), sym("cbuf")]],
            [sym("cmac_p"), sym("i64"), [sym("+"), sym("nc_p"), 32n]],
            [sym("smac_rx"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]],
            [sym("smac_exp"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 32n]]]
          ],
          [
            sym("let"),
            [[sym("r1"), sym("i64"), -4n]],
            [
              sym("while"),
              [sym("=="), sym("r1"), -4n],
              [
                sym("set!"),
                sym("r1"),
                [sym("sys"), sym("recvfrom"), sym("fd"), [sym("ptr->i64"), sym("sbuf")], 40n, 256n, 0n, 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("r1"), 40n],
              [
                sym("progn"),
                [sym("if"), [sym("=="), sym("r1"), 0n], [sym("ret"), 2n]],
                [sym("if"), [sym(">"), sym("r1"), 0n], [sym("ret"), 4n]],
                [sym("if"), [sym("=="), sym("r1"), -11n], [sym("ret"), 3n]],
                [sym("ret"), 5n]
              ]
            ]
          ],
          [
            sym("if"),
            [
              sym("!="),
              [sym("load"), sym("i64"), sym("sbuf"), 0n],
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_magic"]]],
                0n
              ]
            ],
            [sym("ret"), 0n]
          ],
          [
            sym("if"),
            [sym("!="), [sym("sys"), sym("getrandom"), sym("nc_p"), 32n, 0n], 32n],
            [sym("ret"), 0n]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                "rt_w2p_mac",
                [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_lbl_c"]],
                sym("ns_p"),
                sym("nc_p"),
                sym("cmac_p")
              ],
              0n
            ],
            [sym("ret"), 0n]
          ],
          [
            sym("let"),
            [[sym("wn3"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
            [sym("if"), [sym("<"), sym("wn3"), 0n], [sym("ret"), 0n]],
            [
              sym("if"),
              [
                sym("<"),
                [
                  sym("call"),
                  "rt_w2p_tcp_write_until",
                  sym("fd"),
                  sym("nc_p"),
                  64n,
                  [sym("+"), sym("wn3"), 5000000000n]
                ],
                0n
              ],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("let"),
            [[sym("r2"), sym("i64"), -4n]],
            [
              sym("while"),
              [sym("=="), sym("r2"), -4n],
              [
                sym("set!"),
                sym("r2"),
                [sym("sys"), sym("recvfrom"), sym("fd"), sym("smac_rx"), 32n, 256n, 0n, 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("r2"), 32n],
              [sym("ret"), [sym("if"), [sym(">"), sym("r2"), 0n], 2n, 0n]]
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [
                sym("call"),
                "rt_w2p_mac",
                [sym("val->i64"), [sym("data"), "rt_d_w2p_nsec_lbl_s"]],
                sym("nc_p"),
                sym("ns_p"),
                sym("smac_exp")
              ],
              0n
            ],
            [sym("ret"), 0n]
          ],
          [
            sym("if"),
            [sym("=="), [sym("call"), "rt_w2p_ct_eq", sym("smac_exp"), sym("smac_rx"), 32n], 0n],
            [sym("ret"), 0n]
          ],
          [sym("store"), sym("i64"), sym("tv"), 0n, 0n],
          [sym("store"), sym("i64"), sym("tv"), 8n, 0n],
          [
            sym("if"),
            [
              sym("<"),
              [sym("sys"), sym("setsockopt"), sym("fd"), 1n, 20n, [sym("ptr->i64"), sym("tv")], 16n],
              0n
            ],
            [sym("ret"), 0n]
          ],
          [sym("ret"), 1n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_peer_lookup",
      [[sym("nid"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("plk"), sym("i64"), [sym("sym-addr"), "rt_peer_lock"]],
          [sym("bkt"), sym("i64"), [sym("and"), sym("nid"), 255n]],
          [sym("bkts"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_peer_buckets"]]]
        ],
        [sym("call-void"), "rt_spin_lock", sym("plk")],
        [
          sym("let"),
          [[sym("cur"), sym("i64"), [sym("loadx"), sym("i64"), sym("bkts"), sym("bkt"), 8n, 0n]]],
          [
            sym("while"),
            [sym("!="), sym("cur"), 0n],
            [
              sym("if"),
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], sym("nid")],
              [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("plk")], [sym("ret"), sym("cur")]]
            ],
            [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("plk")],
          [sym("ret"), 0n]
        ]
      ]
    ]
  ];
}

/** Part 5 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_validate_wire (1 routine). */
// local
function xaAirRtW2pTcpPart05(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_validate_wire",
      [
        [sym("cur"), sym("i64")],
        [sym("end"), sym("i64")],
        [sym("depth"), sym("i64")],
        [sym("sym_bgt_ptr"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("or"), [sym(">="), sym("depth"), 256n], [sym("u>="), sym("cur"), sym("end")]],
        [sym("ret"), 0n]
      ],
      [
        sym("let*"),
        [
          [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("sym_bgt_ptr")]],
          [sym("nb"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("bp"), 8n], 1n]]
        ],
        [sym("if"), [sym("<"), sym("nb"), 0n], [sym("ret"), 0n]],
        [sym("store"), sym("i64"), sym("bp"), 8n, sym("nb")]
      ],
      [
        sym("let"),
        [
          [
            sym("op"),
            sym("i64"),
            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cur")], 0n]]
          ]
        ],
        [sym("set!"), sym("cur"), [sym("+"), sym("cur"), 1n]],
        [
          sym("if"),
          [sym("=="), sym("op"), 1n],
          [
            sym("progn"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 8n], sym("end")], [sym("ret"), 0n]],
            [
              sym("let"),
              [[sym("xv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
              [sym("if"), [sym("!="), [sym("sar"), [sym("shl"), sym("xv"), 3n], 3n], sym("xv")], [sym("ret"), 0n]],
              [sym("ret"), [sym("+"), sym("cur"), 8n]]
            ]
          ]
        ],
        [sym("if"), [sym("=="), sym("op"), 0n], [sym("ret"), sym("cur")]],
        [
          sym("if"),
          [sym("=="), sym("op"), 5n],
          [
            sym("let"),
            [
              [sym("c"), sym("i64"), sym("cur")],
              [sym("bp"), sym("ptr"), [sym("i64->ptr"), sym("sym_bgt_ptr")]],
              [sym("d1"), sym("i64"), [sym("+"), sym("depth"), 1n]]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [[sym("handled"), sym("i64"), 0n]],
                [
                  sym("if"),
                  [sym("and"), [sym("<"), sym("d1"), 256n], [sym("u<"), sym("c"), sym("end")]],
                  [
                    sym("let"),
                    [
                      [
                        sym("eop"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c")], 0n]]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("eop"), 0n],
                      [
                        sym("let"),
                        [[sym("nb1"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("bp"), 8n], 1n]]],
                        [sym("if"), [sym("<"), sym("nb1"), 0n], [sym("ret"), 0n]],
                        [sym("store"), sym("i64"), sym("bp"), 8n, sym("nb1")],
                        [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]],
                        [sym("set!"), sym("handled"), 1n]
                      ],
                      [
                        sym("if"),
                        [sym("and"), [sym("=="), sym("eop"), 1n], [sym("u<="), [sym("+"), sym("c"), 9n], sym("end")]],
                        [
                          sym("let"),
                          [
                            [sym("nb1"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("bp"), 8n], 1n]],
                            [sym("xv"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("c")], 1n]]
                          ],
                          [
                            sym("if"),
                            [
                              sym("or"),
                              [sym("<"), sym("nb1"), 0n],
                              [sym("!="), [sym("sar"), [sym("shl"), sym("xv"), 3n], 3n], sym("xv")]
                            ],
                            [sym("ret"), 0n]
                          ],
                          [sym("store"), sym("i64"), sym("bp"), 8n, sym("nb1")],
                          [sym("set!"), sym("c"), [sym("+"), sym("c"), 9n]],
                          [sym("set!"), sym("handled"), 1n]
                        ]
                      ]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("handled"), 0n],
                  [
                    sym("set!"),
                    sym("c"),
                    [sym("call"), "rt_w2p_validate_wire", sym("c"), sym("end"), sym("d1"), sym("sym_bgt_ptr")]
                  ]
                ]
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
                [
                  sym("let"),
                  [[sym("nb2"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("bp"), 8n], 1n]]],
                  [sym("if"), [sym("<"), sym("nb2"), 0n], [sym("ret"), 0n]],
                  [sym("store"), sym("i64"), sym("bp"), 8n, sym("nb2")],
                  [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("<"), sym("d1"), 256n],
                    [
                      sym("=="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("c")], 0n]],
                      0n
                    ]
                  ],
                  [
                    sym("let"),
                    [[sym("nb3"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("bp"), 8n], 1n]]],
                    [sym("if"), [sym("<"), sym("nb3"), 0n], [sym("ret"), 0n]],
                    [sym("store"), sym("i64"), sym("bp"), 8n, sym("nb3")],
                    [sym("ret"), [sym("+"), sym("c"), 1n]]
                  ],
                  [
                    sym("ret"),
                    [sym("call"), "rt_w2p_validate_wire", sym("c"), sym("end"), sym("d1"), sym("sym_bgt_ptr")]
                  ]
                ]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("op"), 3n], [sym("=="), sym("op"), 22n]],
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
          [sym("=="), sym("op"), 4n],
          [
            sym("progn"),
            [
              sym("let"),
              [[sym("bgt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sym_bgt_ptr")], 0n]]],
              [sym("if"), [sym("<="), sym("bgt"), 0n], [sym("ret"), 0n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sym_bgt_ptr")], 0n, [sym("-"), sym("bgt"), 1n]]
            ],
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
                sym("if"),
                [sym("or"), [sym("u>"), sym("n"), 4096n], [sym("u>"), sym("n"), [sym("-"), sym("end"), sym("p0")]]],
                [sym("ret"), 0n]
              ],
              [sym("ret"), [sym("+"), sym("p0"), sym("n")]]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("op"), 6n], [sym("=="), sym("op"), 7n]],
          [
            sym("progn"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 4n], sym("end")], [sym("ret"), 0n]],
            [
              sym("let*"),
              [
                [
                  sym("cnt0"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
                ],
                [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 4n]],
                [sym("rem"), sym("i64"), [sym("-"), sym("end"), sym("p0")]]
              ],
              [
                sym("if"),
                [sym("=="), sym("op"), 7n],
                [
                  sym("let"),
                  [
                    [
                      sym("mb"),
                      sym("i64"),
                      [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sym_bgt_ptr")], 16n], sym("cnt0")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("mb"), 0n], [sym("u>"), sym("cnt0"), [sym("shr"), sym("rem"), 1n]]],
                    [sym("ret"), 0n]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sym_bgt_ptr")], 16n, sym("mb")],
                  [sym("set!"), sym("cnt0"), [sym("shl"), sym("cnt0"), 1n]]
                ],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("u>"), sym("cnt0"), sym("rem")],
                    [sym("u>"), sym("cnt0"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sym_bgt_ptr")], 8n]]
                  ],
                  [sym("ret"), 0n]
                ]
              ],
              [
                sym("let"),
                [[sym("c"), sym("i64"), sym("p0")], [sym("i"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [sym("<"), sym("i"), sym("cnt0")],
                  [
                    sym("set!"),
                    sym("c"),
                    [
                      sym("call"),
                      "rt_w2p_validate_wire",
                      sym("c"),
                      sym("end"),
                      [sym("+"), sym("depth"), 1n],
                      sym("sym_bgt_ptr")
                    ]
                  ],
                  [sym("if"), [sym("=="), sym("c"), 0n], [sym("ret"), 0n]],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ],
                [sym("ret"), sym("c")]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("op"), 8n], [sym("=="), sym("op"), 11n]],
          [
            sym("ret"),
            [sym("if"), [sym("u>"), [sym("+"), sym("cur"), 8n], sym("end")], 0n, [sym("+"), sym("cur"), 8n]]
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
                [sym("sg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                [
                  sym("nl"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 8n]]
                ],
                [sym("p0"), sym("i64"), [sym("+"), sym("cur"), 12n]],
                [sym("lb"), sym("i64"), [sym("shl"), sym("nl"), 2n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("and"), [sym("!="), sym("sg"), 1n], [sym("!="), sym("sg"), -1n]],
                  [sym("=="), sym("nl"), 0n],
                  [sym("u>"), sym("nl"), 65536n],
                  [sym("u>"), sym("lb"), [sym("-"), sym("end"), sym("p0")]]
                ],
                [sym("ret"), 0n]
              ],
              [
                sym("if"),
                [
                  sym("=="),
                  [sym("loadx"), sym("i32"), [sym("i64->ptr"), sym("p0")], [sym("-"), sym("nl"), 1n], 4n, 0n],
                  0n
                ],
                [sym("ret"), 0n]
              ],
              [sym("ret"), [sym("+"), sym("p0"), sym("lb")]]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("op"), 12n],
            [sym("=="), sym("op"), 21n],
            [sym("=="), sym("op"), 15n],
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
                [
                  sym("maxc"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("op"), 12n], [sym("=="), sym("op"), 21n]],
                    33554430n,
                    [
                      sym("if"),
                      [sym("or"), [sym("=="), sym("op"), 16n], [sym("=="), sym("op"), 17n]],
                      134217724n,
                      [sym("if"), [sym("=="), sym("op"), 15n], 67108864n, 268435456n]
                    ]
                  ]
                ],
                [sym("db"), sym("i64"), [sym("*"), sym("cnt"), sym("eb")]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("u>"), sym("cnt"), sym("maxc")],
                  [sym("u>"), sym("db"), [sym("-"), sym("end"), sym("p0")]]
                ],
                [sym("ret"), 0n]
              ],
              [sym("ret"), [sym("+"), sym("p0"), sym("db")]]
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
              sym("let"),
              [
                [
                  sym("nf"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("cur")], 0n]]
                ]
              ],
              [sym("if"), [sym("u>"), sym("nf"), 33554432n], [sym("ret"), 0n]],
              [
                sym("let"),
                [
                  [
                    sym("c"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_w2p_validate_wire",
                      [sym("+"), sym("cur"), 4n],
                      sym("end"),
                      [sym("+"), sym("depth"), 1n],
                      sym("sym_bgt_ptr")
                    ]
                  ],
                  [sym("db"), sym("i64"), [sym("shl"), sym("nf"), 3n]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("c"), 0n], [sym("u>"), sym("db"), [sym("-"), sym("end"), sym("c")]]],
                  [sym("ret"), 0n]
                ],
                [sym("ret"), [sym("+"), sym("c"), sym("db")]]
              ]
            ]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Part 6 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcl_reserve (1 routine). */
// local
function xaAirRtW2pTcpPart06(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_tcl_reserve",
      [[sym("fd"), sym("i64")], [sym("tok"), sym("i64")], [sym("plen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("raw_ab"), sym("i64"), [sym("and"), [sym("+"), sym("plen"), 4119n], -4096n]],
          [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
          [
            sym("ab"),
            sym("i64"),
            [sym("if"), [sym("<="), sym("raw_ab"), sym("nsz")], sym("nsz"), sym("raw_ab")]
          ],
          [sym("idx"), sym("i64"), [sym("and"), sym("tok"), 255n]],
          [sym("gen"), sym("i64"), [sym("shr"), sym("tok"), 8n]],
          [
            sym("cslot"),
            sym("ptr"),
            [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("idx"), 3n]]]
          ],
          [sym("gptr"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_remote_pend"]]],
          [sym("bms"), sym("i64"), 1n],
          [sym("waited"), sym("i64"), 0n],
          [sym("t0"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]],
          [sym("pfd"), sym("ptr"), [sym("alloca"), 8n]],
          [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
          [sym("avail"), sym("ptr"), [sym("alloca"), 8n]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("c_ok"), sym("i64"), 0n], [sym("after_c"), sym("i64"), 0n]],
            [
              sym("if"),
              [sym("=="), sym("idx"), 0n],
              [sym("set!"), sym("c_ok"), 1n],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [
                  sym("let*"),
                  [
                    [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cslot"), 0n]],
                    [sym("cgen"), sym("i64"), [sym("and"), [sym("shr"), sym("cur"), 48n], 8191n]],
                    [sym("cnt"), sym("i64"), [sym("and"), sym("cur"), 1099511627775n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("cgen"), sym("gen")],
                    [sym("progn"), [sym("set!"), sym("c_ok"), 1n], [sym("break")]]
                  ],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("cnt"), 0n], [sym("u>"), [sym("+"), sym("cnt"), sym("ab")], 16777216n]],
                    [sym("break")]
                  ],
                  [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [sym("cas"), sym("i64"), sym("cslot"), 0n, sym("cur"), [sym("+"), sym("cur"), sym("ab")]],
                    [
                      sym("if"),
                      sym("ok"),
                      [
                        sym("progn"),
                        [sym("set!"), sym("c_ok"), 1n],
                        [sym("set!"), sym("after_c"), [sym("+"), sym("cnt"), sym("ab")]],
                        [sym("break")]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("c_ok"), 0n],
              [
                sym("let*"),
                [
                  [sym("gp"), sym("i64"), [sym("xadd"), sym("i64"), sym("gptr"), 0n, sym("ab")]],
                  [sym("gtot"), sym("i64"), [sym("+"), sym("gp"), sym("ab")]],
                  [
                    sym("cap"),
                    sym("i64"),
                    [
                      sym("if"),
                      [sym("and"), [sym("!="), sym("idx"), 0n], [sym("u<="), sym("after_c"), 262144n]],
                      301989888n,
                      268435456n
                    ]
                  ]
                ],
                [sym("if"), [sym("u<="), sym("gtot"), sym("cap")], [sym("ret"), 1n]],
                [sym("xadd"), sym("i64"), sym("gptr"), 0n, [sym("-"), 0n, sym("ab")]],
                [
                  sym("if"),
                  [sym("!="), sym("idx"), 0n],
                  [
                    sym("while"),
                    [sym("=="), 1n, 1n],
                    [
                      sym("let*"),
                      [
                        [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cslot"), 0n]],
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
                        [sym("cas"), sym("i64"), sym("cslot"), 0n, sym("cur"), [sym("-"), sym("cur"), sym("ab")]],
                        [sym("if"), sym("ok"), [sym("break")]]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("let"),
              [[sym("now"), sym("i64"), [sym("call"), "rt_w1s_now_ns"]]],
              [
                sym("if"),
                [sym("and"), [sym(">="), sym("t0"), 0n], [sym(">="), sym("now"), 0n]],
                [sym("if"), [sym(">="), [sym("-"), sym("now"), sym("t0")], 30000000000n], [sym("ret"), 0n]],
                [sym("if"), [sym(">="), sym("waited"), 30000n], [sym("ret"), 0n]]
              ]
            ],
            [sym("store"), sym("i32"), sym("pfd"), 0n, [sym("trunc"), sym("i32"), sym("fd")]],
            [
              sym("impl"),
              [sym("apple"), [sym("store"), sym("i16"), sym("pfd"), 4n, [sym("trunc"), sym("i16"), 0n]]],
              [sym("portable"), [sym("store"), sym("i16"), sym("pfd"), 4n, [sym("trunc"), sym("i16"), 8192n]]]
            ],
            [sym("store"), sym("i16"), sym("pfd"), 6n, [sym("trunc"), sym("i16"), 0n]],
            [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
            [sym("store"), sym("i64"), sym("ts"), 8n, [sym("*"), sym("bms"), 1000000n]],
            [
              sym("let"),
              [
                [
                  sym("prc"),
                  sym("i64"),
                  [sym("sys"), sym("ppoll"), [sym("ptr->i64"), sym("pfd")], 1n, [sym("ptr->i64"), sym("ts")], 0n, 8n]
                ]
              ],
              [sym("if"), [sym("=="), sym("prc"), -4n], [sym("continue")]],
              [sym("if"), [sym("<"), sym("prc"), 0n], [sym("ret"), 0n]],
              [
                sym("if"),
                [sym(">"), sym("prc"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("rev"),
                      sym("i64"),
                      [sym("and"), [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("pfd"), 6n]], 65535n]
                    ]
                  ],
                  [sym("if"), [sym("!="), [sym("and"), sym("rev"), 56n], 0n], [sym("ret"), 0n]],
                  [
                    sym("if"),
                    [sym("!="), [sym("and"), sym("rev"), 8192n], 0n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), sym("avail"), 0n, 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("irc"),
                            sym("i64"),
                            [sym("sys"), sym("ioctl"), sym("fd"), 21531n, [sym("ptr->i64"), sym("avail")]]
                          ]
                        ],
                        [
                          sym("if"),
                          [
                            sym("and"),
                            [sym(">="), sym("irc"), 0n],
                            [sym("u<"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("avail"), 0n]], sym("plen")]
                          ],
                          [sym("ret"), 0n]
                        ]
                      ],
                      [sym("store"), sym("i64"), sym("ts"), 0n, 0n],
                      [sym("store"), sym("i64"), sym("ts"), 8n, [sym("*"), sym("bms"), 1000000n]],
                      [sym("sys-void"), sym("nanosleep"), [sym("ptr->i64"), sym("ts")], 0n]
                    ]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("waited"), [sym("+"), sym("waited"), sym("bms")]],
            [sym("set!"), sym("bms"), [sym("shl"), sym("bms"), 1n]],
            [sym("if"), [sym(">"), sym("bms"), 50n], [sym("set!"), sym("bms"), 50n]]
          ]
        ],
        [sym("ret"), 0n]
      ]
    ]
  ];
}

/** Part 7 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcp_conn_loop (1 routine). */
// local
function xaAirRtW2pTcpPart07(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_tcp_conn_loop",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("cnt_a_i"), sym("i64"), [sym("sym-addr"), "rt_tcp_conn_cnt"]],
          [sym("hs_ok"), sym("i64"), 0n],
          [sym("tok"), sym("i64"), 0n],
          [sym("claimed"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("u<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cnt_a_i")], 0n], 128n],
          [sym("set!"), sym("hs_ok"), [sym("call"), "rt_w2p_nsec_server_hs", sym("fd")]]
        ],
        [
          sym("if"),
          [sym("!="), sym("hs_ok"), 1n],
          [sym("call"), "rt_w2p_hs_rel", sym("fd")],
          [
            sym("progn"),
            [sym("set!"), sym("tok"), [sym("call"), "rt_w2p_cpend_claim"]],
            [sym("set!"), sym("claimed"), 1n],
            [
              sym("let"),
              [
                [sym("hdr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
                [sym("bgt_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 24n]]]
              ],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [
                  sym("if"),
                  [sym("=="), [sym("call"), "rt_w2p_read_exact", sym("fd"), sym("hdr_i"), 12n], 0n],
                  [sym("break")]
                ],
                [
                  sym("let*"),
                  [
                    [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("hdr_i")]],
                    [sym("plen"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("hp"), 0n]]],
                    [sym("dst_pid"), sym("i64"), [sym("load"), sym("i64"), sym("hp"), 4n]]
                  ],
                  [sym("if"), [sym("u>"), sym("plen"), 16777216n], [sym("break")]],
                  [
                    sym("if"),
                    [sym("=="), [sym("call"), "rt_w2p_tcl_reserve", sym("fd"), sym("tok"), sym("plen")], 0n],
                    [sym("break")]
                  ],
                  [
                    sym("let"),
                    [[sym("msg"), sym("i64"), [sym("call"), "rt_w2p_msg_alloc", sym("plen")]]],
                    [
                      sym("if"),
                      [sym("=="), sym("msg"), 0n],
                      [
                        sym("let*"),
                        [
                          [sym("raw_ab"), sym("i64"), [sym("and"), [sym("+"), sym("plen"), 4119n], -4096n]],
                          [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
                          [
                            sym("ab"),
                            sym("i64"),
                            [sym("if"), [sym("<="), sym("raw_ab"), sym("nsz")], sym("nsz"), sym("raw_ab")]
                          ],
                          [sym("cidx"), sym("i64"), [sym("and"), sym("tok"), 255n]],
                          [sym("cgen0"), sym("i64"), [sym("shr"), sym("tok"), 8n]]
                        ],
                        [
                          sym("xadd"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("sym-addr"), "rt_remote_pend"]],
                          0n,
                          [sym("-"), 0n, sym("ab")]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("cidx"), 0n],
                          [
                            sym("let"),
                            [
                              [
                                sym("csp"),
                                sym("ptr"),
                                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("cidx"), 3n]]]
                              ]
                            ],
                            [
                              sym("while"),
                              [sym("=="), 1n, 1n],
                              [
                                sym("let*"),
                                [
                                  [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("csp"), 0n]],
                                  [sym("cg"), sym("i64"), [sym("and"), [sym("shr"), sym("cur"), 48n], 8191n]],
                                  [sym("cnt"), sym("i64"), [sym("and"), sym("cur"), 1099511627775n]]
                                ],
                                [
                                  sym("if"),
                                  [sym("or"), [sym("!="), sym("cg"), sym("cgen0")], [sym("u<"), sym("cnt"), sym("ab")]],
                                  [sym("break")]
                                ],
                                [
                                  sym("let-mv"),
                                  [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                                  [sym("cas"), sym("i64"), sym("csp"), 0n, sym("cur"), [sym("-"), sym("cur"), sym("ab")]],
                                  [sym("if"), sym("ok"), [sym("break")]]
                                ]
                              ]
                            ]
                          ]
                        ],
                        [sym("break")]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("msg")],
                      16n,
                      [
                        sym("or"),
                        [sym("shl"), 1n, 62n],
                        [sym("shl"), 1n, 61n],
                        [sym("shl"), sym("tok"), 32n],
                        sym("plen")
                      ]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym(">"), sym("plen"), 0n],
                        [
                          sym("=="),
                          [sym("call"), "rt_w2p_read_exact", sym("fd"), [sym("+"), sym("msg"), 24n], sym("plen")],
                          0n
                        ]
                      ],
                      [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("break")]]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 0n, 1024n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 8n, 262144n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bgt_i")], 16n, 65536n],
                    [
                      sym("let"),
                      [
                        [
                          sym("vend"),
                          sym("i64"),
                          [
                            sym("call"),
                            "rt_w2p_validate_wire",
                            [sym("+"), sym("msg"), 24n],
                            [sym("+"), [sym("+"), sym("msg"), 24n], sym("plen")],
                            0n,
                            sym("bgt_i")
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("vend"), [sym("+"), [sym("+"), sym("msg"), 24n], sym("plen")]],
                        [sym("progn"), [sym("call-void"), "rt_w2p_msg_free", sym("msg")], [sym("break")]]
                      ]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("dst_node"), sym("i64"), [sym("shr"), sym("dst_pid"), 32n]],
                        [sym("dst_local"), sym("i64"), [sym("and"), sym("dst_pid"), 4294967295n]],
                        [
                          sym("my_node"),
                          sym("i64"),
                          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("=="), sym("dst_node"), sym("my_node")],
                        [
                          sym("let"),
                          [[sym("act"), sym("i64"), [sym("call"), "rt_w2p_actor_lookup", sym("dst_local")]]],
                          [
                            sym("if"),
                            [
                              sym("or"),
                              [sym("=="), sym("act"), 0n],
                              [sym("=="), [sym("call"), "rt_w2p_actor_send_if_alive", sym("act"), sym("msg")], 0n]
                            ],
                            [sym("call-void"), "rt_w2p_msg_free", sym("msg")]
                          ]
                        ],
                        [sym("call-void"), "rt_w2p_msg_free", sym("msg")]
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
          [sym("and"), [sym("!="), sym("claimed"), 0n], [sym("!="), [sym("and"), sym("tok"), 255n], 0n]],
          [
            sym("let*"),
            [
              [sym("idx"), sym("i64"), [sym("and"), sym("tok"), 255n]],
              [
                sym("sp"),
                sym("ptr"),
                [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_conn_pend"], [sym("shl"), sym("idx"), 3n]]]
              ]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("sp"), 0n]]],
                [
                  sym("let-mv"),
                  [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                  [
                    sym("cas"),
                    sym("i64"),
                    sym("sp"),
                    0n,
                    sym("cur"),
                    [sym("and"), sym("cur"), [sym("xor"), -1n, [sym("shl"), 1n, 62n]]]
                  ],
                  [sym("if"), sym("ok"), [sym("break")]]
                ]
              ]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("hs_ok"), 1n],
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cnt_a_i")], 0n, -1n]
        ],
        [sym("sys-void"), sym("close"), sym("fd")],
        [
          sym("let*"),
          [
            [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
            [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n]],
            [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n]],
            [sym("tid"), sym("i64"), [sym("call"), "rt_pal_thread_handle"]]
          ],
          [sym("call-void"), "rt_w2p_dead_push", sym("sb"), sym("ssz"), sym("tc"), sym("tid")]
        ]
      ]
    ]
  ];
}

/** Part 8 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_w2p_tcp_accept_loop (1 routine). */
// local
function xaAirRtW2pTcpPart08(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_tcp_accept_loop",
      [[sym("lfd"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("one_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 4n]]],
          [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
          [sym("pfd"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
          [sym("pts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]
        ],
        [sym("store"), sym("i32"), [sym("i64->ptr"), sym("one_i")], 0n, [sym("trunc"), sym("i32"), 1n]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts_i")], 8n, 50000000n],
        [
          sym("impl"),
          [sym("apple"), [sym("call-void"), "rt_pal_fcntl_nonblock", sym("lfd"), 1n]],
          [sym("portable"), [sym("progn")]]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [sym("call-void"), "rt_w2p_reap_dead_threads"],
          [
            sym("impl"),
            [
              sym("apple"),
              [
                sym("if"),
                [
                  sym("!="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n],
                  0n
                ],
                [sym("break")]
              ],
              [
                sym("store"),
                sym("i32"),
                [sym("i64->ptr"), sym("pfd")],
                0n,
                [sym("trunc"), sym("i32"), sym("lfd")]
              ],
              [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 4n, [sym("trunc"), sym("i16"), 1n]],
              [sym("store"), sym("i16"), [sym("i64->ptr"), sym("pfd")], 6n, [sym("trunc"), sym("i16"), 0n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pts")], 0n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pts")], 8n, 100000000n],
              [
                sym("let"),
                [[sym("prc"), sym("i64"), [sym("sys"), sym("ppoll"), sym("pfd"), 1n, sym("pts"), 0n, 8n]]],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("prc"), 0n], [sym("=="), sym("prc"), -4n]],
                  [sym("continue")]
                ]
              ],
              [
                sym("if"),
                [
                  sym("!="),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n],
                  0n
                ],
                [sym("break")]
              ]
            ],
            [sym("portable"), [sym("progn")]]
          ],
          [
            sym("let"),
            [[sym("cfd"), sym("i64"), [sym("sys"), sym("accept4"), sym("lfd"), 0n, 0n, 524288n]]],
            [sym("if"), [sym("=="), sym("cfd"), -4n], [sym("continue")]],
            [
              sym("impl"),
              [sym("apple"), [sym("if"), [sym("=="), sym("cfd"), -11n], [sym("continue")]]],
              [sym("portable"), [sym("progn")]]
            ],
            [
              sym("if"),
              [sym("<"), sym("cfd"), 0n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), sym("cfd"), -9n],
                    [sym("=="), sym("cfd"), -22n],
                    [sym("=="), sym("cfd"), -88n]
                  ],
                  [sym("break")]
                ],
                [sym("sys-void"), sym("nanosleep"), sym("ts_i"), 0n],
                [sym("continue")]
              ]
            ],
            [
              sym("if"),
              [sym("=="), [sym("call"), "rt_w2p_hs_reg", sym("cfd")], 0n],
              [sym("progn"), [sym("sys-void"), sym("close"), sym("cfd")], [sym("continue")]]
            ],
            [sym("sys-void"), sym("setsockopt"), sym("cfd"), 6n, 1n, sym("one_i"), 4n],
            [
              sym("impl"),
              [
                sym("apple"),
                [
                  sym("let"),
                  [[sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]]],
                  [
                    sym("if"),
                    [sym("=="), sym("tc"), 0n],
                    [
                      sym("progn"),
                      [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                      [sym("sys-void"), sym("close"), sym("cfd")],
                      [sym("continue")]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n, 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("tid"),
                        sym("i64"),
                        [
                          sym("call"),
                          "rt_pal_thread_spawn_tc_lib",
                          [sym("sym-addr"), "rt_w2p_tcp_conn_loop"],
                          sym("cfd"),
                          sym("tc"),
                          [sym("ptr->i64"), [sym("alloca"), 8n]],
                          1n
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("<"), sym("tid"), 0n],
                      [
                        sym("progn"),
                        [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                        [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                        [sym("sys-void"), sym("close"), sym("cfd")]
                      ]
                    ]
                  ]
                ]
              ],
              [
                sym("portable"),
                [
                  sym("let"),
                  [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 2097152n, 3n, 34n, -1n, 0n]]],
                  [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("stk"), 0n], [sym("u>"), sym("stk"), -4096n]],
                    [
                      sym("progn"),
                      [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                      [sym("sys-void"), sym("close"), sym("cfd")],
                      [sym("continue")]
                    ]
                  ],
                  [sym("sys-void"), sym("mprotect"), sym("stk"), 4096n, 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("tc"),
                        sym("i64"),
                        [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, [sym("+"), sym("stk"), 131072n], 0n, 0n, 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("tc"), 0n],
                      [
                        sym("progn"),
                        [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n],
                        [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                        [sym("sys-void"), sym("close"), sym("cfd")],
                        [sym("continue")]
                      ]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n, sym("stk")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n, 2097152n],
                    [
                      sym("let"),
                      [
                        [
                          sym("tid"),
                          sym("i64"),
                          [
                            sym("call"),
                            "rt_pal_spawn_thread",
                            [sym("sym-addr"), "rt_w2p_tcp_conn_loop"],
                            sym("cfd"),
                            sym("stk"),
                            2097152n,
                            sym("tc"),
                            1n
                          ]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("u>"), sym("tid"), -4096n],
                        [
                          sym("progn"),
                          [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                          [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n],
                          [sym("call"), "rt_w2p_hs_rel", sym("cfd")],
                          [sym("sys-void"), sym("close"), sym("cfd")]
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
          sym("let"),
          [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
          [
            sym("call-void"),
            "rt_w2p_dead_push",
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n],
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n],
            sym("tc"),
            [sym("call"), "rt_pal_thread_handle"]
          ]
        ]
      ]
    ]
  ];
}

/** Part 9 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_b_node_listen (1 routine). */
// local
function xaAirRtW2pTcpPart09(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_node_listen",
      [[sym("node_id"), sym("val")], [sym("port"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let"),
        [
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("node_id")]],
          [sym("wp"), sym("i64"), [sym("val->i64"), sym("port")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wn"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wp"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("ni"), sym("i64"), [sym("sar"), sym("wn"), 3n]],
            [sym("pi"), sym("i64"), [sym("sar"), sym("wp"), 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("ni"), 0n], [sym("=="), sym("ni"), 4294967295n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_id0"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("ni"), 0n],
              [sym("u>"), sym("ni"), 4294967295n],
              [sym("<"), sym("pi"), 0n],
              [sym(">"), sym("pi"), 65535n]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let-mv"),
            [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
            [sym("call"), "rt_w2p_cookie_get"],
            [
              sym("if"),
              [sym("=="), sym("ck_p"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_cookie"]],
                [sym("ret"), [null]]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("baddr"), sym("i64"), [sym("call"), "rt_w2p_bind_addr"]]],
            [sym("call-void"), "rt_w2p_enter_multicore"],
            [sym("call"), "rt_w2p_actor_ensure_self"],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n, sym("ni")],
            [
              sym("store-rel"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_port"]],
              0n,
              sym("pi")
            ],
            [
              sym("let"),
              [[sym("lid"), sym("i64"), [sym("and"), [sym("tc-load"), sym("thread-kind")], 4294967295n]]],
              [sym("tc-store"), sym("thread-kind"), [sym("or"), [sym("shl"), sym("ni"), 32n], sym("lid")]]
            ],
            [
              sym("let"),
              [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2n, 524289n, 0n]]],
              [
                sym("if"),
                [sym("<"), sym("fd"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [[sym("one"), sym("ptr"), [sym("alloca"), 4n]], [sym("sa"), sym("ptr"), [sym("alloca"), 16n]]],
                [sym("store"), sym("i32"), sym("one"), 0n, [sym("trunc"), sym("i32"), 1n]],
                [sym("sys-void"), sym("setsockopt"), sym("fd"), 1n, 2n, [sym("ptr->i64"), sym("one")], 4n],
                [sym("memset"), sym("sa"), [sym("trunc"), sym("i8"), 0n], 16n],
                [sym("store"), sym("i16"), sym("sa"), 0n, [sym("trunc"), sym("i16"), 2n]],
                [sym("store"), sym("i8"), sym("sa"), 2n, [sym("trunc"), sym("i8"), [sym("shr"), sym("pi"), 8n]]],
                [sym("store"), sym("i8"), sym("sa"), 3n, [sym("trunc"), sym("i8"), sym("pi")]],
                [sym("store"), sym("i32"), sym("sa"), 4n, [sym("trunc"), sym("i32"), sym("baddr")]],
                [
                  sym("if"),
                  [sym("<"), [sym("sys"), sym("bind"), sym("fd"), [sym("ptr->i64"), sym("sa")], 16n], 0n],
                  [
                    sym("progn"),
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("<"), [sym("sys"), sym("listen"), sym("fd"), 64n], 0n],
                  [
                    sym("progn"),
                    [sym("sys-void"), sym("close"), sym("fd")],
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                    [sym("ret"), [null]]
                  ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n, sym("fd")],
                [
                  sym("impl"),
                  [
                    sym("apple"),
                    [
                      sym("let"),
                      [[sym("tc"), sym("i64"), [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, 0n, 0n, 0n, 0n]]],
                      [
                        sym("if"),
                        [sym("=="), sym("tc"), 0n],
                        [
                          sym("progn"),
                          [sym("sys-void"), sym("close"), sym("fd")],
                          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                          [sym("ret"), [null]]
                        ]
                      ],
                      [
                        sym("let"),
                        [
                          [
                            sym("tid"),
                            sym("i64"),
                            [
                              sym("call"),
                              "rt_pal_thread_spawn_tc_lib",
                              [sym("sym-addr"), "rt_w2p_tcp_accept_loop"],
                              sym("fd"),
                              sym("tc"),
                              [sym("ptr->i64"), [sym("alloca"), 8n]],
                              1n
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("<"), sym("tid"), 0n],
                          [
                            sym("progn"),
                            [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                            [sym("ret"), [null]]
                          ]
                        ]
                      ]
                    ],
                    [sym("ret"), [sym("true")]]
                  ],
                  [
                    sym("portable"),
                    [
                      sym("let"),
                      [[sym("stk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 2097152n, 3n, 34n, -1n, 0n]]],
                      [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("stk"), 0n], [sym("u>"), sym("stk"), -4096n]],
                        [
                          sym("progn"),
                          [sym("sys-void"), sym("close"), sym("fd")],
                          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                          [sym("ret"), [null]]
                        ]
                      ],
                      [sym("sys-void"), sym("mprotect"), sym("stk"), 4096n, 0n],
                      [
                        sym("let"),
                        [
                          [
                            sym("tc"),
                            sym("i64"),
                            [sym("call"), "rt_w2p_alloc_thread_tc", 0n, 3n, 0n, [sym("+"), sym("stk"), 131072n], 0n, 0n, 0n]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("tc"), 0n],
                          [
                            sym("progn"),
                            [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n],
                            [sym("sys-void"), sym("close"), sym("fd")],
                            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                            [sym("ret"), [null]]
                          ]
                        ],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 584n, sym("stk")],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 592n, 2097152n],
                        [
                          sym("let"),
                          [
                            [
                              sym("tid"),
                              sym("i64"),
                              [
                                sym("call"),
                                "rt_pal_spawn_thread",
                                [sym("sym-addr"), "rt_w2p_tcp_accept_loop"],
                                sym("fd"),
                                sym("stk"),
                                2097152n,
                                sym("tc"),
                                1n
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("u>"), sym("tid"), -4096n],
                            [
                              sym("progn"),
                              [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
                              [sym("sys-void"), sym("munmap"), sym("stk"), 2097152n],
                              [sym("sys-void"), sym("close"), sym("fd")],
                              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
                              [sym("ret"), [null]]
                            ]
                          ]
                        ]
                      ],
                      [sym("ret"), [sym("true")]]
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

/** Part 10 of the TCP transport routine bundle assembled by xa-air-rt-w2p-tcp-routines: rt_b_node_connect (1 routine). */
// local
function xaAirRtW2pTcpPart10(): unknown {
  return [
    [
      sym("routine"),
      "rt_b_node_connect",
      [[sym("node_id"), sym("val")], [sym("host"), sym("val")], [sym("port"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("call-void"), "rt_w1s_chk_cap", 8n],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [
          sym("progn"),
          [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_clone_err"]],
          [sym("ret"), [null]]
        ]
      ],
      [
        sym("let"),
        [
          [sym("wn"), sym("i64"), [sym("val->i64"), sym("node_id")]],
          [sym("wh"), sym("i64"), [sym("val->i64"), sym("host")]],
          [sym("wp"), sym("i64"), [sym("val->i64"), sym("port")]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("and"), sym("wn"), 7n], 0n],
            [sym("!="), [sym("and"), sym("wp"), 7n], 0n]
          ],
          [sym("progn"), [sym("call-void"), "rt_err_not_num"], [sym("ret"), [null]]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), sym("wh"), 7n], 2n],
          [sym("progn"), [sym("call-void"), "rt_err_not_str"], [sym("ret"), [null]]]
        ],
        [
          sym("let"),
          [
            [sym("ni"), sym("i64"), [sym("sar"), sym("wn"), 3n]],
            [sym("pi"), sym("i64"), [sym("sar"), sym("wp"), 3n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("ni"), 0n], [sym("=="), sym("ni"), 4294967295n]],
            [
              sym("progn"),
              [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_id0"]],
              [sym("ret"), [null]]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("<"), sym("ni"), 0n],
              [sym("u>"), sym("ni"), 4294967295n],
              [sym("<"), sym("pi"), 1n],
              [sym(">"), sym("pi"), 65535n]
            ],
            [sym("progn"), [sym("call-void"), "rt_prim_oob"], [sym("ret"), [null]]]
          ],
          [
            sym("let-mv"),
            [[sym("ck_p"), sym("i64")], [sym("ck_l"), sym("i64")]],
            [sym("call"), "rt_w2p_cookie_get"],
            [
              sym("if"),
              [sym("=="), sym("ck_p"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_cookie"]],
                [sym("ret"), [null]]
              ]
            ]
          ],
          [sym("call-void"), "rt_w2p_enter_multicore"],
          [sym("call"), "rt_w2p_actor_ensure_self"],
          [
            sym("let*"),
            [
              [sym("ho"), sym("i64"), [sym("-"), [sym("val->i64"), sym("host")], 2n]],
              [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ho")], 8n]],
              [sym("ip"), sym("i64"), [sym("call"), "rt_w2p_parse_ipv4", [sym("+"), sym("ho"), 16n], sym("hlen")]]
            ],
            [
              sym("if"),
              [sym("<"), sym("ip"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                [sym("ret"), [null]]
              ]
            ],
            [
              sym("let"),
              [[sym("fd"), sym("i64"), [sym("sys"), sym("socket"), 2n, 524289n, 0n]]],
              [
                sym("if"),
                [sym("<"), sym("fd"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [[sym("one"), sym("ptr"), [sym("alloca"), 4n]], [sym("sa"), sym("ptr"), [sym("alloca"), 16n]]],
                [sym("store"), sym("i32"), sym("one"), 0n, [sym("trunc"), sym("i32"), 1n]],
                [sym("sys-void"), sym("setsockopt"), sym("fd"), 6n, 1n, [sym("ptr->i64"), sym("one")], 4n],
                [sym("memset"), sym("sa"), [sym("trunc"), sym("i8"), 0n], 16n],
                [sym("store"), sym("i16"), sym("sa"), 0n, [sym("trunc"), sym("i16"), 2n]],
                [sym("store"), sym("i8"), sym("sa"), 2n, [sym("trunc"), sym("i8"), [sym("shr"), sym("pi"), 8n]]],
                [sym("store"), sym("i8"), sym("sa"), 3n, [sym("trunc"), sym("i8"), sym("pi")]],
                [sym("store"), sym("i32"), sym("sa"), 4n, [sym("trunc"), sym("i32"), sym("ip")]],
                [
                  sym("while"),
                  [sym("=="), 1n, 1n],
                  [
                    sym("let"),
                    [[sym("crc"), sym("i64"), [sym("sys"), sym("connect"), sym("fd"), [sym("ptr->i64"), sym("sa")], 16n]]],
                    [sym("if"), [sym("=="), sym("crc"), -4n], [sym("continue")]],
                    [
                      sym("if"),
                      [sym("<"), sym("crc"), 0n],
                      [
                        sym("progn"),
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_w2p_msg_net_err"]],
                        [sym("ret"), [null]]
                      ]
                    ],
                    [sym("break")]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("hrc"), sym("i64"), [sym("call"), "rt_w2p_nsec_client_hs", sym("fd")]]],
                  [
                    sym("if"),
                    [sym("!="), sym("hrc"), 1n],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("close"), sym("fd")],
                      [
                        sym("let"),
                        [[sym("emsg"), sym("val"), [sym("data"), "rt_d_w2p_msg_auth"]]],
                        [
                          sym("if"),
                          [sym("=="), sym("hrc"), 2n],
                          [sym("set!"), sym("emsg"), [sym("data"), "rt_d_w2p_msg_nc_cap"]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("hrc"), 3n],
                          [sym("set!"), sym("emsg"), [sym("data"), "rt_d_w2p_msg_nc_to"]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("hrc"), 4n],
                          [sym("set!"), sym("emsg"), [sym("data"), "rt_d_w2p_msg_nc_sh"]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("hrc"), 5n],
                          [sym("set!"), sym("emsg"), [sym("data"), "rt_d_w2p_msg_nc_rst"]]
                        ],
                        [sym("call-void"), "rt_fatal_str", sym("emsg")]
                      ],
                      [sym("ret"), [null]]
                    ]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("plk"), sym("i64"), [sym("sym-addr"), "rt_peer_lock"]],
                    [sym("bkt"), sym("i64"), [sym("and"), sym("ni"), 255n]],
                    [sym("bkts_i"), sym("i64"), [sym("sym-addr"), "rt_peer_buckets"]],
                    [sym("new_p"), sym("i64"), 0n]
                  ],
                  [sym("call-void"), "rt_spin_lock", sym("plk")],
                  [sym("call-void"), "rt_w2p_tc_lock_set", 64n],
                  [
                    sym("let"),
                    [
                      [
                        sym("cur"),
                        sym("i64"),
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8n, 0n]
                      ]
                    ],
                    [
                      sym("while"),
                      [sym("!="), sym("cur"), 0n],
                      [
                        sym("if"),
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], sym("ni")],
                        [sym("break")]
                      ],
                      [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
                    ],
                    [
                      sym("if"),
                      [sym("!="), sym("cur"), 0n],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_w2p_tc_lock_clr", 64n],
                        [sym("call-void"), "rt_spin_unlock", sym("plk")],
                        [sym("call-void"), "rt_spin_lock", [sym("+"), sym("cur"), 16n]],
                        [
                          sym("let"),
                          [[sym("old_fd"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]],
                          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("fd")],
                          [sym("if"), [sym(">="), sym("old_fd"), 0n], [sym("sys-void"), sym("close"), sym("old_fd")]]
                        ],
                        [sym("call-void"), "rt_spin_unlock", [sym("+"), sym("cur"), 16n]],
                        [sym("ret"), [sym("true")]]
                      ]
                    ],
                    [sym("set!"), sym("new_p"), [sym("call"), "rt_perm_alloc_try", 32n]],
                    [
                      sym("if"),
                      [sym("=="), sym("new_p"), 0n],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_w2p_tc_lock_clr", 64n],
                        [sym("call-void"), "rt_spin_unlock", sym("plk")],
                        [sym("sys-void"), sym("close"), sym("fd")],
                        [sym("call-void"), "rt_gc_oom"],
                        [sym("ret"), [null]]
                      ]
                    ],
                    [
                      sym("let"),
                      [[sym("np"), sym("ptr"), [sym("i64->ptr"), sym("new_p")]]],
                      [sym("store"), sym("i64"), sym("np"), 0n, sym("ni")],
                      [sym("store-rel"), sym("i64"), sym("np"), 8n, sym("fd")],
                      [sym("store"), sym("i64"), sym("np"), 16n, 0n],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("np"),
                        24n,
                        [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8n, 0n]
                      ],
                      [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("bkts_i")], sym("bkt"), 8n, 0n, sym("new_p")]
                    ],
                    [sym("call-void"), "rt_w2p_tc_lock_clr", 64n],
                    [sym("call-void"), "rt_spin_unlock", sym("plk")],
                    [sym("ret"), [sym("true")]]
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

/** Returns Wave 2 Parallel authenticated TCP handshake, wire validation, and node transport routines. */
export function xaAirRtW2pTcpRoutines(): unknown {
  return xaAirRtW2pConcat(
    [
      xaAirRtW2pTcpPart01(),
      xaAirRtW2pTcpPart02(),
      xaAirRtW2pTcpPart03(),
      xaAirRtW2pTcpPart04(),
      xaAirRtW2pTcpPart05(),
      xaAirRtW2pTcpPart06(),
      xaAirRtW2pTcpPart07(),
      xaAirRtW2pTcpPart08(),
      xaAirRtW2pTcpPart09(),
      xaAirRtW2pTcpPart10()
    ]
  );
}

/** Part 1 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_cap_of .. rt_w2p_pool_chunk_workers (2 routines). */
// local
function xaAirRtW2pGrowPart01(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_cap_of",
      [[sym("ncpu"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lim"), sym("i64"), 7n]],
        [sym("impl"), [sym("static"), [sym("set!"), sym("lim"), 15n]], [sym("portable"), [sym("progn")]]],
        [
          sym("ret"),
          [
            sym("if"),
            [sym("<="), sym("ncpu"), 1n],
            1n,
            [sym("if"), [sym(">"), sym("ncpu"), sym("lim")], sym("lim"), [sym("-"), sym("ncpu"), 1n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_w2p_pool_chunk_workers",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("cap"),
            sym("i64"),
            [
              sym("shr"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n],
              8n
            ]
          ]
        ],
        [
          sym("ret"),
          [
            sym("if"),
            [sym(">"), sym("cap"), 15n],
            15n,
            [sym("if"), [sym("<"), sym("cap"), 1n], 1n, sym("cap")]
          ]
        ]
      ]
    ]
  ];
}

/** Part 2 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_grow (1 routine). */
// local
function xaAirRtW2pGrowPart02(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_grow",
      [[sym("want"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("iv"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n]
          ],
          [sym("cap"), sym("i64"), [sym("shr"), sym("iv"), 8n]],
          [sym("tgt"), sym("i64"), [sym("if"), [sym("<"), sym("want"), sym("cap")], sym("want"), sym("cap")]]
        ],
        [
          sym("if"),
          [
            sym("<="),
            sym("tgt"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n]
          ],
          [sym("ret")]
        ],
        [
          sym("let"),
          [[sym("plk"), sym("i64"), [sym("sym-addr"), "rt_pool_lock"]]],
          [sym("call-void"), "rt_spin_lock", sym("plk")],
          [
            sym("let-mv"),
            [[sym("wsz0"), sym("i64")], [sym("mfl0"), sym("i64")]],
            [sym("call"), "rt_w2p_pool_nursery_sz"],
            [
              sym("let"),
              [
                [
                  sym("nw"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n]
                ],
                [
                  sym("nid"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_node_id"]], 0n]
                ],
                [sym("failed"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("<"), sym("nw"), sym("tgt")],
                [
                  sym("let"),
                  [
                    [sym("blk"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 2228224n, 3n, 34n, -1n, 0n]],
                    [sym("ns"), sym("i64"), 0n],
                    [sym("wsz"), sym("i64"), sym("wsz0")],
                    [sym("mfl"), sym("i64"), sym("mfl0")]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("blk"), 0n], [sym("u>"), sym("blk"), -4096n]],
                    [sym("progn"), [sym("set!"), sym("failed"), 1n], [sym("break")]]
                  ],
                  [
                    sym("if"),
                    [sym("<"), [sym("sys"), sym("mprotect"), sym("blk"), 4096n, 0n], 0n],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("blk"), 2228224n],
                      [sym("set!"), sym("failed"), 1n],
                      [sym("break")]
                    ]
                  ],
                  [sym("set!"), sym("ns"), [sym("sys"), sym("mmap"), 0n, sym("wsz"), 3n, sym("mfl"), -1n, 0n]],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("or"), [sym("<="), sym("ns"), 0n], [sym("u>"), sym("ns"), -4096n]],
                      [sym("!="), sym("mfl"), 34n]
                    ],
                    [
                      sym("progn"),
                      [sym("set!"), sym("wsz"), 16777216n],
                      [sym("set!"), sym("mfl"), 34n],
                      [sym("set!"), sym("ns"), [sym("sys"), sym("mmap"), 0n, sym("wsz"), 3n, 34n, -1n, 0n]]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("or"), [sym("<="), sym("ns"), 0n], [sym("u>"), sym("ns"), -4096n]],
                    [
                      sym("progn"),
                      [sym("sys-void"), sym("munmap"), sym("blk"), 2228224n],
                      [sym("set!"), sym("failed"), 1n],
                      [sym("break")]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("mfl"), 16418n],
                    [sym("call-void"), "rt_w1s_thp_hint", sym("ns"), sym("wsz"), 0n]
                  ],
                  [
                    sym("let"),
                    [[sym("os"), sym("i64"), 0n], [sym("oe"), sym("i64"), 0n]],
                    [
                      sym("if"),
                      [sym("=="), sym("mfl"), 16418n],
                      [
                        sym("let*"),
                        [
                          [sym("osz"), sym("i64"), [sym("shl"), sym("wsz"), 1n]],
                          [sym("om"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("osz"), 3n, 16418n, -1n, 0n]]
                        ],
                        [
                          sym("if"),
                          [sym("and"), [sym(">"), sym("om"), 0n], [sym("u<="), sym("om"), -4096n]],
                          [
                            sym("progn"),
                            [sym("set!"), sym("os"), sym("om")],
                            [sym("set!"), sym("oe"), [sym("+"), sym("om"), sym("osz")]]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("let*"),
                      [
                        [sym("lid"), sym("i64"), [sym("call"), "rt_w2p_alloc_local_id"]],
                        [sym("tc"), sym("i64"), [sym("+"), sym("blk"), 2097152n]],
                        [sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]
                      ],
                      [sym("store"), sym("i64"), sym("tp"), 0n, sym("tc")],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("tp"),
                        8n,
                        [sym("or"), [sym("shl"), sym("nid"), 32n], [sym("and"), sym("lid"), 4294967295n]]
                      ],
                      [sym("store"), sym("i64"), sym("tp"), 16n, sym("ns")],
                      [sym("store"), sym("i64"), sym("tp"), 24n, [sym("+"), sym("ns"), sym("wsz")]],
                      [sym("store"), sym("i64"), sym("tp"), 32n, sym("wsz")],
                      [sym("store"), sym("i64"), sym("tp"), 40n, sym("os")],
                      [sym("store"), sym("i64"), sym("tp"), 48n, sym("oe")],
                      [sym("store"), sym("i64"), sym("tp"), 56n, sym("os")],
                      [sym("store"), sym("i64"), sym("tp"), 64n, 0n],
                      [sym("store"), sym("i64"), sym("tp"), 72n, 0n],
                      [sym("store"), sym("i64"), sym("tp"), 80n, sym("wsz")],
                      [sym("store"), sym("i64"), sym("tp"), 120n, 0n],
                      [sym("store"), sym("i64"), sym("tp"), 136n, 0n],
                      [sym("store"), sym("val"), sym("tp"), 232n, [null]],
                      [sym("store"), sym("val"), sym("tp"), 240n, [null]],
                      [sym("store"), sym("val"), sym("tp"), 248n, [null]],
                      [sym("store"), sym("val"), sym("tp"), 256n, [null]],
                      [sym("store"), sym("i64"), sym("tp"), 272n, 2n],
                      [sym("store"), sym("i64"), sym("tp"), 504n, [sym("+"), sym("blk"), 131072n]],
                      [sym("store"), sym("val"), sym("tp"), 65480n, [null]],
                      [sym("store"), sym("i64"), sym("tp"), 69648n, 0n],
                      [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]],
                        0n,
                        [sym("+"), sym("nw"), 1n]
                      ],
                      [
                        sym("let"),
                        [[sym("tid"), sym("i64"), 0n]],
                        [
                          sym("impl"),
                          [
                            sym("apple"),
                            [
                              sym("let*"),
                              [
                                [sym("hout"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                                [
                                  sym("rc"),
                                  sym("i64"),
                                  [
                                    sym("call"),
                                    "rt_pal_thread_spawn_tc_lib",
                                    [sym("sym-addr"), "rt_pool_worker_entry"],
                                    0n,
                                    sym("tc"),
                                    sym("hout"),
                                    0n
                                  ]
                                ]
                              ],
                              [
                                sym("set!"),
                                sym("tid"),
                                [
                                  sym("if"),
                                  [sym("<"), sym("rc"), 0n],
                                  sym("rc"),
                                  [
                                    sym("if"),
                                    [
                                      sym("=="),
                                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
                                      0n
                                    ],
                                    0n,
                                    [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout")], 0n], [sym("shl"), 1n, 63n]]
                                  ]
                                ]
                              ]
                            ]
                          ],
                          [
                            sym("android"),
                            [
                              sym("let*"),
                              [
                                [sym("hout"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
                                [
                                  sym("rc"),
                                  sym("i64"),
                                  [
                                    sym("call"),
                                    "rt_pal_thread_spawn_tc",
                                    [sym("sym-addr"), "rt_pool_worker_entry"],
                                    0n,
                                    sym("tc"),
                                    sym("hout")
                                  ]
                                ]
                              ],
                              [
                                sym("set!"),
                                sym("tid"),
                                [
                                  sym("if"),
                                  [sym("<"), sym("rc"), 0n],
                                  sym("rc"),
                                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hout")], 0n]
                                ]
                              ]
                            ]
                          ],
                          [
                            sym("portable"),
                            [
                              sym("set!"),
                              sym("tid"),
                              [
                                sym("call"),
                                "rt_pal_spawn_thread",
                                [sym("sym-addr"), "rt_pool_worker_entry"],
                                0n,
                                sym("blk"),
                                2097152n,
                                sym("tc"),
                                0n
                              ]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("u>"), sym("tid"), -4096n],
                          [
                            sym("progn"),
                            [
                              sym("store-rel"),
                              sym("i64"),
                              [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]],
                              0n,
                              sym("nw")
                            ],
                            [
                              sym("if"),
                              [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
                              [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]]
                            ],
                            [sym("sys-void"), sym("munmap"), sym("ns"), sym("wsz")],
                            [sym("sys-void"), sym("munmap"), sym("blk"), 2228224n],
                            [sym("set!"), sym("failed"), 1n],
                            [sym("break")]
                          ]
                        ],
                        [
                          sym("impl"),
                          [sym("static"), [sym("progn")]],
                          [
                            sym("linux"),
                            [
                              sym("let"),
                              [
                                [
                                  sym("ep"),
                                  sym("ptr"),
                                  [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("nw"), 4n]]]
                                ]
                              ],
                              [sym("store"), sym("i64"), sym("ep"), 0n, sym("tid")],
                              [sym("store"), sym("i64"), sym("ep"), 8n, sym("tc")]
                            ]
                          ],
                          [
                            sym("android"),
                            [
                              sym("let"),
                              [
                                [
                                  sym("ep"),
                                  sym("ptr"),
                                  [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("nw"), 4n]]]
                                ]
                              ],
                              [sym("store"), sym("i64"), sym("ep"), 0n, sym("tid")],
                              [sym("store"), sym("i64"), sym("ep"), 8n, sym("tc")]
                            ]
                          ],
                          [
                            sym("apple"),
                            [
                              sym("if"),
                              [sym("!="), sym("tid"), 0n],
                              [
                                sym("let"),
                                [
                                  [
                                    sym("ep"),
                                    sym("ptr"),
                                    [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_lib_pool_thr"], [sym("shl"), sym("nw"), 4n]]]
                                  ]
                                ],
                                [sym("store"), sym("i64"), sym("ep"), 0n, sym("tid")],
                                [sym("store"), sym("i64"), sym("ep"), 8n, sym("tc")]
                              ]
                            ]
                          ]
                        ]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("nw"), [sym("+"), sym("nw"), 1n]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("failed"), 0n],
                [
                  sym("store-rel"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]],
                  0n,
                  [sym("or"), 1n, [sym("shl"), sym("nw"), 8n]]
                ]
              ],
              [sym("call-void"), "rt_spin_unlock", sym("plk")]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Part 3 of the pool-grow routine bundle assembled by xa-air-rt-w2p-pool-grow-routines: rt_w2p_pool_park_trim (1 routine). */
// local
function xaAirRtW2pGrowPart03(): unknown {
  return [
    [
      sym("routine"),
      "rt_w2p_pool_park_trim",
      [[sym("trim_gen"), sym("i64")], [sym("gen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("impl"), [sym("static"), [sym("progn")]], [sym("portable"), [sym("ret"), -1n]]],
      [
        sym("if"),
        [sym("or"), [sym("<"), sym("trim_gen"), 0n], [sym("=="), sym("trim_gen"), sym("gen")]],
        [sym("ret"), sym("trim_gen")]
      ],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_opt_sbworker"]], 0n],
          0n
        ],
        [sym("ret"), -1n]
      ],
      [
        sym("let*"),
        [
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("ne"), sym("i64"), [sym("tc-load"), sym("nursery-end")]],
          [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
          [sym("oe"), sym("i64"), [sym("tc-load"), sym("old-end")]],
          [sym("ks"), sym("i64"), [sym("and"), [sym("+"), sym("ns"), 3145727n], -2097152n]],
          [sym("nlen"), sym("i64"), [sym("and"), [sym("-"), sym("ne"), sym("ks")], -4096n]],
          [sym("olen"), sym("i64"), [sym("and"), [sym("-"), sym("oe"), sym("os")], -4096n]]
        ],
        [sym("if"), [sym("=="), sym("ns"), 0n], [sym("ret"), -1n]],
        [
          sym("if"),
          [sym("and"), [sym("u>"), sym("ne"), sym("ks")], [sym(">"), sym("nlen"), 0n]],
          [
            sym("if"),
            [sym("!="), [sym("sys"), sym("madvise"), sym("ks"), sym("nlen"), 4n], 0n],
            [sym("ret"), -1n]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("os"), 0n],
            [sym("u>"), sym("oe"), sym("os")],
            [sym(">"), sym("olen"), 0n]
          ],
          [
            sym("if"),
            [sym("!="), [sym("sys"), sym("madvise"), sym("os"), sym("olen"), 4n], 0n],
            [sym("ret"), -1n]
          ]
        ],
        [sym("call-void"), "rt_w2p_poa_drop", [sym("+"), [sym("tc-load"), sym("base")], 69952n]],
        [sym("ret"), sym("gen")]
      ]
    ]
  ];
}

/** Returns Wave 2 Parallel dynamic work-steal pool growth and idle worker parking routines. */
export function xaAirRtW2pPoolGrowRoutines(): unknown {
  return xaAirRtW2pConcat([xaAirRtW2pGrowPart01(), xaAirRtW2pGrowPart02(), xaAirRtW2pGrowPart03()]);
}

