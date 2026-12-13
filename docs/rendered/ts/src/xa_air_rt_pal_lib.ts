// [Alien pure view (ts) | 29 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Provide the C ABI version, lifecycle lock, error buffer, and slab cleanup. */
// local
function xaAirRtPalLibLifecycleState(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_abi_version",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 1n]
    ],
    [
      sym("routine"),
      "rt_lib_lock_acquire",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_lifecycle_lock"]]]],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let-mv"),
                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                [sym("cas"), sym("i64"), sym("lp"), 0n, 0n, 1n],
                [sym("if"), sym("ok"), [sym("break")]]
              ],
              [sym("spin-hint")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_lock_release",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_lifecycle_lock"]],
            0n,
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_set_init_err",
      [[sym("src_i"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("dst"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]], [sym("i"), sym("i64"), 0n]],
            [
              sym("if"),
              [sym("!="), sym("src_i"), 0n],
              [
                sym("while"),
                [sym("<"), sym("i"), 255n],
                [
                  sym("let"),
                  [
                    [
                      sym("b"),
                      sym("i8"),
                      [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("src_i"), sym("i")]], 0n]
                    ]
                  ],
                  [sym("if"), [sym("=="), [sym("zext"), sym("i64"), sym("b")], 0n], [sym("break")]],
                  [sym("store"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("dst"), sym("i")]], 0n, sym("b")],
                  [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
                ]
              ]
            ],
            [
              sym("store"),
              sym("i8"),
              [sym("i64->ptr"), [sym("+"), sym("dst"), sym("i")]],
              0n,
              [sym("trunc"), sym("i8"), 0n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_free_perm_slabs",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("cur"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_chunk_head"]], 0n]
              ]
            ],
            [
              sym("while"),
              [sym("!="), sym("cur"), 0n],
              [
                sym("let"),
                [
                  [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                  [sym("sz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
                ],
                [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")],
                [sym("set!"), sym("cur"), sym("nxt")]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_chunk_head"]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_ptr"]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_perm_end"]], 0n, 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_free_scratch",
      [[sym("sc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("sc"), 0n], [sym("ret")]],
      [
        sym("let"),
        [
          [sym("ns"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 0n]],
          [sym("nsz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 16n]],
          [sym("os"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 24n]],
          [sym("oe"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 32n]],
          [sym("rb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 48n]],
          [sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sc")], 56n]],
          [
            sym("nc"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2152n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("ns"), 0n], [sym(">"), sym("nsz"), 0n]],
          [sym("call-void"), "rt_pal_munmap_raw", sym("ns"), sym("nsz")]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
          [sym("call-void"), "rt_pal_munmap_raw", sym("os"), [sym("-"), sym("oe"), sym("os")]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("rb"), 0n], [sym(">"), sym("rcap"), 0n]],
          [sym("call-void"), "rt_pal_munmap_raw", sym("rb"), [sym("shl"), sym("rcap"), 3n]]
        ],
        [sym("call-void"), "rt_w2p_poa_drop", [sym("+"), sym("sc"), 2672n]],
        [sym("if"), [sym("u>"), sym("nc"), 64n], [sym("set!"), sym("nc"), 64n]],
        [
          sym("let"),
          [[sym("ci"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("ci"), sym("nc")],
            [
              sym("let*"),
              [
                [sym("slot"), sym("i64"), [sym("+"), [sym("+"), sym("sc"), 2160n], [sym("shl"), sym("ci"), 3n]]],
                [sym("ch"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]]
              ],
              [
                sym("if"),
                [sym("!="), sym("ch"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n, 0n],
                  [sym("call-void"), "rt_pal_munmap_raw", sym("ch"), 16384n]
                ]
              ]
            ],
            [sym("set!"), sym("ci"), [sym("+"), sym("ci"), 1n]]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 8n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 24n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 32n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 48n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sc")], 56n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2136n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2144n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("sc"), 2152n]], 0n, 0n]
      ]
    ]
  ];
}

/** Release orphan messages and detach actors during lifecycle transitions. */
// local
function xaAirRtPalLibMessagesAndActors(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_release_msgs",
      [[sym("head"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [sym("cur"), sym("i64"), sym("head")],
              [sym("oh"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_orphan_msgs"]]]
            ],
            [
              sym("while"),
              [sym("and"), [sym("!="), sym("cur"), 0n], [sym("!="), sym("cur"), 1n]],
              [
                sym("let"),
                [
                  [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                  [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]],
                  [sym("ab"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("fl"), 3746994889972252672n], 0n],
                  [
                    sym("let"),
                    [[sym("done"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [sym("=="), sym("done"), 0n],
                      [
                        sym("let"),
                        [[sym("old"), sym("i64"), [sym("load-acq"), sym("i64"), sym("oh"), 0n]]],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("old")],
                        [
                          sym("let-mv"),
                          [[sym("o2"), sym("i64")], [sym("ok"), sym("b1")]],
                          [sym("cas"), sym("i64"), sym("oh"), 0n, sym("old"), sym("cur")],
                          [sym("if"), sym("ok"), [sym("set!"), sym("done"), 1n]]
                        ]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("ab"), 0n],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("ab")]
                  ]
                ],
                [sym("set!"), sym("cur"), sym("nxt")]
              ]
            ]
          ],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_drain_orphans",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("oh"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_orphan_msgs"]]]],
            [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), sym("oh"), 0n], 0n], [sym("ret")]],
            [
              sym("let"),
              [[sym("cur"), sym("i64"), [sym("xchg"), sym("i64"), sym("oh"), 0n, 0n]]],
              [
                sym("while"),
                [sym("!="), sym("cur"), 0n],
                [
                  sym("let"),
                  [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
                  [sym("call-void"), "rt_w2p_msg_free", sym("cur")],
                  [sym("set!"), sym("cur"), sym("nxt")]
                ]
              ]
            ]
          ],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_free_orphans_raw",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("cur"),
                sym("i64"),
                [sym("xchg"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_orphan_msgs"]], 0n, 0n]
              ],
              [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]]
            ],
            [
              sym("while"),
              [sym("!="), sym("cur"), 0n],
              [
                sym("let"),
                [
                  [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                  [sym("ab"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("ab"), sym("nsz")],
                  [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("ab")]
                ],
                [sym("set!"), sym("cur"), sym("nxt")]
              ]
            ]
          ],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_actor_detach",
      [[sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("portable"),
          [sym("if"), [sym("=="), sym("act"), 0n], [sym("ret")]],
          [
            sym("let*"),
            [
              [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]],
              [sym("lid"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("ap"), 0n], 4294967295n]],
              [sym("alp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_actor_lock"]]],
              [
                sym("slot"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [sym("+"), [sym("sym-addr"), "rt_actor_buckets"], [sym("shl"), [sym("and"), sym("lid"), 1023n], 3n]]
                ]
              ],
              [sym("mlp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("act"), 48n]]]
            ],
            [sym("while"), [sym("!="), [sym("xchg"), sym("i64"), sym("alp"), 0n, 1n], 0n], [sym("spin-hint")]],
            [
              sym("let"),
              [
                [sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("slot"), 0n]],
                [sym("prev"), sym("i64"), 0n]
              ],
              [
                sym("while"),
                [sym("!="), sym("cur"), 0n],
                [
                  sym("let"),
                  [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]],
                  [
                    sym("if"),
                    [sym("=="), sym("cur"), sym("act")],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym("=="), sym("prev"), 0n],
                        [sym("store-rel"), sym("i64"), sym("slot"), 0n, sym("nxt")],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("prev")], 8n, sym("nxt")]
                      ],
                      [sym("break")]
                    ]
                  ],
                  [sym("set!"), sym("prev"), sym("cur")],
                  [sym("set!"), sym("cur"), sym("nxt")]
                ]
              ]
            ],
            [sym("store-rel"), sym("i64"), sym("alp"), 0n, 0n],
            [sym("while"), [sym("!="), [sym("xchg"), sym("i64"), sym("mlp"), 0n, 1n], 0n], [sym("spin-hint")]],
            [sym("store-rel"), sym("i64"), sym("ap"), 40n, 0n],
            [sym("store-rel"), sym("i64"), sym("mlp"), 0n, 0n],
            [
              sym("let"),
              [[sym("stash"), sym("i64"), [sym("load"), sym("i64"), sym("ap"), 24n]]],
              [sym("store"), sym("i64"), sym("ap"), 24n, 0n],
              [sym("call-void"), "rt_lib_release_msgs", sym("stash")]
            ],
            [sym("call-void"), "rt_lib_release_msgs", [sym("xchg"), sym("i64"), sym("ap"), 16n, 1n]]
          ],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_actor_detach_nopar",
      [[sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret")]
    ]
  ];
}

/** Allocate, initialize, and destroy library thread contexts. */
// local
function xaAirRtPalLibThreadContexts(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_tc_free",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret")]],
      [
        sym("let"),
        [
          [
            sym("eb_tab"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n]
          ],
          [
            sym("eb_cap"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("eb_tab"), 0n], [sym(">"), sym("eb_cap"), 0n]],
          [
            sym("let"),
            [[sym("ei"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("ei"), sym("eb_cap")],
              [
                sym("let"),
                [
                  [
                    sym("est"),
                    sym("i64"),
                    [
                      sym("and"),
                      [
                        sym("load"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("eb_tab"), [sym("shl"), sym("ei"), 6n]]],
                        0n
                      ],
                      255n
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("est"), 1n], [sym("=="), sym("est"), 3n]],
                  [
                    sym("let"),
                    [[sym("_rc"), sym("i64"), [sym("call"), "rt_lib_eb_revoke_slot", sym("tc"), sym("ei"), 1n, 1n]]],
                    [sym("progn")]
                  ]
                ]
              ],
              [sym("set!"), sym("ei"), [sym("+"), sym("ei"), 1n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("_mu"),
                  sym("i64"),
                  [sym("call"), "rt_pal_munmap_raw", sym("eb_tab"), [sym("shl"), sym("eb_cap"), 6n]]
                ]
              ],
              [sym("progn")]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), sym("eb_tab"), 0n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728n]], 0n], 0n]
          ],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73752n]], 0n, 0n]
          ]
        ]
      ],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n], 0n],
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]], 0n], 0n]
        ],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]], 0n, 0n],
          [
            sym("let"),
            [[sym("hi"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("hi"), 62n],
              [
                sym("let"),
                [[sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("hi"), 4n]]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 0n, 7n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n, 0n]
              ],
              [sym("set!"), sym("hi"), [sym("+"), sym("hi"), 1n]]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70048n]], 0n], 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70048n]], 0n, 0n],
          [sym("call-void"), "rt_lib_err_active_add", -1n]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264n]], 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("act"), 0n],
            [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n], 0n]
          ],
          [sym("call-void"), "rt_lib_actor_detach", sym("act")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 264n]], 0n, 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("cur"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70064n]], 0n]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70064n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 74224n]], 0n, 0n],
        [
          sym("while"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("let"),
            [
              [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
              [sym("sz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("sz"), 1n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n, 0n]
              ],
              [
                sym("if"),
                [sym("u>="), sym("sz"), 4096n],
                [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("sz")]
              ]
            ],
            [sym("set!"), sym("cur"), sym("nxt")]
          ]
        ]
      ],
      [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("tc"), 1n],
      [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("tc"), 1n],
      [
        sym("call-void"),
        "rt_lib_free_scratch",
        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69640n]], 0n]
      ],
      [
        sym("let"),
        [
          [
            sym("rb"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 120n]], 0n]
          ],
          [
            sym("rcap"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 136n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("rb"), 0n], [sym(">"), sym("rcap"), 0n]],
          [sym("call-void"), "rt_pal_munmap_raw", sym("rb"), [sym("shl"), sym("rcap"), 3n]]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("os"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 40n]], 0n]
          ],
          [
            sym("oe"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 48n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
          [sym("call-void"), "rt_pal_munmap_raw", sym("os"), [sym("-"), sym("oe"), sym("os")]]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("as"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 64n]], 0n]
          ],
          [
            sym("ae"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 72n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("as"), 0n], [sym("u>"), sym("ae"), sym("as")]],
          [sym("call-void"), "rt_pal_munmap_raw", sym("as"), [sym("-"), sym("ae"), sym("as")]]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("ns"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 16n]], 0n]
          ],
          [
            sym("ne"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 24n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("ns"), 0n], [sym("u>"), sym("ne"), sym("ns")]],
          [sym("call-void"), "rt_pal_munmap_raw", sym("ns"), [sym("-"), sym("ne"), sym("ns")]]
        ]
      ],
      [sym("call-void"), "rt_pal_munmap_raw", sym("tc"), 131072n]
    ],
    [
      sym("routine"),
      "rt_lib_tc_destroy",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("portable"),
          [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret")]],
          [sym("call-void"), "rt_lib_tc_free", sym("tc")],
          [sym("call-void"), "rt_lib_lock_acquire"],
          [
            sym("let*"),
            [
              [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]]],
              [sym("c"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 0n]]
            ],
            [
              sym("if"),
              [sym(">"), sym("c"), 0n],
              [sym("store"), sym("i64"), sym("cp"), 0n, [sym("-"), sym("c"), 1n]]
            ]
          ],
          [sym("call-void"), "rt_lib_lock_release"]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_alloc_tc_raw",
      [[sym("non_main"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("slim"), sym("i64"), [sym("call"), "rt_pal_stack_limit_raw"]]],
        [sym("if"), [sym("=="), sym("slim"), -1n], [sym("ret"), 0n]],
        [
          sym("let"),
          [[sym("tc"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 131072n]]],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("tc"), 0n], [sym("u>"), sym("tc"), -4096n]],
            [sym("ret"), 0n]
          ],
          [
            sym("let"),
            [[sym("nur"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 4194304n]]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("nur"), 0n], [sym("u>"), sym("nur"), -4096n]],
              [sym("progn"), [sym("call-void"), "rt_pal_munmap_raw", sym("tc"), 131072n], [sym("ret"), 0n]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 0n, sym("tc")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 16n]], 0n, sym("nur")],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 24n]],
              0n,
              [sym("+"), sym("nur"), 4194304n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 32n]], 0n, 4194304n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 80n]], 0n, 4194304n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 272n]], 0n, sym("non_main")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n, 3n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 504n]], 0n, sym("slim")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70016n]], 0n, sym("nur")],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("tc"), 70024n]],
              0n,
              [sym("+"), sym("nur"), 4194304n]
            ],
            [sym("ret"), sym("tc")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_init_main_tc",
      [[sym("argc"), sym("i64")], [sym("argv"), sym("i64")], [sym("nursery_bytes"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("nur"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", sym("nursery_bytes")]]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("nur"), 0n], [sym("u>"), sym("nur"), -4096n]],
          [sym("call-void"), "rt_pal_exit", 1n]
        ],
        [
          sym("store-rel"),
          sym("i64"),
          [sym("i64->ptr"), [sym("sym-addr"), "rt_semi_size"]],
          0n,
          sym("nursery_bytes")
        ],
        [
          sym("let"),
          [[sym("end"), sym("i64"), [sym("+"), sym("nur"), sym("nursery_bytes")]]],
          [sym("tc-store"), sym("nursery-start"), sym("nur")],
          [sym("tc-store"), sym("nursery-end"), sym("end")],
          [sym("tc-store"), sym("nursery-size"), sym("nursery_bytes")],
          [sym("tc-store"), sym("semi-size"), sym("nursery_bytes")],
          [sym("tc-store"), sym("ffi-saved-hp"), sym("nur")],
          [sym("tc-store"), sym("ffi-saved-hl"), sym("end")],
          [sym("hp-set"), sym("nur")],
          [sym("hl-set"), sym("end")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argc"]], 0n, sym("argc")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_cli_argv"]], 0n, sym("argv")],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]],
          0n,
          -7046029254386353131n
        ],
        [
          sym("let"),
          [[sym("tab"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 135168n]]],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("tab"), 0n], [sym("u>"), sym("tab"), -4096n]],
            [sym("call-void"), "rt_pal_exit", 1n]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n, sym("tab")]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]],
          0n,
          [sym("+"), [sym("sym-addr"), "rt_str_empty"], 2n]
        ],
        [
          sym("let"),
          [
            [
              sym("tv"),
              sym("val"),
              [
                sym("call"),
                "rt_intern_buf",
                [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_sym_t"]], 2n], 16n],
                1n
              ]
            ]
          ],
          [sym("store"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n, sym("tv")]
        ],
        [sym("tc-store"), sym("ffi-saved-hp"), [sym("hp-get")]],
        [sym("tc-store"), sym("ffi-saved-hl"), [sym("hl-get")]],
        [sym("tc-store"), sym("ffi-tramp-prev"), 1n]
      ]
    ]
  ];
}

/** Initialize shared globals and roll back partial library initialization. */
// local
function xaAirRtPalLibInitAndRollback(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_init_globals_on_tc",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("sym-addr"), "rt_hash_seed"]],
        0n,
        -7046029254386353131n
      ],
      [
        sym("let"),
        [[sym("tab"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 135168n]]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("tab"), 0n], [sym("u>"), sym("tab"), -4096n]],
          [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret")]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n, sym("tab")]
      ],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("sym-addr"), "rt_val_empty_str"]],
        0n,
        [sym("+"), [sym("sym-addr"), "rt_str_empty"], 2n]
      ],
      [
        sym("let"),
        [
          [
            sym("tv"),
            sym("val"),
            [
              sym("call"),
              "rt_intern_buf",
              [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_sym_t"]], 2n], 16n],
              1n
            ]
          ]
        ],
        [sym("store"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n, sym("tv")]
      ],
      [sym("call-void"), "xa_init_program"],
      [sym("call-void"), "rt_freeze_const_globals"]
    ],
    [
      sym("routine"),
      "rt_lib_release_globals",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("portable"),
          [
            sym("let"),
            [
              [
                sym("sb"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("sb"), 0n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_sym_buckets"]], 0n, 0n],
                [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), 135168n]
              ]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ffi_state_root"]], 0n, 7n],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n, 0n],
          [sym("call-void"), "rt_lib_free_orphans_raw"],
          [sym("call-void"), "rt_lib_free_perm_slabs"],
          [
            sym("let"),
            [[sym("_dr"), sym("i64"), [sym("call"), "rt_w1s_slab_pool_op", 2n, 0n, 0n]]],
            [sym("call-void"), "rt_pal_futex_table_destroy"]
          ],
          [sym("ret")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_init_rollback",
      [[sym("itc"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), -1n]],
        [sym("acr-lib"), [sym("tailcall"), "rt_acr_lib_init_rollback", sym("itc")]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("src"), sym("i64"), [sym("call"), "rt_lib_stop_threads"]]],
            [sym("if"), [sym("!="), sym("itc"), 0n], [sym("call-void"), "rt_lib_tc_free", sym("itc")]],
            [sym("if"), [sym("!="), sym("src"), 0n], [sym("ret"), -3n]],
            [sym("call-void"), "rt_lib_release_globals"],
            [sym("ret"), -1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_do_init",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), -1n]],
        [
          sym("portable"),
          [sym("call-void"), "rt_pal_init_fsgsbase"],
          [
            sym("let"),
            [[sym("frc"), sym("i64"), [sym("call"), "rt_pal_futex_table_init"]]],
            [
              sym("if"),
              [sym("!="), sym("frc"), 0n],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_lib_set_init_err",
                  [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2n], 16n]
                ],
                [sym("ret"), -1n]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("itc"), sym("i64"), [sym("call"), "rt_lib_alloc_tc_raw", 1n]]],
            [
              sym("if"),
              [sym("=="), sym("itc"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_pal_futex_table_destroy"],
                [
                  sym("call-void"),
                  "rt_lib_set_init_err",
                  [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2n], 16n]
                ],
                [sym("ret"), -4n]
              ]
            ],
            [
              sym("let"),
              [[sym("irc"), sym("i64"), [sym("call"), "rt_lib_run_init_on_tc", sym("itc")]]],
              [
                sym("if"),
                [sym("!="), sym("irc"), 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [
                      sym("!="),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("itc"), 65536n]], 0n]
                      ],
                      0n
                    ],
                    [sym("call-void"), "rt_lib_set_init_err", [sym("+"), sym("itc"), 65536n]],
                    [
                      sym("call-void"),
                      "rt_lib_set_init_err",
                      [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2n], 16n]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("rb"), sym("i64"), [sym("call"), "rt_lib_init_rollback", sym("itc")]],
                      [sym("eb"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("=="), sym("rb"), -1n],
                        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("eb")], 0n], 8534075464491299923n],
                        [
                          sym("=="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("eb")], 8n]],
                          1818653285n
                        ]
                      ],
                      [sym("ret"), -4n]
                    ],
                    [sym("ret"), sym("rb")]
                  ]
                ]
              ]
            ],
            [sym("call-void"), "rt_lib_tc_free", sym("itc")]
          ],
          [
            sym("let"),
            [
              [
                sym("krc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [
                      sym("call-ext-raw"),
                      "pthread_key_create",
                      0n,
                      [sym("sym-addr"), "rt_lib_tc_key"],
                      [sym("sym-addr"), "rt_lib_tc_destroy"]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("krc"), 0n],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_lib_set_init_err",
                  [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_fail"]], 2n], 16n]
                ],
                [sym("ret"), [sym("call"), "rt_lib_init_rollback", 0n]]
              ]
            ]
          ],
          [sym("ret"), 0n]
        ]
      ]
    ]
  ];
}

/** Serialize initialization and attach caller threads to the library runtime. */
// local
function xaAirRtPalLibInitAndAttach(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_ensure_init",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), -1n]],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("spins"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [sym("call-void"), "rt_lib_lock_acquire"],
              [
                sym("let"),
                [
                  [
                    sym("st"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("st"), 1n],
                  [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("st"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_owner"]],
                      0n,
                      [sym("call-ext-raw"), "pthread_self", 0n]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, 2n],
                    [sym("call-void"), "rt_lib_lock_release"],
                    [
                      sym("let"),
                      [[sym("rc"), sym("i64"), [sym("call"), "rt_lib_do_init"]]],
                      [sym("call-void"), "rt_lib_lock_acquire"],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_owner"]], 0n, 0n],
                      [
                        sym("if"),
                        [sym("=="), sym("rc"), 0n],
                        [
                          sym("progn"),
                          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_const_frozen"]], 0n, 1n],
                          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_multicore_active"]], 0n, 1n],
                          [
                            sym("store"),
                            sym("i8"),
                            [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_errbuf"]],
                            0n,
                            [sym("trunc"), sym("i8"), 0n]
                          ],
                          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, 1n]
                        ],
                        [
                          sym("store-rel"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]],
                          0n,
                          [sym("if"), [sym("=="), sym("rc"), -4n], 0n, sym("rc")]
                        ]
                      ],
                      [sym("call-void"), "rt_lib_lock_release"],
                      [sym("ret"), [sym("if"), [sym("=="), sym("rc"), 0n], 0n, -1n]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("st"), 2n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [
                        sym("=="),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_owner"]], 0n],
                        [sym("call-ext-raw"), "pthread_self", 0n]
                      ],
                      [
                        sym("progn"),
                        [
                          sym("call-void"),
                          "rt_lib_set_init_err",
                          [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_init_reent"]], 2n], 16n]
                        ],
                        [sym("call-void"), "rt_lib_lock_release"],
                        [sym("ret"), -1n]
                      ]
                    ],
                    [sym("call-void"), "rt_lib_lock_release"],
                    [
                      sym("if"),
                      [sym("<"), sym("spins"), 64n],
                      [sym("spin-hint")],
                      [sym("call-void"), "rt_pal_sched_yield_raw"]
                    ],
                    [sym("set!"), sym("spins"), [sym("+"), sym("spins"), 1n]],
                    [sym("continue")]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("st"), -2n], [sym("=="), sym("st"), 3n]],
                  [
                    sym("call-void"),
                    "rt_lib_set_init_err",
                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_shutdown_msg"]], 2n], 16n]
                  ]
                ],
                [sym("call-void"), "rt_lib_lock_release"],
                [sym("ret"), -1n]
              ]
            ],
            [sym("ret"), -1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_init",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("tailcall"), "rt_lib_ensure_init"]
    ],
    [
      sym("routine"),
      "rt_lib_attach_tc_slow",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [sym("if"), [sym("!="), [sym("call"), "rt_lib_ensure_init"], 0n], [sym("ret"), 0n]],
          [sym("call-void"), "rt_lib_lock_acquire"],
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
              1n
            ],
            [
              sym("progn"),
              [
                sym("call-void"),
                "rt_lib_set_init_err",
                [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_stopping_msg"]], 2n], 16n]
              ],
              [sym("call-void"), "rt_lib_lock_release"],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("let*"),
            [
              [
                sym("key"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
              ],
              [sym("tc0"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0n, sym("key")]]
            ],
            [
              sym("if"),
              [sym("!="), sym("tc0"), 0n],
              [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), sym("tc0")]]
            ],
            [
              sym("let"),
              [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_alloc_tc_raw", 1n]]],
              [
                sym("if"),
                [sym("=="), sym("tc"), 0n],
                [
                  sym("progn"),
                  [
                    sym("call-void"),
                    "rt_lib_set_init_err",
                    [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_attach_fail"]], 2n], 16n]
                  ],
                  [sym("call-void"), "rt_lib_lock_release"],
                  [sym("ret"), 0n]
                ]
              ],
              [
                sym("let"),
                [
                  [
                    sym("src"),
                    sym("i64"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_setspecific", 0n, sym("key"), sym("tc")]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("src"), 0n],
                  [
                    sym("progn"),
                    [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                    [
                      sym("call-void"),
                      "rt_lib_set_init_err",
                      [sym("+"), [sym("-"), [sym("val->i64"), [sym("data"), "rt_d_lib_attach_fail"]], 2n], 16n]
                    ],
                    [sym("call-void"), "rt_lib_lock_release"],
                    [sym("ret"), 0n]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]]]],
                [sym("store"), sym("i64"), sym("cp"), 0n, [sym("+"), [sym("load"), sym("i64"), sym("cp"), 0n], 1n]]
              ],
              [sym("call-void"), "rt_lib_lock_release"],
              [sym("ret"), sym("tc")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_attach_tc",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [
            sym("if"),
            [
              sym("=="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
              1n
            ],
            [
              sym("let*"),
              [
                [
                  sym("key"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
                ],
                [sym("tc"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0n, sym("key")]]
              ],
              [sym("if"), [sym("!="), sym("tc"), 0n], [sym("ret"), sym("tc")]]
            ]
          ],
          [sym("tailcall"), "rt_lib_attach_tc_slow"]
        ]
      ]
    ]
  ];
}

/** Detach thread contexts and maintain thread stop bookkeeping. */
// local
function xaAirRtPalLibDetachAndStopCheck(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_thread_detach",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [sym("call-void"), "rt_lib_lock_acquire"],
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
              1n
            ],
            [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0n]]
          ],
          [
            sym("let*"),
            [
              [
                sym("key"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
              ],
              [sym("tc"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0n, sym("key")]]
            ],
            [
              sym("if"),
              [sym("=="), sym("tc"), 0n],
              [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040n]], 0n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072n]], 0n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]], 0n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73752n]], 0n], 0n]
              ],
              [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1n]]
            ],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pthread_setspecific", 0n, sym("key"), 0n]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("rc"), 0n],
                [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1n]]
              ]
            ],
            [sym("call-void"), "rt_lib_lock_release"],
            [sym("call-void"), "rt_lib_tc_free", sym("tc")],
            [sym("call-void"), "rt_lib_lock_acquire"],
            [
              sym("let*"),
              [
                [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]]],
                [sym("c"), sym("i64"), [sym("load"), sym("i64"), sym("cp"), 0n]]
              ],
              [
                sym("if"),
                [sym(">"), sym("c"), 0n],
                [sym("store"), sym("i64"), sym("cp"), 0n, [sym("-"), sym("c"), 1n]]
              ]
            ],
            [sym("call-void"), "rt_lib_lock_release"],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_sched_yield_raw",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("apple"), [sym("call-ext-raw-void"), "sched_yield", 0n]],
        [sym("portable"), [sym("sys-void"), sym("sched_yield")]]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_thr_key_set",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("linux"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072n]], 0n, 1n],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
              1n
            ],
            [
              sym("call-ext-raw-void"),
              "pthread_setspecific",
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n],
              sym("tc")
            ]
          ],
          [sym("ret")]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_thr_key_clear",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("linux"),
          [
            sym("let"),
            [
              [
                sym("st"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("or"), [sym("=="), sym("st"), 1n], [sym("=="), sym("st"), 3n]],
              [
                sym("let"),
                [
                  [
                    sym("key"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("call-ext-raw"), "pthread_getspecific", 0n, sym("key")], sym("tc")],
                  [sym("call-ext-raw-void"), "pthread_setspecific", 0n, sym("key"), 0n]
                ]
              ]
            ]
          ],
          [sym("ret")]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_stop_check",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("linux"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n],
              0n
            ],
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_lib_stopping_msg"]]
          ],
          [sym("ret")]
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
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_lib_stopping_msg"]]
          ],
          [sym("ret")]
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
            [sym("call-void"), "rt_fatal_str", [sym("data"), "rt_d_lib_stopping_msg"]]
          ],
          [sym("ret")]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ]
  ];
}

/** Wake actors and evict pending handshakes during shutdown. */
// local
function xaAirRtPalLibWakeAndEvict(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_wake_actors",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("linux"),
          [
            sym("let"),
            [
              [sym("alp"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
              [sym("bkts"), sym("i64"), [sym("sym-addr"), "rt_actor_buckets"]],
              [sym("b"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0n, 1n], 0n],
              [sym("spin-hint")]
            ],
            [
              sym("while"),
              [sym("<"), sym("b"), 1024n],
              [
                sym("let"),
                [
                  [
                    sym("cur"),
                    sym("i64"),
                    [
                      sym("load-acq"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("bkts"), [sym("shl"), sym("b"), 3n]]],
                      0n
                    ]
                  ]
                ],
                [
                  sym("while"),
                  [sym("!="), sym("cur"), 0n],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n, 2n],
                  [sym("sys-void"), sym("futex"), [sym("+"), sym("cur"), 32n], 129n, 2147483647n, 0n, 0n, 0n],
                  [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
                ]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0n, 0n]
          ],
          [sym("ret")]
        ],
        [
          sym("android"),
          [
            sym("let"),
            [
              [sym("alp"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
              [sym("bkts"), sym("i64"), [sym("sym-addr"), "rt_actor_buckets"]],
              [sym("b"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0n, 1n], 0n],
              [sym("spin-hint")]
            ],
            [
              sym("while"),
              [sym("<"), sym("b"), 1024n],
              [
                sym("let"),
                [
                  [
                    sym("cur"),
                    sym("i64"),
                    [
                      sym("load-acq"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("bkts"), [sym("shl"), sym("b"), 3n]]],
                      0n
                    ]
                  ]
                ],
                [
                  sym("while"),
                  [sym("!="), sym("cur"), 0n],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n, 2n],
                  [sym("sys-void"), sym("futex"), [sym("+"), sym("cur"), 32n], 129n, 2147483647n, 0n, 0n, 0n],
                  [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
                ]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0n, 0n]
          ],
          [sym("ret")]
        ],
        [
          sym("apple"),
          [
            sym("let"),
            [
              [sym("alp"), sym("i64"), [sym("sym-addr"), "rt_actor_lock"]],
              [sym("bkts"), sym("i64"), [sym("sym-addr"), "rt_actor_buckets"]],
              [sym("b"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0n, 1n], 0n],
              [sym("spin-hint")]
            ],
            [
              sym("while"),
              [sym("<"), sym("b"), 1024n],
              [
                sym("let"),
                [
                  [
                    sym("cur"),
                    sym("i64"),
                    [
                      sym("load-acq"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("bkts"), [sym("shl"), sym("b"), 3n]]],
                      0n
                    ]
                  ]
                ],
                [
                  sym("while"),
                  [sym("!="), sym("cur"), 0n],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n, 2n],
                  [sym("call-void"), "rt_pal_futex_wake", [sym("+"), sym("cur"), 32n], 2147483647n],
                  [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]]
                ]
              ],
              [sym("set!"), sym("b"), [sym("+"), sym("b"), 1n]]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("alp")], 0n, 0n]
          ],
          [sym("ret")]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_evict_handshakes",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("linux"),
          [
            sym("let"),
            [
              [sym("slots"), sym("i64"), [sym("sym-addr"), "rt_hs_slots"]],
              [sym("e_bit"), sym("i64"), [sym("shl"), 1n, 40n]],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), 32n],
              [
                sym("let*"),
                [
                  [sym("sp"), sym("i64"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3n]]],
                  [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("cur"), 0n], [sym("u<"), sym("cur"), sym("e_bit")]],
                  [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [
                      sym("cas"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("sp")],
                      0n,
                      sym("cur"),
                      [sym("or"), sym("cur"), sym("e_bit")]
                    ],
                    [
                      sym("if"),
                      sym("ok"),
                      [
                        sym("progn"),
                        [sym("sys-void"), sym("shutdown"), [sym("-"), sym("cur"), 1n], 2n],
                        [
                          sym("store-rel"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("sp")],
                          0n,
                          [sym("or"), sym("cur"), [sym("shl"), 1n, 41n]]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret")]
        ],
        [
          sym("android"),
          [
            sym("let"),
            [
              [sym("slots"), sym("i64"), [sym("sym-addr"), "rt_hs_slots"]],
              [sym("e_bit"), sym("i64"), [sym("shl"), 1n, 40n]],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), 32n],
              [
                sym("let*"),
                [
                  [sym("sp"), sym("i64"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3n]]],
                  [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("cur"), 0n], [sym("u<"), sym("cur"), sym("e_bit")]],
                  [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [
                      sym("cas"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("sp")],
                      0n,
                      sym("cur"),
                      [sym("or"), sym("cur"), sym("e_bit")]
                    ],
                    [
                      sym("if"),
                      sym("ok"),
                      [
                        sym("progn"),
                        [sym("sys-void"), sym("shutdown"), [sym("-"), sym("cur"), 1n], 2n],
                        [
                          sym("store-rel"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("sp")],
                          0n,
                          [sym("or"), sym("cur"), [sym("shl"), 1n, 41n]]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret")]
        ],
        [
          sym("apple"),
          [
            sym("let"),
            [
              [sym("slots"), sym("i64"), [sym("sym-addr"), "rt_hs_slots"]],
              [sym("e_bit"), sym("i64"), [sym("shl"), 1n, 40n]],
              [sym("i"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("i"), 32n],
              [
                sym("let*"),
                [
                  [sym("sp"), sym("i64"), [sym("+"), sym("slots"), [sym("shl"), sym("i"), 3n]]],
                  [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n]]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("cur"), 0n], [sym("u<"), sym("cur"), sym("e_bit")]],
                  [
                    sym("let-mv"),
                    [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                    [
                      sym("cas"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("sp")],
                      0n,
                      sym("cur"),
                      [sym("or"), sym("cur"), sym("e_bit")]
                    ],
                    [
                      sym("if"),
                      sym("ok"),
                      [
                        sym("progn"),
                        [sym("sys-void"), sym("shutdown"), [sym("-"), sym("cur"), 1n], 2n],
                        [
                          sym("store-rel"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("sp")],
                          0n,
                          [sym("or"), sym("cur"), [sym("shl"), 1n, 41n]]
                        ]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ]
          ],
          [sym("ret")]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ]
  ];
}

/** Reap actors and release message slab and transfer block storage. */
// local
function xaAirRtPalLibReapAndFree(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_reap_all",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("linux"),
          [
            sym("let"),
            [
              [sym("lk"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_lock"]]],
              [sym("hd"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_head"]]]
            ],
            [sym("while"), [sym("!="), [sym("xchg"), sym("i64"), sym("lk"), 0n, 1n], 0n], [sym("spin-hint")]],
            [
              sym("let"),
              [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("hd"), 0n]]],
              [sym("store"), sym("i64"), sym("hd"), 0n, 0n],
              [sym("store-rel"), sym("i64"), sym("lk"), 0n, 0n],
              [
                sym("while"),
                [sym("!="), sym("cur"), 0n],
                [
                  sym("let"),
                  [
                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n]],
                    [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                    [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
                    [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]],
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
                  ],
                  [sym("call-void"), "rt_pal_thread_join", sym("h")],
                  [sym("if"), [sym("!="), sym("tc"), 0n], [sym("call-void"), "rt_lib_tc_free", sym("tc")]],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("sb"), 0n], [sym(">"), sym("ssz"), 0n]],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), sym("ssz")]
                  ],
                  [sym("set!"), sym("cur"), sym("nxt")]
                ]
              ]
            ]
          ],
          [sym("ret")]
        ],
        [
          sym("apple"),
          [
            sym("let"),
            [
              [sym("lk"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_lock"]]],
              [sym("hd"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_head"]]]
            ],
            [sym("while"), [sym("!="), [sym("xchg"), sym("i64"), sym("lk"), 0n, 1n], 0n], [sym("spin-hint")]],
            [
              sym("let"),
              [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("hd"), 0n]]],
              [sym("store"), sym("i64"), sym("hd"), 0n, 0n],
              [sym("store-rel"), sym("i64"), sym("lk"), 0n, 0n],
              [
                sym("while"),
                [sym("!="), sym("cur"), 0n],
                [
                  sym("let"),
                  [
                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n]],
                    [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                    [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
                    [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]],
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
                  ],
                  [sym("call-void"), "rt_pal_thread_join", sym("h")],
                  [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("h"), 0n], [sym("!="), sym("tc"), 0n]],
                    [
                      sym("while"),
                      [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 192n]], 0n], 0n],
                      [sym("call-void"), "rt_pal_sched_yield_raw"]
                    ]
                  ],
                  [sym("if"), [sym("!="), sym("tc"), 0n], [sym("call-void"), "rt_lib_tc_free", sym("tc")]],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("sb"), 0n], [sym(">"), sym("ssz"), 0n]],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), sym("ssz")]
                  ],
                  [sym("set!"), sym("cur"), sym("nxt")]
                ]
              ]
            ]
          ],
          [sym("ret")]
        ],
        [
          sym("android"),
          [
            sym("let"),
            [
              [sym("lk"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_lock"]]],
              [sym("hd"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "rt_dead_thr_head"]]]
            ],
            [sym("while"), [sym("!="), [sym("xchg"), sym("i64"), sym("lk"), 0n, 1n], 0n], [sym("spin-hint")]],
            [
              sym("let"),
              [[sym("cur"), sym("i64"), [sym("load"), sym("i64"), sym("hd"), 0n]]],
              [sym("store"), sym("i64"), sym("hd"), 0n, 0n],
              [sym("store-rel"), sym("i64"), sym("lk"), 0n, 0n],
              [
                sym("while"),
                [sym("!="), sym("cur"), 0n],
                [
                  sym("let"),
                  [
                    [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 32n]],
                    [sym("sb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                    [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n]],
                    [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n]],
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 24n]]
                  ],
                  [sym("call-void"), "rt_pal_thread_join", sym("h")],
                  [
                    sym("if"),
                    [sym("and"), [sym(">="), sym("h"), 0n], [sym("!="), sym("tc"), 0n]],
                    [
                      sym("while"),
                      [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 192n]], 0n], 0n],
                      [sym("call-void"), "rt_pal_sched_yield_raw"]
                    ]
                  ],
                  [sym("if"), [sym("!="), sym("tc"), 0n], [sym("call-void"), "rt_lib_tc_free", sym("tc")]],
                  [
                    sym("if"),
                    [sym("and"), [sym("!="), sym("sb"), 0n], [sym(">"), sym("ssz"), 0n]],
                    [sym("call-void"), "rt_pal_munmap_raw", sym("sb"), sym("ssz")]
                  ],
                  [sym("set!"), sym("cur"), sym("nxt")]
                ]
              ]
            ]
          ],
          [sym("ret")]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_free_msg_slabs",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [sym("hd"), sym("i64"), [sym("sym-addr"), "rt_msg_slab_head"]],
          [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
          [sym("cur"), sym("i64"), 0n]
        ],
        [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_msg_slab_cnt"]], 0n, 0n],
        [
          sym("while"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("let"),
            [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
            [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("nsz")],
            [sym("set!"), sym("cur"), sym("nxt")]
          ]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_free_xf_blks",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("cls"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("cls"), 5n],
          [
            sym("let*"),
            [
              [
                sym("hd"),
                sym("i64"),
                [sym("+"), [sym("sym-addr"), "rt_xf_blk_head"], [sym("shl"), sym("cls"), 3n]]
              ],
              [sym("bytes"), sym("i64"), [sym("shl"), 65536n, [sym("shl"), sym("cls"), 1n]]],
              [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n, 0n],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "rt_xf_blk_cnt"], [sym("shl"), sym("cls"), 3n]]],
              0n,
              0n
            ],
            [
              sym("while"),
              [sym("!="), sym("cur"), 0n],
              [
                sym("let"),
                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
                [sym("call-void"), "rt_pal_munmap_raw", sym("cur"), sym("bytes")],
                [sym("set!"), sym("cur"), sym("nxt")]
              ]
            ]
          ],
          [sym("set!"), sym("cls"), [sym("+"), sym("cls"), 1n]]
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/** Stop and drain library pool workers before teardown. */
// local
function xaAirRtPalLibStopPool(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_stop_pool",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret")]],
        [
          sym("linux"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n],
              0n
            ],
            [
              sym("let"),
              [
                [
                  sym("nw"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n]
                ],
                [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_lib_pool_thr"]],
                [sym("i"), sym("i64"), 0n]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n, 1n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0n, 1n],
              [
                sym("sys-void"),
                sym("futex"),
                [sym("sym-addr"), "rt_pool_wake_seq"],
                129n,
                2147483647n,
                0n,
                0n,
                0n
              ],
              [sym("if"), [sym(">"), sym("nw"), 8n], [sym("set!"), sym("nw"), 8n]],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("nw")],
                [
                  sym("let*"),
                  [
                    [sym("ep"), sym("i64"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4n]]],
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n]],
                    [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("h"), 0n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_pal_thread_join", sym("h")],
                      [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                      [sym("call-void"), "rt_pal_munmap_raw", [sym("-"), sym("tc"), 2097152n], 2097152n]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n, 0n]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n, 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n, 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n, 0n]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("sc"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0n]
              ]
            ],
            [sym("call-void"), "rt_lib_free_scratch", sym("sc")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0n, 0n]
          ],
          [sym("call-void"), "rt_lib_free_msg_slabs"],
          [sym("call-void"), "rt_lib_free_xf_blks"],
          [sym("ret")]
        ],
        [
          sym("apple"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n],
              0n
            ],
            [
              sym("let"),
              [
                [
                  sym("nw"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n]
                ],
                [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_lib_pool_thr"]],
                [sym("i"), sym("i64"), 0n]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n, 1n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0n, 1n],
              [sym("call-void"), "rt_pal_futex_wake", [sym("sym-addr"), "rt_pool_wake_seq"], 2147483647n],
              [sym("if"), [sym(">"), sym("nw"), 8n], [sym("set!"), sym("nw"), 8n]],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("nw")],
                [
                  sym("let*"),
                  [
                    [sym("ep"), sym("i64"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4n]]],
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n]],
                    [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("h"), 0n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_pal_thread_join", sym("h")],
                      [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                      [sym("call-void"), "rt_pal_munmap_raw", [sym("-"), sym("tc"), 2097152n], 2097152n]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n, 0n]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n, 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n, 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n, 0n]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("sc"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0n]
              ]
            ],
            [sym("call-void"), "rt_lib_free_scratch", sym("sc")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0n, 0n]
          ],
          [sym("call-void"), "rt_lib_free_msg_slabs"],
          [sym("call-void"), "rt_lib_free_xf_blks"],
          [sym("ret")]
        ],
        [
          sym("android"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n],
              0n
            ],
            [
              sym("let"),
              [
                [
                  sym("nw"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n]
                ],
                [sym("tab"), sym("i64"), [sym("sym-addr"), "rt_lib_pool_thr"]],
                [sym("i"), sym("i64"), 0n]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n, 1n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_wake_seq"]], 0n, 1n],
              [
                sym("sys-void"),
                sym("futex"),
                [sym("sym-addr"), "rt_pool_wake_seq"],
                129n,
                2147483647n,
                0n,
                0n,
                0n
              ],
              [sym("if"), [sym(">"), sym("nw"), 8n], [sym("set!"), sym("nw"), 8n]],
              [
                sym("while"),
                [sym("<"), sym("i"), sym("nw")],
                [
                  sym("let*"),
                  [
                    [sym("ep"), sym("i64"), [sym("+"), sym("tab"), [sym("shl"), sym("i"), 4n]]],
                    [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n]],
                    [sym("tc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("h"), 0n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_pal_thread_join", sym("h")],
                      [sym("call-void"), "rt_lib_tc_free", sym("tc")],
                      [sym("call-void"), "rt_pal_munmap_raw", [sym("-"), sym("tc"), 2097152n], 2097152n]
                    ]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 0n, 0n],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ep")], 8n, 0n]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_nworkers"]], 0n, 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n, 0n],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_stop"]], 0n, 0n]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("sc"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0n]
              ]
            ],
            [sym("call-void"), "rt_lib_free_scratch", sym("sc")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_l0_scratch"]], 0n, 0n]
          ],
          [sym("call-void"), "rt_lib_free_msg_slabs"],
          [sym("call-void"), "rt_lib_free_xf_blks"],
          [sym("ret")]
        ],
        [sym("portable"), [sym("ret")]]
      ]
    ]
  ];
}

/** Stop and join library actor threads before teardown. */
// local
function xaAirRtPalLibStopThreads(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_stop_threads",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [
          sym("linux"),
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n, 1n],
          [sym("call-void"), "rt_lib_wake_actors"],
          [
            sym("let"),
            [
              [
                sym("lfd"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n]
              ]
            ],
            [sym("if"), [sym(">="), sym("lfd"), 0n], [sym("sys-void"), sym("shutdown"), sym("lfd"), 2n]]
          ],
          [sym("call-void"), "rt_lib_evict_handshakes"],
          [
            sym("let"),
            [[sym("waited"), sym("i64"), 0n], [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 1000000n],
            [
              sym("while"),
              [
                sym("!="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n],
                0n
              ],
              [
                sym("if"),
                [sym(">="), sym("waited"), 5000n],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n, 0n],
                  [sym("ret"), -1n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("waited"), 63n], 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_lib_wake_actors"],
                  [sym("call-void"), "rt_lib_evict_handshakes"]
                ]
              ],
              [sym("sys-void"), sym("nanosleep"), sym("ts"), 0n],
              [sym("set!"), sym("waited"), [sym("+"), sym("waited"), 1n]]
            ]
          ],
          [sym("call-void"), "rt_lib_reap_all"],
          [
            sym("let"),
            [
              [
                sym("lfd2"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("lfd2"), 0n],
              [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n, -1n],
                [sym("sys-void"), sym("close"), sym("lfd2")]
              ]
            ]
          ],
          [sym("call-void"), "rt_lib_stop_pool"],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n, 0n],
          [sym("ret"), 0n]
        ],
        [
          sym("apple"),
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n, 1n],
          [sym("call-void"), "rt_lib_wake_actors"],
          [
            sym("let"),
            [
              [
                sym("lfd"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n]
              ]
            ],
            [sym("if"), [sym(">="), sym("lfd"), 0n], [sym("sys-void"), sym("shutdown"), sym("lfd"), 2n]]
          ],
          [sym("call-void"), "rt_lib_evict_handshakes"],
          [
            sym("let"),
            [[sym("waited"), sym("i64"), 0n], [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 1000000n],
            [
              sym("while"),
              [
                sym("!="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n],
                0n
              ],
              [
                sym("if"),
                [sym(">="), sym("waited"), 5000n],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n, 0n],
                  [sym("ret"), -1n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("waited"), 63n], 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_lib_wake_actors"],
                  [sym("call-void"), "rt_lib_evict_handshakes"]
                ]
              ],
              [sym("sys-void"), sym("nanosleep"), sym("ts"), 0n],
              [sym("set!"), sym("waited"), [sym("+"), sym("waited"), 1n]]
            ]
          ],
          [sym("call-void"), "rt_lib_reap_all"],
          [
            sym("let"),
            [
              [
                sym("lfd2"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("lfd2"), 0n],
              [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n, -1n],
                [sym("sys-void"), sym("close"), sym("lfd2")]
              ]
            ]
          ],
          [sym("call-void"), "rt_lib_stop_pool"],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n, 0n],
          [sym("ret"), 0n]
        ],
        [
          sym("android"),
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n, 1n],
          [sym("call-void"), "rt_lib_wake_actors"],
          [
            sym("let"),
            [
              [
                sym("lfd"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n]
              ]
            ],
            [sym("if"), [sym(">="), sym("lfd"), 0n], [sym("sys-void"), sym("shutdown"), sym("lfd"), 2n]]
          ],
          [sym("call-void"), "rt_lib_evict_handshakes"],
          [
            sym("let"),
            [[sym("waited"), sym("i64"), 0n], [sym("ts"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ts")], 8n, 1000000n],
            [
              sym("while"),
              [
                sym("!="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n],
                0n
              ],
              [
                sym("if"),
                [sym(">="), sym("waited"), 5000n],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n, 0n],
                  [sym("ret"), -1n]
                ]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("waited"), 63n], 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_lib_wake_actors"],
                  [sym("call-void"), "rt_lib_evict_handshakes"]
                ]
              ],
              [sym("sys-void"), sym("nanosleep"), sym("ts"), 0n],
              [sym("set!"), sym("waited"), [sym("+"), sym("waited"), 1n]]
            ]
          ],
          [sym("call-void"), "rt_lib_reap_all"],
          [
            sym("let"),
            [
              [
                sym("lfd2"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym(">="), sym("lfd2"), 0n],
              [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_listen_fd"]], 0n, -1n],
                [sym("sys-void"), sym("close"), sym("lfd2")]
              ]
            ]
          ],
          [sym("call-void"), "rt_lib_stop_pool"],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_stopping"]], 0n, 0n],
          [sym("ret"), 0n]
        ],
        [sym("portable"), [sym("ret"), 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_stop_threads_nopar",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("ret"), 0n]
    ]
  ];
}

/** Finish library shutdown and retrieve the current error string. */
// local
function xaAirRtPalLibShutdownAndError(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_shutdown",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [sym("call-void"), "rt_lib_lock_acquire"],
          [
            sym("let"),
            [
              [
                sym("st"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("st"), -2n],
              [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), 0n]]
            ],
            [
              sym("if"),
              [sym("=="), sym("st"), 0n],
              [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -2n],
                [sym("call-void"), "rt_lib_lock_release"],
                [sym("ret"), 0n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("st"), -1n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [
                    sym("or"),
                    [
                      sym("!="),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_thr_live"]], 0n],
                      0n
                    ],
                    [
                      sym("!="),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_pool_inited"]], 0n],
                      0n
                    ]
                  ],
                  [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1n]]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -2n],
                [sym("call-void"), "rt_lib_lock_release"],
                [sym("ret"), 0n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("st"), -3n],
              [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, 4n],
                [sym("call-void"), "rt_lib_lock_release"],
                [
                  sym("let"),
                  [[sym("frc"), sym("i64"), [sym("call"), "rt_lib_stop_threads"]]],
                  [sym("call-void"), "rt_lib_lock_acquire"],
                  [
                    sym("if"),
                    [sym("!="), sym("frc"), 0n],
                    [
                      sym("progn"),
                      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -3n],
                      [sym("call-void"), "rt_lib_lock_release"],
                      [sym("ret"), -1n]
                    ]
                  ],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -2n],
                  [sym("call-void"), "rt_lib_release_globals"],
                  [sym("call-void"), "rt_lib_lock_release"],
                  [sym("ret"), 0n]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("st"), 1n],
              [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1n]]
            ],
            [
              sym("if"),
              [
                sym("!="),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]], 0n],
                0n
              ],
              [sym("progn"), [sym("call-void"), "rt_lib_lock_release"], [sym("ret"), -1n]]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, 3n],
            [sym("call-void"), "rt_lib_lock_release"]
          ],
          [
            sym("let"),
            [[sym("src"), sym("i64"), [sym("call"), "rt_lib_stop_threads"]]],
            [sym("call-void"), "rt_lib_lock_acquire"],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), sym("src"), 0n],
                [
                  sym("!="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_count"]], 0n],
                  0n
                ]
              ],
              [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, 1n],
                [sym("call-void"), "rt_lib_lock_release"],
                [sym("ret"), -1n]
              ]
            ]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n, -2n],
          [
            sym("let"),
            [
              [
                sym("key"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
              ]
            ],
            [sym("call-ext-raw-void"), "pthread_key_delete", 0n, sym("key")]
          ],
          [sym("call-void"), "rt_lib_eb_reclaim_private"],
          [sym("call-void"), "rt_lib_release_globals"],
          [sym("call-void"), "rt_lib_lock_release"],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_last_error",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [sym("call-void"), "rt_lib_lock_acquire"],
          [
            sym("let"),
            [
              [
                sym("st"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n]
              ],
              [sym("res"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("st"), 0n],
              [
                sym("let"),
                [[sym("eb0"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]]],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("eb0")], 0n]],
                    0n
                  ],
                  [sym("set!"), sym("res"), sym("eb0")]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("st"), 1n],
                [
                  sym("let"),
                  [[sym("eb"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]]],
                  [
                    sym("if"),
                    [
                      sym("!="),
                      [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("eb")], 0n]],
                      0n
                    ],
                    [sym("set!"), sym("res"), sym("eb")]
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [
                      sym("key"),
                      sym("i64"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
                    ],
                    [sym("tc"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0n, sym("key")]]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("tc"), 0n],
                    [
                      sym("let"),
                      [[sym("eb"), sym("i64"), [sym("sym-addr"), "rt_lib_init_errbuf"]]],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("eb")], 0n]],
                          0n
                        ],
                        [sym("set!"), sym("res"), sym("eb")]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70048n]], 0n], 0n],
                      [sym("set!"), sym("res"), [sym("+"), sym("tc"), 65536n]]
                    ]
                  ]
                ]
              ]
            ],
            [sym("call-void"), "rt_lib_lock_release"],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Per-thread GC-rooted R1 library handle table: 62 slots at TC+72704..73695 (16B each: val @+0, meta @+8),
 * 64-bit live-slot bitmask at TC+73696, and 64-bit busy-slot bitmask at TC+73704.
 * Fail-closed on Tier-1 sandboxes (sandbox == 2), par-pool workers (non-main == 2), and ACR green actors (TC+122888 != 0).
 */
// local
function xaAirRtPalFfiHandlesRw(): unknown {
  return [
    [
      sym("routine"),
      "rt_ffi_handle_bad_thread",
      null,
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_ffi_trap_msg", [sym("data"), "rt_d_ffi_handle_thread"]],
      [sym("ret"), [null]]
    ],
    [
      sym("routine"),
      "rt_ffi_handle_poison_busy",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
          [
            sym("bm"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("bm"), 0n], [sym("ret")]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]], 0n, 0n],
        [
          sym("let"),
          [
            [
              sym("lm"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n]
            ],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), 62n],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("bm"), [sym("shl"), 1n, sym("i")]], 0n],
              [
                sym("let*"),
                [
                  [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("i"), 4n]]],
                  [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]]
                ],
                [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0n, [null]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("sb")],
                  8n,
                  [sym("or"), [sym("and"), sym("meta"), -5n], 2n]
                ],
                [sym("set!"), sym("lm"), [sym("and"), sym("lm"), [sym("xor"), [sym("shl"), 1n, sym("i")], -1n]]]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n, sym("lm")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_handle_new",
      [[sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("non-main")], 2n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n]
          ],
          [sym("tailcall"), "rt_ffi_handle_bad_thread"]
        ],
        [
          sym("let"),
          [[sym("base"), sym("i64"), [sym("+"), sym("tc"), 72704n]], [sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), 62n],
            [
              sym("let*"),
              [
                [sym("sb"), sym("i64"), [sym("+"), sym("base"), [sym("shl"), sym("i"), 4n]]],
                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("meta"), 1n], 0n],
                [
                  sym("let*"),
                  [
                    [
                      sym("raw_g"),
                      sym("i64"),
                      [
                        sym("+"),
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ffi_handle_next_gen"]], 0n, 1n],
                        1n
                      ]
                    ],
                    [sym("ng0"), sym("i64"), [sym("and"), sym("raw_g"), 281474976710655n]],
                    [sym("ng"), sym("i64"), [sym("if"), [sym("=="), sym("ng0"), 0n], 1n, sym("ng0")]],
                    [sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]
                  ],
                  [
                    sym("if"),
                    [sym(">"), sym("depth"), 0n],
                    [
                      sym("let"),
                      [[sym("arr"), sym("i64"), [sym("+"), sym("tc"), 63424n]], [sym("ai"), sym("i64"), 0n]],
                      [
                        sym("while"),
                        [sym("<"), sym("ai"), sym("depth")],
                        [
                          sym("let"),
                          [[sym("ent"), sym("i64"), [sym("+"), sym("arr"), [sym("shl"), sym("ai"), 5n]]]],
                          [
                            sym("store"),
                            sym("i64"),
                            [sym("i64->ptr"), sym("ent")],
                            16n,
                            [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16n], 1n]
                          ]
                        ],
                        [sym("set!"), sym("ai"), [sym("+"), sym("ai"), 1n]]
                      ]
                    ]
                  ],
                  [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0n, sym("v")],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("sb")],
                    8n,
                    [sym("or"), [sym("shl"), sym("ng"), 8n], 1n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]],
                    0n,
                    [
                      sym("or"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n],
                      [sym("shl"), 1n, sym("i")]
                    ]
                  ],
                  [
                    sym("ret"),
                    [
                      sym("fix-word"),
                      [sym("shl"), [sym("or"), [sym("shl"), sym("ng"), 8n], [sym("+"), sym("i"), 1n]], 3n]
                    ]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret"), [sym("fix-word"), 0n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_handle_get",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("non-main")], 2n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n]
          ],
          [sym("tailcall"), "rt_ffi_handle_bad_thread"]
        ],
        [
          sym("let"),
          [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
          [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7n], 0n], [sym("ret"), [null]]],
          [
            sym("let*"),
            [
              [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3n]],
              [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255n], 1n]],
              [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<="), sym("tok"), 0n],
                [sym("<"), sym("slot"), 0n],
                [sym(">="), sym("slot"), 62n],
                [sym("=="), sym("wgen"), 0n]
              ],
              [sym("ret"), [null]]
            ],
            [
              sym("let*"),
              [
                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("slot"), 4n]]],
                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), [sym("and"), sym("meta"), 7n], 1n],
                  [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8n], 281474976710655n], sym("wgen")]
                ],
                [sym("ret"), [null]]
              ],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("sb")], 0n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_handle_set",
      [[sym("h"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("non-main")], 2n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n]
          ],
          [sym("tailcall"), "rt_ffi_handle_bad_thread"]
        ],
        [
          sym("let"),
          [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
          [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7n], 0n], [sym("ret"), [sym("fix-word"), 0n]]],
          [
            sym("let*"),
            [
              [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3n]],
              [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255n], 1n]],
              [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<="), sym("tok"), 0n],
                [sym("<"), sym("slot"), 0n],
                [sym(">="), sym("slot"), 62n],
                [sym("=="), sym("wgen"), 0n]
              ],
              [sym("ret"), [sym("fix-word"), 0n]]
            ],
            [
              sym("let*"),
              [
                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("slot"), 4n]]],
                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), [sym("and"), sym("meta"), 7n], 1n],
                  [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8n], 281474976710655n], sym("wgen")]
                ],
                [sym("ret"), [sym("fix-word"), 0n]]
              ],
              [
                sym("let"),
                [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
                [
                  sym("if"),
                  [sym(">"), sym("depth"), 0n],
                  [
                    sym("let"),
                    [[sym("arr"), sym("i64"), [sym("+"), sym("tc"), 63424n]], [sym("ai"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [sym("<"), sym("ai"), sym("depth")],
                      [
                        sym("let"),
                        [[sym("ent"), sym("i64"), [sym("+"), sym("arr"), [sym("shl"), sym("ai"), 5n]]]],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("ent")],
                          16n,
                          [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16n], 1n]
                        ]
                      ],
                      [sym("set!"), sym("ai"), [sym("+"), sym("ai"), 1n]]
                    ]
                  ]
                ]
              ],
              [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0n, sym("v")],
              [sym("ret"), [sym("fix-word"), 8n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Per-thread R1 library handle busy-transition, poison, free, and status-query primitives. */
// local
function xaAirRtPalFfiHandlesCtl(): unknown {
  return [
    [
      sym("routine"),
      "rt_ffi_handle_take",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("non-main")], 2n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n]
          ],
          [sym("tailcall"), "rt_ffi_handle_bad_thread"]
        ],
        [
          sym("let"),
          [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
          [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7n], 0n], [sym("ret"), [null]]],
          [
            sym("let*"),
            [
              [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3n]],
              [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255n], 1n]],
              [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<="), sym("tok"), 0n],
                [sym("<"), sym("slot"), 0n],
                [sym(">="), sym("slot"), 62n],
                [sym("=="), sym("wgen"), 0n]
              ],
              [sym("ret"), [null]]
            ],
            [
              sym("let*"),
              [
                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("slot"), 4n]]],
                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), [sym("and"), sym("meta"), 7n], 1n],
                  [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8n], 281474976710655n], sym("wgen")]
                ],
                [sym("ret"), [null]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n, [sym("or"), sym("meta"), 4n]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]],
                0n,
                [
                  sym("or"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]], 0n],
                  [sym("shl"), 1n, sym("slot")]
                ]
              ],
              [sym("ret"), [sym("load"), sym("val"), [sym("i64->ptr"), sym("sb")], 0n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_handle_put",
      [[sym("h"), sym("val")], [sym("v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("non-main")], 2n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n]
          ],
          [sym("tailcall"), "rt_ffi_handle_bad_thread"]
        ],
        [
          sym("let"),
          [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
          [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7n], 0n], [sym("ret"), [sym("fix-word"), 0n]]],
          [
            sym("let*"),
            [
              [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3n]],
              [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255n], 1n]],
              [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<="), sym("tok"), 0n],
                [sym("<"), sym("slot"), 0n],
                [sym(">="), sym("slot"), 62n],
                [sym("=="), sym("wgen"), 0n]
              ],
              [sym("ret"), [sym("fix-word"), 0n]]
            ],
            [
              sym("let*"),
              [
                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("slot"), 4n]]],
                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), [sym("and"), sym("meta"), 7n], 5n],
                  [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8n], 281474976710655n], sym("wgen")]
                ],
                [sym("ret"), [sym("fix-word"), 0n]]
              ],
              [
                sym("let"),
                [[sym("depth"), sym("i64"), [sym("tc-load"), sym("arena-depth")]]],
                [
                  sym("if"),
                  [sym(">"), sym("depth"), 0n],
                  [
                    sym("let"),
                    [[sym("arr"), sym("i64"), [sym("+"), sym("tc"), 63424n]], [sym("ai"), sym("i64"), 0n]],
                    [
                      sym("while"),
                      [sym("<"), sym("ai"), sym("depth")],
                      [
                        sym("let"),
                        [[sym("ent"), sym("i64"), [sym("+"), sym("arr"), [sym("shl"), sym("ai"), 5n]]]],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("ent")],
                          16n,
                          [sym("or"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ent")], 16n], 1n]
                        ]
                      ],
                      [sym("set!"), sym("ai"), [sym("+"), sym("ai"), 1n]]
                    ]
                  ]
                ]
              ],
              [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0n, sym("v")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n, [sym("and"), sym("meta"), -5n]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]],
                0n,
                [
                  sym("and"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]], 0n],
                  [sym("xor"), [sym("shl"), 1n, sym("slot")], -1n]
                ]
              ],
              [sym("ret"), [sym("fix-word"), 8n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_handle_poison",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("non-main")], 2n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n]
          ],
          [sym("tailcall"), "rt_ffi_handle_bad_thread"]
        ],
        [
          sym("let"),
          [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
          [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7n], 0n], [sym("ret"), [sym("fix-word"), 0n]]],
          [
            sym("let*"),
            [
              [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3n]],
              [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255n], 1n]],
              [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<="), sym("tok"), 0n],
                [sym("<"), sym("slot"), 0n],
                [sym(">="), sym("slot"), 62n],
                [sym("=="), sym("wgen"), 0n]
              ],
              [sym("ret"), [sym("fix-word"), 0n]]
            ],
            [
              sym("let*"),
              [
                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("slot"), 4n]]],
                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), [sym("and"), sym("meta"), 1n], 0n],
                  [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8n], 281474976710655n], sym("wgen")]
                ],
                [sym("ret"), [sym("fix-word"), 0n]]
              ],
              [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0n, [null]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("sb")],
                8n,
                [sym("or"), [sym("and"), sym("meta"), -5n], 2n]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]],
                0n,
                [
                  sym("and"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n],
                  [sym("xor"), [sym("shl"), 1n, sym("slot")], -1n]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]],
                0n,
                [
                  sym("and"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73704n]], 0n],
                  [sym("xor"), [sym("shl"), 1n, sym("slot")], -1n]
                ]
              ],
              [sym("ret"), [sym("fix-word"), 8n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_handle_free",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("non-main")], 2n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n]
          ],
          [sym("tailcall"), "rt_ffi_handle_bad_thread"]
        ],
        [
          sym("let"),
          [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
          [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7n], 0n], [sym("ret"), [sym("fix-word"), 0n]]],
          [
            sym("let*"),
            [
              [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3n]],
              [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255n], 1n]],
              [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<="), sym("tok"), 0n],
                [sym("<"), sym("slot"), 0n],
                [sym(">="), sym("slot"), 62n],
                [sym("=="), sym("wgen"), 0n]
              ],
              [sym("ret"), [sym("fix-word"), 0n]]
            ],
            [
              sym("let*"),
              [
                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("slot"), 4n]]],
                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), [sym("and"), sym("meta"), 1n], 0n],
                  [sym("!="), [sym("and"), sym("meta"), 4n], 0n],
                  [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8n], 281474976710655n], sym("wgen")]
                ],
                [sym("ret"), [sym("fix-word"), 0n]]
              ],
              [sym("store"), sym("val"), [sym("i64->ptr"), sym("sb")], 0n, [null]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n, [sym("and"), sym("meta"), -8n]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]],
                0n,
                [
                  sym("and"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73696n]], 0n],
                  [sym("xor"), [sym("shl"), 1n, sym("slot")], -1n]
                ]
              ],
              [sym("ret"), [sym("fix-word"), 8n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_ffi_handle_valid_p",
      [[sym("h"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("tc-load"), sym("sandbox")], 2n],
        [sym("tailcall"), "rt_ffi_sb_cap_val"]
      ],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), [sym("tc-load"), sym("non-main")], 2n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n]
          ],
          [sym("tailcall"), "rt_ffi_handle_bad_thread"]
        ],
        [
          sym("let"),
          [[sym("hw"), sym("i64"), [sym("val->i64"), sym("h")]]],
          [sym("if"), [sym("!="), [sym("and"), sym("hw"), 7n], 0n], [sym("ret"), [sym("fix-word"), 0n]]],
          [
            sym("let*"),
            [
              [sym("tok"), sym("i64"), [sym("sar"), sym("hw"), 3n]],
              [sym("slot"), sym("i64"), [sym("-"), [sym("and"), sym("tok"), 255n], 1n]],
              [sym("wgen"), sym("i64"), [sym("shr"), sym("tok"), 8n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("<="), sym("tok"), 0n],
                [sym("<"), sym("slot"), 0n],
                [sym(">="), sym("slot"), 62n],
                [sym("=="), sym("wgen"), 0n]
              ],
              [sym("ret"), [sym("fix-word"), 0n]]
            ],
            [
              sym("let*"),
              [
                [sym("sb"), sym("i64"), [sym("+"), [sym("+"), sym("tc"), 72704n], [sym("shl"), sym("slot"), 4n]]],
                [sym("meta"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sb")], 8n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), [sym("and"), sym("meta"), 1n], 0n],
                  [sym("!="), [sym("and"), [sym("shr"), sym("meta"), 8n], 281474976710655n], sym("wgen")]
                ],
                [sym("ret"), [sym("fix-word"), 0n]]
              ],
              [sym("if"), [sym("!="), [sym("and"), sym("meta"), 2n], 0n], [sym("ret"), [sym("fix-word"), -8n]]],
              [sym("if"), [sym("!="), [sym("and"), sym("meta"), 4n], 0n], [sym("ret"), [sym("fix-word"), 16n]]],
              [sym("ret"), [sym("fix-word"), 8n]]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** R2 ext-bytes C-ABI registry helpers: active registry lookup, spinlock, page size, TC validation, table growth. */
// local
function xaAirRtPalExtBytesCore(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_eb_reg",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [
            sym("p"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_reg_ptr"]], 0n]
          ]
        ],
        [sym("if"), [sym("!="), sym("p"), 0n], [sym("ret"), sym("p")]],
        [sym("ret"), [sym("sym-addr"), "rt_ext_bytes_default_reg"]]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_eb_lock",
      [[sym("reg"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let-mv"),
          [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
          [sym("cas"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("reg"), 16n]], 0n, 0n, 1n],
          [sym("if"), sym("ok"), [sym("break")]]
        ],
        [sym("call-void"), "rt_pal_sched_yield_raw"]
      ],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_lib_eb_unlock",
      [[sym("reg"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("reg"), 16n]], 0n, 0n],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_lib_eb_pagesz",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 4096n]],
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lib_pagesz"]]]],
              [sym("c"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cp"), 0n]]
            ],
            [sym("if"), [sym("!="), sym("c"), 0n], [sym("ret"), sym("c")]],
            [
              sym("let*"),
              [
                [
                  sym("pg0"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "getpagesize", 0n]]]
                ],
                [
                  sym("pg"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym(">="), sym("pg0"), 4096n],
                      [sym("=="), [sym("and"), sym("pg0"), [sym("-"), sym("pg0"), 1n]], 0n]
                    ],
                    sym("pg0"),
                    4096n
                  ]
                ]
              ],
              [sym("store-rel"), sym("i64"), sym("cp"), 0n, sym("pg")],
              [sym("ret"), sym("pg")]
            ]
          ]
        ],
        [
          sym("android"),
          [
            sym("let*"),
            [
              [sym("cp"), sym("ptr"), [sym("i64->ptr"), [sym("val->i64"), [sym("data"), "rt_d_lib_pagesz"]]]],
              [sym("c"), sym("i64"), [sym("load-acq"), sym("i64"), sym("cp"), 0n]]
            ],
            [sym("if"), [sym("!="), sym("c"), 0n], [sym("ret"), sym("c")]],
            [
              sym("let*"),
              [
                [
                  sym("pg0"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "getpagesize", 0n]]]
                ],
                [
                  sym("pg"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym(">="), sym("pg0"), 4096n],
                      [sym("=="), [sym("and"), sym("pg0"), [sym("-"), sym("pg0"), 1n]], 0n]
                    ],
                    sym("pg0"),
                    4096n
                  ]
                ]
              ],
              [sym("store-rel"), sym("i64"), sym("cp"), 0n, sym("pg")],
              [sym("ret"), sym("pg")]
            ]
          ]
        ],
        [sym("windows"), [sym("ret"), 4096n]],
        [sym("x86-64"), [sym("ret"), 4096n]],
        [sym("portable"), [sym("tailcall"), "rt_pal_auxv_query", 0n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_eb_peek_tc",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), -1n]],
        [
          sym("portable"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
              1n
            ],
            [sym("ret"), -1n]
          ],
          [
            sym("let*"),
            [
              [
                sym("key"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
              ],
              [sym("tc"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0n, sym("key")]]
            ],
            [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), 0n]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 272n]], 0n], 2n],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072n]], 0n], 0n]
              ],
              [sym("ret"), -1n]
            ],
            [sym("ret"), sym("tc")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_eb_get_tc",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [sym("static"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [
            sym("if"),
            [
              sym("!="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_init_state"]], 0n],
              1n
            ],
            [sym("ret"), 0n]
          ],
          [
            sym("let*"),
            [
              [
                sym("key"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_lib_tc_key"]], 0n]
              ],
              [sym("tc0"), sym("i64"), [sym("call-ext-raw"), "pthread_getspecific", 0n, sym("key")]],
              [
                sym("tc"),
                sym("i64"),
                [sym("if"), [sym("!="), sym("tc0"), 0n], sym("tc0"), [sym("call"), "rt_lib_attach_tc"]]
              ]
            ],
            [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), 0n]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 272n]], 0n], 2n],
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 320n]], 0n], 2n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122888n]], 0n], 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70072n]], 0n], 0n]
              ],
              [sym("ret"), 0n]
            ],
            [sym("ret"), sym("tc")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_eb_ensure_f_cap",
      [[sym("reg"), sym("i64")], [sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("fcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 104n]]],
        [sym("if"), [sym("u>="), sym("fcap"), sym("need")], [sym("ret"), 0n]],
        [
          sym("let"),
          [[sym("ncap"), sym("i64"), [sym("if"), [sym("=="), sym("fcap"), 0n], 64n, sym("fcap")]]],
          [
            sym("while"),
            [sym("u<"), sym("ncap"), sym("need")],
            [sym("set!"), sym("ncap"), [sym("shl"), sym("ncap"), 1n]]
          ],
          [
            sym("let*"),
            [
              [sym("nbytes"), sym("i64"), [sym("*"), sym("ncap"), 48n]],
              [sym("nbuf"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", sym("nbytes")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("nbuf"), 0n], [sym("u>"), sym("nbuf"), -4096n]],
              [sym("ret"), -3n]
            ],
            [
              sym("let"),
              [
                [sym("fptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 88n]],
                [sym("flen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96n]]
              ],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("fptr"), 0n], [sym(">"), sym("flen"), 0n]],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("nbuf")],
                  [sym("i64->ptr"), sym("fptr")],
                  [sym("*"), sym("flen"), 48n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("fptr"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("_u"),
                      sym("i64"),
                      [sym("call"), "rt_pal_munmap_raw", sym("fptr"), [sym("*"), sym("fcap"), 48n]]
                    ]
                  ],
                  [sym("progn")]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 88n, sym("nbuf")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 104n, sym("ncap")],
              [sym("ret"), 0n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_eb_ensure_r_cap",
      [[sym("reg"), sym("i64")], [sym("need"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 72n]]],
        [sym("if"), [sym("u>="), sym("rcap"), sym("need")], [sym("ret"), 0n]],
        [
          sym("let"),
          [[sym("ncap"), sym("i64"), [sym("if"), [sym("=="), sym("rcap"), 0n], 64n, sym("rcap")]]],
          [
            sym("while"),
            [sym("u<"), sym("ncap"), sym("need")],
            [sym("set!"), sym("ncap"), [sym("shl"), sym("ncap"), 1n]]
          ],
          [
            sym("let*"),
            [
              [sym("nbytes"), sym("i64"), [sym("shl"), sym("ncap"), 4n]],
              [sym("nbuf"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", sym("nbytes")]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("nbuf"), 0n], [sym("u>"), sym("nbuf"), -4096n]],
              [sym("ret"), -3n]
            ],
            [
              sym("let"),
              [
                [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56n]],
                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64n]]
              ],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("rptr"), 0n], [sym(">"), sym("rlen"), 0n]],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("nbuf")],
                  [sym("i64->ptr"), sym("rptr")],
                  [sym("shl"), sym("rlen"), 4n]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("rptr"), 0n],
                [
                  sym("let"),
                  [
                    [
                      sym("_u"),
                      sym("i64"),
                      [sym("call"), "rt_pal_munmap_raw", sym("rptr"), [sym("shl"), sym("rcap"), 4n]]
                    ]
                  ],
                  [sym("progn")]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56n, sym("nbuf")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 72n, sym("ncap")],
              [sym("ret"), 0n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** R2 ext-bytes C-ABI registry init/bind/disable and VA cap/reserve/release/quarantine routines. */
// local
function xaAirRtPalExtBytesVa(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_ext_bytes_registry_init",
      [[sym("reg"), sym("i64")], [sym("reg_size"), sym("i64")], [sym("abi_ver"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("av"), sym("i64"), [sym("and"), sym("abi_ver"), 4294967295n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("reg"), 0n],
            [sym("!="), sym("reg_size"), 128n],
            [sym("!="), sym("av"), 1n]
          ],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [
            [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
            [sym("magic"), sym("i64"), [sym("or"), [sym("shl"), 1379026264n, 32n], 1413634388n]]
          ],
          [
            sym("if"),
            [sym("=="), [sym("load-acq"), sym("i64"), sym("rp"), 0n], sym("magic")],
            [sym("ret"), -2n]
          ],
          [sym("memset"), sym("rp"), [sym("trunc"), sym("i8"), 0n], 128n],
          [sym("store"), sym("i64"), sym("rp"), 8n, 549755813889n],
          [sym("store"), sym("i64"), sym("rp"), 24n, 1n],
          [sym("store"), sym("i64"), sym("rp"), 32n, 1n],
          [sym("store"), sym("i64"), sym("rp"), 40n, 536870912n],
          [sym("store"), sym("i64"), sym("rp"), 80n, 1n],
          [sym("store-rel"), sym("i64"), sym("rp"), 0n, sym("magic")],
          [sym("ret"), 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_ext_bytes_bind_registry",
      [[sym("reg"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("reg"), 0n], [sym("ret"), -1n]],
      [
        sym("let"),
        [
          [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
          [sym("magic"), sym("i64"), [sym("or"), [sym("shl"), 1379026264n, 32n], 1413634388n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("load-acq"), sym("i64"), sym("rp"), 0n], sym("magic")],
            [sym("!="), [sym("load"), sym("i64"), sym("rp"), 8n], 549755813889n],
            [sym("=="), [sym("load-acq"), sym("i64"), sym("rp"), 24n], 0n],
            [sym("=="), [sym("load-acq"), sym("i64"), sym("rp"), 32n], 0n],
            [sym("!="), [sym("load"), sym("i64"), sym("rp"), 120n], 0n]
          ],
          [sym("ret"), -1n]
        ]
      ],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let"),
          [
            [
              sym("st"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("st"), 8n], 0n],
            [sym("call-void"), "rt_pal_sched_yield_raw"],
            [
              sym("if"),
              [sym("!="), sym("st"), 0n],
              [sym("ret"), -2n],
              [
                sym("let-mv"),
                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                [sym("cas"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0n, 0n, 8n],
                [
                  sym("if"),
                  sym("ok"),
                  [
                    sym("progn"),
                    [
                      sym("store-rel"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_reg_ptr"]],
                      0n,
                      sym("reg")
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0n, 1n],
                    [sym("ret"), 0n]
                  ]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("ret"), -2n]
    ],
    [
      sym("routine"),
      "rt_lib_ext_bytes_disable_host_reg",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let"),
          [
            [
              sym("st"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("st"), 8n], 0n],
            [sym("call-void"), "rt_pal_sched_yield_raw"],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("st"), 6n], 0n],
              [sym("ret"), -2n],
              [
                sym("let-mv"),
                [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                [
                  sym("cas"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]],
                  0n,
                  sym("st"),
                  [sym("or"), sym("st"), 4n]
                ],
                [sym("if"), sym("ok"), [sym("ret"), 0n]]
              ]
            ]
          ]
        ]
      ],
      [sym("ret"), -2n]
    ],
    [
      sym("routine"),
      "rt_lib_ext_bytes_set_va_cap",
      [[sym("cap_bytes"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]]],
        [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 40n, sym("cap_bytes")],
        [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
        [sym("ret"), 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_ext_bytes_va_reserve",
      [[sym("byte_len"), sym("i64")], [sym("out_res_id"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("=="), sym("out_res_id"), 0n],
          [sym("<="), sym("byte_len"), 0n],
          [sym("u>"), sym("byte_len"), 1073741824n]
        ],
        [sym("ret"), -1n]
      ],
      [sym("if"), [sym("!="), [sym("call"), "rt_lib_eb_mark_used"], 0n], [sym("ret"), -1n]],
      [
        sym("let*"),
        [
          [sym("pg"), sym("i64"), [sym("call"), "rt_lib_eb_pagesz"]],
          [sym("pm"), sym("i64"), [sym("-"), sym("pg"), 1n]]
        ],
        [sym("if"), [sym("u>"), sym("byte_len"), [sym("-"), -1n, sym("pm")]], [sym("ret"), -5n]],
        [
          sym("let*"),
          [
            [
              sym("rounded"),
              sym("i64"),
              [sym("and"), [sym("+"), sym("byte_len"), sym("pm")], [sym("xor"), sym("pm"), -1n]]
            ],
            [sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]]
          ],
          [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
          [
            sym("let"),
            [
              [sym("vcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 40n]],
              [sym("vres"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 48n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("vcap"), 0n],
                [sym("u>"), sym("rounded"), sym("vcap")],
                [sym("u>"), sym("vres"), [sym("-"), sym("vcap"), sym("rounded")]]
              ],
              [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -4n]]
            ],
            [
              sym("let"),
              [
                [sym("flen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96n]],
                [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64n]]
              ],
              [
                sym("if"),
                [
                  sym("!="),
                  [
                    sym("call"),
                    "rt_lib_eb_ensure_f_cap",
                    sym("reg"),
                    [sym("+"), [sym("+"), sym("flen"), sym("rlen")], 1n]
                  ],
                  0n
                ],
                [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -3n]]
              ],
              [
                sym("if"),
                [sym("!="), [sym("call"), "rt_lib_eb_ensure_r_cap", sym("reg"), [sym("+"), sym("rlen"), 1n]], 0n],
                [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -3n]]
              ],
              [
                sym("let"),
                [[sym("rid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 80n]]],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("rid"), 0n], [sym("=="), sym("rid"), -1n]],
                  [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -5n]]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 80n, [sym("+"), sym("rid"), 1n]],
                [
                  sym("let"),
                  [
                    [
                      sym("re"),
                      sym("ptr"),
                      [
                        sym("i64->ptr"),
                        [
                          sym("+"),
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56n],
                          [sym("shl"), sym("rlen"), 4n]
                        ]
                      ]
                    ]
                  ],
                  [sym("store"), sym("i64"), sym("re"), 0n, sym("rid")],
                  [sym("store"), sym("i64"), sym("re"), 8n, sym("rounded")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64n, [sym("+"), sym("rlen"), 1n]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("reg")],
                  48n,
                  [sym("+"), sym("vres"), sym("rounded")]
                ],
                [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("out_res_id")], 0n, sym("rid")],
                [sym("ret"), 0n]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** R2 ext-bytes C-ABI VA release, quarantine_raw, state CAS, and private table reclaim routines. */
// local
function xaAirRtPalExtBytesVaRel(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_eb_reclaim_private",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [
          sym("!="),
          [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_reg_ptr"]], 0n],
          0n
        ],
        [sym("ret")]
      ],
      [
        sym("let"),
        [[sym("reg"), sym("i64"), [sym("sym-addr"), "rt_ext_bytes_default_reg"]]],
        [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64n], 0n],
            [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96n], 0n]
          ],
          [
            sym("let"),
            [
              [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56n]],
              [sym("rcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 72n]],
              [sym("fptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 88n]],
              [sym("fcap"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 104n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("rptr"), 0n], [sym(">"), sym("rcap"), 0n]],
              [
                sym("let"),
                [
                  [
                    sym("_ur"),
                    sym("i64"),
                    [sym("call"), "rt_pal_munmap_raw", sym("rptr"), [sym("shl"), sym("rcap"), 4n]]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 72n, 0n]
              ]
            ],
            [
              sym("if"),
              [sym("and"), [sym("!="), sym("fptr"), 0n], [sym(">"), sym("fcap"), 0n]],
              [
                sym("let"),
                [
                  [
                    sym("_uf"),
                    sym("i64"),
                    [sym("call"), "rt_pal_munmap_raw", sym("fptr"), [sym("*"), sym("fcap"), 48n]]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 88n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 104n, 0n]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_eb_mark_used",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("while"),
        [sym("=="), 1n, 1n],
        [
          sym("let"),
          [
            [
              sym("st"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("and"), sym("st"), 8n], 0n],
            [sym("call-void"), "rt_pal_sched_yield_raw"],
            [
              sym("if"),
              [sym("!="), [sym("and"), sym("st"), 4n], 0n],
              [sym("ret"), -1n],
              [
                sym("if"),
                [sym("!="), [sym("and"), sym("st"), 2n], 0n],
                [sym("ret"), 0n],
                [
                  sym("let-mv"),
                  [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                  [
                    sym("cas"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("sym-addr"), "rt_ext_bytes_state"]],
                    0n,
                    sym("st"),
                    [sym("or"), sym("st"), 2n]
                  ],
                  [sym("if"), sym("ok"), [sym("ret"), 0n]]
                ]
              ]
            ]
          ]
        ]
      ],
      [sym("ret"), -1n]
    ],
    [
      sym("routine"),
      "rt_lib_ext_bytes_va_release",
      [[sym("res_id"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("res_id"), 0n], [sym("ret"), -1n]],
      [
        sym("let"),
        [[sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]]],
        [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
        [
          sym("let*"),
          [
            [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
            [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 56n]],
            [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 64n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("rlen")],
            [
              sym("let"),
              [[sym("re"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("i"), 4n]]]]],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), sym("re"), 0n], sym("res_id")],
                [
                  sym("let"),
                  [
                    [sym("rounded"), sym("i64"), [sym("load"), sym("i64"), sym("re"), 8n]],
                    [sym("last"), sym("i64"), [sym("-"), sym("rlen"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("i"), sym("last")],
                    [
                      sym("let"),
                      [[sym("le"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("last"), 4n]]]]],
                      [sym("store"), sym("i64"), sym("re"), 0n, [sym("load"), sym("i64"), sym("le"), 0n]],
                      [sym("store"), sym("i64"), sym("re"), 8n, [sym("load"), sym("i64"), sym("le"), 8n]]
                    ]
                  ],
                  [sym("store"), sym("i64"), sym("rp"), 64n, sym("last")],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("rp"),
                    48n,
                    [sym("-"), [sym("load"), sym("i64"), sym("rp"), 48n], sym("rounded")]
                  ],
                  [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                  [sym("ret"), 0n]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
        [sym("ret"), -1n]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_ext_bytes_va_quarantine_raw",
      [[sym("res_id"), sym("i64")], [sym("foot_lo"), sym("i64")], [sym("foot_hi"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("if"),
        [sym("or"), [sym("=="), sym("res_id"), 0n], [sym("u>="), sym("foot_lo"), sym("foot_hi")]],
        [sym("ret"), -1n]
      ],
      [
        sym("let"),
        [[sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]]],
        [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
        [
          sym("let*"),
          [
            [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
            [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 56n]],
            [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 64n]],
            [sym("i"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("rlen")],
            [
              sym("let"),
              [[sym("re"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("i"), 4n]]]]],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), sym("re"), 0n], sym("res_id")],
                [
                  sym("let"),
                  [
                    [sym("rounded"), sym("i64"), [sym("load"), sym("i64"), sym("re"), 8n]],
                    [sym("last"), sym("i64"), [sym("-"), sym("rlen"), 1n]]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("-"), sym("foot_hi"), sym("foot_lo")], sym("rounded")],
                    [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -1n]]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("i"), sym("last")],
                    [
                      sym("let"),
                      [[sym("le"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("last"), 4n]]]]],
                      [sym("store"), sym("i64"), sym("re"), 0n, [sym("load"), sym("i64"), sym("le"), 0n]],
                      [sym("store"), sym("i64"), sym("re"), 8n, [sym("load"), sym("i64"), sym("le"), 8n]]
                    ]
                  ],
                  [sym("store"), sym("i64"), sym("rp"), 64n, sym("last")],
                  [
                    sym("let*"),
                    [
                      [sym("flen"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 96n]],
                      [
                        sym("fe"),
                        sym("ptr"),
                        [
                          sym("i64->ptr"),
                          [sym("+"), [sym("load"), sym("i64"), sym("rp"), 88n], [sym("*"), sym("flen"), 48n]]
                        ]
                      ]
                    ],
                    [sym("store"), sym("i64"), sym("fe"), 0n, 0n],
                    [sym("store"), sym("i64"), sym("fe"), 8n, 0n],
                    [sym("store"), sym("i64"), sym("fe"), 16n, sym("foot_lo")],
                    [sym("store"), sym("i64"), sym("fe"), 24n, sym("foot_hi")],
                    [sym("store"), sym("i64"), sym("fe"), 32n, sym("rounded")],
                    [sym("store"), sym("i64"), sym("fe"), 40n, 13n],
                    [sym("store"), sym("i64"), sym("rp"), 96n, [sym("+"), sym("flen"), 1n]]
                  ],
                  [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                  [sym("ret"), 0n]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
        [sym("ret"), -1n]
      ]
    ]
  ];
}

/** R2 ext-bytes per-TC slot preparation and C-ABI register routine. */
// local
function xaAirRtPalExtBytesReg(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_eb_prep_slot",
      [[sym("tc"), sym("i64")], [sym("reg"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [
            sym("oid"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("oid"), 0n],
          [
            sym("let"),
            [[sym("got"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("=="), sym("got"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("cur"),
                    sym("i64"),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("reg"), 24n]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("cur"), 0n], [sym("=="), sym("cur"), -1n]],
                  [sym("ret"), -8n]
                ],
                [
                  sym("let-mv"),
                  [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                  [
                    sym("cas"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("reg"), 24n]],
                    0n,
                    sym("cur"),
                    [sym("+"), sym("cur"), 1n]
                  ],
                  [sym("if"), sym("ok"), [sym("set!"), sym("got"), sym("cur")]]
                ]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728n]], 0n, sym("got")]
          ]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("tptr"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n]
          ],
          [
            sym("tcap"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tptr"), 0n],
          [
            sym("let"),
            [[sym("nb"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", 4096n]]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("nb"), 0n], [sym("u>"), sym("nb"), -4096n]],
              [sym("ret"), -3n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n, sym("nb")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744n]], 0n, 64n],
            [sym("ret"), 0n]
          ]
        ],
        [
          sym("let"),
          [[sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("tcap")],
            [
              sym("if"),
              [
                sym("=="),
                [
                  sym("and"),
                  [
                    sym("load"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("i"), 6n]]],
                    0n
                  ],
                  255n
                ],
                0n
              ],
              [sym("ret"), sym("i")]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ]
        ],
        [sym("if"), [sym(">="), sym("tcap"), 4096n], [sym("ret"), -14n]],
        [
          sym("let*"),
          [
            [sym("ncap"), sym("i64"), [sym("shl"), sym("tcap"), 1n]],
            [sym("nb"), sym("i64"), [sym("call"), "rt_pal_mmap_anon_raw", [sym("shl"), sym("ncap"), 6n]]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<="), sym("nb"), 0n], [sym("u>"), sym("nb"), -4096n]],
            [sym("ret"), -3n]
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), sym("nb")],
            [sym("i64->ptr"), sym("tptr")],
            [sym("shl"), sym("tcap"), 6n]
          ],
          [
            sym("let"),
            [
              [
                sym("_u"),
                sym("i64"),
                [sym("call"), "rt_pal_munmap_raw", sym("tptr"), [sym("shl"), sym("tcap"), 6n]]
              ]
            ],
            [sym("progn")]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n, sym("nb")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744n]], 0n, sym("ncap")],
          [sym("ret"), sym("tcap")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_eb_check_overlap",
      [
        [sym("reg"), sym("i64")],
        [sym("tc_oid"), sym("i64")],
        [sym("foot_lo"), sym("i64")],
        [sym("foot_hi"), sym("i64")],
        [sym("umode"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
          [sym("fptr"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 88n]],
          [sym("flen"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 96n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("flen")],
          [
            sym("let*"),
            [
              [sym("fe"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fptr"), [sym("*"), sym("i"), 48n]]]],
              [sym("elo"), sym("i64"), [sym("load"), sym("i64"), sym("fe"), 16n]],
              [sym("ehi"), sym("i64"), [sym("load"), sym("i64"), sym("fe"), 24n]]
            ],
            [
              sym("if"),
              [sym("and"), [sym("u<"), sym("foot_lo"), sym("ehi")], [sym("u<"), sym("elo"), sym("foot_hi")]],
              [
                sym("if"),
                [sym("=="), sym("umode"), 1n],
                [sym("ret"), -7n],
                [
                  sym("let*"),
                  [
                    [sym("ms"), sym("i64"), [sym("load"), sym("i64"), sym("fe"), 40n]],
                    [sym("em"), sym("i64"), [sym("and"), sym("ms"), 3n]],
                    [sym("es"), sym("i64"), [sym("and"), [sym("shr"), sym("ms"), 2n], 3n]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("=="), sym("em"), 1n],
                      [sym("=="), sym("es"), 3n],
                      [sym("=="), [sym("load"), sym("i64"), sym("fe"), 0n], sym("tc_oid")]
                    ],
                    [sym("ret"), -7n]
                  ]
                ]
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
      "rt_lib_ext_bytes_register",
      [
        [sym("base"), sym("i64")],
        [sym("blen"), sym("i64")],
        [sym("owner_tag"), sym("i64")],
        [sym("umode_raw"), sym("i64")],
        [sym("res_id"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("umode"), sym("i64"), [sym("and"), sym("umode_raw"), 4294967295n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("base"), 0n],
            [sym("<="), sym("blen"), 0n],
            [sym("u>"), sym("blen"), 1073741824n],
            [sym("and"), [sym("!="), sym("umode"), 0n], [sym("!="), sym("umode"), 1n]]
          ],
          [sym("ret"), -1n]
        ],
        [sym("if"), [sym("!="), [sym("call"), "rt_lib_eb_mark_used"], 0n], [sym("ret"), -1n]],
        [
          sym("let"),
          [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_get_tc"]]],
          [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), -1n]],
          [
            sym("let*"),
            [
              [sym("pg"), sym("i64"), [sym("call"), "rt_lib_eb_pagesz"]],
              [sym("pm"), sym("i64"), [sym("-"), sym("pg"), 1n]],
              [sym("va_chg"), sym("i64"), 0n],
              [sym("foot_hi"), sym("i64"), 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("umode"), 1n],
              [
                sym("progn"),
                [sym("if"), [sym("=="), sym("res_id"), 0n], [sym("ret"), -1n]],
                [sym("if"), [sym("!="), [sym("and"), sym("base"), sym("pm")], 0n], [sym("ret"), -6n]],
                [sym("if"), [sym("u>"), sym("blen"), [sym("-"), -1n, sym("pm")]], [sym("ret"), -5n]],
                [
                  sym("set!"),
                  sym("va_chg"),
                  [sym("and"), [sym("+"), sym("blen"), sym("pm")], [sym("xor"), sym("pm"), -1n]]
                ],
                [sym("if"), [sym("u>"), sym("va_chg"), [sym("-"), -1n, sym("base")]], [sym("ret"), -5n]],
                [sym("set!"), sym("foot_hi"), [sym("+"), sym("base"), sym("va_chg")]]
              ],
              [
                sym("progn"),
                [sym("if"), [sym("!="), sym("res_id"), 0n], [sym("ret"), -1n]],
                [sym("if"), [sym("u>"), sym("blen"), [sym("-"), -1n, sym("base")]], [sym("ret"), -5n]],
                [sym("set!"), sym("foot_hi"), [sym("+"), sym("base"), sym("blen")]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]],
                [sym("sidx"), sym("i64"), [sym("call"), "rt_lib_eb_prep_slot", sym("tc"), sym("reg")]]
              ],
              [sym("if"), [sym("<"), sym("sidx"), 0n], [sym("ret"), sym("sidx")]],
              [
                sym("let"),
                [
                  [
                    sym("tc_oid"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728n]], 0n]
                  ],
                  [sym("ridx"), sym("i64"), -1n]
                ],
                [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
                [
                  sym("if"),
                  [sym("=="), sym("umode"), 1n],
                  [
                    sym("let"),
                    [
                      [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56n]],
                      [sym("rlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64n]],
                      [sym("ri"), sym("i64"), 0n]
                    ],
                    [
                      sym("while"),
                      [sym("<"), sym("ri"), sym("rlen")],
                      [
                        sym("let"),
                        [[sym("re"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("ri"), 4n]]]]],
                        [
                          sym("if"),
                          [sym("=="), [sym("load"), sym("i64"), sym("re"), 0n], sym("res_id")],
                          [
                            sym("progn"),
                            [
                              sym("if"),
                              [sym("=="), [sym("load"), sym("i64"), sym("re"), 8n], sym("va_chg")],
                              [sym("set!"), sym("ridx"), sym("ri")]
                            ],
                            [sym("break")]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("ri"), [sym("+"), sym("ri"), 1n]]
                    ],
                    [
                      sym("if"),
                      [sym("<"), sym("ridx"), 0n],
                      [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -1n]]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("!="),
                    [
                      sym("call"),
                      "rt_lib_eb_check_overlap",
                      sym("reg"),
                      sym("tc_oid"),
                      sym("base"),
                      sym("foot_hi"),
                      sym("umode")
                    ],
                    0n
                  ],
                  [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -7n]]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("umode"), 0n],
                  [
                    sym("if"),
                    [
                      sym("!="),
                      [
                        sym("call"),
                        "rt_lib_eb_ensure_f_cap",
                        sym("reg"),
                        [
                          sym("+"),
                          [
                            sym("+"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96n],
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64n]
                          ],
                          1n
                        ]
                      ],
                      0n
                    ],
                    [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -3n]]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("gen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 32n]]],
                  [
                    sym("if"),
                    [sym("or"), [sym("=="), sym("gen"), 0n], [sym("u>="), sym("gen"), 281474976710655n]],
                    [sym("progn"), [sym("call-void"), "rt_lib_eb_unlock", sym("reg")], [sym("ret"), -9n]]
                  ],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 32n, [sym("+"), sym("gen"), 1n]],
                  [
                    sym("if"),
                    [sym("=="), sym("umode"), 1n],
                    [
                      sym("let*"),
                      [
                        [sym("rptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 56n]],
                        [
                          sym("last"),
                          sym("i64"),
                          [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64n], 1n]
                        ]
                      ],
                      [
                        sym("if"),
                        [sym("<"), sym("ridx"), sym("last")],
                        [
                          sym("let"),
                          [
                            [sym("re"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("ridx"), 4n]]]],
                            [sym("le"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("rptr"), [sym("shl"), sym("last"), 4n]]]]
                          ],
                          [sym("store"), sym("i64"), sym("re"), 0n, [sym("load"), sym("i64"), sym("le"), 0n]],
                          [sym("store"), sym("i64"), sym("re"), 8n, [sym("load"), sym("i64"), sym("le"), 8n]]
                        ]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 64n, sym("last")]
                    ]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("flen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96n]],
                      [
                        sym("fe"),
                        sym("ptr"),
                        [
                          sym("i64->ptr"),
                          [
                            sym("+"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("reg")], 88n],
                            [sym("*"), sym("flen"), 48n]
                          ]
                        ]
                      ]
                    ],
                    [sym("store"), sym("i64"), sym("fe"), 0n, sym("tc_oid")],
                    [sym("store"), sym("i64"), sym("fe"), 8n, sym("sidx")],
                    [sym("store"), sym("i64"), sym("fe"), 16n, sym("base")],
                    [sym("store"), sym("i64"), sym("fe"), 24n, sym("foot_hi")],
                    [sym("store"), sym("i64"), sym("fe"), 32n, sym("va_chg")],
                    [sym("store"), sym("i64"), sym("fe"), 40n, sym("umode")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("reg")], 96n, [sym("+"), sym("flen"), 1n]]
                  ],
                  [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
                  [
                    sym("let"),
                    [
                      [
                        sym("sl"),
                        sym("ptr"),
                        [
                          sym("i64->ptr"),
                          [
                            sym("+"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n],
                            [sym("shl"), sym("sidx"), 6n]
                          ]
                        ]
                      ]
                    ],
                    [sym("store"), sym("i64"), sym("sl"), 8n, sym("base")],
                    [sym("store"), sym("i64"), sym("sl"), 16n, sym("blen")],
                    [sym("store"), sym("i64"), sym("sl"), 24n, 1n],
                    [sym("store"), sym("i64"), sym("sl"), 32n, sym("owner_tag")],
                    [sym("store"), sym("i64"), sym("sl"), 40n, sym("umode")],
                    [sym("store"), sym("i64"), sym("sl"), 48n, sym("va_chg")],
                    [sym("store"), sym("i64"), sym("sl"), 56n, 0n],
                    [sym("store"), sym("i64"), sym("sl"), 0n, [sym("or"), [sym("shl"), sym("gen"), 8n], 1n]]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("tc"), 73752n]],
                    0n,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73752n]], 0n], 1n]
                  ],
                  [sym("ret"), [sym("or"), [sym("shl"), sym("gen"), 12n], sym("sidx")]]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread routines. */
// local
function xaAirRtPalExtBytesRevoke(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_eb_f_update",
      [
        [sym("reg"), sym("i64")],
        [sym("tc_oid"), sym("i64")],
        [sym("sidx"), sym("i64")],
        [sym("op"), sym("i64")],
        [sym("new_st"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("call-void"), "rt_lib_eb_lock", sym("reg")],
      [
        sym("let*"),
        [
          [sym("rp"), sym("ptr"), [sym("i64->ptr"), sym("reg")]],
          [sym("fptr"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 88n]],
          [sym("flen"), sym("i64"), [sym("load"), sym("i64"), sym("rp"), 96n]],
          [sym("i"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("flen")],
          [
            sym("let"),
            [[sym("fe"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("fptr"), [sym("*"), sym("i"), 48n]]]]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("load"), sym("i64"), sym("fe"), 0n], sym("tc_oid")],
                [sym("=="), [sym("load"), sym("i64"), sym("fe"), 8n], sym("sidx")]
              ],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), sym("op"), 0n],
                  [
                    sym("store"),
                    sym("i64"),
                    sym("fe"),
                    40n,
                    [
                      sym("or"),
                      [sym("and"), [sym("load"), sym("i64"), sym("fe"), 40n], 3n],
                      [sym("shl"), sym("new_st"), 2n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("=="), sym("op"), 1n],
                    [
                      sym("let"),
                      [
                        [sym("vc"), sym("i64"), [sym("load"), sym("i64"), sym("fe"), 32n]],
                        [sym("last"), sym("i64"), [sym("-"), sym("flen"), 1n]]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("rp"),
                        48n,
                        [sym("-"), [sym("load"), sym("i64"), sym("rp"), 48n], sym("vc")]
                      ],
                      [
                        sym("if"),
                        [sym("<"), sym("i"), sym("last")],
                        [
                          sym("memcpy"),
                          sym("fe"),
                          [sym("i64->ptr"), [sym("+"), sym("fptr"), [sym("*"), sym("last"), 48n]]],
                          48n
                        ]
                      ],
                      [sym("store"), sym("i64"), sym("rp"), 96n, sym("last")]
                    ],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), sym("fe"), 0n, 0n],
                      [sym("store"), sym("i64"), sym("fe"), 8n, 0n],
                      [
                        sym("store"),
                        sym("i64"),
                        sym("fe"),
                        40n,
                        [sym("or"), [sym("and"), [sym("load"), sym("i64"), sym("fe"), 40n], 3n], 12n]
                      ]
                    ]
                  ]
                ],
                [sym("break")]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ],
      [sym("call-void"), "rt_lib_eb_unlock", sym("reg")],
      [sym("ret")]
    ],
    [
      sym("routine"),
      "rt_lib_eb_revoke_slot",
      [
        [sym("tc"), sym("i64")],
        [sym("sidx"), sym("i64")],
        [sym("force_p"), sym("i64")],
        [sym("quar_p"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [
            sym("tptr"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n]
          ],
          [sym("sl_a"), sym("i64"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6n]]],
          [sym("sg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sl_a")], 0n]],
          [sym("st"), sym("i64"), [sym("and"), sym("sg"), 255n]],
          [sym("gen"), sym("i64"), [sym("shr"), sym("sg"), 8n]],
          [
            sym("tc_oid"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73728n]], 0n]
          ],
          [sym("reg"), sym("i64"), [sym("call"), "rt_lib_eb_reg"]]
        ],
        [
          sym("if"),
          [sym("=="), sym("st"), 1n],
          [
            sym("progn"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), sym("force_p"), 0n],
                [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sl_a")], 24n], 0n]
              ],
              [sym("ret"), -11n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("sl_a")],
              0n,
              [sym("or"), [sym("shl"), sym("gen"), 8n], 2n]
            ],
            [sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 0n, 1n]
          ],
          [sym("if"), [sym("!="), sym("st"), 3n], [sym("ret"), -12n]]
        ],
        [
          sym("let*"),
          [
            [sym("bptr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sl_a")], 8n]],
            [sym("mlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sl_a")], 16n]],
            [sym("umode"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sl_a")], 40n]],
            [
              sym("rc"),
              sym("i64"),
              [
                sym("if"),
                [sym("=="), sym("umode"), 1n],
                [sym("call"), "rt_pal_munmap_raw", sym("bptr"), sym("mlen")],
                0n
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("rc"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 1n, 0n],
              [
                sym("let"),
                [[sym("sl"), sym("ptr"), [sym("i64->ptr"), sym("sl_a")]]],
                [sym("store"), sym("i64"), sym("sl"), 0n, [sym("shl"), sym("gen"), 8n]],
                [sym("store"), sym("i64"), sym("sl"), 8n, 0n],
                [sym("store"), sym("i64"), sym("sl"), 16n, 0n],
                [sym("store"), sym("i64"), sym("sl"), 24n, 0n],
                [sym("store"), sym("i64"), sym("sl"), 32n, 0n],
                [sym("store"), sym("i64"), sym("sl"), 40n, 0n],
                [sym("store"), sym("i64"), sym("sl"), 48n, 0n]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 73752n]],
                0n,
                [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73752n]], 0n], 1n]
              ],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("quar_p"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 2n, 3n],
              [
                sym("let"),
                [[sym("sl"), sym("ptr"), [sym("i64->ptr"), sym("sl_a")]]],
                [sym("store"), sym("i64"), sym("sl"), 0n, [sym("shl"), sym("gen"), 8n]],
                [sym("store"), sym("i64"), sym("sl"), 8n, 0n],
                [sym("store"), sym("i64"), sym("sl"), 16n, 0n],
                [sym("store"), sym("i64"), sym("sl"), 24n, 0n],
                [sym("store"), sym("i64"), sym("sl"), 32n, 0n],
                [sym("store"), sym("i64"), sym("sl"), 40n, 0n],
                [sym("store"), sym("i64"), sym("sl"), 48n, 0n]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("tc"), 73752n]],
                0n,
                [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73752n]], 0n], 1n]
              ],
              [sym("ret"), -13n]
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("sl_a")],
            0n,
            [sym("or"), [sym("shl"), sym("gen"), 8n], 3n]
          ],
          [sym("call-void"), "rt_lib_eb_f_update", sym("reg"), sym("tc_oid"), sym("sidx"), 0n, 2n],
          [sym("ret"), -13n]
        ]
      ]
    ]
  ];
}

/** R2 ext-bytes C-ABI pin, unpin, revoke, force_revoke_tag, and force_revoke_thread public entrypoints. */
// local
function xaAirRtPalExtBytesRevokeApi(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_ext_bytes_pin",
      [[sym("tok"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_peek_tc"]]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("tc"), 0n], [sym("<="), sym("tok"), 0n]],
          [sym("ret"), -12n]
        ],
        [
          sym("let*"),
          [
            [sym("sidx"), sym("i64"), [sym("and"), sym("tok"), 4095n]],
            [sym("gen"), sym("i64"), [sym("shr"), sym("tok"), 12n]],
            [
              sym("tptr"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n]
            ],
            [
              sym("tcap"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("tptr"), 0n], [sym("u>="), sym("sidx"), sym("tcap")]],
            [sym("ret"), -12n]
          ],
          [
            sym("let"),
            [[sym("sl"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6n]]]]],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), sym("sl"), 0n], [sym("or"), [sym("shl"), sym("gen"), 8n], 1n]],
              [sym("ret"), -12n]
            ],
            [
              sym("let"),
              [[sym("pc"), sym("i64"), [sym("load"), sym("i64"), sym("sl"), 24n]]],
              [sym("if"), [sym("=="), sym("pc"), -1n], [sym("ret"), -5n]],
              [sym("store"), sym("i64"), sym("sl"), 24n, [sym("+"), sym("pc"), 1n]],
              [sym("ret"), 0n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_ext_bytes_unpin",
      [[sym("tok"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_peek_tc"]]],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("tc"), 0n], [sym("<="), sym("tok"), 0n]],
          [sym("ret"), -12n]
        ],
        [
          sym("let*"),
          [
            [sym("sidx"), sym("i64"), [sym("and"), sym("tok"), 4095n]],
            [sym("gen"), sym("i64"), [sym("shr"), sym("tok"), 12n]],
            [
              sym("tptr"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n]
            ],
            [
              sym("tcap"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("tptr"), 0n], [sym("u>="), sym("sidx"), sym("tcap")]],
            [sym("ret"), -12n]
          ],
          [
            sym("let"),
            [[sym("sl"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6n]]]]],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), sym("sl"), 0n], [sym("or"), [sym("shl"), sym("gen"), 8n], 1n]],
              [sym("ret"), -12n]
            ],
            [
              sym("let"),
              [[sym("pc"), sym("i64"), [sym("load"), sym("i64"), sym("sl"), 24n]]],
              [sym("if"), [sym("=="), sym("pc"), 0n], [sym("ret"), -5n]],
              [sym("store"), sym("i64"), sym("sl"), 24n, [sym("-"), sym("pc"), 1n]],
              [sym("ret"), 0n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_ext_bytes_revoke",
      [[sym("tok"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_peek_tc"]]],
        [sym("if"), [sym("<"), sym("tc"), 0n], [sym("ret"), -1n]],
        [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), -12n]],
        [
          sym("if"),
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040n]], 0n], 0n],
          [sym("ret"), -10n]
        ],
        [sym("if"), [sym("<="), sym("tok"), 0n], [sym("ret"), -12n]],
        [
          sym("let*"),
          [
            [sym("sidx"), sym("i64"), [sym("and"), sym("tok"), 4095n]],
            [sym("gen"), sym("i64"), [sym("shr"), sym("tok"), 12n]],
            [
              sym("tptr"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n]
            ],
            [
              sym("tcap"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744n]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("tptr"), 0n], [sym("u>="), sym("sidx"), sym("tcap")]],
            [sym("ret"), -12n]
          ],
          [
            sym("let*"),
            [
              [
                sym("sg"),
                sym("i64"),
                [
                  sym("load"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("sidx"), 6n]]],
                  0n
                ]
              ],
              [sym("st"), sym("i64"), [sym("and"), sym("sg"), 255n]]
            ],
            [
              sym("if"),
              [
                sym("or"),
                [sym("!="), [sym("shr"), sym("sg"), 8n], sym("gen")],
                [sym("and"), [sym("!="), sym("st"), 1n], [sym("!="), sym("st"), 3n]]
              ],
              [sym("ret"), -12n]
            ],
            [sym("tailcall"), "rt_lib_eb_revoke_slot", sym("tc"), sym("sidx"), 0n, 0n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_ext_bytes_force_revoke_tag",
      [[sym("owner_tag"), sym("i64")], [sym("flags_raw"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("flags"), sym("i64"), [sym("and"), sym("flags_raw"), 4294967295n]]],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("flags"), 0n], [sym("!="), sym("flags"), 1n]],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_peek_tc"]]],
          [sym("if"), [sym("<"), sym("tc"), 0n], [sym("ret"), -1n]],
          [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), 0n]],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040n]], 0n], 0n],
            [sym("ret"), -10n]
          ],
          [
            sym("let"),
            [
              [
                sym("tptr"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n]
              ],
              [
                sym("tcap"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744n]], 0n]
              ],
              [sym("i"), sym("i64"), 0n],
              [sym("res"), sym("i64"), 0n]
            ],
            [sym("if"), [sym("=="), sym("tptr"), 0n], [sym("ret"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("tcap")],
              [
                sym("let*"),
                [
                  [sym("sl"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("i"), 6n]]]],
                  [sym("st"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("sl"), 0n], 255n]]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("or"), [sym("=="), sym("st"), 1n], [sym("=="), sym("st"), 3n]],
                    [sym("=="), [sym("load"), sym("i64"), sym("sl"), 32n], sym("owner_tag")]
                  ],
                  [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_lib_eb_revoke_slot", sym("tc"), sym("i"), 1n, sym("flags")], 0n],
                    [sym("set!"), sym("res"), -13n]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_ext_bytes_force_revoke_thread",
      [[sym("flags_raw"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("flags"), sym("i64"), [sym("and"), sym("flags_raw"), 4294967295n]]],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("flags"), 0n], [sym("!="), sym("flags"), 1n]],
          [sym("ret"), -1n]
        ],
        [
          sym("let"),
          [[sym("tc"), sym("i64"), [sym("call"), "rt_lib_eb_peek_tc"]]],
          [sym("if"), [sym("<"), sym("tc"), 0n], [sym("ret"), -1n]],
          [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), 0n]],
          [
            sym("if"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70040n]], 0n], 0n],
            [sym("ret"), -10n]
          ],
          [
            sym("let"),
            [
              [
                sym("tptr"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73736n]], 0n]
              ],
              [
                sym("tcap"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 73744n]], 0n]
              ],
              [sym("i"), sym("i64"), 0n],
              [sym("res"), sym("i64"), 0n]
            ],
            [sym("if"), [sym("=="), sym("tptr"), 0n], [sym("ret"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("i"), sym("tcap")],
              [
                sym("let*"),
                [
                  [sym("sl"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("tptr"), [sym("shl"), sym("i"), 6n]]]],
                  [sym("st"), sym("i64"), [sym("and"), [sym("load"), sym("i64"), sym("sl"), 0n], 255n]]
                ],
                [
                  sym("if"),
                  [sym("or"), [sym("=="), sym("st"), 1n], [sym("=="), sym("st"), 3n]],
                  [
                    sym("if"),
                    [sym("!="), [sym("call"), "rt_lib_eb_revoke_slot", sym("tc"), sym("i"), 1n, sym("flags")], 0n],
                    [sym("set!"), sym("res"), -13n]
                  ]
                ]
              ],
              [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
            ],
            [sym("ret"), sym("res")]
          ]
        ]
      ]
    ]
  ];
}

/** No-TC page-safe SIMD c-str length and single-byte scan helpers for zero-copy export-c leaves. */
// local
function xaAirRtPalLibCstrLenByte(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_cstr_len",
      [[sym("p"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [sym("if"), [sym("=="), sym("p"), 0n], [sym("ret"), -1n]],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("let*"),
            [
              [sym("aligned"), sym("i64"), [sym("and"), sym("p"), -16n]],
              [sym("off"), sym("i64"), [sym("and"), sym("p"), 15n]],
              [sym("vz"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 0n]],
              [
                sym("m0"),
                sym("i64"),
                [
                  sym("shr"),
                  [
                    sym("vmask"),
                    [
                      sym("veq"),
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], [sym("i64->ptr"), sym("aligned")], 0n],
                      sym("vz")
                    ]
                  ],
                  sym("off")
                ]
              ]
            ],
            [sym("if"), [sym("!="), sym("m0"), 0n], [sym("ret"), [sym("ctz"), sym("m0")]]],
            [
              sym("let"),
              [
                [sym("n"), sym("i64"), [sym("-"), 16n, sym("off")]],
                [
                  sym("m1"),
                  sym("i64"),
                  [
                    sym("vmask"),
                    [
                      sym("veq"),
                      [sym("vload"), [sym("vec"), sym("i8"), 16n], [sym("i64->ptr"), sym("aligned")], 16n],
                      sym("vz")
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("!="), sym("m1"), 0n], [sym("ret"), [sym("+"), sym("n"), [sym("ctz"), sym("m1")]]]],
              [
                sym("let"),
                [[sym("q"), sym("i64"), [sym("+"), sym("aligned"), 32n]]],
                [sym("set!"), sym("n"), [sym("+"), sym("n"), 16n]],
                [
                  sym("if"),
                  [sym("!="), [sym("and"), sym("q"), 16n], 0n],
                  [
                    sym("progn"),
                    [
                      sym("let"),
                      [
                        [
                          sym("m2"),
                          sym("i64"),
                          [
                            sym("vmask"),
                            [
                              sym("veq"),
                              [sym("vload"), [sym("vec"), sym("i8"), 16n], [sym("i64->ptr"), sym("q")], 0n],
                              sym("vz")
                            ]
                          ]
                        ]
                      ],
                      [sym("if"), [sym("!="), sym("m2"), 0n], [sym("ret"), [sym("+"), sym("n"), [sym("ctz"), sym("m2")]]]]
                    ],
                    [sym("set!"), sym("q"), [sym("+"), sym("q"), 16n]],
                    [sym("set!"), sym("n"), [sym("+"), sym("n"), 16n]]
                  ]
                ],
                [
                  sym("while"),
                  [sym("<"), sym("n"), 16777216n],
                  [
                    sym("let"),
                    [
                      [
                        sym("v0"),
                        [sym("vec"), sym("i8"), 16n],
                        [
                          sym("veq"),
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], [sym("i64->ptr"), sym("q")], 0n],
                          sym("vz")
                        ]
                      ],
                      [
                        sym("v1"),
                        [sym("vec"), sym("i8"), 16n],
                        [
                          sym("veq"),
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], [sym("i64->ptr"), sym("q")], 16n],
                          sym("vz")
                        ]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("!="), [sym("vmask"), [sym("vor"), sym("v0"), sym("v1")]], 0n],
                      [
                        sym("let*"),
                        [
                          [sym("ma"), sym("i64"), [sym("vmask"), sym("v0")]],
                          [
                            sym("res"),
                            sym("i64"),
                            [
                              sym("if"),
                              [sym("!="), sym("ma"), 0n],
                              [sym("+"), sym("n"), [sym("ctz"), sym("ma")]],
                              [sym("+"), [sym("+"), sym("n"), 16n], [sym("ctz"), [sym("vmask"), sym("v1")]]]
                            ]
                          ]
                        ],
                        [sym("ret"), [sym("if"), [sym("<"), sym("res"), 16777216n], sym("res"), -1n]]
                      ]
                    ]
                  ],
                  [sym("set!"), sym("q"), [sym("+"), sym("q"), 32n]],
                  [sym("set!"), sym("n"), [sym("+"), sym("n"), 32n]]
                ],
                [sym("ret"), -1n]
              ]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("n"), sym("i64"), 0n]],
            [
              sym("while"),
              [sym("<"), sym("n"), 16777216n],
              [
                sym("if"),
                [
                  sym("=="),
                  [
                    sym("zext"),
                    sym("i64"),
                    [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("p"), sym("n")]], 0n]
                  ],
                  0n
                ],
                [sym("ret"), sym("n")]
              ],
              [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
            ],
            [sym("ret"), -1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_cstr_find_byte_raw",
      [
        [sym("sp"), sym("ptr")],
        [sym("pos"), sym("i64")],
        [sym("slen"), sym("i64")],
        [sym("target"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("impl"),
        [
          sym("x86-64"),
          [
            sym("if"),
            [sym("<="), [sym("+"), sym("pos"), 16n], sym("slen")],
            [
              sym("let*"),
              [
                [
                  sym("vt"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("vbcast"), [sym("vec"), sym("i8"), 16n], sym("target")]
                ],
                [
                  sym("m0"),
                  sym("i64"),
                  [
                    sym("vmask"),
                    [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pos")], sym("vt")]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("m0"), 0n],
                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m0")]], 3n]]]
              ],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16n]],
              [
                sym("while"),
                [sym("<="), [sym("+"), sym("pos"), 32n], sym("slen")],
                [
                  sym("let"),
                  [
                    [
                      sym("v0"),
                      [sym("vec"), sym("i8"), 16n],
                      [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pos")], sym("vt")]
                    ],
                    [
                      sym("v1"),
                      [sym("vec"), sym("i8"), 16n],
                      [
                        sym("veq"),
                        [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), [sym("+"), sym("pos"), 16n]],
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
                        [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("ma")]], 3n]]],
                        [
                          sym("ret"),
                          [
                            sym("fix-word"),
                            [sym("shl"), [sym("+"), [sym("+"), sym("pos"), 16n], [sym("ctz"), [sym("vmask"), sym("v1")]]], 3n]
                          ]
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
                  sym("let"),
                  [
                    [
                      sym("m1"),
                      sym("i64"),
                      [
                        sym("vmask"),
                        [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pos")], sym("vt")]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("m1"), 0n],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m1")]], 3n]]]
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
                    [sym("tpos"), sym("i64"), [sym("-"), sym("slen"), 16n]],
                    [
                      sym("mt"),
                      sym("i64"),
                      [
                        sym("shr"),
                        [
                          sym("vmask"),
                          [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("tpos")], sym("vt")]
                        ],
                        [sym("-"), sym("pos"), sym("tpos")]
                      ]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("!="), sym("mt"), 0n],
                    [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("mt")]], 3n]]]
                  ]
                ]
              ],
              [sym("ret"), [sym("i64->val"), -8n]]
            ]
          ],
          [
            sym("if"),
            [sym(">="), sym("slen"), 16n],
            [
              sym("let*"),
              [
                [sym("tpos"), sym("i64"), [sym("-"), sym("slen"), 16n]],
                [
                  sym("vt"),
                  [sym("vec"), sym("i8"), 16n],
                  [sym("vbcast"), [sym("vec"), sym("i8"), 16n], sym("target")]
                ],
                [
                  sym("mt"),
                  sym("i64"),
                  [
                    sym("shr"),
                    [
                      sym("vmask"),
                      [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("tpos")], sym("vt")]
                    ],
                    [sym("-"), sym("pos"), sym("tpos")]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("mt"), 0n],
                [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("mt")]], 3n]]]
              ],
              [sym("ret"), [sym("i64->val"), -8n]]
            ]
          ],
          [
            sym("while"),
            [sym("<"), sym("pos"), sym("slen")],
            [
              sym("if"),
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                sym("target")
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3n]]]
            ],
            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
          ],
          [sym("ret"), [sym("i64->val"), -8n]]
        ],
        [
          sym("portable"),
          [
            sym("while"),
            [sym("<"), sym("pos"), sym("slen")],
            [
              sym("if"),
              [
                sym("=="),
                [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]],
                sym("target")
              ],
              [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3n]]]
            ],
            [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
          ],
          [sym("ret"), [sym("i64->val"), -8n]]
        ]
      ]
    ]
  ];
}

/** No-TC zero-copy string-find and string-eq-at helpers accepting borrowed c-str descriptors or static strings. */
// local
function xaAirRtPalLibCstrFind(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_cstr_find_multi",
      [
        [sym("hp"), sym("ptr")],
        [sym("hlen"), sym("i64")],
        [sym("np"), sym("ptr")],
        [sym("nlen"), sym("i64")],
        [sym("si"), sym("i64")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [[sym("lim"), sym("i64"), [sym("-"), sym("hlen"), sym("nlen")]]],
        [sym("if"), [sym(">"), sym("si"), sym("lim")], [sym("ret"), [sym("i64->val"), -8n]]],
        [
          sym("let"),
          [
            [sym("last"), sym("i64"), [sym("-"), sym("nlen"), 1n]],
            [sym("c0"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0n]]],
            [
              sym("cl"),
              sym("i64"),
              [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), [sym("-"), sym("nlen"), 1n]]]
            ]
          ],
          [
            sym("impl"),
            [
              sym("x86-64"),
              [
                sym("if"),
                [sym("<="), [sym("+"), sym("si"), 15n], sym("lim")],
                [
                  sym("let"),
                  [
                    [sym("vc0"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], sym("c0")]],
                    [sym("vcl"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], sym("cl")]]
                  ],
                  [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("si"), 15n], sym("lim")],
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
                              [sym("veq"), [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("hp"), sym("si")], sym("vc0")]
                            ],
                            [
                              sym("vmask"),
                              [
                                sym("veq"),
                                [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("hp"), [sym("+"), sym("si"), sym("last")]],
                                sym("vcl")
                              ]
                            ]
                          ]
                        ]
                      ],
                      [
                        sym("while"),
                        [sym("!="), sym("m"), 0n],
                        [
                          sym("let"),
                          [[sym("cand"), sym("i64"), [sym("+"), sym("si"), [sym("ctz"), sym("m")]]]],
                          [
                            sym("if"),
                            [sym("=="), sym("nlen"), 2n],
                            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("cand"), 3n]]]
                          ],
                          [
                            sym("let"),
                            [[sym("ok"), sym("i64"), 1n], [sym("k"), sym("i64"), 1n]],
                            [
                              sym("while"),
                              [sym("<="), [sym("+"), sym("k"), 8n], sym("last")],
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
                                [sym("<"), sym("k"), sym("last")],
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
                        ],
                        [sym("set!"), sym("m"), [sym("and"), sym("m"), [sym("-"), sym("m"), 1n]]]
                      ]
                    ],
                    [sym("set!"), sym("si"), [sym("+"), sym("si"), 16n]]
                  ]
                ]
              ]
            ],
            [sym("portable"), [sym("progn")]]
          ],
          [
            sym("while"),
            [sym("<="), sym("si"), sym("lim")],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), sym("si")]], sym("c0")],
                [
                  sym("=="),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("si"), sym("last")]]],
                  sym("cl")
                ]
              ],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym("=="), sym("nlen"), 2n],
                  [sym("ret"), [sym("fix-word"), [sym("shl"), sym("si"), 3n]]]
                ],
                [
                  sym("let"),
                  [[sym("ok"), sym("i64"), 1n], [sym("k"), sym("i64"), 1n]],
                  [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("k"), 8n], sym("last")],
                    [
                      sym("if"),
                      [
                        sym("!="),
                        [sym("load"), sym("i64"), sym("hp"), [sym("+"), sym("si"), sym("k")]],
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
                      [sym("<"), sym("k"), sym("last")],
                      [
                        sym("if"),
                        [
                          sym("!="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("hp"), [sym("+"), sym("si"), sym("k")]]],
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
                    [sym("ret"), [sym("fix-word"), [sym("shl"), sym("si"), 3n]]]
                  ]
                ]
              ]
            ],
            [sym("set!"), sym("si"), [sym("+"), sym("si"), 1n]]
          ],
          [sym("ret"), [sym("i64->val"), -8n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_cstr_find",
      [[sym("hay"), sym("val")], [sym("needle"), sym("val")], [sym("start"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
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
          [sym("ret"), [sym("i64->val"), 15n]]
        ],
        [
          sym("let*"),
          [
            [sym("hlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 6n]],
            [sym("nlen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wn")], 6n]],
            [sym("si"), sym("i64"), [sym("sar"), sym("ws"), 3n]]
          ],
          [sym("if"), [sym("<"), sym("si"), 0n], [sym("set!"), sym("si"), 0n]],
          [
            sym("if"),
            [sym("=="), sym("nlen"), 0n],
            [
              sym("ret"),
              [
                sym("if"),
                [sym(">"), sym("si"), sym("hlen")],
                [sym("i64->val"), -8n],
                [sym("fix-word"), [sym("shl"), sym("si"), 3n]]
              ]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("hh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], -2n]],
              [sym("nh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wn")], -2n]],
              [
                sym("hp"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("if"),
                    [sym("<"), sym("hh"), 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wh")], 14n],
                    [sym("+"), sym("wh"), 14n]
                  ]
                ]
              ],
              [
                sym("np"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("if"),
                    [sym("<"), sym("nh"), 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wn")], 14n],
                    [sym("+"), sym("wn"), 14n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("nlen"), 1n],
              [
                sym("progn"),
                [sym("if"), [sym(">="), sym("si"), sym("hlen")], [sym("ret"), [sym("i64->val"), -8n]]],
                [
                  sym("tailcall"),
                  "rt_lib_cstr_find_byte_raw",
                  sym("hp"),
                  sym("si"),
                  sym("hlen"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("np"), 0n]]
                ]
              ]
            ],
            [
              sym("tailcall"),
              "rt_lib_cstr_find_multi",
              sym("hp"),
              sym("hlen"),
              sym("np"),
              sym("nlen"),
              sym("si")
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_cstr_eq_at",
      [[sym("s"), sym("val")], [sym("idx"), sym("val")], [sym("sub"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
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
            sym("!="),
            [
              sym("and"),
              [sym("or"), [sym("or"), [sym("xor"), sym("ws"), 2n], [sym("xor"), sym("wsub"), 2n]], sym("wi")],
              7n
            ],
            0n
          ],
          [sym("ret"), [sym("i64->val"), 15n]]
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
            sym("let*"),
            [
              [
                sym("tv"),
                sym("val"),
                [sym("load"), sym("val"), [sym("i64->ptr"), [sym("sym-addr"), "rt_val_t"]], 0n]
              ],
              [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2n]],
              [sym("bh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsub")], -2n]],
              [
                sym("a"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("+"),
                    [
                      sym("if"),
                      [sym("<"), sym("sh"), 0n],
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14n],
                      [sym("+"), sym("ws"), 14n]
                    ],
                    sym("i")
                  ]
                ]
              ],
              [
                sym("b"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("if"),
                    [sym("<"), sym("bh"), 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wsub")], 14n],
                    [sym("+"), sym("wsub"), 14n]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("<"), sym("n"), 16n],
              [
                sym("progn"),
                [
                  sym("if"),
                  [sym(">="), sym("n"), 8n],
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
                            [sym("load"), sym("i64"), sym("a"), [sym("-"), sym("n"), 8n]],
                            [sym("load"), sym("i64"), sym("b"), [sym("-"), sym("n"), 8n]]
                          ]
                        ],
                        0n
                      ],
                      sym("tv"),
                      [null]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("n"), 4n],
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
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("a"), [sym("-"), sym("n"), 4n]]],
                            [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("b"), [sym("-"), sym("n"), 4n]]]
                          ]
                        ],
                        0n
                      ],
                      sym("tv"),
                      [null]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym(">="), sym("n"), 2n],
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
                            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("a"), [sym("-"), sym("n"), 2n]]],
                            [sym("zext"), sym("i64"), [sym("load"), sym("i16"), sym("b"), [sym("-"), sym("n"), 2n]]]
                          ]
                        ],
                        0n
                      ],
                      sym("tv"),
                      [null]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), sym("n"), 1n],
                  [
                    sym("ret"),
                    [
                      sym("select"),
                      [
                        sym("=="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("a"), 0n]],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b"), 0n]]
                      ],
                      sym("tv"),
                      [null]
                    ]
                  ]
                ],
                [sym("ret"), sym("tv")]
              ]
            ],
            [
              sym("let"),
              [[sym("k"), sym("i64"), 0n]],
              [
                sym("impl"),
                [
                  sym("x86-64"),
                  [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("k"), 16n], sym("n")],
                    [
                      sym("if"),
                      [
                        sym("!="),
                        [
                          sym("vmask"),
                          [
                            sym("veq"),
                            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), sym("k")],
                            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), sym("k")]
                          ]
                        ],
                        65535n
                      ],
                      [sym("ret"), [null]]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 16n]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("!="),
                      [
                        sym("vmask"),
                        [
                          sym("veq"),
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("a"), [sym("-"), sym("n"), 16n]],
                          [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("b"), [sym("-"), sym("n"), 16n]]
                        ]
                      ],
                      65535n
                    ],
                    [sym("ret"), [null]]
                  ],
                  [sym("ret"), sym("tv")]
                ],
                [
                  sym("portable"),
                  [
                    sym("while"),
                    [sym("<="), [sym("+"), sym("k"), 8n], sym("n")],
                    [
                      sym("if"),
                      [
                        sym("!="),
                        [sym("load"), sym("i64"), sym("a"), sym("k")],
                        [sym("load"), sym("i64"), sym("b"), sym("k")]
                      ],
                      [sym("ret"), [null]]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 8n]]
                  ],
                  [
                    sym("while"),
                    [sym("<"), sym("k"), sym("n")],
                    [
                      sym("if"),
                      [
                        sym("!="),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("a"), sym("k")]],
                        [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("b"), sym("k")]]
                      ],
                      [sym("ret"), [null]]
                    ],
                    [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
                  ],
                  [sym("ret"), sym("tv")]
                ]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** No-TC zero-copy byte/whitespace/JSON/HTML scanner helpers for c-str export-c leaves. */
// local
function xaAirRtPalLibCstrScan(): unknown {
  return [
    [
      sym("routine"),
      "rt_lib_cstr_find_byte",
      [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("byte_v"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]],
          [sym("wb"), sym("i64"), [sym("val->i64"), sym("byte_v")]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2n], [sym("or"), sym("wstart"), sym("wb")]], 7n],
            0n
          ],
          [sym("ret"), [sym("i64->val"), 15n]]
        ],
        [
          sym("let"),
          [
            [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3n]],
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]
          ],
          [sym("if"), [sym("<"), sym("pos"), 0n], [sym("ret"), [sym("i64->val"), 15n]]],
          [sym("if"), [sym(">="), sym("pos"), sym("slen")], [sym("ret"), [sym("i64->val"), -8n]]],
          [
            sym("let*"),
            [
              [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2n]],
              [
                sym("sp"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("if"),
                    [sym("<"), sym("sh"), 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14n],
                    [sym("+"), sym("ws"), 14n]
                  ]
                ]
              ]
            ],
            [
              sym("tailcall"),
              "rt_lib_cstr_find_byte_raw",
              sym("sp"),
              sym("pos"),
              sym("slen"),
              [sym("and"), [sym("sar"), sym("wb"), 3n], 255n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_cstr_find_byte_in",
      [
        [sym("s"), sym("val")],
        [sym("start"), sym("val")],
        [sym("end"), sym("val")],
        [sym("ch"), sym("val")]
      ],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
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
          [sym("ret"), [sym("i64->val"), 15n]]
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
          [sym("if"), [sym("=="), sym("lo"), sym("hi")], [sym("ret"), [sym("i64->val"), -8n]]],
          [
            sym("let*"),
            [
              [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2n]],
              [
                sym("sp"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("if"),
                    [sym("<"), sym("sh"), 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14n],
                    [sym("+"), sym("ws"), 14n]
                  ]
                ]
              ]
            ],
            [
              sym("tailcall"),
              "rt_lib_cstr_find_byte_raw",
              sym("sp"),
              sym("lo"),
              sym("hi"),
              [sym("and"), [sym("sar"), sym("wch"), 3n], 255n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_cstr_skip_ws",
      [[sym("s"), sym("val")], [sym("start"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2n], sym("wstart")], 7n], 0n],
          [sym("ret"), [sym("i64->val"), 15n]]
        ],
        [
          sym("let"),
          [
            [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3n]],
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]
          ],
          [sym("if"), [sym("<"), sym("pos"), 0n], [sym("ret"), [sym("i64->val"), 15n]]],
          [
            sym("if"),
            [sym(">="), sym("pos"), sym("slen")],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3n]]]
          ],
          [
            sym("let*"),
            [
              [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2n]],
              [
                sym("sp"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("if"),
                    [sym("<"), sym("sh"), 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14n],
                    [sym("+"), sym("ws"), 14n]
                  ]
                ]
              ]
            ],
            [
              sym("while"),
              [sym("<"), sym("pos"), sym("slen")],
              [
                sym("let"),
                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("c"), 32n],
                    [
                      sym("and"),
                      [sym("!="), sym("c"), 9n],
                      [sym("and"), [sym("!="), sym("c"), 10n], [sym("!="), sym("c"), 13n]]
                    ]
                  ],
                  [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3n]]]
                ]
              ],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("slen"), 3n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_cstr_find_json_special",
      [[sym("s"), sym("val")], [sym("start"), sym("val")], [sym("end"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("a"), sym("i64"), [sym("val->i64"), sym("start")]],
          [sym("b"), sym("i64"), [sym("val->i64"), sym("end")]]
        ],
        [
          sym("if"),
          [
            sym("!="),
            [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2n], [sym("or"), sym("a"), sym("b")]], 7n],
            0n
          ],
          [sym("ret"), [sym("i64->val"), 15n]]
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
            [sym("=="), sym("lo"), sym("hi")],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("hi"), 3n]]]
          ],
          [
            sym("let*"),
            [
              [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2n]],
              [
                sym("sp"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("if"),
                    [sym("<"), sym("sh"), 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14n],
                    [sym("+"), sym("ws"), 14n]
                  ]
                ]
              ]
            ],
            [
              sym("impl"),
              [
                sym("x86-64"),
                [
                  sym("if"),
                  [sym("<="), [sym("+"), sym("lo"), 16n], sym("hi")],
                  [
                    sym("let"),
                    [
                      [sym("v32"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 32n]],
                      [sym("vq"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 34n]],
                      [sym("vs"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 92n]]
                    ],
                    [
                      sym("while"),
                      [sym("<="), [sym("+"), sym("lo"), 16n], sym("hi")],
                      [
                        sym("let*"),
                        [
                          [
                            sym("w"),
                            [sym("vec"), sym("i8"), 16n],
                            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("lo")]
                          ],
                          [
                            sym("m"),
                            sym("i64"),
                            [
                              sym("vmask"),
                              [
                                sym("vor"),
                                [sym("vgt"), sym("v32"), sym("w")],
                                [sym("vor"), [sym("veq"), sym("w"), sym("vq")], [sym("veq"), sym("w"), sym("vs")]]
                              ]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("m"), 0n],
                          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("lo"), [sym("ctz"), sym("m")]], 3n]]]
                        ]
                      ],
                      [sym("set!"), sym("lo"), [sym("+"), sym("lo"), 16n]]
                    ]
                  ]
                ]
              ],
              [sym("portable"), [sym("progn")]]
            ],
            [
              sym("while"),
              [sym("<"), sym("lo"), sym("hi")],
              [
                sym("let"),
                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("lo")]]]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("<"), sym("c"), 32n],
                    [sym(">="), sym("c"), 128n],
                    [sym("=="), sym("c"), 34n],
                    [sym("=="), sym("c"), 92n]
                  ],
                  [sym("ret"), [sym("fix-word"), [sym("shl"), sym("lo"), 3n]]]
                ]
              ],
              [sym("set!"), sym("lo"), [sym("+"), sym("lo"), 1n]]
            ],
            [sym("ret"), [sym("fix-word"), [sym("shl"), sym("hi"), 3n]]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_lib_cstr_find_html_special",
      [[sym("s"), sym("val")], [sym("start"), sym("val")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let"),
        [
          [sym("ws"), sym("i64"), [sym("val->i64"), sym("s")]],
          [sym("wstart"), sym("i64"), [sym("val->i64"), sym("start")]]
        ],
        [
          sym("if"),
          [sym("!="), [sym("and"), [sym("or"), [sym("xor"), sym("ws"), 2n], sym("wstart")], 7n], 0n],
          [sym("ret"), [sym("i64->val"), 15n]]
        ],
        [
          sym("let"),
          [
            [sym("pos"), sym("i64"), [sym("sar"), sym("wstart"), 3n]],
            [sym("slen"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 6n]]
          ],
          [sym("if"), [sym("<"), sym("pos"), 0n], [sym("set!"), sym("pos"), 0n]],
          [sym("if"), [sym(">="), sym("pos"), sym("slen")], [sym("ret"), [sym("i64->val"), -8n]]],
          [
            sym("let*"),
            [
              [sym("sh"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], -2n]],
              [
                sym("sp"),
                sym("ptr"),
                [
                  sym("i64->ptr"),
                  [
                    sym("if"),
                    [sym("<"), sym("sh"), 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ws")], 14n],
                    [sym("+"), sym("ws"), 14n]
                  ]
                ]
              ]
            ],
            [
              sym("impl"),
              [
                sym("x86-64"),
                [
                  sym("if"),
                  [sym("<="), [sym("+"), sym("pos"), 16n], sym("slen")],
                  [
                    sym("let"),
                    [
                      [sym("k34"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 34n]],
                      [sym("k1"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 1n]],
                      [sym("k39"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 39n]],
                      [sym("k2"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 2n]],
                      [sym("k62"), [sym("vec"), sym("i8"), 16n], [sym("vbcast"), [sym("vec"), sym("i8"), 16n], 62n]]
                    ],
                    [
                      sym("while"),
                      [sym("<="), [sym("+"), sym("pos"), 16n], sym("slen")],
                      [
                        sym("let*"),
                        [
                          [
                            sym("v"),
                            [sym("vec"), sym("i8"), 16n],
                            [sym("vload"), [sym("vec"), sym("i8"), 16n], sym("sp"), sym("pos")]
                          ],
                          [
                            sym("m"),
                            sym("i64"),
                            [
                              sym("vmask"),
                              [
                                sym("vor"),
                                [sym("veq"), sym("v"), sym("k34")],
                                [
                                  sym("vor"),
                                  [sym("veq"), [sym("vor"), sym("v"), sym("k1")], sym("k39")],
                                  [sym("veq"), [sym("vor"), sym("v"), sym("k2")], sym("k62")]
                                ]
                              ]
                            ]
                          ]
                        ],
                        [
                          sym("if"),
                          [sym("!="), sym("m"), 0n],
                          [sym("ret"), [sym("fix-word"), [sym("shl"), [sym("+"), sym("pos"), [sym("ctz"), sym("m")]], 3n]]]
                        ]
                      ],
                      [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 16n]]
                    ]
                  ]
                ]
              ],
              [sym("portable"), [sym("progn")]]
            ],
            [
              sym("while"),
              [sym("<"), sym("pos"), sym("slen")],
              [
                sym("let"),
                [[sym("c"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i8"), sym("sp"), sym("pos")]]]],
                [
                  sym("if"),
                  [
                    sym("or"),
                    [sym("=="), sym("c"), 34n],
                    [sym("=="), [sym("or"), sym("c"), 1n], 39n],
                    [sym("=="), [sym("or"), sym("c"), 2n], 62n]
                  ],
                  [sym("ret"), [sym("fix-word"), [sym("shl"), sym("pos"), 3n]]]
                ]
              ],
              [sym("set!"), sym("pos"), [sym("+"), sym("pos"), 1n]]
            ],
            [sym("ret"), [sym("i64->val"), -8n]]
          ]
        ]
      ]
    ]
  ];
}

/** Return linearizable --lib lifecycle routines (rt_lib_lifecycle_lock, init, attach, detach, shutdown, last_error). */
export function xaAirRtPalLibRoutines(): unknown {
  const __th_1 = xaAirRtPalLibShutdownAndError();
  const __th_2 = xaAppendFast(xaAirRtPalLibCstrScan(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtPalLibCstrFind(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtPalLibCstrLenByte(), __th_3);
  const __th_5 = xaAppendFast(xaAirRtPalExtBytesRevokeApi(), __th_4);
  const __th_6 = xaAppendFast(xaAirRtPalExtBytesRevoke(), __th_5);
  const __th_7 = xaAppendFast(xaAirRtPalExtBytesReg(), __th_6);
  const __th_8 = xaAppendFast(xaAirRtPalExtBytesVaRel(), __th_7);
  const __th_9 = xaAppendFast(xaAirRtPalExtBytesVa(), __th_8);
  const __th_10 = xaAppendFast(xaAirRtPalExtBytesCore(), __th_9);
  const __th_11 = xaAppendFast(xaAirRtPalFfiHandlesCtl(), __th_10);
  const __th_12 = xaAppendFast(xaAirRtPalFfiHandlesRw(), __th_11);
  const __th_13 = xaAppendFast(xaAirRtPalLibStopThreads(), __th_12);
  const __th_14 = xaAppendFast(xaAirRtPalLibStopPool(), __th_13);
  const __th_15 = xaAppendFast(xaAirRtPalLibReapAndFree(), __th_14);
  const __th_16 = xaAppendFast(xaAirRtPalLibWakeAndEvict(), __th_15);
  const __th_17 = xaAppendFast(xaAirRtPalLibDetachAndStopCheck(), __th_16);
  const __th_18 = xaAppendFast(xaAirRtPalLibInitAndAttach(), __th_17);
  const __th_19 = xaAppendFast(xaAirRtPalLibInitAndRollback(), __th_18);
  const __th_20 = xaAppendFast(xaAirRtPalLibThreadContexts(), __th_19);
  const __th_21 = xaAppendFast(xaAirRtPalLibMessagesAndActors(), __th_20);
  return xaAppendFast(xaAirRtPalLibLifecycleState(), __th_21);
}

/** Provide fd I/O and normalize path and fd stat results. */
// local
function xaAirRtPalFsFileIo(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_open",
      [[sym("path"), sym("i64")], [sym("pal_flags"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("os_fl"), sym("i64"), [sym("call"), "rt_pal_map_open_flags", sym("pal_flags")]]],
        [
          sym("impl"),
          [
            sym("apple"),
            [
              sym("let"),
              [
                [
                  sym("fd"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [sym("call-ext-raw"), "open", 2n, sym("path"), sym("os_fl"), sym("mode")]
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("fd"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [sym("ret"), sym("fd")]
            ]
          ],
          [
            sym("portable"),
            [sym("ret"), [sym("sys"), sym("openat"), -100n, sym("path"), sym("os_fl"), sym("mode")]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_close",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [sym("sext"), sym("i64"), [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "close", 0n, sym("fd")]]]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("close"), sym("fd")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_read",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("call-ext-raw"), "read", 0n, sym("fd"), sym("buf"), sym("n")]]],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("rc")]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("read"), sym("fd"), sym("buf"), sym("n")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_write",
      [[sym("fd"), sym("i64")], [sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("rc"), sym("i64"), [sym("call-ext-raw"), "write", 0n, sym("fd"), sym("buf"), sym("n")]]],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("rc")]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("write"), sym("fd"), sym("buf"), sym("n")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_stat",
      [[sym("path"), sym("i64")], [sym("nofollow"), sym("i64")], [sym("out_i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("sb_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 160n]]],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("nofollow"), 0n],
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "lstat", 0n, sym("path"), sym("sb_i")]]
                  ],
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "stat", 0n, sym("path"), sym("sb_i")]]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [
              sym("let*"),
              [
                [sym("sbp"), sym("ptr"), [sym("i64->ptr"), sym("sb_i")]],
                [sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]],
                [sym("sdev"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("sbp"), 0n]]]
              ],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                0n,
                [sym("zext"), sym("i32"), [sym("load"), sym("i16"), sym("sbp"), 4n]]
              ],
              [sym("store"), sym("i32"), sym("out"), 4n, [sym("trunc"), sym("i32"), 0n]],
              [sym("store"), sym("i64"), sym("out"), 8n, [sym("load"), sym("i64"), sym("sbp"), 96n]],
              [sym("store"), sym("i64"), sym("out"), 16n, [sym("load"), sym("i64"), sym("sbp"), 48n]],
              [sym("store"), sym("i64"), sym("out"), 24n, [sym("load"), sym("i64"), sym("sbp"), 56n]],
              [sym("store"), sym("i64"), sym("out"), 32n, [sym("load"), sym("i64"), sym("sbp"), 8n]],
              [
                sym("store"),
                sym("i64"),
                sym("out"),
                40n,
                [
                  sym("or"),
                  [sym("shl"), [sym("and"), [sym("shr"), sym("sdev"), 24n], 255n], 32n],
                  [sym("and"), sym("sdev"), 16777215n]
                ]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("tmp"), sym("ptr"), [sym("alloca"), 48n]],
              [sym("rc"), sym("i64"), [sym("call"), "rt_w1s_stat_path", sym("path"), sym("nofollow"), sym("tmp")]]
            ],
            [sym("if"), [sym("!="), sym("rc"), 0n], [sym("ret"), sym("rc")]],
            [
              sym("let"),
              [[sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]]],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                0n,
                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("tmp"), 0n]]
              ],
              [sym("store"), sym("i32"), sym("out"), 4n, [sym("trunc"), sym("i32"), 0n]],
              [sym("store"), sym("i64"), sym("out"), 8n, [sym("load"), sym("i64"), sym("tmp"), 8n]],
              [sym("store"), sym("i64"), sym("out"), 16n, [sym("load"), sym("i64"), sym("tmp"), 16n]],
              [sym("store"), sym("i64"), sym("out"), 24n, 0n],
              [sym("store"), sym("i64"), sym("out"), 32n, [sym("load"), sym("i64"), sym("tmp"), 24n]],
              [sym("store"), sym("i64"), sym("out"), 40n, [sym("load"), sym("i64"), sym("tmp"), 32n]],
              [sym("ret"), 0n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_fstat",
      [[sym("fd"), sym("i64")], [sym("out_i"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("sb_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 160n]]],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fstat", 0n, sym("fd"), sym("sb_i")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [
              sym("let*"),
              [
                [sym("sbp"), sym("ptr"), [sym("i64->ptr"), sym("sb_i")]],
                [sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]],
                [sym("sdev"), sym("i64"), [sym("zext"), sym("i64"), [sym("load"), sym("i32"), sym("sbp"), 0n]]]
              ],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                0n,
                [sym("zext"), sym("i32"), [sym("load"), sym("i16"), sym("sbp"), 4n]]
              ],
              [sym("store"), sym("i32"), sym("out"), 4n, [sym("trunc"), sym("i32"), 0n]],
              [sym("store"), sym("i64"), sym("out"), 8n, [sym("load"), sym("i64"), sym("sbp"), 96n]],
              [sym("store"), sym("i64"), sym("out"), 16n, [sym("load"), sym("i64"), sym("sbp"), 48n]],
              [sym("store"), sym("i64"), sym("out"), 24n, [sym("load"), sym("i64"), sym("sbp"), 56n]],
              [sym("store"), sym("i64"), sym("out"), 32n, [sym("load"), sym("i64"), sym("sbp"), 8n]],
              [
                sym("store"),
                sym("i64"),
                sym("out"),
                40n,
                [
                  sym("or"),
                  [sym("shl"), [sym("and"), [sym("shr"), sym("sdev"), 24n], 255n], 32n],
                  [sym("and"), sym("sdev"), 16777215n]
                ]
              ],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("tmp"), sym("ptr"), [sym("alloca"), 48n]],
              [sym("rc"), sym("i64"), [sym("call"), "rt_w1s_stat_fd", sym("fd"), sym("tmp")]]
            ],
            [sym("if"), [sym("!="), sym("rc"), 0n], [sym("ret"), sym("rc")]],
            [
              sym("let"),
              [[sym("out"), sym("ptr"), [sym("i64->ptr"), sym("out_i")]]],
              [
                sym("store"),
                sym("i32"),
                sym("out"),
                0n,
                [sym("trunc"), sym("i32"), [sym("load"), sym("i64"), sym("tmp"), 0n]]
              ],
              [sym("store"), sym("i32"), sym("out"), 4n, [sym("trunc"), sym("i32"), 0n]],
              [sym("store"), sym("i64"), sym("out"), 8n, [sym("load"), sym("i64"), sym("tmp"), 8n]],
              [sym("store"), sym("i64"), sym("out"), 16n, [sym("load"), sym("i64"), sym("tmp"), 16n]],
              [sym("store"), sym("i64"), sym("out"), 24n, 0n],
              [sym("store"), sym("i64"), sym("out"), 32n, [sym("load"), sym("i64"), sym("tmp"), 24n]],
              [sym("store"), sym("i64"), sym("out"), 40n, [sym("load"), sym("i64"), sym("tmp"), 32n]],
              [sym("ret"), 0n]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Wrap path operations and descriptor flag changes in the PAL ABI. */
// local
function xaAirRtPalFsPathsAndFlags(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_mkdir",
      [[sym("path"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "mkdir", 0n, sym("path"), sym("mode")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("mkdirat"), -100n, sym("path"), sym("mode")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_unlink",
      [[sym("path"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "unlink", 0n, sym("path")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("unlinkat"), -100n, sym("path"), 0n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_rename",
      [[sym("src"), sym("i64")], [sym("dst"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "rename", 0n, sym("src"), sym("dst")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("renameat"), -100n, sym("src"), -100n, sym("dst")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_readlink",
      [[sym("path"), sym("i64")], [sym("buf"), sym("i64")], [sym("buflen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [sym("call-ext-raw"), "readlink", 0n, sym("path"), sym("buf"), sym("buflen")]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), sym("rc")]
          ]
        ],
        [
          sym("portable"),
          [sym("ret"), [sym("sys"), sym("readlinkat"), -100n, sym("path"), sym("buf"), sym("buflen")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_getcwd",
      [[sym("buf"), sym("i64")], [sym("buflen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("p"), sym("i64"), [sym("call-ext-raw"), "getcwd", 0n, sym("buf"), sym("buflen")]]],
            [sym("if"), [sym("=="), sym("p"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [
              sym("let"),
              [[sym("n"), sym("i64"), 0n]],
              [
                sym("while"),
                [
                  sym("and"),
                  [sym("<"), sym("n"), sym("buflen")],
                  [
                    sym("!="),
                    [
                      sym("zext"),
                      sym("i64"),
                      [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("buf"), sym("n")]], 0n]
                    ],
                    0n
                  ]
                ],
                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
              ],
              [sym("ret"), [sym("+"), sym("n"), 1n]]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("getcwd"), sym("buf"), sym("buflen")]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_chmod",
      [[sym("path"), sym("i64")], [sym("mode"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "chmod", 0n, sym("path"), sym("mode")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("fchmodat"), -100n, sym("path"), sym("mode"), 0n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_fcntl_nonblock",
      [[sym("fd"), sym("i64")], [sym("on"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("fl"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2n, sym("fd"), 3n]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("fl"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [
              sym("let*"),
              [
                [
                  sym("nfl"),
                  sym("i64"),
                  [sym("if"), [sym("!="), sym("on"), 0n], [sym("or"), sym("fl"), 4n], [sym("and"), sym("fl"), -5n]]
                ],
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2n, sym("fd"), 4n, sym("nfl")]]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let"),
            [[sym("fl"), sym("i64"), [sym("sys"), sym("fcntl"), sym("fd"), 3n, 0n]]],
            [sym("if"), [sym("<"), sym("fl"), 0n], [sym("ret"), sym("fl")]],
            [
              sym("let"),
              [
                [
                  sym("nfl"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("!="), sym("on"), 0n],
                    [sym("or"), sym("fl"), 2048n],
                    [sym("and"), sym("fl"), -2049n]
                  ]
                ]
              ],
              [sym("ret"), [sym("sys"), sym("fcntl"), sym("fd"), 4n, sym("nfl")]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_fcntl_cloexec",
      [[sym("fd"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "fcntl", 2n, sym("fd"), 2n, 1n]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [sym("ret"), 0n]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("fcntl"), sym("fd"), 2n, 1n]]]
      ]
    ]
  ];
}

/** Provide clocks, RNG, exit, pipes, and executable path lookup. */
// local
function xaAirRtPalFsProcessBasics(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_clock_ns",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let*"),
            [
              [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "clock_gettime", 0n, 6n, sym("ts_i")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("ret"), 0n]],
            [
              sym("let"),
              [[sym("ts"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]],
              [
                sym("ret"),
                [
                  sym("+"),
                  [sym("*"), [sym("load"), sym("i64"), sym("ts"), 0n], 1000000000n],
                  [sym("load"), sym("i64"), sym("ts"), 8n]
                ]
              ]
            ]
          ]
        ],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("ts"), sym("ptr"), [sym("alloca"), 16n]],
              [sym("_rc"), sym("i64"), [sym("sys"), sym("clock_gettime"), 1n, [sym("ptr->i64"), sym("ts")]]]
            ],
            [
              sym("ret"),
              [
                sym("+"),
                [sym("*"), [sym("load"), sym("i64"), sym("ts"), 0n], 1000000000n],
                [sym("load"), sym("i64"), sym("ts"), 8n]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_nanosleep",
      [[sym("ns"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<="), sym("ns"), 0n], [sym("ret"), 0n]],
      [
        sym("let*"),
        [
          [sym("ts_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 16n]]],
          [sym("ts"), sym("ptr"), [sym("i64->ptr"), sym("ts_i")]]
        ],
        [sym("store"), sym("i64"), sym("ts"), 0n, [sym("sdiv"), sym("ns"), 1000000000n]],
        [sym("store"), sym("i64"), sym("ts"), 8n, [sym("srem"), sym("ns"), 1000000000n]],
        [
          sym("impl"),
          [
            sym("apple"),
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "nanosleep", 0n, sym("ts_i"), 0n]]
                  ]
                ]
              ],
              [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
              [sym("ret"), 0n]
            ]
          ],
          [sym("portable"), [sym("ret"), [sym("sys"), sym("nanosleep"), sym("ts_i"), 0n]]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_getrandom",
      [[sym("buf"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [sym("call-ext-raw-void"), "arc4random_buf", 0n, sym("buf"), sym("n")],
          [sym("ret"), sym("n")]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("getrandom"), sym("buf"), sym("n"), 0n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_exit",
      [[sym("code"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("call-ext-raw-void"), "_exit", 0n, sym("code")]],
        [sym("portable"), [sym("sys-void"), sym("exit_group"), sym("code")]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_pipe",
      [[sym("fds_ptr"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "pipe", 0n, sym("fds_ptr")]]
                ]
              ]
            ],
            [sym("if"), [sym("<"), sym("rc"), 0n], [sym("tailcall"), "rt_pal_neg_errno"]],
            [
              sym("let"),
              [
                [
                  sym("rfd"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("fds_ptr")], 0n]]
                ],
                [
                  sym("wfd"),
                  sym("i64"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("fds_ptr")], 4n]]
                ]
              ],
              [sym("call-void"), "rt_pal_fcntl_cloexec", sym("rfd")],
              [sym("call-void"), "rt_pal_fcntl_cloexec", sym("wfd")],
              [sym("ret"), 0n]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), [sym("sys"), sym("pipe2"), sym("fds_ptr"), 524288n]]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_self_exe",
      [[sym("buf"), sym("i64")], [sym("buflen"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("darwin"),
          [
            sym("let"),
            [[sym("sz_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]],
            [
              sym("store"),
              sym("i32"),
              [sym("i64->ptr"), sym("sz_i")],
              0n,
              [sym("trunc"), sym("i32"), sym("buflen")]
            ],
            [
              sym("let"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [
                      sym("trunc"),
                      sym("i32"),
                      [sym("call-ext-raw"), "_NSGetExecutablePath", 0n, sym("buf"), sym("sz_i")]
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym("!="), sym("rc"), 0n], [sym("ret"), -34n]],
              [
                sym("let"),
                [[sym("n"), sym("i64"), 0n]],
                [
                  sym("while"),
                  [
                    sym("and"),
                    [sym("<"), sym("n"), sym("buflen")],
                    [
                      sym("!="),
                      [
                        sym("zext"),
                        sym("i64"),
                        [sym("load"), sym("i8"), [sym("i64->ptr"), [sym("+"), sym("buf"), sym("n")]], 0n]
                      ],
                      0n
                    ]
                  ],
                  [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
                ],
                [sym("ret"), sym("n")]
              ]
            ]
          ]
        ],
        [sym("ios"), [sym("ret"), -38n]],
        [sym("ios-sim"), [sym("ret"), -38n]],
        [sym("portable"), [sym("ret"), -38n]]
      ]
    ]
  ];
}

/** Enumerate directory entries through the native filesystem ABI. */
// local
function xaAirRtPalFsDirectoryList(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_dir_list",
      [[sym("path_cstr"), sym("i64")]],
      sym("->"),
      [sym("val")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("apple"),
          [
            sym("let"),
            [[sym("dirp"), sym("i64"), [sym("call-ext-raw"), "opendir", 0n, sym("path_cstr")]]],
            [sym("if"), [sym("=="), sym("dirp"), 0n], [sym("ret"), [null]]],
            [
              sym("let"),
              [
                [sym("buf"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 65536n, 3n, 34n, -1n, 0n]],
                [sym("cap"), sym("i64"), 65536n],
                [sym("used"), sym("i64"), 0n],
                [sym("oom"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<="), sym("buf"), 0n], [sym("u>"), sym("buf"), -4096n]],
                [
                  sym("progn"),
                  [sym("call-ext-raw-void"), "closedir", 0n, sym("dirp")],
                  [sym("call-void"), "rt_gc_oom"],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("while"),
                [sym("=="), 1n, 1n],
                [
                  sym("let"),
                  [[sym("ent"), sym("i64"), [sym("call-ext-raw"), "readdir", 0n, sym("dirp")]]],
                  [sym("if"), [sym("=="), sym("ent"), 0n], [sym("break")]],
                  [
                    sym("let*"),
                    [
                      [
                        sym("namlen"),
                        sym("i64"),
                        [sym("zext"), sym("i64"), [sym("load"), sym("i16"), [sym("i64->ptr"), sym("ent")], 18n]]
                      ],
                      [sym("name_p"), sym("i64"), [sym("+"), sym("ent"), 21n]],
                      [sym("skip"), sym("i64"), 0n]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("namlen"), 1n],
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 0n]],
                          46n
                        ],
                        [sym("set!"), sym("skip"), 1n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("namlen"), 2n],
                      [
                        sym("if"),
                        [
                          sym("and"),
                          [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 0n]],
                            46n
                          ],
                          [
                            sym("=="),
                            [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("name_p")], 1n]],
                            46n
                          ]
                        ],
                        [sym("set!"), sym("skip"), 1n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("skip"), 0n],
                      [
                        sym("progn"),
                        [
                          sym("if"),
                          [sym("u>"), [sym("+"), [sym("+"), sym("used"), sym("namlen")], 2n], sym("cap")],
                          [
                            sym("let"),
                            [
                              [
                                sym("nb"),
                                sym("i64"),
                                [sym("sys"), sym("mmap"), 0n, [sym("shl"), sym("cap"), 1n], 3n, 34n, -1n, 0n]
                              ]
                            ],
                            [
                              sym("if"),
                              [sym("or"), [sym("<="), sym("nb"), 0n], [sym("u>"), sym("nb"), -4096n]],
                              [sym("progn"), [sym("set!"), sym("oom"), 1n], [sym("break")]]
                            ],
                            [sym("memcpy"), [sym("i64->ptr"), sym("nb")], [sym("i64->ptr"), sym("buf")], sym("used")],
                            [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                            [sym("set!"), sym("buf"), sym("nb")],
                            [sym("set!"), sym("cap"), [sym("shl"), sym("cap"), 1n]]
                          ]
                        ],
                        [
                          sym("store"),
                          sym("i16"),
                          [sym("i64->ptr"), [sym("+"), sym("buf"), sym("used")]],
                          0n,
                          [sym("trunc"), sym("i16"), sym("namlen")]
                        ],
                        [
                          sym("if"),
                          [sym(">"), sym("namlen"), 0n],
                          [
                            sym("memcpy"),
                            [sym("i64->ptr"), [sym("+"), [sym("+"), sym("buf"), sym("used")], 2n]],
                            [sym("i64->ptr"), sym("name_p")],
                            sym("namlen")
                          ]
                        ],
                        [sym("set!"), sym("used"), [sym("+"), [sym("+"), sym("used"), sym("namlen")], 2n]]
                      ]
                    ]
                  ]
                ]
              ],
              [sym("call-ext-raw-void"), "closedir", 0n, sym("dirp")],
              [
                sym("if"),
                [sym("!="), sym("oom"), 0n],
                [
                  sym("progn"),
                  [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                  [sym("call-void"), "rt_gc_oom"],
                  [sym("ret"), [null]]
                ]
              ],
              [
                sym("let"),
                [
                  [sym("tc"), sym("i64"), [sym("tc-load"), sym("base")]],
                  [sym("acc"), sym("val"), [null]],
                  [sym("off"), sym("i64"), 0n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, sym("buf")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, sym("cap")],
                [
                  sym("while"),
                  [sym("<"), sym("off"), sym("used")],
                  [
                    sym("let*"),
                    [
                      [
                        sym("nl"),
                        sym("i64"),
                        [
                          sym("zext"),
                          sym("i64"),
                          [sym("load"), sym("i16"), [sym("i64->ptr"), [sym("+"), sym("buf"), sym("off")]], 0n]
                        ]
                      ],
                      [sym("s"), sym("val"), [sym("call"), "rt_str_alloc", sym("nl")]],
                      [sym("dst"), sym("i64"), [sym("+"), [sym("-"), [sym("val->i64"), sym("s")], 2n], 16n]]
                    ],
                    [
                      sym("if"),
                      [sym(">"), sym("nl"), 0n],
                      [
                        sym("memcpy"),
                        [sym("i64->ptr"), sym("dst")],
                        [sym("i64->ptr"), [sym("+"), [sym("+"), sym("buf"), sym("off")], 2n]],
                        sym("nl")
                      ]
                    ],
                    [sym("set!"), sym("acc"), [sym("call"), "rt_b_cons", sym("s"), sym("acc")]],
                    [sym("set!"), sym("off"), [sym("+"), [sym("+"), sym("off"), sym("nl")], 2n]]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 88n]], 0n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 312n]], 0n, 0n],
                [sym("sys-void"), sym("munmap"), sym("buf"), sym("cap")],
                [sym("ret"), sym("acc")]
              ]
            ]
          ]
        ],
        [sym("portable"), [sym("ret"), [null]]]
      ]
    ]
  ];
}

/** Provide process spawning and PATH-based executable lookup. */
// local
function xaAirRtPalFsSpawn(): unknown {
  return [
    [
      sym("routine"),
      "rt_pal_posix_spawn",
      [
        [sym("pid_out"), sym("i64")],
        [sym("path"), sym("i64")],
        [sym("file_actions"), sym("i64")],
        [sym("attrp"), sym("i64")],
        [sym("argv"), sym("i64")],
        [sym("envp"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("darwin"),
          [
            sym("let"),
            [
              [
                sym("rc"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [
                    sym("trunc"),
                    sym("i32"),
                    [
                      sym("call-ext-raw"),
                      "posix_spawn",
                      0n,
                      sym("pid_out"),
                      sym("path"),
                      sym("file_actions"),
                      sym("attrp"),
                      sym("argv"),
                      sym("envp")
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("rc"), 0n],
              [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc")]]]
            ],
            [sym("ret"), 0n]
          ]
        ],
        [sym("ios"), [sym("ret"), -38n]],
        [sym("ios-sim"), [sym("ret"), -38n]],
        [sym("portable"), [sym("ret"), -38n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_spawn_exec",
      [
        [sym("path"), sym("i64")],
        [sym("argv"), sym("i64")],
        [sym("envp"), sym("i64")],
        [sym("in_fd"), sym("i64")],
        [sym("out_fd"), sym("i64")],
        [sym("err_fd"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("darwin"),
          [
            sym("let*"),
            [
              [sym("attr_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [sym("fa_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [sym("sigset_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [sym("pid_i"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [
                sym("rc1"),
                sym("i64"),
                [
                  sym("sext"),
                  sym("i64"),
                  [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "posix_spawnattr_init", 0n, sym("attr_i")]]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("rc1"), 0n],
              [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc1")]]]
            ],
            [sym("call-ext-raw-void"), "posix_spawnattr_setflags", 0n, sym("attr_i"), 16388n],
            [
              sym("store"),
              sym("i32"),
              [sym("i64->ptr"), sym("sigset_i")],
              0n,
              [sym("trunc"), sym("i32"), 16781312n]
            ],
            [sym("call-ext-raw-void"), "posix_spawnattr_setsigdefault", 0n, sym("attr_i"), sym("sigset_i")],
            [
              sym("let"),
              [
                [
                  sym("rc2"),
                  sym("i64"),
                  [
                    sym("sext"),
                    sym("i64"),
                    [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "posix_spawn_file_actions_init", 0n, sym("fa_i")]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("rc2"), 0n],
                [
                  sym("progn"),
                  [sym("call-ext-raw-void"), "posix_spawnattr_destroy", 0n, sym("attr_i")],
                  [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc2")]]]
                ]
              ],
              [
                sym("if"),
                [sym("and"), [sym(">="), sym("in_fd"), 0n], [sym("!="), sym("in_fd"), 0n]],
                [sym("call-ext-raw-void"), "posix_spawn_file_actions_adddup2", 0n, sym("fa_i"), sym("in_fd"), 0n],
                [sym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0n, sym("fa_i"), 0n]
              ],
              [
                sym("if"),
                [sym("and"), [sym(">="), sym("out_fd"), 0n], [sym("!="), sym("out_fd"), 1n]],
                [sym("call-ext-raw-void"), "posix_spawn_file_actions_adddup2", 0n, sym("fa_i"), sym("out_fd"), 1n],
                [sym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0n, sym("fa_i"), 1n]
              ],
              [
                sym("if"),
                [sym("and"), [sym(">="), sym("err_fd"), 0n], [sym("!="), sym("err_fd"), 2n]],
                [sym("call-ext-raw-void"), "posix_spawn_file_actions_adddup2", 0n, sym("fa_i"), sym("err_fd"), 2n],
                [sym("call-ext-raw-void"), "posix_spawn_file_actions_addinherit_np", 0n, sym("fa_i"), 2n]
              ],
              [sym("store"), sym("i32"), [sym("i64->ptr"), sym("pid_i")], 0n, [sym("trunc"), sym("i32"), 0n]],
              [
                sym("let"),
                [
                  [
                    sym("rc3"),
                    sym("i64"),
                    [
                      sym("sext"),
                      sym("i64"),
                      [
                        sym("trunc"),
                        sym("i32"),
                        [
                          sym("call-ext-raw"),
                          "posix_spawn",
                          0n,
                          sym("pid_i"),
                          sym("path"),
                          sym("fa_i"),
                          sym("attr_i"),
                          sym("argv"),
                          [
                            sym("if"),
                            [sym("!="), sym("envp"), 0n],
                            sym("envp"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("call-ext-raw"), "_NSGetEnviron", 0n]], 0n]
                          ]
                        ]
                      ]
                    ]
                  ]
                ],
                [sym("call-ext-raw-void"), "posix_spawn_file_actions_destroy", 0n, sym("fa_i")],
                [sym("call-ext-raw-void"), "posix_spawnattr_destroy", 0n, sym("attr_i")],
                [
                  sym("if"),
                  [sym("!="), sym("rc3"), 0n],
                  [sym("ret"), [sym("-"), 0n, [sym("call"), "rt_pal_map_os_errno", sym("rc3")]]]
                ],
                [
                  sym("ret"),
                  [sym("sext"), sym("i64"), [sym("load"), sym("i32"), [sym("i64->ptr"), sym("pid_i")], 0n]]
                ]
              ]
            ]
          ]
        ],
        [sym("ios"), [sym("ret"), -38n]],
        [sym("ios-sim"), [sym("ret"), -38n]],
        [sym("portable"), [sym("ret"), -38n]]
      ]
    ],
    [
      sym("routine"),
      "rt_pal_spawn_exec_search",
      [
        [sym("cmd"), sym("i64")],
        [sym("argv"), sym("i64")],
        [sym("envp"), sym("i64")],
        [sym("in_fd"), sym("i64")],
        [sym("out_fd"), sym("i64")],
        [sym("err_fd"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [
          sym("darwin"),
          [
            sym("let"),
            [
              [sym("clen"), sym("i64"), 0n],
              [sym("has_slash"), sym("i64"), 0n],
              [sym("pid"), sym("i64"), -2n],
              [sym("k"), sym("i64"), 0n],
              [sym("pbuf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 512n]]],
              [sym("st_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 160n]]]
            ],
            [
              sym("while"),
              [sym("<"), sym("clen"), 4096n],
              [
                sym("let"),
                [
                  [
                    sym("c"),
                    sym("i64"),
                    [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("cmd")], sym("clen")]]
                  ]
                ],
                [sym("if"), [sym("=="), sym("c"), 0n], [sym("break")]],
                [sym("if"), [sym("=="), sym("c"), 47n], [sym("set!"), sym("has_slash"), 1n]]
              ],
              [sym("set!"), sym("clen"), [sym("+"), sym("clen"), 1n]]
            ],
            [sym("if"), [sym("=="), sym("clen"), 0n], [sym("ret"), -2n]],
            [
              sym("if"),
              [sym("!="), sym("has_slash"), 0n],
              [
                sym("tailcall"),
                "rt_pal_spawn_exec",
                sym("cmd"),
                sym("argv"),
                sym("envp"),
                sym("in_fd"),
                sym("out_fd"),
                sym("err_fd")
              ]
            ],
            [sym("if"), [sym(">="), sym("clen"), 480n], [sym("ret"), -36n]],
            [
              sym("while"),
              [sym("<"), sym("k"), 3n],
              [
                sym("let*"),
                [
                  [
                    sym("pv"),
                    sym("val"),
                    [
                      sym("if"),
                      [sym("=="), sym("k"), 0n],
                      [sym("data"), "rt_d_w1s_usrbin"],
                      [
                        sym("if"),
                        [sym("=="), sym("k"), 1n],
                        [sym("data"), "rt_d_w1s_bin"],
                        [sym("data"), "rt_d_w1s_usrlocbin"]
                      ]
                    ]
                  ],
                  [sym("po"), sym("i64"), [sym("-"), [sym("val->i64"), sym("pv")], 2n]],
                  [sym("pl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("po")], 8n]]
                ],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("pbuf")],
                  [sym("i64->ptr"), [sym("+"), sym("po"), 16n]],
                  sym("pl")
                ],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("+"), sym("pbuf"), sym("pl")]],
                  [sym("i64->ptr"), sym("cmd")],
                  [sym("+"), sym("clen"), 1n]
                ],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [
                      sym("sext"),
                      sym("i64"),
                      [sym("trunc"), sym("i32"), [sym("call-ext-raw"), "stat", 0n, sym("pbuf"), sym("st_buf")]]
                    ],
                    0n
                  ],
                  [
                    sym("progn"),
                    [
                      sym("set!"),
                      sym("pid"),
                      [
                        sym("call"),
                        "rt_pal_spawn_exec",
                        sym("pbuf"),
                        sym("argv"),
                        sym("envp"),
                        sym("in_fd"),
                        sym("out_fd"),
                        sym("err_fd")
                      ]
                    ],
                    [sym("break")]
                  ]
                ]
              ],
              [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
            ],
            [sym("ret"), sym("pid")]
          ]
        ],
        [sym("portable"), [sym("ret"), -38n]]
      ]
    ]
  ];
}

/** Return PAL file, filesystem, time, RNG, and process routines. */
export function xaAirRtPalFsRoutines(): unknown {
  const __th_1 = xaAirRtPalFsSpawn();
  const __th_2 = xaAppendFast(xaAirRtPalFsDirectoryList(), __th_1);
  const __th_3 = xaAppendFast(xaAirRtPalFsProcessBasics(), __th_2);
  const __th_4 = xaAppendFast(xaAirRtPalFsPathsAndFlags(), __th_3);
  return xaAppendFast(xaAirRtPalFsFileIo(), __th_4);
}

