// [Alien pure view (ts) | 29 fns, 0 structs | 0 effectful]
// integer model: every Alien integer is a BigInt (123n; exact, arbitrary precision); f64 values are Numbers;
// mixing the two throws TypeError as in Alien. String(x) prints an integer without the n suffix.
// Alien semantics helpers used below
const sym = (s: string): symbol => Symbol.for(s); // an Alien symbol: interned by name, so === / switch compare symbols by name

/** Emit configuration parsing, simulator RNG, and TC cleanup routines. */
// local
function xaAcrRtCoreEnvAndTcCleanup(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_parse_env_u64",
      [
        [sym("key_ptr"), sym("i64")],
        [sym("key_len"), sym("i64")],
        [sym("def_val"), sym("i64")],
        [sym("min_val"), sym("i64")],
        [sym("max_val"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("vp"), sym("i64")], [sym("vl"), sym("i64")]],
        [sym("call"), "rt_w2p_env_get", sym("key_ptr"), sym("key_len")],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("vp"), 0n], [sym("<="), sym("vl"), 0n]],
          [sym("ret"), sym("def_val")]
        ],
        [
          sym("let"),
          [[sym("acc"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("vl")],
            [
              sym("let"),
              [
                [
                  sym("c"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("vp")], sym("i")]]
                ]
              ],
              [
                sym("if"),
                [sym("or"), [sym("<"), sym("c"), 48n], [sym(">"), sym("c"), 57n]],
                [sym("ret"), sym("def_val")]
              ],
              [
                sym("if"),
                [sym(">"), sym("acc"), 900000000000000000n],
                [sym("set!"), sym("acc"), sym("max_val")],
                [
                  sym("progn"),
                  [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10n], [sym("-"), sym("c"), 48n]]],
                  [sym("if"), [sym(">"), sym("acc"), sym("max_val")], [sym("set!"), sym("acc"), sym("max_val")]]
                ]
              ]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("if"), [sym("<"), sym("acc"), sym("min_val")], [sym("ret"), sym("min_val")]],
          [sym("if"), [sym(">"), sym("acc"), sym("max_val")], [sym("ret"), sym("max_val")]],
          [sym("ret"), sym("acc")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_parse_sim_seed",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("vp"), sym("i64")], [sym("vl"), sym("i64")]],
        [sym("call"), "rt_w2p_env_get", [sym("val->i64"), [sym("data"), "acr_d_env_sim_seed"]], 19n],
        [sym("if"), [sym("or"), [sym("=="), sym("vp"), 0n], [sym("<="), sym("vl"), 0n]], [sym("ret"), 0n]],
        [
          sym("let"),
          [[sym("acc"), sym("i64"), 0n], [sym("i"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("<"), sym("i"), sym("vl")],
            [
              sym("let*"),
              [
                [
                  sym("c"),
                  sym("i64"),
                  [sym("zext"), sym("i64"), [sym("load"), sym("i8"), [sym("i64->ptr"), sym("vp")], sym("i")]]
                ],
                [sym("digit"), sym("i64"), [sym("-"), sym("c"), 48n]]
              ],
              [sym("if"), [sym("or"), [sym("<"), sym("c"), 48n], [sym(">"), sym("c"), 57n]], [sym("ret"), 0n]],
              [
                sym("if"),
                [sym("u>"), sym("acc"), [sym("udiv"), [sym("-"), -1n, sym("digit")], 10n]],
                [sym("ret"), 0n]
              ],
              [sym("set!"), sym("acc"), [sym("+"), [sym("*"), sym("acc"), 10n], sym("digit")]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [sym("ret"), sym("acc")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_sim_rand",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("rp"), sym("i64"), [sym("sym-addr"), "acr_sim_rng"]],
          [sym("x0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rp")], 0n]],
          [sym("x1"), sym("i64"), [sym("xor"), sym("x0"), [sym("shr"), sym("x0"), 12n]]],
          [sym("x2"), sym("i64"), [sym("xor"), sym("x1"), [sym("shl"), sym("x1"), 25n]]],
          [sym("x3"), sym("i64"), [sym("xor"), sym("x2"), [sym("shr"), sym("x2"), 27n]]]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rp")], 0n, sym("x3")],
        [sym("ret"), [sym("*"), sym("x3"), 2685821657736338717n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_scrub_qwords",
      [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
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
            sym("if"),
            [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 0n], 0n],
            [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 0n, 0n]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_scrub_tc",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_acr_scrub_qwords", sym("tc"), 64n],
      [sym("call-void"), "rt_acr_scrub_qwords", [sym("+"), sym("tc"), 63392n], 4n],
      [sym("call-void"), "rt_acr_scrub_qwords", [sym("+"), sym("tc"), 65472n], 8n],
      [sym("call-void"), "rt_acr_scrub_qwords", [sym("+"), sym("tc"), 69632n], 21n],
      [sym("call-void"), "rt_acr_scrub_qwords", [sym("+"), sym("tc"), 72704n], 126n],
      [sym("call-void"), "rt_acr_scrub_qwords", [sym("+"), sym("tc"), 122880n], 16n]
    ],
    [
      sym("routine"),
      "rt_acr_tc_ffi_release",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("cur"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70064n]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("progn"),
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
                  [sym("if"), [sym("u>="), sym("sz"), 4096n], [sym("sys-void"), sym("munmap"), sym("cur"), sym("sz")]]
                ],
                [sym("set!"), sym("cur"), sym("nxt")]
              ]
            ]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70080n]], 0n], 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 70080n]], 0n, 0n]
      ]
    ]
  ];
}

/** Emit the cold-slot ledger and actor-region allocator. */
// local
function xaAcrRtCoreSlabAlloc(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_slab_cold_push_locked",
      [[sym("stk"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_slab_cold_pages"]],
          [sym("pg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("pg"), 0n],
            [sym(">="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8n], 510n]
          ],
          [
            sym("let"),
            [[sym("np"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 4096n, 3n, 34n, -1n, 0n]]],
            [sym("if"), [sym("or"), [sym("<="), sym("np"), 0n], [sym("u>"), sym("np"), -4096n]], [sym("ret")]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("np")], 0n, sym("pg")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("np")], 8n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n, sym("np")],
            [sym("set!"), sym("pg"), sym("np")]
          ]
        ],
        [
          sym("let"),
          [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8n]]],
          [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("pg")], sym("cnt"), 8n, 16n, sym("stk")],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8n, [sym("+"), sym("cnt"), 1n]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_slab_cold_pop_locked",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_slab_cold_pages"]],
          [sym("pg"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n]]
        ],
        [sym("if"), [sym("=="), sym("pg"), 0n], [sym("ret"), 0n]],
        [
          sym("let"),
          [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8n]]],
          [
            sym("if"),
            [sym("<="), sym("cnt"), 0n],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("cp")],
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 0n]
              ],
              [sym("sys-void"), sym("munmap"), sym("pg"), 4096n],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("ni"), sym("i64"), [sym("-"), sym("cnt"), 1n]],
              [
                sym("stk"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("pg")], sym("ni"), 8n, 16n]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("ni"), 0n],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("cp")],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pg")], 0n]
                ],
                [sym("sys-void"), sym("munmap"), sym("pg"), 4096n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pg")], 8n, sym("ni")]
            ],
            [sym("ret"), sym("stk")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_alloc_actor_region",
      null,
      sym("->"),
      [sym("i64"), sym("i64"), sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [
            sym("ssz"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stack_bytes"]], 0n]
          ],
          [
            sym("nsz"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0n]
          ],
          [
            sym("slab"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("slab"), 0n],
          [
            sym("let*"),
            [
              [
                sym("slot_sz"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), sym("ssz"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 147456n, 135168n]],
                  sym("nsz")
                ]
              ],
              [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("slot_sz"), 3n, 34n, -1n, 0n]]
            ],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
              [sym("ret"), 0n, 0n, 0n, 0n]
            ],
            [
              sym("if"),
              [
                sym("<"),
                [
                  sym("sys"),
                  sym("mprotect"),
                  sym("m"),
                  [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n],
                  0n
                ],
                0n
              ],
              [
                sym("progn"),
                [sym("sys-void"), sym("munmap"), sym("m"), sym("slot_sz")],
                [sym("ret"), 0n, 0n, 0n, 0n]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("tc"), sym("i64"), [sym("+"), sym("m"), sym("ssz")]],
                [sym("ns"), sym("i64"), [sym("+"), sym("tc"), 123008n]]
              ],
              [sym("ret"), sym("m"), sym("tc"), sym("ns"), [sym("+"), sym("ns"), sym("nsz")]]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [
              sym("slot_sz"),
              sym("i64"),
              [
                sym("+"),
                [sym("+"), sym("ssz"), sym("nsz")],
                [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 12288n]
              ]
            ],
            [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_slab_lock"]],
            [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_slab_free"]],
            [sym("stk"), sym("i64"), 0n]
          ],
          [
            sym("let*"),
            [
              [
                sym("mw"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
              ],
              [
                sym("mslot"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("mw"), 0n],
                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48n], 124064n],
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("mslot"), 0n],
              [
                sym("let"),
                [
                  [
                    sym("b"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_acr_mag_pop",
                      sym("mslot"),
                      112n,
                      120n,
                      sym("lk"),
                      [sym("sym-addr"), "acr_slab_batches"]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("b"), 0n],
                  [
                    sym("let"),
                    [[sym("ns"), sym("i64"), [sym("+"), sym("b"), 896n]]],
                    [
                      sym("ret"),
                      [sym("-"), [sym("-"), sym("b"), sym("ssz")], 2560n],
                      0n,
                      sym("ns"),
                      [sym("+"), sym("ns"), sym("nsz")]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
          [
            sym("let"),
            [
              [
                sym("b"),
                sym("i64"),
                [sym("call"), "rt_acr_glob_pop", sym("fp"), [sym("sym-addr"), "acr_slab_batches"], 112n, 120n]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("b"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_slab_warm_add_locked", -1n],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                  sym("let"),
                  [[sym("ns"), sym("i64"), [sym("+"), sym("b"), 896n]]],
                  [
                    sym("ret"),
                    [sym("-"), [sym("-"), sym("b"), sym("ssz")], 2560n],
                    0n,
                    sym("ns"),
                    [sym("+"), sym("ns"), sym("nsz")]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("cstk"), sym("i64"), [sym("call"), "rt_acr_slab_cold_pop_locked"]]],
            [
              sym("if"),
              [sym("!="), sym("cstk"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                  sym("let"),
                  [[sym("ns"), sym("i64"), [sym("+"), [sym("+"), sym("cstk"), sym("ssz")], 3456n]]],
                  [sym("ret"), sym("cstk"), 0n, sym("ns"), [sym("+"), sym("ns"), sym("nsz")]]
                ]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("chunk_sz"), sym("i64"), [sym("*"), sym("slot_sz"), 256n]]],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [
                  [
                    sym("cur"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cur"]], 0n]
                  ],
                  [
                    sym("end"),
                    sym("i64"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_end"]], 0n]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("cur"), 0n],
                    [sym("u<="), [sym("+"), sym("cur"), sym("slot_sz")], sym("end")]
                  ],
                  [
                    sym("progn"),
                    [sym("set!"), sym("stk"), sym("cur")],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cur"]],
                      0n,
                      [sym("+"), sym("cur"), sym("slot_sz")]
                    ],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [sym("break")]
                  ]
                ],
                [
                  sym("if"),
                  [
                    sym("=="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_growing"]], 0n],
                    0n
                  ],
                  [
                    sym("progn"),
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_growing"]], 0n, 1n],
                    [sym("call-void"), "rt_spin_unlock", sym("lk")],
                    [
                      sym("let"),
                      [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("chunk_sz"), 3n, 34n, -1n, 0n]]],
                      [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_growing"]], 0n, 0n],
                      [
                        sym("if"),
                        [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
                        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), 0n, 0n, 0n, 0n]]
                      ],
                      [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("m"), sym("chunk_sz")]]],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_end"]],
                        0n,
                        [sym("+"), sym("m"), sym("chunk_sz")]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_cur"]],
                        0n,
                        [sym("+"), sym("m"), sym("slot_sz")]
                      ],
                      [sym("set!"), sym("stk"), sym("m")],
                      [sym("call-void"), "rt_spin_unlock", sym("lk")],
                      [sym("break")]
                    ]
                  ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                  sym("let"),
                  [[sym("spn"), sym("i64"), 0n]],
                  [
                    sym("while"),
                    [
                      sym("!="),
                      [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_growing"]], 0n],
                      0n
                    ],
                    [
                      sym("if"),
                      [sym("<"), sym("spn"), 64n],
                      [sym("progn"), [sym("spin-hint")], [sym("set!"), sym("spn"), [sym("+"), sym("spn"), 1n]]],
                      [sym("progn"), [sym("sys-void"), sym("sched_yield")], [sym("set!"), sym("spn"), 0n]]
                    ]
                  ]
                ],
                [sym("call-void"), "rt_acr_pool_lock", sym("lk")]
              ]
            ]
          ],
          [
            sym("let"),
            [[sym("ns"), sym("i64"), [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 3456n]]],
            [sym("ret"), sym("stk"), 0n, sym("ns"), [sym("+"), sym("ns"), sym("nsz")]]
          ]
        ]
      ]
    ]
  ];
}

/** Emit slot release and bounded slab reclamation on yield. */
// local
function xaAcrRtCoreSlabRelease(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_free_actor_region",
      [
        [sym("stk"), sym("i64")],
        [sym("tc"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("rb"), sym("i64")],
        [sym("ssz"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("or"), [sym("=="), sym("stk"), 0n], [sym("<="), sym("ssz"), 0n]], [sym("ret")]],
      [
        sym("let*"),
        [
          [
            sym("nsz"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0n]
          ],
          [
            sym("slab"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0n]
          ],
          [sym("b"), sym("i64"), [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 2560n]],
          [
            sym("cns"),
            sym("i64"),
            [
              sym("if"),
              [sym("=="), sym("slab"), 0n],
              [sym("+"), sym("tc"), 123008n],
              [sym("+"), sym("b"), 896n]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("ns"), 0n], [sym("!="), sym("ns"), sym("cns")]],
          [sym("call-void"), "rt_acr_nur_free", sym("ns"), sym("nsz")]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("rb"), 0n], [sym("!="), sym("rb"), [sym("+"), sym("cns"), sym("nsz")]]],
          [sym("sys-void"), sym("munmap"), sym("rb"), 4096n]
        ],
        [
          sym("if"),
          [sym("!="), sym("slab"), 0n],
          [
            sym("let*"),
            [
              [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_slab_lock"]],
              [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_slab_free"]],
              [
                sym("mw"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
              ],
              [
                sym("mslot"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("!="), sym("mw"), 0n],
                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48n], 124064n],
                  0n
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("mslot"), 0n],
              [
                sym("progn"),
                [
                  sym("call-void"),
                  "rt_acr_mag_push",
                  sym("mslot"),
                  sym("b"),
                  112n,
                  120n,
                  sym("lk"),
                  [sym("sym-addr"), "acr_slab_batches"]
                ],
                [sym("ret")]
              ]
            ],
            [sym("call-void"), "rt_spin_lock", sym("lk")],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("b")],
              112n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, sym("b")],
            [sym("call-void"), "rt_acr_slab_warm_add_locked", 1n],
            [sym("call-void"), "rt_spin_unlock", sym("lk")],
            [sym("ret")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("tc"), [sym("+"), sym("stk"), sym("ssz")]],
          [
            sym("sys-void"),
            sym("munmap"),
            sym("stk"),
            [
              sym("+"),
              [sym("+"), sym("ssz"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 147456n, 135168n]],
              sym("nsz")
            ]
          ],
          [
            sym("progn"),
            [sym("sys-void"), sym("munmap"), sym("tc"), 131072n],
            [sym("sys-void"), sym("munmap"), sym("stk"), sym("ssz")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_slab_warm_add_locked",
      [[sym("delta"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("p"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_warm_count"]]]],
        [
          sym("store-rel"),
          sym("i64"),
          sym("p"),
          0n,
          [sym("+"), [sym("load"), sym("i64"), sym("p"), 0n], sym("delta")]
        ],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_act"]], 0n, 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_slab_detach_excess",
      [[sym("gb"), sym("i64")], [sym("fp"), sym("i64")], [sym("keep"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("bp"), sym("i64"), sym("gb")],
          [sym("sp"), sym("i64"), sym("fp")],
          [sym("room"), sym("i64"), sym("keep")]
        ],
        [
          sym("while"),
          [sym(">="), sym("room"), 32n],
          [
            sym("let"),
            [[sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n]]],
            [sym("if"), [sym("=="), sym("b"), 0n], [sym("break")]],
            [sym("set!"), sym("bp"), [sym("+"), sym("b"), 120n]],
            [sym("set!"), sym("room"), [sym("-"), sym("room"), 32n]]
          ]
        ],
        [
          sym("let"),
          [[sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n]]],
          [
            sym("if"),
            [sym("!="), sym("b"), 0n],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("bp")],
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 120n]
              ],
              [sym("call-void"), "rt_acr_slab_warm_add_locked", -32n],
              [sym("ret"), sym("b")]
            ]
          ]
        ],
        [
          sym("while"),
          [sym(">"), sym("room"), 0n],
          [
            sym("let"),
            [[sym("s"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n]]],
            [sym("if"), [sym("=="), sym("s"), 0n], [sym("ret"), 0n]],
            [sym("set!"), sym("sp"), [sym("+"), sym("s"), 112n]],
            [sym("set!"), sym("room"), [sym("-"), sym("room"), 1n]]
          ]
        ],
        [
          sym("let"),
          [[sym("s"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sp")], 0n]]],
          [
            sym("if"),
            [sym("!="), sym("s"), 0n],
            [
              sym("let"),
              [[sym("last"), sym("i64"), sym("s")], [sym("k"), sym("i64"), 1n]],
              [
                sym("while"),
                [
                  sym("and"),
                  [sym("<"), sym("k"), 32n],
                  [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("last")], 112n], 0n]
                ],
                [sym("set!"), sym("last"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("last")], 112n]],
                [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("sp")],
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("last")], 112n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("last")], 112n, 0n],
              [sym("call-void"), "rt_acr_slab_warm_add_locked", [sym("-"), 0n, sym("k")]]
            ]
          ],
          [sym("ret"), sym("s")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_slab_reclaim_yield",
      [
        [sym("w"), sym("i64")],
        [sym("wseq_s"), sym("i64")],
        [sym("dl"), sym("i64")],
        [sym("epfd"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32n], sym("wseq_s")],
        [sym("ret"), 1n]
      ],
      [
        sym("if"),
        [sym(">"), sym("dl"), 0n],
        [
          sym("let"),
          [[sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]]],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("now"), 0n], [sym(">="), sym("now"), sym("dl")]],
            [sym("ret"), 1n]
          ]
        ]
      ],
      [
        sym("impl"),
        [sym("acr-no-reactor"), [sym("progn")]],
        [
          sym("portable"),
          [
            sym("if"),
            [sym(">="), sym("epfd"), 0n],
            [sym("if"), [sym(">"), [sym("call"), "rt_w1s_ppoll_fd", sym("epfd"), 1n, 0n], 0n], [sym("ret"), 1n]]
          ]
        ]
      ],
      [sym("ret"), 0n]
    ]
  ];
}

/** Set the idle reclaimer's optional epoll fd; no shard state exists in the actor-only variant. */
// local
function xaAcrRtCoreIdleEpfd(): unknown {
  return [
    sym("impl"),
    [sym("acr-no-reactor"), [sym("progn")]],
    [
      sym("portable"),
      [
        sym("let*"),
        [
          [
            sym("shs"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
          ],
          [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n]],
          [
            sym("sh"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("shs"), 0n],
                [sym(">="), sym("wid"), 0n],
                [
                  sym("<"),
                  sym("wid"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
                ]
              ],
              [sym("+"), sym("shs"), [sym("shl"), sym("wid"), 7n]],
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("sh"), 0n],
            [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 32n], 0n]
          ],
          [sym("set!"), sym("epfd"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sh")], 8n]]
        ]
      ]
    ]
  ];
}

/** Emit the idle slab reclamation path. */
// local
function xaAcrRtCoreSlabIdle(): unknown {
  return [[sym("routine"), "rt_acr_slab_reclaim_idle", [[sym("w"), sym("i64")], [sym("wseq_s"), sym("i64")], [sym("dl"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_enabled"]], 0n], 0n], [sym("progn"), [sym("call-void"), "rt_acr_msg_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), -1n], [sym("call-void"), "rt_acr_old_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), -1n], [sym("ret")]]], [sym("let*"), [[sym("ssz"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_stack_bytes"]], 0n]], [sym("nsz"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0n]], [sym("slot_sz"), sym("i64"), [sym("+"), [sym("+"), sym("ssz"), sym("nsz")], [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 12288n]]], [sym("pcap"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0n]], [sym("nw_r"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]], [sym("keep"), sym("i64"), [sym("if"), [sym("<="), sym("pcap"), 16n], 0n, [sym("if"), [sym(">"), sym("nw_r"), 16n], [sym("shl"), sym("nw_r"), 2n], 64n]]], [sym("warm"), sym("i64"), [sym("sym-addr"), "acr_slab_warm_count"]], [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_slab_lock"]], [sym("gb"), sym("i64"), [sym("sym-addr"), "acr_slab_batches"]], [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_slab_free"]], [sym("sp_buf"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 256n]]], [sym("epfd"), sym("i64"), -1n], [sym("trim_ok"), sym("i64"), 0n]], xaAcrRtCoreIdleEpfd(), [sym("if"), [sym("<="), sym("pcap"), 16n], [sym("let"), [[sym("mslot"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n], 124064n]]], [sym("while"), [sym("and"), [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n], sym("pcap")], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0n]], [sym("let*"), [[sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n]], [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 112n]], [sym("s0"), sym("i64"), [sym("-"), [sym("-"), sym("b"), sym("ssz")], 2560n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n, sym("nxt")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n], 1n]], [sym("call-void"), "rt_acr_madvise_inward", sym("s0"), [sym("+"), sym("s0"), sym("slot_sz")]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("call-void"), "rt_acr_slab_cold_push_locked", sym("s0")], [sym("call-void"), "rt_spin_unlock", sym("lk")]]]]], [sym("if"), [sym("or"), [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("warm")], 0n], sym("keep")], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_batches"]], 0n], 0n]], [sym("set!"), sym("trim_ok"), [sym("call"), "rt_acr_slab_trim_ready"]]], [sym("while"), [sym("and"), [sym("!="), sym("trim_ok"), 0n], [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("warm")], 0n], sym("keep")], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0n]], [sym("let"), [[sym("batch"), sym("i64"), 0n], [sym("cnt"), sym("i64"), 0n]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32n], sym("wseq_s")], [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("warm")], 0n], sym("keep")]], [sym("set!"), sym("batch"), [sym("call"), "rt_acr_slab_detach_excess", sym("gb"), sym("fp"), sym("keep")]]], [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("if"), [sym("=="), sym("batch"), 0n], [sym("break")]], [sym("let"), [[sym("cur"), sym("i64"), sym("batch")]], [sym("while"), [sym("!="), sym("cur"), 0n], [sym("let"), [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 112n]], [sym("s0"), sym("i64"), [sym("-"), [sym("-"), sym("cur"), sym("ssz")], 2560n]]], [sym("call-void"), "rt_acr_madvise_inward", sym("s0"), [sym("+"), sym("s0"), sym("slot_sz")]], [sym("if"), [sym("<"), sym("cnt"), 32n], [sym("progn"), [sym("storex"), sym("i64"), [sym("i64->ptr"), sym("sp_buf")], sym("cnt"), 8n, 0n, sym("s0")], [sym("set!"), sym("cnt"), [sym("+"), sym("cnt"), 1n]]], [sym("progn"), [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("call-void"), "rt_acr_slab_cold_push_locked", sym("s0")], [sym("call-void"), "rt_spin_unlock", sym("lk")]]], [sym("set!"), sym("cur"), sym("nxt")]]]], [sym("if"), [sym(">"), sym("cnt"), 0n], [sym("progn"), [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("let"), [[sym("j"), sym("i64"), 0n]], [sym("while"), [sym("<"), sym("j"), sym("cnt")], [sym("call-void"), "rt_acr_slab_cold_push_locked", [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("sp_buf")], sym("j"), 8n, 0n]], [sym("set!"), sym("j"), [sym("+"), sym("j"), 1n]]]], [sym("call-void"), "rt_spin_unlock", sym("lk")]]]]], [sym("let"), [[sym("tlk"), sym("i64"), [sym("sym-addr"), "acr_tcp_lock"]], [sym("tgb"), sym("i64"), [sym("sym-addr"), "acr_tcp_batches"]], [sym("keep_b"), sym("i64"), [sym("if"), [sym("<="), sym("pcap"), 16n], 0n, [sym("if"), [sym(">"), sym("nw_r"), 16n], [sym("shr"), [sym("+"), sym("nw_r"), 15n], 4n], 2n]]]], [sym("while"), [sym("and"), [sym("!="), sym("trim_ok"), 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tgb")], 0n], 0n], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0n]], [sym("let"), [[sym("tb"), sym("i64"), 0n]], [sym("call-void"), "rt_spin_lock", sym("tlk")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32n], sym("wseq_s")], [sym("let"), [[sym("prev"), sym("i64"), 0n], [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tgb")], 0n]], [sym("seen"), sym("i64"), 0n]], [sym("while"), [sym("and"), [sym("!="), sym("cur"), 0n], [sym("<"), sym("seen"), sym("keep_b")]], [sym("set!"), sym("prev"), sym("cur")], [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 122952n]], 0n]], [sym("set!"), sym("seen"), [sym("+"), sym("seen"), 1n]]], [sym("if"), [sym("and"), [sym("!="), sym("cur"), 0n], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 122992n]], 0n], 0n]], [sym("let"), [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 122952n]], 0n]]], [sym("if"), [sym("=="), sym("prev"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tgb")], 0n, sym("nxt")], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("prev"), 122952n]], 0n, sym("nxt")]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("cur"), 122952n]], 0n, 0n], [sym("set!"), sym("tb"), sym("cur")]]]]], [sym("call-void"), "rt_spin_unlock", sym("tlk")], [sym("if"), [sym("=="), sym("tb"), 0n], [sym("break")]], [sym("let"), [[sym("c"), sym("i64"), sym("tb")]], [sym("while"), [sym("!="), sym("c"), 0n], [sym("let"), [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("c"), 122944n]], 0n]]], [sym("call-void"), "rt_acr_tc_drop_cold_pages", sym("c")], [sym("set!"), sym("c"), sym("nx")]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tb"), 122992n]], 0n, 1n], [sym("call-void"), "rt_spin_lock", sym("tlk")], [sym("let"), [[sym("tail"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tgb")], 0n]]], [sym("if"), [sym("=="), sym("tail"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tgb")], 0n, sym("tb")], [sym("progn"), [sym("while"), [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tail"), 122952n]], 0n], 0n], [sym("set!"), sym("tail"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tail"), 122952n]], 0n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tail"), 122952n]], 0n, sym("tb")]]]], [sym("call-void"), "rt_spin_unlock", sym("tlk")]]]], [sym("if"), [sym("!="), sym("trim_ok"), 0n], [sym("if"), [sym("and"), [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("warm")], 0n], sym("keep")], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0n]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_trim_ns"]], 0n, 0n]]], [sym("call-void"), "rt_acr_msg_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], [sym("call-void"), "rt_acr_old_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], [sym("call-void"), "rt_acr_nur_pool_trim_idle", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")]]]];
}

/** Emit batch and TC acquisition plus cold-page advice. */
// local
function xaAcrRtCoreTcPoolGet(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_glob_pop",
      [
        [sym("fp"), sym("i64")],
        [sym("gbatch"), sym("i64")],
        [sym("link"), sym("i64")],
        [sym("blink"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]]],
        [
          sym("if"),
          [sym("!="), sym("h"), 0n],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("fp")],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("h"), sym("link")]], 0n]
            ],
            [sym("ret"), sym("h")]
          ]
        ]
      ],
      [
        sym("let"),
        [[sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gbatch")], 0n]]],
        [sym("if"), [sym("=="), sym("b"), 0n], [sym("ret"), 0n]],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("gbatch")],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), sym("blink")]], 0n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("fp")],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), sym("link")]], 0n]
        ],
        [sym("ret"), sym("b")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tc_bump",
      [[sym("cp"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("while"),
        [sym("=="), 0n, 0n],
        [
          sym("let*"),
          [
            [sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n]],
            [sym("slot"), sym("i64"), [sym("and"), sym("cur"), 63n]]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("cur"), 0n], [sym("=="), sym("slot"), 32n]],
            [sym("ret"), 0n]
          ],
          [
            sym("let-mv"),
            [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n, sym("cur"), [sym("+"), sym("cur"), 1n]],
            [
              sym("if"),
              sym("ok"),
              [sym("ret"), [sym("+"), [sym("-"), sym("cur"), sym("slot")], [sym("*"), sym("slot"), 135168n]]]
            ]
          ]
        ]
      ],
      [sym("ret"), 0n]
    ],
    [
      sym("routine"),
      "rt_acr_tc_get_ex",
      null,
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_tcp_lock"]],
          [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_tcp_free"]],
          [sym("batches"), sym("i64"), [sym("sym-addr"), "acr_tcp_batches"]],
          [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_tcp_cur"]],
          [
            sym("mw"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
          ],
          [
            sym("mslot"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("mw"), 0n],
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48n], 124088n],
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("mslot"), 0n],
          [
            sym("let"),
            [
              [
                sym("tc"),
                sym("i64"),
                [sym("call"), "rt_acr_mag_pop", sym("mslot"), 122944n, 122952n, sym("lk"), sym("batches")]
              ]
            ],
            [sym("if"), [sym("!="), sym("tc"), 0n], [sym("ret"), sym("tc"), 0n]]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n], 0n],
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("batches")], 0n], 0n]
          ],
          [
            sym("let"),
            [[sym("tc"), sym("i64"), [sym("call"), "rt_acr_tc_bump", sym("cp")]]],
            [sym("if"), [sym("!="), sym("tc"), 0n], [sym("ret"), sym("tc"), 1n]]
          ]
        ],
        [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
        [
          sym("let"),
          [
            [
              sym("tc"),
              sym("i64"),
              [sym("call"), "rt_acr_glob_pop", sym("fp"), sym("batches"), 122944n, 122952n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("tc"), 0n],
            [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("tc"), 0n]]
          ]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("tc"), sym("i64"), [sym("call"), "rt_acr_tc_bump", sym("cp")]]],
            [
              sym("if"),
              [sym("!="), sym("tc"), 0n],
              [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("tc"), 1n]]
            ]
          ],
          [
            sym("if"),
            [
              sym("=="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_growing"]], 0n],
              0n
            ],
            [
              sym("progn"),
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_growing"]], 0n, 1n],
              [sym("call-void"), "rt_spin_unlock", sym("lk")],
              [
                sym("let"),
                [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 4325376n, 3n, 34n, -1n, 0n]]],
                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_growing"]], 0n, 0n],
                [
                  sym("if"),
                  [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
                  [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), 0n, 0n]]
                ],
                [
                  sym("impl"),
                  [
                    sym("acr-lib"),
                    [sym("call-void"), "rt_acr_lib_track", sym("m"), [sym("or"), 4325376n, [sym("shl"), 1n, 62n]]]
                  ]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n, [sym("+"), sym("m"), 1n]],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("ret"), sym("m"), 1n]
              ]
            ]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("lk")],
          [
            sym("let"),
            [[sym("spn"), sym("i64"), 0n]],
            [
              sym("while"),
              [
                sym("!="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tcp_growing"]], 0n],
                0n
              ],
              [
                sym("if"),
                [sym("<"), sym("spn"), 64n],
                [sym("progn"), [sym("spin-hint")], [sym("set!"), sym("spn"), [sym("+"), sym("spn"), 1n]]],
                [sym("progn"), [sym("sys-void"), sym("sched_yield")], [sym("set!"), sym("spn"), 0n]]
              ]
            ]
          ],
          [sym("call-void"), "rt_acr_pool_lock", sym("lk")]
        ],
        [sym("ret"), 0n, 0n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tc_get",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("tc"), sym("i64")], [sym("_fresh"), sym("i64")]],
        [sym("call"), "rt_acr_tc_get_ex"],
        [sym("ret"), sym("tc")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_madvise_pages",
      [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")], [sym("pg"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("a"),
            sym("i64"),
            [sym("and"), [sym("+"), sym("lo"), [sym("-"), sym("pg"), 1n]], [sym("-"), 0n, sym("pg")]]
          ],
          [sym("b"), sym("i64"), [sym("and"), sym("hi"), [sym("-"), 0n, sym("pg")]]]
        ],
        [sym("if"), [sym("u>="), sym("a"), sym("b")], [sym("ret"), 0n]],
        [sym("ret"), [sym("call"), "rt_acr_madvise", sym("a"), [sym("-"), sym("b"), sym("a")], 4n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_pagesz",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("pg"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_pgsz"]], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("pg"), 0n],
          [
            sym("progn"),
            [sym("set!"), sym("pg"), [sym("call"), "rt_acr_probe_pagesz"]],
            [
              sym("store-rel"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_pgsz"]],
              0n,
              [sym("if"), [sym("=="), sym("pg"), 0n], -1n, sym("pg")]
            ]
          ]
        ],
        [sym("ret"), [sym("if"), [sym("<"), sym("pg"), 0n], 0n, sym("pg")]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_madvise_inward",
      [[sym("lo"), sym("i64")], [sym("hi"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("pg"), sym("i64"), 0n]],
        [
          sym("impl"),
          [sym("apple"), [sym("set!"), sym("pg"), 16384n]],
          [sym("portable"), [sym("set!"), sym("pg"), [sym("call"), "rt_acr_pagesz"]]]
        ],
        [sym("ret"), [sym("call"), "rt_acr_madvise_pages", sym("lo"), sym("hi"), sym("pg")]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tc_drop_cold_pages",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("pg"), sym("i64"), 0n],
          [
            sym("room"),
            sym("i64"),
            [
              sym("if"),
              [
                sym("u<"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69936n]], 0n],
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 69944n]], 0n]
              ],
              1n,
              0n
            ]
          ]
        ],
        [
          sym("impl"),
          [sym("apple"), [sym("set!"), sym("pg"), 16384n]],
          [sym("portable"), [sym("set!"), sym("pg"), [sym("call"), "rt_acr_pagesz"]]]
        ],
        [sym("if"), [sym("=="), sym("pg"), 0n], [sym("ret")]],
        [
          sym("if"),
          [sym("!="), sym("room"), 0n],
          [
            sym("progn"),
            [sym("call-void"), "rt_acr_madvise_pages", sym("tc"), [sym("+"), sym("tc"), 69632n], sym("pg")],
            [
              sym("call-void"),
              "rt_acr_madvise_pages",
              [sym("+"), sym("tc"), 73760n],
              [sym("+"), sym("tc"), 122880n],
              sym("pg")
            ]
          ],
          [sym("call-void"), "rt_acr_madvise_pages", sym("tc"), [sym("+"), sym("tc"), 122880n], sym("pg")]
        ],
        [sym("ret")]
      ]
    ]
  ];
}

/** Emit TC pooling, acquisition policy, and state snapshots. */
// local
function xaAcrRtCoreTcPoolState(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tc_put",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_tcp_lock"]],
          [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_tcp_free"]],
          [
            sym("mw"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
          ],
          [
            sym("mslot"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("mw"), 0n],
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48n], 124088n],
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("!="), sym("mslot"), 0n],
            [
              sym(">="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0n],
              64n
            ]
          ],
          [
            sym("let*"),
            [
              [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("mslot"), 24n]]],
              [sym("d"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("dp"), 0n], 1n]]
            ],
            [
              sym("if"),
              [sym("<="), sym("d"), -16n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), sym("dp"), 0n, 0n],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n, sym("d")]
              ],
              [sym("store"), sym("i64"), sym("dp"), 0n, sym("d")]
            ]
          ],
          [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n, -1n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 123000n]], 0n, 0n],
        [
          sym("if"),
          [
            sym("<="),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0n],
            16n
          ],
          [sym("call-void"), "rt_acr_tc_drop_cold_pages", sym("tc")]
        ],
        [
          sym("if"),
          [sym("!="), sym("mslot"), 0n],
          [
            sym("progn"),
            [
              sym("call-void"),
              "rt_acr_mag_push",
              sym("mslot"),
              sym("tc"),
              122944n,
              122952n,
              sym("lk"),
              [sym("sym-addr"), "acr_tcp_batches"]
            ],
            [sym("ret")]
          ]
        ],
        [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), [sym("+"), sym("tc"), 122944n]],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, sym("tc")],
        [sym("call-void"), "rt_spin_unlock", sym("lk")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tc_fresh",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("tc"), sym("i64")], [sym("fresh"), sym("i64")]],
        [sym("call"), "rt_acr_tc_alloc_ex"],
        [sym("if"), [sym("=="), sym("tc"), 0n], [sym("ret"), 0n]],
        [sym("if"), [sym("=="), sym("fresh"), 0n], [sym("call-void"), "rt_acr_clear_tc", sym("tc")]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 0n, sym("tc")],
        [sym("ret"), sym("tc")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tc_alloc_ex",
      null,
      sym("->"),
      [sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("tc"), sym("i64")], [sym("fresh"), sym("i64")]],
        [sym("call"), "rt_acr_tc_get_ex"],
        [
          sym("if"),
          [sym("!="), sym("tc"), 0n],
          [
            sym("progn"),
            [
              sym("if"),
              [sym("=="), sym("fresh"), 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tc"), 122992n]], 0n, 0n]
            ],
            [
              sym("let"),
              [[sym("mslot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 124088n]]],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("!="), sym("mslot"), 0n],
                  [
                    sym(">="),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_cache"]], 0n],
                    64n
                  ]
                ],
                [
                  sym("let*"),
                  [
                    [sym("dp"), sym("ptr"), [sym("i64->ptr"), [sym("+"), sym("mslot"), 24n]]],
                    [sym("d"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), sym("dp"), 0n], 1n]]
                  ],
                  [
                    sym("if"),
                    [sym(">="), sym("d"), 16n],
                    [
                      sym("progn"),
                      [sym("store"), sym("i64"), sym("dp"), 0n, 0n],
                      [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n, sym("d")]
                    ],
                    [sym("store"), sym("i64"), sym("dp"), 0n, sym("d")]
                  ]
                ],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tc_attached"]], 0n, 1n]
              ]
            ]
          ]
        ],
        [sym("ret"), sym("tc"), sym("fresh")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tc_alloc",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let-mv"),
        [[sym("tc"), sym("i64")], [sym("_fresh"), sym("i64")]],
        [sym("call"), "rt_acr_tc_alloc_ex"],
        [sym("ret"), sym("tc")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_fn_needs_tc",
      [[sym("fn"), sym("val")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("obj"), sym("i64"), [sym("-"), [sym("val->i64"), sym("fn")], 4n]],
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("hp"), sym("i64"), [sym("hp-get")]],
          [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
          [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]]
        ],
        [
          sym("ret"),
          [
            sym("if"),
            [
              sym("or"),
              [
                sym("and"),
                [sym("!="), sym("ns"), 0n],
                [sym("u>="), sym("obj"), sym("ns")],
                [sym("u<"), sym("obj"), sym("hp")]
              ],
              [
                sym("and"),
                [sym("!="), sym("os"), 0n],
                [sym("u>="), sym("obj"), sym("os")],
                [sym("u<"), sym("obj"), sym("ob")]
              ]
            ],
            1n,
            0n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tc_clean",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tp"), sym("ptr"), [sym("i64->ptr"), sym("tc")]]],
        [
          sym("ret"),
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 208n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 200n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 320n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 400n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 65472n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 65496n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 69632n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 70040n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 70056n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 70064n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 73696n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 73704n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 122904n], 0n],
              [sym("!="), [sym("load"), sym("i64"), sym("tp"), 122984n], 0n]
            ],
            0n,
            1n
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tc_snapshot",
      [[sym("tc"), sym("i64")], [sym("b"), sym("i64")], [sym("restore"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), sym("restore"), 0n],
        [
          sym("progn"),
          [
            sym("memcpy"),
            [sym("i64->ptr"), sym("b")],
            [sym("i64->ptr"), [sym("+"), sym("tc"), 122880n]],
            112n
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("b"), 112n]],
            [sym("i64->ptr"), [sym("+"), sym("tc"), 8n]],
            504n
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("b"), 616n]],
            [sym("i64->ptr"), [sym("+"), sym("tc"), 63392n]],
            32n
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("b"), 648n]],
            [sym("i64->ptr"), [sym("+"), sym("tc"), 65472n]],
            64n
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("b"), 712n]],
            [sym("i64->ptr"), [sym("+"), sym("tc"), 69632n]],
            168n
          ]
        ],
        [
          sym("progn"),
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 122880n]],
            [sym("i64->ptr"), sym("b")],
            112n
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 8n]],
            [sym("i64->ptr"), [sym("+"), sym("b"), 112n]],
            504n
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 63392n]],
            [sym("i64->ptr"), [sym("+"), sym("b"), 616n]],
            32n
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 65472n]],
            [sym("i64->ptr"), [sym("+"), sym("b"), 648n]],
            64n
          ],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("tc"), 69632n]],
            [sym("i64->ptr"), [sym("+"), sym("b"), 712n]],
            168n
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 0n, sym("tc")]
        ]
      ]
    ]
  ];
}

/** Emit allocation and recycling for compact parked-actor blocks. */
// local
function xaAcrRtCoreCompactBlocks(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_cblk_alloc",
      [[sym("cls"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cblk_lock"]],
          [
            sym("fp"),
            sym("i64"),
            [sym("+"), [sym("sym-addr"), "acr_cblk_free"], [sym("shl"), sym("cls"), 3n]]
          ],
          [
            sym("gb"),
            sym("i64"),
            [sym("+"), [sym("sym-addr"), "acr_cblk_batches"], [sym("shl"), sym("cls"), 3n]]
          ],
          [sym("bsz"), sym("i64"), [sym("shl"), [sym("+"), sym("cls"), 1n], 6n]],
          [
            sym("mw"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
          ],
          [
            sym("stc"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("mw"), 0n],
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48n],
              0n
            ]
          ],
          [
            sym("mslot"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("stc"), 0n],
              [sym("+"), sym("stc"), [sym("+"), 124128n, [sym("shl"), sym("cls"), 4n]]],
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("mslot"), 0n],
          [
            sym("let"),
            [[sym("mb"), sym("i64"), [sym("call"), "rt_acr_mag_pop", sym("mslot"), 0n, 8n, sym("lk"), sym("gb")]]],
            [sym("if"), [sym("!="), sym("mb"), 0n], [sym("ret"), sym("mb")]],
            [
              sym("if"),
              [sym("<"), sym("cls"), 31n],
              [
                sym("let"),
                [
                  [
                    sym("ub"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_acr_mag_pop",
                      [sym("+"), sym("mslot"), 16n],
                      0n,
                      8n,
                      sym("lk"),
                      [sym("+"), sym("gb"), 8n]
                    ]
                  ]
                ],
                [sym("if"), [sym("!="), sym("ub"), 0n], [sym("ret"), sym("ub")]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("bp"), sym("i64"), [sym("+"), sym("stc"), 124640n]],
                [sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n]]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), sym("p"), 0n],
                  [
                    sym("u>"),
                    [sym("+"), sym("p"), sym("bsz")],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 8n]
                  ]
                ],
                [
                  sym("let"),
                  [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 262144n, 3n, 32802n, -1n, 0n]]],
                  [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
                  [sym("set!"), sym("p"), sym("m")],
                  [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("m"), 262144n]]],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bp")], 8n, [sym("+"), sym("m"), 262144n]]
                ]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n, [sym("+"), sym("p"), sym("bsz")]],
              [sym("ret"), sym("p")]
            ]
          ]
        ],
        [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
        [
          sym("let"),
          [[sym("gbk"), sym("i64"), [sym("call"), "rt_acr_glob_pop", sym("fp"), sym("gb"), 0n, 8n]]],
          [
            sym("if"),
            [sym("!="), sym("gbk"), 0n],
            [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("gbk")]]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("p"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_ptr"]], 0n]
            ],
            [
              sym("e"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_end"]], 0n]
            ],
            [sym("drop_m"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("p"), 0n], [sym("u>"), [sym("+"), sym("p"), sym("bsz")], sym("e")]],
            [
              sym("progn"),
              [sym("call-void"), "rt_spin_unlock", sym("lk")],
              [
                sym("let"),
                [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 1048576n, 3n, 34n, -1n, 0n]]],
                [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                [
                  sym("set!"),
                  sym("p"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_ptr"]], 0n]
                ],
                [
                  sym("set!"),
                  sym("e"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_end"]], 0n]
                ],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("p"), 0n], [sym("u<="), [sym("+"), sym("p"), sym("bsz")], sym("e")]],
                  [sym("set!"), sym("drop_m"), sym("m")],
                  [
                    sym("progn"),
                    [sym("set!"), sym("p"), sym("m")],
                    [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("m"), 1048576n]]],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_end"]],
                      0n,
                      [sym("+"), sym("m"), 1048576n]
                    ]
                  ]
                ]
              ]
            ]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("sym-addr"), "acr_cblk_ptr"]],
            0n,
            [sym("+"), sym("p"), sym("bsz")]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("lk")],
          [
            sym("if"),
            [sym("!="), sym("drop_m"), 0n],
            [sym("sys-void"), sym("munmap"), sym("drop_m"), 1048576n]
          ],
          [sym("ret"), sym("p")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_cblk_pop_free",
      [[sym("cls"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cblk_lock"]],
          [
            sym("fp"),
            sym("i64"),
            [sym("+"), [sym("sym-addr"), "acr_cblk_free"], [sym("shl"), sym("cls"), 3n]]
          ],
          [
            sym("gb"),
            sym("i64"),
            [sym("+"), [sym("sym-addr"), "acr_cblk_batches"], [sym("shl"), sym("cls"), 3n]]
          ],
          [
            sym("mslot"),
            sym("i64"),
            [sym("call"), "rt_acr_mag_slot", [sym("+"), 124128n, [sym("shl"), sym("cls"), 4n]]]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("mslot"), 0n],
          [
            sym("let"),
            [[sym("mb"), sym("i64"), [sym("call"), "rt_acr_mag_pop", sym("mslot"), 0n, 8n, sym("lk"), sym("gb")]]],
            [sym("if"), [sym("!="), sym("mb"), 0n], [sym("ret"), sym("mb")]]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n], 0n],
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0n], 0n]
          ],
          [sym("ret"), 0n]
        ],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("let"),
          [[sym("gbk"), sym("i64"), [sym("call"), "rt_acr_glob_pop", sym("fp"), sym("gb"), 0n, 8n]]],
          [sym("call-void"), "rt_spin_unlock", sym("lk")],
          [sym("ret"), sym("gbk")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_cblk_shrink",
      [
        [sym("act"), sym("i64")],
        [sym("b"), sym("i64")],
        [sym("ncls"), sym("i64")],
        [sym("used_bytes"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("cls"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 0n]],
          [sym("bp"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 124640n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("bp"), 0n],
            [sym("<"), sym("ncls"), 0n],
            [sym(">="), sym("ncls"), sym("cls")]
          ],
          [sym("ret")]
        ],
        [
          sym("let*"),
          [
            [
              sym("newest"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("=="),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n],
                  [sym("+"), sym("b"), [sym("shl"), [sym("+"), sym("cls"), 1n], 6n]]
                ],
                1n,
                0n
              ]
            ],
            [
              sym("mslot"),
              sym("i64"),
              [sym("call"), "rt_acr_mag_slot", [sym("+"), 124128n, [sym("shl"), sym("ncls"), 4n]]]
            ],
            [
              sym("has_free"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("or"),
                  [
                    sym("and"),
                    [sym("!="), sym("mslot"), 0n],
                    [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n], 0n]
                  ],
                  [
                    sym("!="),
                    [
                      sym("load-acq"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_cblk_batches"], [sym("shl"), sym("ncls"), 3n]]],
                      0n
                    ],
                    0n
                  ],
                  [
                    sym("!="),
                    [
                      sym("load-acq"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_cblk_free"], [sym("shl"), sym("ncls"), 3n]]],
                      0n
                    ],
                    0n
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
              [sym("!="), sym("has_free"), 0n],
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 16n], 0n]
            ],
            [
              sym("let"),
              [[sym("nb"), sym("i64"), [sym("call"), "rt_acr_cblk_pop_free", sym("ncls")]]],
              [
                sym("if"),
                [sym("!="), sym("nb"), 0n],
                [
                  sym("progn"),
                  [sym("memcpy"), [sym("i64->ptr"), sym("nb")], [sym("i64->ptr"), sym("b")], sym("used_bytes")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("nb")], 0n, sym("ncls")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248n, sym("nb")],
                  [
                    sym("if"),
                    [sym("!="), sym("newest"), 0n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bp")], 0n, sym("b")],
                    [sym("call-void"), "rt_acr_cblk_free", sym("b")]
                  ],
                  [sym("ret")]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("newest"), 0n],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("bp")],
                0n,
                [sym("+"), sym("b"), [sym("shl"), [sym("+"), sym("ncls"), 1n], 6n]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("b")], 0n, sym("ncls")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_cblk_free",
      [[sym("b"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cls"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 0n]],
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cblk_lock"]],
          [
            sym("fp"),
            sym("i64"),
            [sym("+"), [sym("sym-addr"), "acr_cblk_free"], [sym("shl"), sym("cls"), 3n]]
          ],
          [
            sym("mw"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
          ],
          [
            sym("mslot"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("mw"), 0n],
              [
                sym("+"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48n],
                [sym("+"), 124128n, [sym("shl"), sym("cls"), 4n]]
              ],
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("mslot"), 0n],
          [
            sym("progn"),
            [
              sym("call-void"),
              "rt_acr_mag_push",
              sym("mslot"),
              sym("b"),
              0n,
              8n,
              sym("lk"),
              [sym("+"), [sym("sym-addr"), "acr_cblk_batches"], [sym("shl"), sym("cls"), 3n]]
            ],
            [sym("ret")]
          ]
        ],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("b")],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, sym("b")],
        [sym("call-void"), "rt_spin_unlock", sym("lk")]
      ]
    ]
  ];
}

/**
 * Emit the per-worker message-node magazine: a lock-free [head, count] list at sched TC+127600 that refills from
 * and spills to acr_msg_batches in B-node batches (B = 32 x 4 KiB on x86-64, 8 x 16 KiB on AArch64), so steady fanout
 * takes acr_msg_lock once per B nodes. A magazine keeps at most 2B nodes (256 KiB) warm per worker and is never trimmed;
 * the global pool counts only nodes on acr_msg_head and acr_msg_batches (acr_msg_cnt = |head| + B * |batches|).
 */
// local
function xaAcrRtCoreMsgMag(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_msg_mag",
      [[sym("cap"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("<"), sym("cap"), 512n], [sym("ret"), 0n]],
      [sym("tailcall"), "rt_acr_mag_slot", 127600n]
    ],
    [
      sym("routine"),
      "rt_acr_msg_node_init",
      [[sym("n"), sym("i64")], [sym("nsz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 0n, 0n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 8n, sym("nsz")],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("n")], 16n, 0n],
      [sym("ret"), sym("n")]
    ],
    [
      sym("routine"),
      "rt_acr_msg_refill",
      [[sym("ms"), sym("i64")], [sym("nsz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]],
          [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_msg_head"]],
          [sym("gb"), sym("i64"), [sym("sym-addr"), "acr_msg_batches"]],
          [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]],
          [sym("ga"), sym("i64"), [sym("sym-addr"), "acr_msg_gact"]],
          [sym("bsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 8n, 32n]],
          [sym("fst"), sym("i64"), 0n],
          [sym("n"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0n], 0n],
            [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n], 0n]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
          [sym("call-void"), "rt_spin_lock", sym("lk")]
        ],
        [sym("set!"), sym("fst"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0n]],
        [
          sym("if"),
          [sym("!="), sym("fst"), 0n],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("gb")],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fst")], 8n]
            ],
            [sym("set!"), sym("n"), sym("bsz")]
          ],
          [
            sym("let"),
            [
              [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]],
              [sym("lst"), sym("i64"), 0n]
            ],
            [sym("set!"), sym("fst"), sym("cur")],
            [
              sym("while"),
              [sym("and"), [sym("!="), sym("cur"), 0n], [sym("<"), sym("n"), sym("bsz")]],
              [sym("set!"), sym("lst"), sym("cur")],
              [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
              [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
            ],
            [
              sym("if"),
              [sym("!="), sym("lst"), 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("lst")], 0n, 0n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n, sym("cur")]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("n"), 0n],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("ca")],
              0n,
              [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n], sym("n")]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("ga")],
              0n,
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ga")], 0n], 1n]
            ]
          ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n],
        [sym("if"), [sym("=="), sym("n"), 0n], [sym("ret"), 0n]],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("ms")],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fst")], 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8n, [sym("-"), sym("n"), 1n]],
        [sym("tailcall"), "rt_acr_msg_node_init", sym("fst"), sym("nsz")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_msg_spill",
      [[sym("ms"), sym("i64")], [sym("cap"), sym("i64")], [sym("nsz"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0n]],
          [sym("lst"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0n]],
          [sym("bsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 8n, 32n]],
          [sym("i"), sym("i64"), 1n],
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]],
          [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]]
        ],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("bsz")],
          [sym("set!"), sym("lst"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lst")], 0n]],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("ms")],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lst")], 0n]
        ],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("ms")],
          8n,
          [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8n], sym("bsz")]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("lst")], 0n, 0n],
        [
          sym("if"),
          [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
          [sym("call-void"), "rt_spin_lock", sym("lk")]
        ],
        [
          sym("let"),
          [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n]]],
          [
            sym("if"),
            [sym("<="), [sym("+"), sym("cnt"), sym("bsz")], sym("cap")],
            [
              sym("let"),
              [
                [sym("gb"), sym("i64"), [sym("sym-addr"), "acr_msg_batches"]],
                [sym("ga"), sym("i64"), [sym("sym-addr"), "acr_msg_gact"]]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("b")],
                8n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0n]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0n, sym("b")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n, [sym("+"), sym("cnt"), sym("bsz")]],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("ga")],
                0n,
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ga")], 0n], 1n]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n],
              [sym("ret")]
            ]
          ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n],
        [
          sym("while"),
          [sym("!="), sym("b"), 0n],
          [
            sym("let"),
            [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 0n]]],
            [sym("sys-void"), sym("munmap"), sym("b"), sym("nsz")],
            [sym("set!"), sym("b"), sym("nx")]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Emit ACR-dedicated message-node pool (page-size-aware 16 MiB default cap, overridable via
 * ALIEN_ACR_MSG_POOL_CAP) and wire encoder so high-fanout non-immediate bursts reuse nodes without
 * 256-node munmap TLB shootdowns or touching stock w2_par.
 */
// local
function xaAcrRtCoreMsgPool(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_msg_alloc",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
          [
            sym("raw_cap"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cap"]], 0n]
          ],
          [
            sym("cap"),
            sym("i64"),
            [
              sym("if"),
              [sym(">"), sym("raw_cap"), 0n],
              [sym("-"), sym("raw_cap"), 1n],
              [sym("if"), [sym("=="), [sym("arch-id")], 1n], 1024n, 4096n]
            ]
          ],
          [sym("ms"), sym("i64"), [sym("call"), "rt_acr_msg_mag", sym("cap")]]
        ],
        [
          sym("if"),
          [sym("!="), sym("ms"), 0n],
          [
            sym("let"),
            [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0n]]],
            [
              sym("if"),
              [sym("!="), sym("h"), 0n],
              [
                sym("progn"),
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("ms")],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0n]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("ms")],
                  8n,
                  [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8n], 1n]
                ],
                [sym("tailcall"), "rt_acr_msg_node_init", sym("h"), sym("nsz")]
              ]
            ],
            [
              sym("let"),
              [[sym("r"), sym("i64"), [sym("call"), "rt_acr_msg_refill", sym("ms"), sym("nsz")]]],
              [sym("if"), [sym("!="), sym("r"), 0n], [sym("ret"), sym("r")]]
            ]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [
                sym("!="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_head"]], 0n],
                0n
              ],
              [
                sym("!="),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_batches"]], 0n],
                0n
              ]
            ],
            [
              sym("let"),
              [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]], [sym("n"), sym("i64"), 0n]],
              [
                sym("if"),
                [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
                [sym("call-void"), "rt_spin_lock", sym("lk")]
              ],
              [
                sym("set!"),
                sym("n"),
                [
                  sym("call"),
                  "rt_acr_glob_pop",
                  [sym("sym-addr"), "acr_msg_head"],
                  [sym("sym-addr"), "acr_msg_batches"],
                  0n,
                  8n
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("n"), 0n],
                [
                  sym("let"),
                  [
                    [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]],
                    [sym("ga"), sym("i64"), [sym("sym-addr"), "acr_msg_gact"]]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("ca")],
                    0n,
                    [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n], 1n]
                  ],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("ga")],
                    0n,
                    [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ga")], 0n], 1n]
                  ]
                ]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n],
              [
                sym("if"),
                [sym("!="), sym("n"), 0n],
                [sym("tailcall"), "rt_acr_msg_node_init", sym("n"), sym("nsz")]
              ]
            ]
          ]
        ],
        [sym("tailcall"), "rt_acr_msg_alloc_fresh", sym("ms"), sym("cap"), sym("nsz")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_msg_alloc_fresh",
      [[sym("ms"), sym("i64")], [sym("cap"), sym("i64")], [sym("nsz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("nsh"), sym("i64"), [sym("if"), [sym("=="), sym("nsz"), 16384n], 14n, 12n]],
          [sym("nper"), sym("i64"), [sym("shr"), 65536n, sym("nsh")]],
          [sym("bm"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 65536n, 3n, 34n, -1n, 0n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("<="), sym("bm"), 0n], [sym("u>"), sym("bm"), -4096n]],
          [sym("tailcall"), "rt_w2p_msg_alloc", 0n]
        ],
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
          [sym("!="), sym("ms"), 0n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0n, [sym("+"), sym("bm"), sym("nsz")]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8n, [sym("-"), sym("nper"), 1n]],
            [sym("tailcall"), "rt_acr_msg_node_init", sym("bm"), sym("nsz")]
          ]
        ],
        [
          sym("let"),
          [
            [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]],
            [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_msg_head"]],
            [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]]
          ],
          [
            sym("if"),
            [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
            [sym("call-void"), "rt_spin_lock", sym("lk")]
          ],
          [
            sym("let"),
            [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n]]],
            [
              sym("if"),
              [sym("<"), [sym("+"), sym("cnt"), [sym("-"), sym("nper"), 1n]], sym("cap")],
              [
                sym("let"),
                [[sym("ga"), sym("i64"), [sym("sym-addr"), "acr_msg_gact"]]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("bm"), [sym("-"), 65536n, sym("nsz")]]],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n, [sym("+"), sym("bm"), sym("nsz")]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("ca")],
                  0n,
                  [sym("+"), sym("cnt"), [sym("-"), sym("nper"), 1n]]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("ga")],
                  0n,
                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ga")], 0n], 1n]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n]
              ],
              [
                sym("progn"),
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n],
                [sym("sys-void"), sym("munmap"), [sym("+"), sym("bm"), sym("nsz")], [sym("-"), 65536n, sym("nsz")]]
              ]
            ]
          ]
        ],
        [sym("tailcall"), "rt_acr_msg_node_init", sym("bm"), sym("nsz")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_msg_free",
      [[sym("msg"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("msg"), 0n], [sym("ret")]],
      [
        sym("let*"),
        [
          [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 16n]],
          [sym("ab"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("msg")], 8n]],
          [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
          [
            sym("raw_cap"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cap"]], 0n]
          ],
          [
            sym("cap"),
            sym("i64"),
            [
              sym("if"),
              [sym(">"), sym("raw_cap"), 0n],
              [sym("-"), sym("raw_cap"), 1n],
              [sym("if"), [sym("=="), [sym("arch-id")], 1n], 1024n, 4096n]
            ]
          ]
        ],
        [
          sym("if"),
          [
            sym("and"),
            [sym("=="), [sym("and"), sym("fl"), 3746994889972252672n], 0n],
            [sym("=="), sym("ab"), sym("nsz")]
          ],
          [
            sym("let"),
            [[sym("ms"), sym("i64"), [sym("call"), "rt_acr_msg_mag", sym("cap")]]],
            [
              sym("if"),
              [sym("!="), sym("ms"), 0n],
              [
                sym("let"),
                [[sym("c"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8n], 1n]]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("msg")],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ms")], 0n, sym("msg")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ms")], 8n, sym("c")],
                [
                  sym("if"),
                  [sym("<"), sym("c"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16n, 64n]],
                  [sym("ret")]
                ],
                [sym("tailcall"), "rt_acr_msg_spill", sym("ms"), sym("cap"), sym("nsz")]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]],
                [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_msg_head"]],
                [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]]
              ],
              [
                sym("if"),
                [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
                [sym("call-void"), "rt_spin_lock", sym("lk")]
              ],
              [
                sym("let"),
                [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n]]],
                [
                  sym("if"),
                  [sym("<"), sym("cnt"), sym("cap")],
                  [
                    sym("let"),
                    [[sym("ga"), sym("i64"), [sym("sym-addr"), "acr_msg_gact"]]],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("msg")],
                      0n,
                      [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]
                    ],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n, sym("msg")],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n, [sym("+"), sym("cnt"), 1n]],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), sym("ga")],
                      0n,
                      [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ga")], 0n], 1n]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n],
                    [sym("ret")]
                  ]
                ]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n]
            ]
          ]
        ],
        [sym("tailcall"), "rt_w2p_msg_free", sym("msg")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_wire_encode",
      [[sym("v"), sym("val")], [sym("is_remote"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_ext_bytes_prescan_no_host", [sym("val->i64"), sym("v")]],
      [
        sym("let"),
        [[sym("msg"), sym("i64"), [sym("call"), "rt_acr_msg_alloc"]]],
        [
          sym("if"),
          [sym("=="), sym("msg"), 0n],
          [sym("progn"), [sym("call-void"), "rt_gc_oom"], [sym("ret"), 0n]]
        ],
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
            [
              sym("if"),
              [sym("!="), sym("fmsg"), 0n],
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
                [sym("ret"), sym("fmsg")]
              ]
            ],
            [
              sym("if"),
              [sym("=="), sym("ek"), 1n],
              [sym("call-void"), "rt_prim_oob"],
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
                    [sym("call-void"), "rt_fatal_str", [sym("data"), "acr_d_msg_unser"]]
                  ]
                ]
              ]
            ],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ]
  ];
}

/** Emit ACR message-node pool shutdown drain (no-TC, for --acr --lib) and the hysteresis-gated idle trimmer. */
// local
function xaAcrRtCoreMsgPoolMaint(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_msg_pool_drain",
      null,
      sym("->"),
      null,
      [sym("attrs"), sym("noguard"), sym("no-tc")],
      [
        sym("let*"),
        [
          [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
          [sym("lp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_lock"]]],
          [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_msg_head"]],
          [sym("gb"), sym("i64"), [sym("sym-addr"), "acr_msg_batches"]],
          [sym("cur"), sym("i64"), 0n],
          [sym("bat"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("!="), [sym("xchg"), sym("i64"), sym("lp"), 0n, 1n], 0n],
          [sym("while"), [sym("!="), [sym("load-acq"), sym("i64"), sym("lp"), 0n], 0n], [sym("spin-hint")]]
        ],
        [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]],
        [sym("set!"), sym("bat"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0n]],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cnt"]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_gact"]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_act"]], 0n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_ns"]], 0n, 0n],
        [sym("store-rel"), sym("i64"), sym("lp"), 0n, 0n],
        [
          sym("while"),
          [sym("!="), sym("bat"), 0n],
          [
            sym("let"),
            [[sym("nb"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bat")], 8n]]],
            [
              sym("while"),
              [sym("!="), sym("bat"), 0n],
              [
                sym("let"),
                [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bat")], 0n]]],
                [sym("call-void"), "rt_pal_munmap_raw", sym("bat"), sym("nsz")],
                [sym("set!"), sym("bat"), sym("nx")]
              ]
            ],
            [sym("set!"), sym("bat"), sym("nb")]
          ]
        ],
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
      "rt_acr_msg_trim_ready",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("act"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_gact"]], 0n]
          ],
          [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
          [
            sym("ts"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_ns"]], 0n]
          ]
        ],
        [sym("if"), [sym("<="), sym("now"), 0n], [sym("ret"), 1n]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("ts"), 0n],
            [
              sym("!="),
              sym("act"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_act"]], 0n]
            ]
          ],
          [
            sym("progn"),
            [
              sym("store-rel"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_act"]],
              0n,
              sym("act")
            ],
            [
              sym("store-rel"),
              sym("i64"),
              [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_ns"]],
              0n,
              sym("now")
            ],
            [sym("ret"), 0n]
          ]
        ],
        [sym("ret"), [sym("if"), [sym(">="), [sym("-"), sym("now"), sym("ts")], 250000000n], 1n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_msg_trim_due",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("keep"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 64n, 256n]],
          [
            sym("ts"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_trim_ns"]], 0n]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("ts"), 0n],
            [
              sym("<="),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_msg_cnt"]], 0n],
              sym("keep")
            ]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("let"),
          [
            [sym("now"), sym("i64"), [sym("call"), "rt_acr_now_ns"]],
            [sym("due"), sym("i64"), [sym("+"), sym("ts"), 251000000n]]
          ],
          [sym("if"), [sym("<="), sym("now"), 0n], [sym("ret"), 0n]],
          [
            sym("ret"),
            [sym("if"), [sym(">"), sym("due"), sym("now")], sym("due"), [sym("+"), sym("now"), 10000000n]]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_msg_trim_detach",
      [[sym("keep"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_msg_lock"]],
          [sym("hd"), sym("i64"), [sym("sym-addr"), "acr_msg_head"]],
          [sym("gb"), sym("i64"), [sym("sym-addr"), "acr_msg_batches"]],
          [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]],
          [sym("batch"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
          [sym("call-void"), "rt_spin_lock", sym("lk")]
        ],
        [
          sym("let"),
          [
            [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n]],
            [sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gb")], 0n]]
          ],
          [
            sym("if"),
            [
              sym("and"),
              [sym(">"), sym("cnt"), sym("keep")],
              [sym("!="), sym("b"), 0n],
              [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n], 0n]
            ],
            [
              sym("progn"),
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("gb")],
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("b")], 8n]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), sym("ca")],
                0n,
                [sym("-"), sym("cnt"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 8n, 32n]]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n],
              [sym("ret"), sym("b")]
            ]
          ],
          [
            sym("let"),
            [
              [sym("cur"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]],
              [sym("n"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [
                sym("and"),
                [sym(">"), sym("cnt"), sym("keep")],
                [sym("!="), sym("cur"), 0n],
                [sym("<"), sym("n"), 64n]
              ],
              [
                sym("let"),
                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, sym("batch")],
                [sym("set!"), sym("batch"), sym("cur")],
                [sym("set!"), sym("cur"), sym("nxt")],
                [sym("set!"), sym("cnt"), [sym("-"), sym("cnt"), 1n]],
                [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n, sym("cur")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n, sym("cnt")]
          ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n],
        [sym("ret"), sym("batch")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_msg_pool_trim_idle",
      [
        [sym("w"), sym("i64")],
        [sym("wseq_s"), sym("i64")],
        [sym("dl"), sym("i64")],
        [sym("epfd"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("nsz"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]],
          [sym("keep"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 64n, 256n]],
          [sym("ca"), sym("i64"), [sym("sym-addr"), "acr_msg_cnt"]],
          [sym("done"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n], sym("keep")],
          [sym("ret")]
        ],
        [sym("if"), [sym("=="), [sym("call"), "rt_acr_msg_trim_ready"], 0n], [sym("ret")]],
        [
          sym("while"),
          [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("ca")], 0n], sym("keep")],
          [sym("if"), [sym("and"), [sym("=="), sym("w"), 0n], [sym(">="), sym("done"), 256n]], [sym("ret")]],
          [
            sym("if"),
            [
              sym("and"),
              [sym("!="), sym("w"), 0n],
              [
                sym("!="),
                [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")],
                0n
              ]
            ],
            [sym("ret")]
          ],
          [
            sym("let"),
            [[sym("batch"), sym("i64"), [sym("call"), "rt_acr_msg_trim_detach", sym("keep")]]],
            [sym("if"), [sym("=="), sym("batch"), 0n], [sym("ret")]],
            [
              sym("while"),
              [sym("!="), sym("batch"), 0n],
              [
                sym("let"),
                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("batch")], 0n]]],
                [sym("sys-void"), sym("munmap"), sym("batch"), sym("nsz")],
                [sym("set!"), sym("batch"), sym("nxt")],
                [sym("set!"), sym("done"), [sym("+"), sym("done"), 1n]]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit the sparse TC encoding used for parked actors. */
// local
function xaAcrRtCoreSparseSnapshot(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_nz_range",
      [[sym("p"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n], [sym("c"), sym("i64"), 0n]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("if"),
            [sym("!="), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 0n], 0n],
            [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("c")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_snap_nnz",
      [[sym("tc"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("ret"),
        [
          sym("+"),
          [
            sym("+"),
            [
              sym("+"),
              [sym("call"), "rt_acr_nz_range", [sym("+"), sym("tc"), 122880n], 14n],
              [sym("call"), "rt_acr_nz_range", [sym("+"), sym("tc"), 8n], 63n]
            ],
            [
              sym("+"),
              [sym("call"), "rt_acr_nz_range", [sym("+"), sym("tc"), 63392n], 4n],
              [sym("call"), "rt_acr_nz_range", [sym("+"), sym("tc"), 65472n], 8n]
            ]
          ],
          [sym("call"), "rt_acr_nz_range", [sym("+"), sym("tc"), 69632n], 21n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_spk_pack",
      [
        [sym("p"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("bm"), sym("i64")],
        [sym("bit0"), sym("i64")],
        [sym("d"), sym("i64")],
        [sym("lim"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("d"), 0n], [sym("ret"), 0n]],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n], [sym("q"), sym("i64"), sym("d")]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let"),
            [[sym("v"), sym("i64"), [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("p")], sym("i"), 8n, 0n]]],
            [
              sym("if"),
              [sym("!="), sym("v"), 0n],
              [
                sym("let*"),
                [
                  [sym("bit"), sym("i64"), [sym("+"), sym("bit0"), sym("i")]],
                  [sym("wp"), sym("i64"), [sym("+"), sym("bm"), [sym("shl"), [sym("shr"), sym("bit"), 6n], 3n]]]
                ],
                [sym("if"), [sym("u>"), [sym("+"), sym("q"), 8n], sym("lim")], [sym("ret"), 0n]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("wp")],
                  0n,
                  [
                    sym("or"),
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("wp")], 0n],
                    [sym("shl"), 1n, [sym("and"), sym("bit"), 63n]]
                  ]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("q")], 0n, sym("v")],
                [sym("set!"), sym("q"), [sym("+"), sym("q"), 8n]]
              ]
            ]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [sym("ret"), sym("q")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_spk_unpack",
      [
        [sym("p"), sym("i64")],
        [sym("n"), sym("i64")],
        [sym("bm"), sym("i64")],
        [sym("bit0"), sym("i64")],
        [sym("q0"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n], [sym("q"), sym("i64"), sym("q0")]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("n")],
          [
            sym("let*"),
            [
              [sym("bit"), sym("i64"), [sym("+"), sym("bit0"), sym("i")]],
              [sym("sh"), sym("i64"), [sym("and"), sym("bit"), 63n]],
              [sym("room"), sym("i64"), [sym("-"), 64n, sym("sh")]],
              [
                sym("take"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("<"), [sym("-"), sym("n"), sym("i")], sym("room")],
                  [sym("-"), sym("n"), sym("i")],
                  sym("room")
                ]
              ],
              [
                sym("wv0"),
                sym("i64"),
                [
                  sym("shr"),
                  [
                    sym("load"),
                    sym("i64"),
                    [sym("i64->ptr"), [sym("+"), sym("bm"), [sym("shl"), [sym("shr"), sym("bit"), 6n], 3n]]],
                    0n
                  ],
                  sym("sh")
                ]
              ],
              [
                sym("wv"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("<"), sym("take"), 64n],
                  [sym("and"), sym("wv0"), [sym("-"), [sym("shl"), 1n, sym("take")], 1n]],
                  sym("wv0")
                ]
              ]
            ],
            [
              sym("while"),
              [sym("!="), sym("wv"), 0n],
              [
                sym("storex"),
                sym("i64"),
                [sym("i64->ptr"), sym("p")],
                [sym("+"), sym("i"), [sym("ctz"), sym("wv")]],
                8n,
                0n,
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("q")], 0n]
              ],
              [sym("set!"), sym("q"), [sym("+"), sym("q"), 8n]],
              [sym("set!"), sym("wv"), [sym("and"), sym("wv"), [sym("-"), sym("wv"), 1n]]]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), sym("take")]]
          ]
        ],
        [sym("ret"), sym("q")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_snap_sparse",
      [
        [sym("tc"), sym("i64")],
        [sym("s"), sym("i64")],
        [sym("restore"), sym("i64")],
        [sym("lim"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), sym("restore"), 0n],
        [
          sym("progn"),
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("s")], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("s")], 8n, 0n],
          [
            sym("let*"),
            [
              [
                sym("d0"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_acr_spk_pack",
                  [sym("+"), sym("tc"), 122880n],
                  14n,
                  sym("s"),
                  0n,
                  [sym("+"), sym("s"), 16n],
                  sym("lim")
                ]
              ],
              [
                sym("d1"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_acr_spk_pack",
                  [sym("+"), sym("tc"), 8n],
                  63n,
                  sym("s"),
                  14n,
                  sym("d0"),
                  sym("lim")
                ]
              ],
              [
                sym("d2"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_acr_spk_pack",
                  [sym("+"), sym("tc"), 63392n],
                  4n,
                  sym("s"),
                  77n,
                  sym("d1"),
                  sym("lim")
                ]
              ],
              [
                sym("d3"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_acr_spk_pack",
                  [sym("+"), sym("tc"), 65472n],
                  8n,
                  sym("s"),
                  81n,
                  sym("d2"),
                  sym("lim")
                ]
              ]
            ],
            [
              sym("ret"),
              [
                sym("call"),
                "rt_acr_spk_pack",
                [sym("+"), sym("tc"), 69632n],
                21n,
                sym("s"),
                89n,
                sym("d3"),
                sym("lim")
              ]
            ]
          ]
        ]
      ],
      [
        sym("let*"),
        [
          [
            sym("q0"),
            sym("i64"),
            [
              sym("call"),
              "rt_acr_spk_unpack",
              [sym("+"), sym("tc"), 122880n],
              14n,
              sym("s"),
              0n,
              [sym("+"), sym("s"), 16n]
            ]
          ],
          [
            sym("q1"),
            sym("i64"),
            [sym("call"), "rt_acr_spk_unpack", [sym("+"), sym("tc"), 8n], 63n, sym("s"), 14n, sym("q0")]
          ],
          [
            sym("q2"),
            sym("i64"),
            [sym("call"), "rt_acr_spk_unpack", [sym("+"), sym("tc"), 63392n], 4n, sym("s"), 77n, sym("q1")]
          ],
          [
            sym("q3"),
            sym("i64"),
            [sym("call"), "rt_acr_spk_unpack", [sym("+"), sym("tc"), 65472n], 8n, sym("s"), 81n, sym("q2")]
          ],
          [
            sym("q4"),
            sym("i64"),
            [sym("call"), "rt_acr_spk_unpack", [sym("+"), sym("tc"), 69632n], 21n, sym("s"), 89n, sym("q3")]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tc")], 0n, sym("tc")],
        [sym("ret"), sym("q4")]
      ]
    ]
  ];
}

/** Emit stack detachment and restoration routines. */
// local
function xaAcrRtCoreStackImage(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_stk_detach",
      [[sym("act"), sym("i64")], [sym("atc"), sym("i64")], [sym("blk"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("stk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n]],
          [
            sym("top"),
            sym("i64"),
            [
              sym("+"),
              [sym("+"), sym("stk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48n]],
              2560n
            ]
          ],
          [sym("srsp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 24n]],
          [sym("used"), sym("i64"), [sym("-"), sym("top"), sym("srsp")]],
          [sym("prev"), sym("i64"), sym("srsp")],
          [
            sym("fp"),
            sym("i64"),
            [
              sym("load"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("srsp"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 40n, 0n]]],
              0n
            ]
          ],
          [
            sym("sv"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("atc"), 122920n]], 0n]
          ],
          [
            sym("cap"),
            sym("i64"),
            [sym("shl"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n], 1n], 6n]
          ]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24n], 0n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("atc")], 128n], 0n]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("<="), sym("used"), 0n],
            [sym(">"), sym("used"), 4096n],
            [sym("!="), [sym("and"), sym("used"), 7n], 0n]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("sv"), sym("srsp")],
            [sym("u>"), [sym("+"), sym("sv"), 48n], sym("top")]
          ],
          [sym("ret"), 0n]
        ],
        [
          sym("while"),
          [sym("!="), sym("fp"), 0n],
          [
            sym("if"),
            [
              sym("or"),
              [sym("!="), [sym("and"), sym("fp"), 7n], 0n],
              [sym("u<="), sym("fp"), sym("prev")],
              [sym("u>"), [sym("+"), sym("fp"), 16n], sym("top")]
            ],
            [sym("ret"), 0n]
          ],
          [sym("set!"), sym("prev"), sym("fp")],
          [sym("set!"), sym("fp"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]]
        ],
        [
          sym("let*"),
          [
            [
              sym("soff"),
              sym("i64"),
              [
                sym("+"),
                64n,
                [sym("and"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16n], 15n], -16n]
              ]
            ],
            [
              sym("hkey"),
              sym("i64"),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 56n], 1099511627775n]
            ],
            [
              sym("hinted"),
              sym("i64"),
              [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 56n], 40n]
            ],
            [
              sym("dend"),
              sym("i64"),
              [
                sym("call"),
                "rt_acr_dimg_store",
                sym("act"),
                sym("atc"),
                sym("blk"),
                sym("soff"),
                sym("srsp"),
                sym("used"),
                sym("top"),
                [sym("+"), sym("blk"), sym("cap")]
              ]
            ],
            [
              sym("send"),
              sym("i64"),
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("!="), sym("dend"), 0n],
                  [
                    sym("u>"),
                    [
                      sym("+"),
                      [sym("+"), 96n, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16n]],
                      sym("used")
                    ],
                    sym("cap")
                  ]
                ],
                0n,
                [
                  sym("call"),
                  "rt_acr_snap_sparse",
                  sym("atc"),
                  [sym("+"), sym("blk"), sym("soff")],
                  0n,
                  [sym("+"), sym("blk"), [sym("and"), [sym("-"), sym("cap"), sym("used")], -16n]]
                ]
              ]
            ]
          ],
          [sym("if"), [sym("=="), sym("dend"), 0n], [sym("call-void"), "rt_acr_dimg_learn", sym("hkey"), -1n]],
          [
            sym("if"),
            [sym("!="), sym("dend"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 32n, sym("used")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n, sym("top")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 48n, sym("soff")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 56n, 0n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24n, 1n],
              [
                sym("if"),
                [sym("=="), sym("hinted"), 0n],
                [
                  sym("call-void"),
                  "rt_acr_cblk_shrink",
                  sym("act"),
                  sym("blk"),
                  [sym("shr"), [sym("+"), [sym("-"), sym("dend"), sym("blk")], 31n], 6n],
                  [sym("-"), sym("dend"), sym("blk")]
                ]
              ],
              [sym("ret"), 1n]
            ]
          ],
          [sym("if"), [sym("=="), sym("send"), 0n], [sym("ret"), 0n]],
          [
            sym("let"),
            [[sym("stoff"), sym("i64"), [sym("and"), [sym("+"), [sym("-"), sym("send"), sym("blk")], 15n], -16n]]],
            [
              sym("memcpy"),
              [sym("i64->ptr"), [sym("+"), sym("blk"), sym("stoff")]],
              [sym("i64->ptr"), sym("srsp")],
              sym("used")
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 32n, sym("used")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n, sym("top")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 48n, sym("soff")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 56n, sym("stoff")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24n, 1n],
            [
              sym("call-void"),
              "rt_acr_cblk_shrink",
              sym("act"),
              sym("blk"),
              [sym("shr"), [sym("-"), [sym("+"), sym("stoff"), sym("used")], 1n], 6n],
              [sym("+"), sym("stoff"), sym("used")]
            ],
            [sym("ret"), 1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_snap_word",
      [[sym("s"), sym("i64")], [sym("idx"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("i"), sym("i64"), 0n], [sym("q"), sym("i64"), [sym("+"), sym("s"), 16n]]],
        [
          sym("while"),
          [sym("<"), sym("i"), sym("idx")],
          [
            sym("if"),
            [
              sym("!="),
              [
                sym("and"),
                [
                  sym("load"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("s"), [sym("shl"), [sym("shr"), sym("i"), 6n], 3n]]],
                  0n
                ],
                [sym("shl"), 1n, [sym("and"), sym("i"), 63n]]
              ],
              0n
            ],
            [sym("set!"), sym("q"), [sym("+"), sym("q"), 8n]]
          ],
          [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
        ],
        [
          sym("if"),
          [
            sym("=="),
            [
              sym("and"),
              [
                sym("load"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("s"), [sym("shl"), [sym("shr"), sym("idx"), 6n], 3n]]],
                0n
              ],
              [sym("shl"), 1n, [sym("and"), sym("idx"), 63n]]
            ],
            0n
          ],
          [sym("ret"), 0n]
        ],
        [sym("ret"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("q")], 0n]]
      ]
    ]
  ];
}

/** Emit the release and the re-attach of a stack-detached parked image. */
// local
function xaAcrRtCoreStackAttach(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_stk_drop",
      [[sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("blk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248n]],
          [sym("os"), sym("i64"), [sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 18n]],
          [sym("oe"), sym("i64"), [sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 19n]],
          [sym("ob"), sym("i64"), [sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 20n]],
          [sym("os_split"), sym("i64"), [sym("call"), "rt_acr_dimg_word", sym("act"), sym("blk"), 36n]]
        ],
        [
          sym("if"),
          [sym("and"), [sym("!="), sym("os"), 0n], [sym("u>"), sym("oe"), sym("os")]],
          [
            sym("if"),
            [sym("!="), sym("os_split"), 0n],
            [sym("sys-void"), sym("munmap"), sym("os"), [sym("-"), sym("oe"), sym("os")]],
            [
              sym("call-void"),
              "rt_acr_old_free",
              sym("os"),
              [sym("-"), sym("oe"), sym("os")],
              [
                sym("if"),
                [sym("u>="), sym("ob"), sym("os")],
                [sym("-"), sym("ob"), sym("os")],
                [sym("-"), sym("oe"), sym("os")]
              ]
            ]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248n, 0n],
        [sym("call-void"), "rt_acr_cblk_free", sym("blk")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_stk_attach",
      [[sym("act"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("blk"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 248n]],
          [
            sym("bend"),
            sym("i64"),
            [
              sym("+"),
              sym("blk"),
              [sym("shl"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 0n], 1n], 6n]
            ]
          ],
          [sym("tp"), sym("i64"), [sym("+"), sym("blk"), 64n]],
          [sym("tch"), sym("i64"), 0n],
          [sym("ntc"), sym("i64"), 0n],
          [sym("nfresh"), sym("i64"), 0n]
        ],
        [
          sym("while"),
          [sym("u<"), sym("tp"), sym("bend")],
          [
            sym("set!"),
            sym("tch"),
            [sym("xor"), sym("tch"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0n]]
          ],
          [sym("set!"), sym("tp"), [sym("+"), sym("tp"), 64n]]
        ],
        [sym("if"), [sym("=="), sym("tch"), 1n], [sym("spin-hint")]],
        [
          sym("if"),
          [
            sym("=="),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sim_tc_oom"]], 0n],
            0n
          ],
          [
            sym("let-mv"),
            [[sym("tc0"), sym("i64")], [sym("fr0"), sym("i64")]],
            [sym("call"), "rt_acr_tc_alloc_ex"],
            [sym("set!"), sym("ntc"), sym("tc0")],
            [sym("set!"), sym("nfresh"), sym("fr0")]
          ]
        ],
        [
          sym("if"),
          [sym("=="), sym("ntc"), 0n],
          [sym("progn"), [sym("call-void"), "rt_acr_stk_drop", sym("act")], [sym("ret"), 0n]]
        ],
        [
          sym("let-mv"),
          [
            [sym("stk"), sym("i64")],
            [sym("_tc0"), sym("i64")],
            [sym("ns"), sym("i64")],
            [sym("rb"), sym("i64")]
          ],
          [sym("call"), "rt_acr_alloc_actor_region"],
          [
            sym("if"),
            [sym("=="), sym("stk"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_acr_tc_put", sym("ntc")],
              [sym("call-void"), "rt_acr_stk_drop", sym("act")],
              [sym("ret"), 0n]
            ]
          ],
          [
            sym("let*"),
            [
              [sym("ssz"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 48n]],
              [sym("top"), sym("i64"), [sym("+"), [sym("+"), sym("stk"), sym("ssz")], 2560n]],
              [sym("used"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 32n]],
              [sym("otop"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 40n]],
              [sym("ostk"), sym("i64"), [sym("-"), [sym("-"), sym("otop"), 2560n], sym("ssz")]],
              [sym("delta"), sym("i64"), [sym("-"), sym("top"), sym("otop")]],
              [
                sym("srsp"),
                sym("i64"),
                [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 24n], sym("delta")]
              ],
              [
                sym("nsz"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_bytes"]], 0n]
              ],
              [sym("x64"), sym("i64"), [sym("if"), [sym("=="), [sym("arch-id")], 0n], 1n, 0n]],
              [
                sym("slot"),
                sym("i64"),
                [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0n], 40n, 0n]]
              ]
            ],
            [
              sym("if"),
              [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 8n], 0n],
              [
                sym("call-void"),
                "rt_acr_dimg_restore",
                sym("act"),
                sym("blk"),
                sym("ntc"),
                sym("top"),
                sym("nfresh")
              ],
              [
                sym("progn"),
                [sym("if"), [sym("=="), sym("nfresh"), 0n], [sym("call-void"), "rt_acr_clear_tc", sym("ntc")]],
                [
                  sym("call"),
                  "rt_acr_snap_sparse",
                  sym("ntc"),
                  [sym("+"), sym("blk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 48n]],
                  1n,
                  0n
                ],
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), [sym("-"), sym("top"), sym("used")]],
                  [
                    sym("i64->ptr"),
                    [sym("+"), sym("blk"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 56n]]
                  ],
                  sym("used")
                ]
              ]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [[sym("ofp"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]]],
                [sym("if"), [sym("=="), sym("ofp"), 0n], [sym("break")]],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n, [sym("+"), sym("ofp"), sym("delta")]],
                [sym("set!"), sym("slot"), [sym("+"), sym("ofp"), sym("delta")]]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("sv"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 122920n]], 0n]
                ],
                [
                  sym("mvm"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 224n]], 0n]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("ntc"), 122920n]],
                0n,
                [sym("+"), sym("sv"), sym("delta")]
              ],
              [
                sym("if"),
                [sym("and"), [sym("u>="), sym("mvm"), sym("ostk")], [sym("u<"), sym("mvm"), sym("otop")]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("ntc"), 224n]],
                  0n,
                  [sym("+"), sym("mvm"), sym("delta")]
                ]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 16n]], 0n, sym("ns")],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("ntc"), 24n]],
              0n,
              [sym("+"), sym("ns"), sym("nsz")]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 120n]], 0n, sym("rb")],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), sym("ntc"), 504n]],
              0n,
              [
                sym("+"),
                sym("stk"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_guard_bytes"]], 0n]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("hd"),
                  sym("i64"),
                  [sym("call"), "rt_acr_park_heap_direct", sym("ntc"), sym("blk"), sym("srsp"), sym("ns")]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0n], 24n, 80n]]],
                0n,
                [
                  sym("+"),
                  sym("ns"),
                  [
                    sym("if"),
                    [sym("!="), sym("hd"), 0n],
                    [sym("load"), sym("i64"), [sym("i64->ptr"), sym("blk")], 16n],
                    0n
                  ]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("srsp"), [sym("if"), [sym("!="), sym("x64"), 0n], 16n, 72n]]],
                0n,
                [sym("+"), sym("ns"), sym("nsz")]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("blk")], 24n, 0n],
              [
                sym("if"),
                [sym("!="), sym("hd"), 0n],
                [
                  sym("progn"),
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 248n, 0n],
                  [sym("call-void"), "rt_acr_cblk_free", sym("blk")]
                ]
              ]
            ],
            [
              sym("let"),
              [
                [
                  sym("pol"),
                  sym("i64"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nursery_max"]], 0n]
                ]
              ],
              [
                sym("store"),
                sym("i64"),
                [sym("i64->ptr"), [sym("+"), sym("ntc"), 122992n]],
                0n,
                [sym("if"), [sym("<"), sym("pol"), 0n], [sym("-"), 0n, sym("pol")], sym("pol")]
              ]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("ntc"), 123000n]], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 24n, sym("srsp")],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 40n, sym("stk")],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 32n, sym("ntc")],
            [sym("ret"), 1n]
          ]
        ]
      ]
    ]
  ];
}

/** Emit inline and compact spawn-argument handling. */
// local
function xaAcrRtCoreSpawnArgs(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_sarg_try_inline",
      [[sym("args"), sym("val")]],
      sym("->"),
      [sym("i64"), sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("aw"), sym("i64"), [sym("val->i64"), sym("args")]]],
        [sym("if"), [sym("=="), sym("aw"), 7n], [sym("ret"), 0n, 0n, 0n]],
        [sym("if"), [sym("!="), [sym("and"), sym("aw"), 7n], 1n], [sym("ret"), -1n, 0n, 0n]],
        [
          sym("let*"),
          [
            [sym("true_w"), sym("i64"), [sym("val->i64"), [sym("true")]]],
            [sym("a0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("aw"), 1n]], 8n]],
            [
              sym("tl1"),
              sym("i64"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("aw"), 1n]], 16n]
            ],
            [sym("w0"), sym("i64"), 0n],
            [sym("p0"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [
              sym("or"),
              [sym("=="), [sym("and"), sym("a0"), 7n], 0n],
              [sym("=="), [sym("and"), sym("a0"), 7n], 3n],
              [sym("=="), sym("a0"), 7n],
              [sym("=="), sym("a0"), sym("true_w")]
            ],
            [sym("set!"), sym("w0"), [sym("if"), [sym("=="), sym("a0"), sym("true_w")], 6n, sym("a0")]],
            [
              sym("if"),
              [
                sym("and"),
                [sym("=="), [sym("and"), sym("a0"), 7n], 5n],
                [
                  sym("=="),
                  [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("a0"), 5n]], 0n], 248n],
                  72n
                ]
              ],
              [
                sym("progn"),
                [
                  sym("set!"),
                  sym("w0"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("a0"), 5n]], 8n]
                ],
                [sym("set!"), sym("p0"), 4n]
              ],
              [sym("ret"), -1n, 0n, 0n]
            ]
          ],
          [sym("if"), [sym("=="), sym("tl1"), 7n], [sym("ret"), [sym("or"), 1n, sym("p0")], sym("w0"), 0n]],
          [sym("if"), [sym("!="), [sym("and"), sym("tl1"), 7n], 1n], [sym("ret"), -1n, 0n, 0n]],
          [
            sym("let"),
            [
              [
                sym("tl2"),
                sym("i64"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("tl1"), 1n]], 16n]
              ]
            ],
            [sym("if"), [sym("!="), sym("tl2"), 7n], [sym("ret"), -1n, 0n, 0n]],
            [
              sym("let"),
              [
                [
                  sym("a1"),
                  sym("i64"),
                  [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("tl1"), 1n]], 8n]
                ],
                [sym("w1"), sym("i64"), 0n],
                [sym("p1"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym("=="), [sym("and"), sym("a1"), 7n], 0n],
                  [sym("=="), [sym("and"), sym("a1"), 7n], 3n],
                  [sym("=="), sym("a1"), 7n],
                  [sym("=="), sym("a1"), sym("true_w")]
                ],
                [sym("set!"), sym("w1"), [sym("if"), [sym("=="), sym("a1"), sym("true_w")], 6n, sym("a1")]],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("=="), [sym("and"), sym("a1"), 7n], 5n],
                    [
                      sym("=="),
                      [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("a1"), 5n]], 0n], 248n],
                      72n
                    ]
                  ],
                  [
                    sym("progn"),
                    [
                      sym("set!"),
                      sym("w1"),
                      [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("-"), sym("a1"), 5n]], 8n]
                    ],
                    [sym("set!"), sym("p1"), 8n]
                  ],
                  [sym("ret"), -1n, 0n, 0n]
                ]
              ],
              [sym("ret"), [sym("or"), [sym("or"), 2n, sym("p0")], sym("p1")], sym("w0"), sym("w1")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_sarg_compact",
      [[sym("m"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("u<="), sym("m"), 15n], [sym("ret"), sym("m")]],
      [
        sym("let*"),
        [
          [sym("fl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 16n]],
          [sym("plen"), sym("i64"), [sym("and"), sym("fl"), 4294967295n]]
        ],
        [
          sym("if"),
          [sym("or"), [sym("!="), [sym("shr"), sym("fl"), 32n], 0n], [sym("u>"), sym("plen"), 232n]],
          [sym("ret"), sym("m")]
        ],
        [
          sym("let"),
          [
            [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_sarg_lock"]],
            [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_sarg_free"]],
            [sym("slot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 124048n]],
            [sym("c"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("!="), sym("slot"), 0n],
            [
              sym("set!"),
              sym("c"),
              [
                sym("call"),
                "rt_acr_mag_pop",
                sym("slot"),
                0n,
                16n,
                sym("lk"),
                [sym("sym-addr"), "acr_sarg_batches"]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("=="), sym("c"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
              [
                sym("set!"),
                sym("c"),
                [sym("call"), "rt_acr_glob_pop", sym("fp"), [sym("sym-addr"), "acr_sarg_batches"], 0n, 16n]
              ],
              [
                sym("let"),
                [[sym("drop_m"), sym("i64"), 0n]],
                [
                  sym("if"),
                  [sym("=="), sym("c"), 0n],
                  [
                    sym("let"),
                    [
                      [
                        sym("p"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_ptr"]], 0n]
                      ],
                      [
                        sym("e"),
                        sym("i64"),
                        [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_end"]], 0n]
                      ]
                    ],
                    [
                      sym("if"),
                      [sym("or"), [sym("=="), sym("p"), 0n], [sym("u>"), [sym("+"), sym("p"), 256n], sym("e")]],
                      [
                        sym("progn"),
                        [sym("call-void"), "rt_spin_unlock", sym("lk")],
                        [
                          sym("let"),
                          [[sym("nm"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 1048576n, 3n, 34n, -1n, 0n]]],
                          [
                            sym("if"),
                            [sym("or"), [sym("<="), sym("nm"), 0n], [sym("u>"), sym("nm"), -4096n]],
                            [sym("ret"), sym("m")]
                          ],
                          [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                          [
                            sym("set!"),
                            sym("p"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_ptr"]], 0n]
                          ],
                          [
                            sym("set!"),
                            sym("e"),
                            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_end"]], 0n]
                          ],
                          [
                            sym("if"),
                            [sym("and"), [sym("!="), sym("p"), 0n], [sym("u<="), [sym("+"), sym("p"), 256n], sym("e")]],
                            [sym("set!"), sym("drop_m"), sym("nm")],
                            [
                              sym("progn"),
                              [sym("set!"), sym("p"), sym("nm")],
                              [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("nm"), 1048576n]]],
                              [
                                sym("store"),
                                sym("i64"),
                                [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_end"]],
                                0n,
                                [sym("+"), sym("nm"), 1048576n]
                              ]
                            ]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("store"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("sym-addr"), "acr_sarg_ptr"]],
                      0n,
                      [sym("+"), sym("p"), 256n]
                    ],
                    [sym("set!"), sym("c"), sym("p")]
                  ]
                ],
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [
                  sym("if"),
                  [sym("!="), sym("drop_m"), 0n],
                  [sym("sys-void"), sym("munmap"), sym("drop_m"), 1048576n]
                ]
              ]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 0n, 0n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 8n, 256n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("c")], 16n, sym("fl")],
          [
            sym("memcpy"),
            [sym("i64->ptr"), [sym("+"), sym("c"), 24n]],
            [sym("i64->ptr"), [sym("+"), sym("m"), 24n]],
            sym("plen")
          ],
          [sym("call-void"), "rt_acr_msg_free", sym("m")],
          [sym("ret"), sym("c")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_sarg_free",
      [[sym("m"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("u<="), sym("m"), 15n], [sym("ret")]],
      [
        sym("if"),
        [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("m")], 8n], 256n],
        [sym("tailcall"), "rt_acr_msg_free", sym("m")]
      ],
      [
        sym("let"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_sarg_lock"]],
          [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_sarg_free"]],
          [sym("slot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 124048n]]
        ],
        [
          sym("if"),
          [sym("!="), sym("slot"), 0n],
          [
            sym("progn"),
            [
              sym("call-void"),
              "rt_acr_mag_push",
              sym("slot"),
              sym("m"),
              0n,
              16n,
              sym("lk"),
              [sym("sym-addr"), "acr_sarg_batches"]
            ],
            [sym("ret")]
          ]
        ],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("m")],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, sym("m")],
        [sym("call-void"), "rt_spin_unlock", sym("lk")]
      ]
    ]
  ];
}

/** Emit slab magazines and descriptor allocation and recycling. */
// local
function xaAcrRtCoreDescriptors(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_mag_slot",
      [[sym("off"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("w"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("w"), 0n], [sym("ret"), 0n]],
        [sym("ret"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n], sym("off")]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_mag_pop",
      [
        [sym("slot"), sym("i64")],
        [sym("link"), sym("i64")],
        [sym("blink"), sym("i64")],
        [sym("glock"), sym("i64")],
        [sym("gbatch"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]]],
        [
          sym("if"),
          [sym("!="), sym("h"), 0n],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("slot")],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("h"), sym("link")]], 0n]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("slot")],
              8n,
              [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8n], 1n]
            ],
            [sym("ret"), sym("h")]
          ]
        ]
      ],
      [
        sym("if"),
        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("gbatch")], 0n], 0n],
        [sym("ret"), 0n]
      ],
      [sym("call-void"), "rt_acr_pool_lock", sym("glock")],
      [
        sym("let"),
        [[sym("b"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gbatch")], 0n]]],
        [
          sym("if"),
          [sym("!="), sym("b"), 0n],
          [
            sym("progn"),
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("gbatch")],
              0n,
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), sym("blink")]], 0n]
            ],
            [
              sym("if"),
              [sym("=="), sym("gbatch"), [sym("sym-addr"), "acr_slab_batches"]],
              [sym("call-void"), "rt_acr_slab_warm_add_locked", -32n],
              [
                sym("if"),
                [sym("=="), sym("gbatch"), [sym("sym-addr"), "acr_tcp_batches"]],
                [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_act"]], 0n, 1n]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_spin_unlock", sym("glock")],
        [sym("if"), [sym("=="), sym("b"), 0n], [sym("ret"), 0n]],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("slot")],
          0n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("b"), sym("link")]], 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8n, 31n],
        [sym("ret"), sym("b")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_mag_push",
      [
        [sym("slot"), sym("i64")],
        [sym("node"), sym("i64")],
        [sym("link"), sym("i64")],
        [sym("blink"), sym("i64")],
        [sym("glock"), sym("i64")],
        [sym("gbatch"), sym("i64")]
      ],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), [sym("+"), sym("node"), sym("link")]],
        0n,
        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]
      ],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n, sym("node")],
      [
        sym("let"),
        [
          [
            sym("c"),
            sym("i64"),
            [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8n], 1n]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("c"), 64n],
          [
            sym("progn"),
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8n, sym("c")],
            [sym("ret")]
          ]
        ],
        [
          sym("let"),
          [[sym("last"), sym("i64"), sym("node")], [sym("i"), sym("i64"), 1n]],
          [
            sym("while"),
            [sym("<"), sym("i"), 32n],
            [
              sym("set!"),
              sym("last"),
              [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("last"), sym("link")]], 0n]
            ],
            [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("slot")],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("last"), sym("link")]], 0n]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8n, 32n],
          [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("last"), sym("link")]], 0n, 0n],
          [sym("call-void"), "rt_acr_pool_lock", sym("glock")],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("node"), sym("blink")]],
            0n,
            [sym("load"), sym("i64"), [sym("i64->ptr"), sym("gbatch")], 0n]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("gbatch")], 0n, sym("node")],
          [
            sym("if"),
            [sym("=="), sym("gbatch"), [sym("sym-addr"), "acr_slab_batches"]],
            [sym("call-void"), "rt_acr_slab_warm_add_locked", 32n],
            [
              sym("if"),
              [sym("=="), sym("gbatch"), [sym("sym-addr"), "acr_tcp_batches"]],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_slab_act"]], 0n, 1n]
            ]
          ],
          [sym("call-void"), "rt_spin_unlock", sym("glock")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_desc_alloc",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_desc_lock"]],
          [sym("pp"), sym("i64"), [sym("sym-addr"), "acr_desc_ptr"]],
          [sym("pe"), sym("i64"), [sym("sym-addr"), "acr_desc_end"]],
          [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_desc_free"]],
          [
            sym("mw"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
          ],
          [
            sym("slot"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("mw"), 0n],
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48n], 124032n],
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("slot"), 0n],
          [
            sym("let"),
            [
              [
                sym("mp"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_acr_mag_pop",
                  sym("slot"),
                  160n,
                  168n,
                  sym("lk"),
                  [sym("sym-addr"), "acr_desc_batches"]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("mp"), 0n],
              [
                sym("progn"),
                [sym("call-void"), "rt_acr_clear_desc", sym("mp")],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("mp")], 208n, 1n],
                [sym("ret"), sym("mp")]
              ]
            ]
          ]
        ],
        [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
        [
          sym("let"),
          [
            [
              sym("free"),
              sym("i64"),
              [sym("call"), "rt_acr_glob_pop", sym("fp"), [sym("sym-addr"), "acr_desc_batches"], 160n, 168n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("free"), 0n],
            [
              sym("progn"),
              [sym("call-void"), "rt_spin_unlock", sym("lk")],
              [sym("call-void"), "rt_acr_clear_desc", sym("free")],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("free")], 208n, 1n],
              [sym("ret"), sym("free")]
            ]
          ]
        ],
        [
          sym("let*"),
          [
            [sym("p"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0n]],
            [sym("e"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pe")], 0n]],
            [sym("want"), sym("i64"), [sym("if"), [sym("!="), sym("slot"), 0n], 8192n, 256n]],
            [sym("drop_m"), sym("i64"), 0n]
          ],
          [
            sym("if"),
            [sym("or"), [sym("=="), sym("p"), 0n], [sym("u>"), [sym("+"), sym("p"), sym("want")], sym("e")]],
            [
              sym("progn"),
              [sym("call-void"), "rt_spin_unlock", sym("lk")],
              [
                sym("let"),
                [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 1048576n, 3n, 34n, -1n, 0n]]],
                [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
                [sym("call-void"), "rt_acr_pool_lock", sym("lk")],
                [sym("set!"), sym("p"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0n]],
                [sym("set!"), sym("e"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("pe")], 0n]],
                [
                  sym("if"),
                  [sym("and"), [sym("!="), sym("p"), 0n], [sym("u<="), [sym("+"), sym("p"), sym("want")], sym("e")]],
                  [sym("set!"), sym("drop_m"), sym("m")],
                  [
                    sym("progn"),
                    [sym("set!"), sym("p"), sym("m")],
                    [sym("set!"), sym("e"), [sym("+"), sym("m"), 1048576n]],
                    [sym("impl"), [sym("acr-lib"), [sym("call-void"), "rt_acr_lib_track", sym("m"), 1048576n]]],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pe")], 0n, sym("e")]
                  ]
                ]
              ]
            ]
          ],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pp")], 0n, [sym("+"), sym("p"), sym("want")]],
          [sym("call-void"), "rt_spin_unlock", sym("lk")],
          [
            sym("if"),
            [sym("!="), sym("drop_m"), 0n],
            [sym("sys-void"), sym("munmap"), sym("drop_m"), 1048576n]
          ],
          [
            sym("if"),
            [sym("!="), sym("slot"), 0n],
            [
              sym("let"),
              [[sym("i"), sym("i64"), 1n]],
              [
                sym("while"),
                [sym("<"), sym("i"), 32n],
                [
                  sym("let"),
                  [[sym("d"), sym("i64"), [sym("+"), sym("p"), [sym("*"), sym("i"), 256n]]]],
                  [
                    sym("store"),
                    sym("i64"),
                    [sym("i64->ptr"), sym("d")],
                    160n,
                    [sym("if"), [sym("<"), sym("i"), 31n], [sym("+"), sym("d"), 256n], 0n]
                  ]
                ],
                [sym("set!"), sym("i"), [sym("+"), sym("i"), 1n]]
              ],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n, [sym("+"), sym("p"), 256n]],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 8n, 31n]
            ]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("p")], 208n, 1n],
          [sym("ret"), sym("p")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_desc_recycle",
      [[sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_desc_lock"]],
          [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_desc_free"]],
          [
            sym("mw"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122896n]], 0n]
          ],
          [
            sym("slot"),
            sym("i64"),
            [
              sym("if"),
              [sym("!="), sym("mw"), 0n],
              [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mw")], 48n], 124032n],
              0n
            ]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("slot"), 0n],
          [
            sym("progn"),
            [
              sym("call-void"),
              "rt_acr_mag_push",
              sym("slot"),
              sym("act"),
              160n,
              168n,
              sym("lk"),
              [sym("sym-addr"), "acr_desc_batches"]
            ],
            [sym("ret")]
          ]
        ],
        [sym("call-void"), "rt_spin_lock", sym("lk")],
        [
          sym("store"),
          sym("i64"),
          [sym("i64->ptr"), sym("act")],
          160n,
          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, sym("act")],
        [sym("call-void"), "rt_spin_unlock", sym("lk")]
      ]
    ]
  ];
}

/** Emit sharded actor-table operations and reference acquisition. */
// local
function xaAcrRtCoreActorTable(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tbl_ensure",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("tp"), sym("i64"), [sym("sym-addr"), "acr_tbl_ptr"]],
          [sym("tbl"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0n]]
        ],
        [sym("if"), [sym("!="), sym("tbl"), 0n], [sym("ret"), sym("tbl")]],
        [
          sym("let"),
          [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_tbl_lock"]]],
          [sym("call-void"), "rt_spin_lock", sym("lk")],
          [sym("set!"), sym("tbl"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0n]],
          [
            sym("if"),
            [sym("!="), sym("tbl"), 0n],
            [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("tbl")]]
          ],
          [
            sym("let"),
            [[sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, 2113536n, 3n, 34n, -1n, 0n]]],
            [
              sym("if"),
              [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]],
              [
                sym("progn"),
                [sym("call-void"), "rt_spin_unlock", sym("lk")],
                [sym("call-void"), "rt_gc_oom"],
                [sym("ret"), 0n]
              ]
            ],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("tp")], 0n, sym("m")],
            [sym("call-void"), "rt_spin_unlock", sym("lk")],
            [sym("ret"), sym("m")]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tbl_insert",
      [[sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tbl"), sym("i64"), [sym("call"), "rt_acr_tbl_ensure"]]],
        [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret")]],
        [
          sym("let*"),
          [
            [
              sym("lid"),
              sym("i64"),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0n], 4294967295n]
            ],
            [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 262143n]],
            [
              sym("lk"),
              sym("i64"),
              [sym("+"), [sym("+"), sym("tbl"), 2097152n], [sym("shl"), [sym("and"), sym("bkt"), 255n], 6n]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
            [sym("call-void"), "rt_spin_lock", sym("lk")]
          ],
          [
            sym("store"),
            sym("i64"),
            [sym("i64->ptr"), sym("act")],
            160n,
            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("tbl")], sym("bkt"), 8n, 0n]
          ],
          [
            sym("store-rel"),
            sym("i64"),
            [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("bkt"), 3n]]],
            0n,
            sym("act")
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tbl_lookup",
      [[sym("local_id"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), sym("local_id"), 1n],
        [
          sym("let"),
          [
            [
              sym("main"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_main_act"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("!="), sym("main"), 0n],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("main")], 208n, 1n]
          ],
          [sym("ret"), sym("main")]
        ]
      ],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tbl_ptr"]], 0n]
          ],
          [sym("lid"), sym("i64"), [sym("and"), sym("local_id"), 4294967295n]]
        ],
        [sym("if"), [sym("or"), [sym("=="), sym("tbl"), 0n], [sym("=="), sym("lid"), 0n]], [sym("ret"), 0n]],
        [
          sym("let*"),
          [
            [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 262143n]],
            [
              sym("lk"),
              sym("i64"),
              [sym("+"), [sym("+"), sym("tbl"), 2097152n], [sym("shl"), [sym("and"), sym("bkt"), 255n], 6n]]
            ],
            [sym("sqp"), sym("i64"), [sym("+"), sym("lk"), 8n]],
            [sym("hdp"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), sym("bkt"), 3n]]],
            [sym("tries"), sym("i64"), 0n]
          ],
          [
            sym("while"),
            [sym("<"), sym("tries"), 4n],
            [
              sym("let"),
              [
                [sym("s1"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sqp")], 0n]],
                [sym("cur"), sym("i64"), 0n],
                [sym("steps"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("=="), [sym("and"), sym("s1"), 1n], 0n],
                [
                  sym("progn"),
                  [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hdp")], 0n]],
                  [
                    sym("while"),
                    [sym("and"), [sym("!="), sym("cur"), 0n], [sym("<"), sym("steps"), 64n]],
                    [
                      sym("if"),
                      [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], sym("lid")],
                      [
                        sym("let"),
                        [[sym("r"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 208n]]],
                        [
                          sym("while"),
                          [sym(">"), sym("r"), 0n],
                          [
                            sym("let-mv"),
                            [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
                            [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("cur")], 208n, sym("r"), [sym("+"), sym("r"), 1n]],
                            [
                              sym("if"),
                              sym("ok"),
                              [
                                sym("progn"),
                                [
                                  sym("if"),
                                  [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], sym("lid")],
                                  [sym("ret"), sym("cur")]
                                ],
                                [sym("call-void"), "rt_acr_desc_release", sym("cur")],
                                [sym("set!"), sym("r"), 0n]
                              ],
                              [sym("set!"), sym("r"), sym("old")]
                            ]
                          ]
                        ],
                        [sym("ret"), 0n]
                      ]
                    ],
                    [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 160n]],
                    [sym("set!"), sym("steps"), [sym("+"), sym("steps"), 1n]]
                  ],
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), sym("cur"), 0n],
                      [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sqp")], 0n], sym("s1")]
                    ],
                    [sym("ret"), 0n]
                  ]
                ],
                [sym("spin-hint")]
              ],
              [sym("set!"), sym("tries"), [sym("+"), sym("tries"), 1n]]
            ]
          ],
          [sym("call-void"), "rt_spin_lock", sym("lk")],
          [
            sym("let"),
            [
              [
                sym("cur"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("tbl")], sym("bkt"), 8n, 0n]
              ]
            ],
            [
              sym("while"),
              [sym("!="), sym("cur"), 0n],
              [
                sym("if"),
                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], sym("lid")],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 88n], 2n],
                    [sym("spin-hint")]
                  ],
                  [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("cur")], 208n, 1n],
                  [sym("call-void"), "rt_spin_unlock", sym("lk")],
                  [sym("ret"), sym("cur")]
                ]
              ],
              [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 160n]]
            ],
            [sym("call-void"), "rt_spin_unlock", sym("lk")],
            [sym("ret"), 0n]
          ]
        ]
      ]
    ]
  ];
}

/** Emit lock-free actor liveness and stripe-unlinked removal routines. */
// local
function xaAcrRtCoreActorTableUnlink(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_tbl_alive_lf",
      [[sym("local_id"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("lid"), sym("i64"), [sym("and"), sym("local_id"), 4294967295n]]],
        [sym("if"), [sym("=="), sym("lid"), 0n], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("=="), sym("lid"), 1n],
          [
            sym("let"),
            [
              [
                sym("main"),
                sym("i64"),
                [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_main_act"]], 0n]
              ]
            ],
            [sym("if"), [sym("=="), sym("main"), 0n], [sym("ret"), 0n]],
            [
              sym("ret"),
              [
                sym("if"),
                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("main")], 88n], 0n],
                1n,
                0n
              ]
            ]
          ]
        ],
        [
          sym("let"),
          [
            [
              sym("tbl"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tbl_ptr"]], 0n]
            ]
          ],
          [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret"), 0n]],
          [
            sym("let*"),
            [
              [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 262143n]],
              [
                sym("sqp"),
                sym("i64"),
                [
                  sym("+"),
                  [sym("+"), [sym("+"), sym("tbl"), 2097152n], [sym("shl"), [sym("and"), sym("bkt"), 255n], 6n]],
                  8n
                ]
              ],
              [sym("hdp"), sym("i64"), [sym("+"), sym("tbl"), [sym("shl"), sym("bkt"), 3n]]],
              [sym("tries"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("tries"), 4n],
              [
                sym("let"),
                [
                  [sym("s1"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sqp")], 0n]],
                  [sym("cur"), sym("i64"), 0n],
                  [sym("steps"), sym("i64"), 0n]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("and"), sym("s1"), 1n], 0n],
                  [
                    sym("progn"),
                    [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("hdp")], 0n]],
                    [
                      sym("while"),
                      [sym("and"), [sym("!="), sym("cur"), 0n], [sym("<"), sym("steps"), 64n]],
                      [
                        sym("if"),
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], sym("lid")],
                        [
                          sym("let"),
                          [[sym("live"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 88n]]],
                          [
                            sym("ret"),
                            [
                              sym("if"),
                              [
                                sym("and"),
                                [sym("!="), sym("live"), 0n],
                                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n], sym("lid")]
                              ],
                              1n,
                              0n
                            ]
                          ]
                        ]
                      ],
                      [sym("set!"), sym("cur"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cur")], 160n]],
                      [sym("set!"), sym("steps"), [sym("+"), sym("steps"), 1n]]
                    ],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("=="), sym("cur"), 0n],
                        [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sqp")], 0n], sym("s1")]
                      ],
                      [sym("ret"), 0n]
                    ]
                  ],
                  [sym("spin-hint")]
                ],
                [sym("set!"), sym("tries"), [sym("+"), sym("tries"), 1n]]
              ]
            ],
            [sym("ret"), -1n]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_tbl_unlink",
      [[sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("tbl"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_tbl_ptr"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("tbl"), 0n], [sym("ret")]],
        [
          sym("let*"),
          [
            [
              sym("lid"),
              sym("i64"),
              [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 0n], 4294967295n]
            ],
            [sym("bkt"), sym("i64"), [sym("and"), sym("lid"), 262143n]],
            [
              sym("lk"),
              sym("i64"),
              [sym("+"), [sym("+"), sym("tbl"), 2097152n], [sym("shl"), [sym("and"), sym("bkt"), 255n], 6n]]
            ]
          ],
          [
            sym("if"),
            [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
            [sym("call-void"), "rt_spin_lock", sym("lk")]
          ],
          [
            sym("let"),
            [
              [
                sym("cur"),
                sym("i64"),
                [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("tbl")], sym("bkt"), 8n, 0n]
              ],
              [sym("prev"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("!="), sym("cur"), 0n],
              [
                sym("let"),
                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 160n]]],
                [
                  sym("if"),
                  [sym("=="), sym("cur"), sym("act")],
                  [
                    sym("let"),
                    [[sym("sq"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("lk")], 8n]]],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 8n, [sym("+"), sym("sq"), 1n]],
                    [
                      sym("if"),
                      [sym("=="), sym("prev"), 0n],
                      [
                        sym("store-rel"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("+"), sym("tbl"), [sym("shl"), sym("bkt"), 3n]]],
                        0n,
                        sym("nxt")
                      ],
                      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("prev")], 160n, sym("nxt")]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 160n, 0n],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 8n, [sym("+"), sym("sq"), 2n]],
                    [sym("break")]
                  ]
                ],
                [sym("set!"), sym("prev"), sym("cur")],
                [sym("set!"), sym("cur"), sym("nxt")]
              ]
            ]
          ],
          [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n]
        ]
      ]
    ]
  ];
}

/** Emit runqueue push and timer-heap bookkeeping. */
// local
function xaAcrRtCoreTimerHeap(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_runq_push_locked",
      [[sym("w"), sym("i64")], [sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]],
          [sym("ap"), sym("ptr"), [sym("i64->ptr"), sym("act")]]
        ],
        [sym("store"), sym("i64"), sym("ap"), 56n, 0n],
        [
          sym("store"),
          sym("i64"),
          sym("wp"),
          152n,
          [sym("+"), [sym("load"), sym("i64"), sym("wp"), 152n], 1n]
        ],
        [
          sym("let"),
          [[sym("tl"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), 16n]]],
          [
            sym("if"),
            [sym("=="), sym("tl"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("wp"), 8n, sym("act")],
              [sym("store"), sym("i64"), sym("wp"), 16n, sym("act")]
            ],
            [
              sym("progn"),
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tl")], 56n, sym("act")],
              [sym("store"), sym("i64"), sym("wp"), 16n, sym("act")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_theap_up",
      [[sym("h"), sym("i64")], [sym("i"), sym("i64")], [sym("dl"), sym("i64")], [sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("h")]], [sym("j"), sym("i64"), sym("i")]],
        [
          sym("while"),
          [sym(">"), sym("j"), 0n],
          [
            sym("let*"),
            [
              [sym("p"), sym("i64"), [sym("shr"), [sym("-"), sym("j"), 1n], 1n]],
              [sym("pdl"), sym("i64"), [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("p"), 1n], 8n, 16n]]
            ],
            [sym("if"), [sym("<="), sym("pdl"), sym("dl")], [sym("break")]],
            [
              sym("let"),
              [
                [
                  sym("pact"),
                  sym("i64"),
                  [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("p"), 1n], 8n, 24n]
                ]
              ],
              [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1n], 8n, 16n, sym("pdl")],
              [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1n], 8n, 24n, sym("pact")],
              [sym("store"), sym("i64"), [sym("i64->ptr"), sym("pact")], 136n, sym("j")]
            ],
            [sym("set!"), sym("j"), sym("p")]
          ]
        ],
        [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1n], 8n, 16n, sym("dl")],
        [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1n], 8n, 24n, sym("act")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 136n, sym("j")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_theap_down",
      [[sym("h"), sym("i64")], [sym("i"), sym("i64")], [sym("dl"), sym("i64")], [sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("h")]],
          [sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0n]],
          [sym("j"), sym("i64"), sym("i")]
        ],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("c"), sym("i64"), [sym("+"), [sym("shl"), sym("j"), 1n], 1n]]],
            [sym("if"), [sym(">="), sym("c"), sym("n")], [sym("break")]],
            [
              sym("let"),
              [[sym("cdl"), sym("i64"), [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("c"), 1n], 8n, 16n]]],
              [
                sym("if"),
                [sym("<"), [sym("+"), sym("c"), 1n], sym("n")],
                [
                  sym("let"),
                  [
                    [
                      sym("c2dl"),
                      sym("i64"),
                      [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), [sym("+"), sym("c"), 1n], 1n], 8n, 16n]
                    ]
                  ],
                  [
                    sym("if"),
                    [sym("<"), sym("c2dl"), sym("cdl")],
                    [
                      sym("progn"),
                      [sym("set!"), sym("c"), [sym("+"), sym("c"), 1n]],
                      [sym("set!"), sym("cdl"), sym("c2dl")]
                    ]
                  ]
                ]
              ],
              [sym("if"), [sym(">="), sym("cdl"), sym("dl")], [sym("break")]],
              [
                sym("let"),
                [
                  [
                    sym("cact"),
                    sym("i64"),
                    [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("c"), 1n], 8n, 24n]
                  ]
                ],
                [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1n], 8n, 16n, sym("cdl")],
                [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1n], 8n, 24n, sym("cact")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cact")], 136n, sym("j")]
              ],
              [sym("set!"), sym("j"), sym("c")]
            ]
          ]
        ],
        [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1n], 8n, 16n, sym("dl")],
        [sym("storex"), sym("i64"), sym("hp"), [sym("shl"), sym("j"), 1n], 8n, 24n, sym("act")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 136n, sym("j")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_theap_delete",
      [[sym("h"), sym("i64")], [sym("i"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("hp"), sym("ptr"), [sym("i64->ptr"), sym("h")]],
          [sym("last"), sym("i64"), [sym("-"), [sym("load"), sym("i64"), sym("hp"), 0n], 1n]]
        ],
        [sym("store"), sym("i64"), sym("hp"), 0n, sym("last")],
        [
          sym("if"),
          [sym("!="), sym("i"), sym("last")],
          [
            sym("let"),
            [
              [
                sym("ldl"),
                sym("i64"),
                [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("last"), 1n], 8n, 16n]
              ],
              [
                sym("lact"),
                sym("i64"),
                [sym("loadx"), sym("i64"), sym("hp"), [sym("shl"), sym("last"), 1n], 8n, 24n]
              ]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym(">"), sym("i"), 0n],
                [
                  sym("<"),
                  sym("ldl"),
                  [
                    sym("loadx"),
                    sym("i64"),
                    sym("hp"),
                    [sym("shl"), [sym("shr"), [sym("-"), sym("i"), 1n], 1n], 1n],
                    8n,
                    16n
                  ]
                ]
              ],
              [sym("call-void"), "rt_acr_theap_up", sym("h"), sym("i"), sym("ldl"), sym("lact")],
              [sym("call-void"), "rt_acr_theap_down", sym("h"), sym("i"), sym("ldl"), sym("lact")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_timer_insert_locked",
      [[sym("w"), sym("i64")], [sym("act"), sym("i64")], [sym("dl"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24n]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("h"), 0n],
            [
              sym(">="),
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0n],
              [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 8n]
            ]
          ],
          [
            sym("let*"),
            [
              [
                sym("ocap"),
                sym("i64"),
                [
                  sym("if"),
                  [sym("=="), sym("h"), 0n],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 8n]
                ]
              ],
              [sym("obytes"), sym("i64"), [sym("+"), [sym("shl"), sym("ocap"), 4n], 16n]],
              [
                sym("nbytes"),
                sym("i64"),
                [sym("if"), [sym("=="), sym("h"), 0n], 4096n, [sym("shl"), sym("obytes"), 1n]]
              ],
              [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("nbytes"), 3n, 34n, -1n, 0n]]
            ],
            [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]],
            [
              sym("if"),
              [sym("!="), sym("h"), 0n],
              [
                sym("progn"),
                [
                  sym("memcpy"),
                  [sym("i64->ptr"), sym("m")],
                  [sym("i64->ptr"), sym("h")],
                  [sym("+"), [sym("shl"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0n], 4n], 16n]
                ],
                [sym("sys-void"), sym("munmap"), sym("h"), sym("obytes")]
              ]
            ],
            [
              sym("store"),
              sym("i64"),
              [sym("i64->ptr"), sym("m")],
              8n,
              [sym("-"), [sym("shr"), sym("nbytes"), 4n], 1n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 24n, sym("m")],
            [sym("set!"), sym("h"), sym("m")]
          ]
        ],
        [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208n, 1n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 144n, 1n],
        [
          sym("let"),
          [[sym("n"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0n]]],
          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("h")], 0n, [sym("+"), sym("n"), 1n]],
          [sym("call-void"), "rt_acr_theap_up", sym("h"), sym("n"), sym("dl"), sym("act")]
        ],
        [sym("ret"), 1n]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_timer_update_locked",
      [[sym("w"), sym("i64")], [sym("act"), sym("i64")], [sym("dl"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24n]],
          [sym("i"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 136n]],
          [
            sym("old"),
            sym("i64"),
            [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("h")], [sym("shl"), sym("i"), 1n], 8n, 16n]
          ]
        ],
        [
          sym("if"),
          [sym("<"), sym("dl"), sym("old")],
          [sym("call-void"), "rt_acr_theap_up", sym("h"), sym("i"), sym("dl"), sym("act")],
          [sym("call-void"), "rt_acr_theap_down", sym("h"), sym("i"), sym("dl"), sym("act")]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_timer_remove_locked",
      [[sym("w"), sym("i64")], [sym("act"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144n], 0n],
        [sym("ret")]
      ],
      [
        sym("let*"),
        [
          [sym("h"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 24n]],
          [sym("i"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 136n]]
        ],
        [
          sym("if"),
          [
            sym("or"),
            [sym("=="), sym("h"), 0n],
            [sym("u>="), sym("i"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("h")], 0n]],
            [
              sym("!="),
              [sym("loadx"), sym("i64"), [sym("i64->ptr"), sym("h")], [sym("shl"), sym("i"), 1n], 8n, 24n],
              sym("act")
            ]
          ],
          [sym("progn"), [sym("sys-void"), sym("exit_group"), 125n], [sym("ret")]]
        ],
        [sym("call-void"), "rt_acr_theap_delete", sym("h"), sym("i")],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 144n, 0n],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 136n, 0n],
        [sym("call-void"), "rt_acr_desc_release", sym("act")]
      ]
    ]
  ];
}

/** Emit runqueue accounting and ready-actor selection. */
// local
function xaAcrRtCoreRunqueuePop(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_runq_dec_locked",
      [[sym("w"), sym("i64")], [sym("n"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("l"),
            sym("i64"),
            [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 152n], sym("n")]
          ]
        ],
        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 152n, sym("l")],
        [
          sym("if"),
          [sym("=="), sym("l"), 0n],
          [
            sym("let"),
            [[sym("stc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]]],
            [
              sym("if"),
              [
                sym("or"),
                [sym("=="), sym("stc"), 0n],
                [
                  sym("and"),
                  [
                    sym("<="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128064n]], 0n],
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127936n]], 0n]
                  ],
                  [
                    sym("=="),
                    [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304n]], 0n],
                    0n
                  ]
                ]
              ],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("w")], 160n, 1n]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_pop_ready",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]],
          [sym("sim"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 184n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("sim"), 0n],
          [
            sym("let"),
            [[sym("act"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), 80n]]],
            [
              sym("if"),
              [sym("!="), sym("act"), 0n],
              [sym("store"), sym("i64"), sym("wp"), 80n, 0n],
              [
                sym("progn"),
                [sym("set!"), sym("act"), [sym("load"), sym("i64"), sym("wp"), 8n]],
                [
                  sym("if"),
                  [sym("!="), sym("act"), 0n],
                  [
                    sym("let"),
                    [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 56n]]],
                    [sym("store"), sym("i64"), sym("wp"), 8n, sym("nxt")],
                    [
                      sym("store"),
                      sym("i64"),
                      sym("wp"),
                      152n,
                      [sym("-"), [sym("load"), sym("i64"), sym("wp"), 152n], 1n]
                    ],
                    [
                      sym("if"),
                      [sym("=="), [sym("load"), sym("i64"), sym("wp"), 152n], 0n],
                      [
                        sym("store-rel"),
                        sym("i64"),
                        sym("wp"),
                        160n,
                        [sym("+"), [sym("load"), sym("i64"), sym("wp"), 160n], 1n]
                      ]
                    ],
                    [sym("if"), [sym("=="), sym("nxt"), 0n], [sym("store"), sym("i64"), sym("wp"), 16n, 0n]]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("act"), 0n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 56n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 1n]
              ]
            ],
            [sym("ret"), sym("act")]
          ]
        ],
        [
          sym("let"),
          [[sym("rn"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), 80n]]],
          [
            sym("if"),
            [sym("!="), sym("rn"), 0n],
            [
              sym("progn"),
              [sym("store"), sym("i64"), sym("wp"), 80n, 0n],
              [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("rn")]
            ]
          ]
        ],
        [
          sym("let"),
          [[sym("head"), sym("i64"), [sym("load"), sym("i64"), sym("wp"), 8n]]],
          [sym("if"), [sym("=="), sym("head"), 0n], [sym("ret"), 0n]],
          [
            sym("let"),
            [[sym("qlen"), sym("i64"), 0n], [sym("cur"), sym("i64"), sym("head")]],
            [
              sym("while"),
              [sym("!="), sym("cur"), 0n],
              [sym("set!"), sym("qlen"), [sym("+"), sym("qlen"), 1n]],
              [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56n]]
            ],
            [
              sym("let"),
              [
                [sym("pick"), sym("i64"), [sym("urem"), [sym("call"), "rt_acr_sim_rand"], sym("qlen")]],
                [sym("prev"), sym("i64"), 0n]
              ],
              [sym("set!"), sym("cur"), sym("head")],
              [
                sym("while"),
                [sym(">"), sym("pick"), 0n],
                [sym("set!"), sym("prev"), sym("cur")],
                [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56n]],
                [sym("set!"), sym("pick"), [sym("-"), sym("pick"), 1n]]
              ],
              [
                sym("let"),
                [[sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56n]]],
                [
                  sym("if"),
                  [sym("=="), sym("prev"), 0n],
                  [sym("store"), sym("i64"), sym("wp"), 8n, sym("nxt")],
                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 56n, sym("nxt")]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  sym("wp"),
                  152n,
                  [sym("-"), [sym("load"), sym("i64"), sym("wp"), 152n], 1n]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), sym("wp"), 152n], 0n],
                  [
                    sym("store-rel"),
                    sym("i64"),
                    sym("wp"),
                    160n,
                    [sym("+"), [sym("load"), sym("i64"), sym("wp"), 160n], 1n]
                  ]
                ],
                [
                  sym("if"),
                  [sym("=="), [sym("load"), sym("i64"), sym("wp"), 16n], sym("cur")],
                  [sym("store"), sym("i64"), sym("wp"), 16n, sym("prev")]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56n, 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n, 1n],
                [sym("ret"), sym("cur")]
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/** Emit idle peer wakeups and runnext probes. */
// local
function xaAcrRtCorePeerWake(): unknown {
  return [[sym("routine"), "rt_acr_wake_sleeping_peer", [[sym("skip_w"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_steal_enabled"]], 0n], 0n], [sym("ret")]], [sym("let"), [[sym("cl_q"), sym("i64"), 0n], [sym("stc_q"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("skip_w")], 48n]]], xaAcrClLenSetForm(sym("skip_w"), sym("cl_q")), [sym("let"), [[sym("ql"), sym("i64"), [sym("+"), [sym("+"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("skip_w")], 152n], sym("cl_q")], [sym("if"), [sym("and"), [sym("!="), sym("stc_q"), 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc_q"), 130304n]], 0n], 0n]], 1n, 0n]]]], [sym("if"), [sym("<="), sym("ql"), 0n], [sym("ret")]], [sym("if"), [sym("and"), [sym("!="), sym("ql"), 2n], [sym("or"), [sym("<"), sym("ql"), 256n], [sym("!="), [sym("and"), sym("ql"), 255n], 0n]]], [sym("progn"), [sym("fence")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n], 0n], [sym("ret")]]]]]], [sym("tailcall"), "rt_acr_signal_sleeping_peer", sym("skip_w")]], [sym("routine"), "rt_acr_wake_sleeping_peer_io", [[sym("w"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_steal_enabled"]], 0n], 0n], [sym("ret")]], [sym("let"), [[sym("cl_q"), sym("i64"), 0n]], xaAcrClLenSetForm(sym("w"), sym("cl_q")), [sym("let"), [[sym("ql"), sym("i64"), [sym("+"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 152n], sym("cl_q")]]], [sym("if"), [sym("<="), sym("ql"), 0n], [sym("ret")]], [sym("fence")], [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_nappers"]], 0n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_idle_sleepers"]], 0n], 0n]], [sym("tailcall"), "rt_acr_signal_sleeping_peer", sym("w")]], [sym("if"), [sym("<="), sym("ql"), 1n], [sym("ret")]], [sym("let"), [[sym("ep"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 160n]], [sym("slot"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n], 124120n]]], [sym("if"), [sym("!="), sym("ep"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("slot")], 0n, sym("ep")], [sym("ret")]]]], [sym("if"), [sym("or"), [sym("=="), sym("ql"), 2n], [sym("and"), [sym(">="), sym("ql"), 256n], [sym("=="), [sym("and"), sym("ql"), 255n], 0n]]], [sym("tailcall"), "rt_acr_signal_sleeping_peer", sym("w")]]]]], [sym("routine"), "rt_acr_peer_runnext_locked", [[sym("w"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("nw"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]], [sym("warr"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]], [sym("k"), sym("i64"), 0n]], [sym("if"), [sym("or"), [sym("<="), sym("nw"), 1n], [sym("=="), sym("warr"), 0n]], [sym("ret"), 0n]], [sym("fence")], [sym("while"), [sym("<"), sym("k"), sym("nw")], [sym("let*"), [[sym("peer"), sym("i64"), [sym("+"), sym("warr"), [sym("*"), sym("k"), 192n]]], [sym("stc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 48n]]], [sym("if"), [sym("and"), [sym("!="), sym("peer"), sym("w")], [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 80n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("peer")], 152n], 0n], [sym("and"), [sym("!="), sym("stc"), 0n], [sym("or"), [sym("<"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 127936n]], 0n], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 128000n]], 0n]], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 130304n]], 0n], 0n]]]]], [sym("ret"), 1n]]], [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]], [sym("ret"), 0n]]], [sym("routine"), "rt_acr_rn_tag", [[sym("w"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("ret"), [sym("or"), [sym("shl"), [sym("+"), [sym("shl"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 144n], 7n], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 120n]], 1n], 1n]]]];
}

/** Emit the cross-worker stealing path (lock-free Chase-Lev steal first, then overflow FIFO & runnext rescue). */
// local
function xaAcrRtCoreSteal(): unknown {
  return [[sym("routine"), "rt_acr_try_steal", [[sym("w"), sym("i64")], [sym("full"), sym("i64")]], sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_steal_enabled"]], 0n], 0n], [sym("ret"), 0n]], [sym("let"), [[sym("nw_s"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]]], [sym("if"), [sym("<="), sym("nw_s"), 1n], [sym("ret"), 0n]], [sym("let*"), [[sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n]], [sym("warr_s"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]], [sym("stc"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n]], [sym("bounded"), sym("i64"), [sym("if"), [sym("and"), [sym("=="), sym("full"), 0n], [sym(">"), sym("nw_s"), 17n]], 1n, 0n]], [sym("max_k"), sym("i64"), [sym("if"), [sym("!="), sym("bounded"), 0n], 16n, [sym("-"), sym("nw_s"), 1n]]], [sym("cur_c"), sym("i64"), [sym("if"), [sym("!="), sym("bounded"), 0n], [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 123008n]], 0n], 0n]], [sym("vid"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("bounded"), 0n], [sym(">"), sym("cur_c"), 0n], [sym("<="), sym("cur_c"), sym("nw_s")]], [sym("-"), sym("cur_c"), 1n], [sym("+"), sym("wid"), 1n]]], [sym("seen"), sym("i64"), 0n], [sym("k"), sym("i64"), 0n]], [sym("if"), [sym("=="), sym("warr_s"), 0n], [sym("ret"), 0n]], [sym("if"), [sym(">="), sym("vid"), sym("nw_s")], [sym("set!"), sym("vid"), 0n]], [sym("if"), [sym("!="), sym("bounded"), 0n], [sym("let"), [[sym("nc"), sym("i64"), [sym("+"), sym("vid"), 16n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("stc"), 123008n]], 0n, [sym("+"), [sym("if"), [sym(">="), sym("nc"), sym("nw_s")], [sym("-"), sym("nc"), sym("nw_s")], sym("nc")], 1n]]]], [sym("while"), [sym("<"), sym("k"), sym("max_k")], [sym("if"), [sym(">="), sym("vid"), sym("nw_s")], [sym("set!"), sym("vid"), 0n]], [sym("if"), [sym("=="), sym("vid"), sym("wid")], [sym("progn"), [sym("set!"), sym("vid"), [sym("+"), sym("vid"), 1n]], [sym("if"), [sym(">="), sym("vid"), sym("nw_s")], [sym("set!"), sym("vid"), 0n]]]], [sym("let*"), [[sym("victim"), sym("i64"), [sym("+"), sym("warr_s"), [sym("*"), sym("vid"), 192n]]], [sym("v_stc"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 48n]], [sym("v_cl0"), sym("i64"), [sym("if"), [sym("!="), sym("v_stc"), 0n], [sym("-"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("v_stc"), 128000n]], 0n], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("v_stc"), 127936n]], 0n]], 0n]], [sym("v_cl"), sym("i64"), [sym("if"), [sym(">"), sym("v_cl0"), 0n], sym("v_cl0"), 0n]], [sym("v_inb"), sym("i64"), [sym("if"), [sym("and"), [sym("!="), sym("v_stc"), 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("v_stc"), 130304n]], 0n], 0n]], 1n, 0n]], [sym("vlen"), sym("i64"), [sym("+"), [sym("+"), sym("v_cl"), sym("v_inb")], [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 152n]]], [sym("vrn_h"), sym("i64"), [sym("if"), [sym(">"), sym("vlen"), 0n], 0n, [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 80n]]], [sym("snap"), sym("i64"), [sym("+"), [sym("+"), sym("stc"), 114688n], [sym("shl"), [sym("and"), sym("vid"), 255n], 4n]]], [sym("go"), sym("i64"), [sym("if"), [sym(">="), sym("vlen"), 256n], 1n, 0n]]], [sym("if"), [sym(">"), sym("vlen"), 0n], [sym("set!"), sym("seen"), [sym("or"), sym("seen"), 1n]]], [sym("if"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 176n], 0n], [sym("set!"), sym("seen"), [sym("or"), sym("seen"), 2n]]], [sym("if"), [sym("and"), [sym("or"), [sym(">"), sym("vlen"), 0n], [sym("!="), sym("vrn_h"), 0n]], [sym("=="), sym("go"), 0n]], [sym("let"), [[sym("tag"), sym("i64"), [sym("if"), [sym(">"), sym("vlen"), 0n], [sym("shl"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 160n], 1n], [sym("call"), "rt_acr_rn_tag", sym("victim")]]]], [sym("if"), [sym("!="), sym("tag"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("snap")], 0n]], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 0n, sym("tag")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8n, 0n], [sym("if"), [sym("!="), sym("vrn_h"), 0n], [sym("set!"), sym("seen"), [sym("or"), sym("seen"), 2n]]]], [sym("let"), [[sym("now"), sym("i64"), [sym("call"), "rt_acr_clock_now", sym("stc")]], [sym("t0"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8n]]], [sym("set!"), sym("seen"), [sym("or"), sym("seen"), 1n]], [sym("if"), [sym("=="), sym("t0"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8n, [sym("if"), [sym("=="), sym("now"), 0n], 1n, sym("now")]], [sym("if"), [sym("or"), [sym("<"), sym("now"), sym("t0")], [sym(">="), [sym("-"), sym("now"), sym("t0")], 200000n]], [sym("set!"), sym("go"), 1n]]]]]]], [sym("if"), [sym("and"), [sym("!="), sym("go"), 0n], [sym(">"), sym("v_cl"), 0n], [sym("!="), sym("v_stc"), 0n]], xaAcrClStealVictimForm(sym("w"), sym("wid"), sym("victim"), sym("v_stc"), sym("v_cl"), sym("snap"))], [sym("if"), [sym("and"), [sym("!="), sym("go"), 0n], [sym("!="), sym("v_inb"), 0n], [sym("!="), sym("v_stc"), 0n]], [sym("let"), [[sym("isa"), sym("i64"), [sym("call"), "rt_acr_inbox_steal", sym("w"), sym("wid"), sym("victim"), sym("v_stc"), sym("snap")]]], [sym("if"), [sym("!="), sym("isa"), 0n], [sym("ret"), sym("isa")]]]], [sym("if"), [sym("and"), [sym("!="), sym("go"), 0n], [sym("or"), [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 8n], 0n], [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 80n], 0n]], [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 0n], 0n]], [sym("let-mv"), [[sym("old_lk"), sym("i64")], [sym("got_lk"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("victim")], 0n, 0n, 1n], [sym("if"), sym("got_lk"), [sym("let*"), [[sym("cur"), sym("i64"), 0n], [sym("prev"), sym("i64"), 0n], [sym("want"), sym("i64"), [sym("shr"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("victim")], 152n], 1n]], [sym("lim"), sym("i64"), [sym("if"), [sym("<"), sym("want"), 1n], 1n, [sym("if"), [sym(">"), sym("want"), 32n], 32n, sym("want")]]], [sym("got"), sym("i64"), 0n], [sym("scanned"), sym("i64"), 0n], [sym("first"), sym("i64"), 0n], [sym("last"), sym("i64"), 0n]], [sym("set!"), sym("cur"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("victim")], 8n]], [sym("while"), [sym("and"), [sym("!="), sym("cur"), 0n], [sym("<"), sym("got"), sym("lim")], [sym("<"), sym("scanned"), 64n]], [sym("let"), [[sym("vnxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56n]]], [sym("set!"), sym("scanned"), [sym("+"), sym("scanned"), 1n]], [sym("if"), [sym("and"), [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 16n], 0n], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 144n], 0n]], [sym("progn"), [sym("if"), [sym("=="), sym("prev"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("victim")], 8n, sym("vnxt")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("prev")], 56n, sym("vnxt")]], [sym("if"), [sym("=="), sym("vnxt"), 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("victim")], 16n, sym("prev")]], [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 8n, sym("wid")], [sym("if"), [sym("=="), sym("first"), 0n], [sym("set!"), sym("first"), sym("cur")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("last")], 56n, sym("cur")]], [sym("set!"), sym("last"), sym("cur")], [sym("set!"), sym("got"), [sym("+"), sym("got"), 1n]]], [sym("set!"), sym("prev"), sym("cur")]], [sym("set!"), sym("cur"), sym("vnxt")]]], [sym("if"), [sym(">"), sym("got"), 0n], [sym("progn"), [sym("call-void"), "rt_acr_runq_dec_locked", sym("victim"), sym("got")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("victim")], 56n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("victim")], 56n], sym("got")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("last")], 56n, 0n], [sym("call-void"), "rt_spin_unlock", sym("victim")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("first")], 16n, 1n], [sym("let"), [[sym("rest"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("first")], 56n]], [sym("ldp"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n], 127576n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("first")], 56n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0n, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0n], sym("got")]], [sym("if"), [sym("!="), sym("rest"), 0n], [sym("progn"), [sym("while"), [sym("!="), sym("rest"), 0n], [sym("let"), [[sym("rn"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("rest")], 56n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rest")], 56n, 0n], xaAcrClPushPubForm(sym("w"), sym("rest"), null), [sym("set!"), sym("rest"), sym("rn")]]], [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("w")]]]], [sym("ret"), sym("first")]], [sym("let"), [[sym("vrn"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("victim")], 80n]]], [sym("if"), [sym("and"), [sym("!="), sym("vrn"), 0n], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vrn")], 16n], 0n], [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("vrn")], 144n], 0n], [sym("=="), [sym("call"), "rt_acr_rn_tag", sym("victim")], [sym("load"), sym("i64"), [sym("i64->ptr"), sym("snap")], 0n]]], [sym("let-mv"), [[sym("_old_rn"), sym("i64")], [sym("rn_ok"), sym("b1")]], [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("victim")], 80n, sym("vrn"), 0n], [sym("if"), sym("rn_ok"), [sym("progn"), [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("vrn")], 8n, sym("wid")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vrn")], 56n, 0n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("vrn")], 16n, 1n], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("victim")], 56n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("victim")], 56n], 1n]], [sym("call-void"), "rt_spin_unlock", sym("victim")], [sym("let"), [[sym("ldp"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n], 127576n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0n, [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ldp")], 0n], 1n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("snap")], 8n, 0n], [sym("ret"), sym("vrn")]], [sym("call-void"), "rt_spin_unlock", sym("victim")]]], [sym("call-void"), "rt_spin_unlock", sym("victim")]]]]]]]]], [sym("set!"), sym("vid"), [sym("+"), sym("vid"), 1n]], [sym("set!"), sym("k"), [sym("+"), sym("k"), 1n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("w")], 168n, sym("seen")], [sym("ret"), 0n]]]]];
}

/** Emit worker wake claims and local I/O notification. */
// local
function xaAcrRtCoreIoWake(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_claim_worker_wake_ex",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]],
          [sym("sf"), sym("i64"), [sym("load-acq"), sym("i64"), sym("wp"), 176n]]
        ],
        [sym("if"), [sym("=="), sym("sf"), 0n], [sym("ret"), 0n]],
        [
          sym("if"),
          [sym("=="), sym("sf"), 1n],
          [
            sym("let-mv"),
            [[sym("_old"), sym("i64")], [sym("claimed"), sym("b1")]],
            [sym("cas"), sym("i64"), sym("wp"), 176n, 1n, 0n],
            [
              sym("if"),
              sym("claimed"),
              [sym("progn"), [sym("xadd"), sym("i64"), sym("wp"), 32n, 1n], [sym("ret"), 1n]]
            ]
          ]
        ],
        [
          sym("impl"),
          [sym("acr-no-reactor"), [sym("progn")]],
          [
            sym("portable"),
            [
              sym("if"),
              [sym("=="), sym("sf"), 2n],
              [
                sym("let-mv"),
                [[sym("_old2"), sym("i64")], [sym("claimed2"), sym("b1")]],
                [sym("cas"), sym("i64"), sym("wp"), 176n, 2n, 0n],
                [
                  sym("if"),
                  sym("claimed2"),
                  [sym("progn"), [sym("xadd"), sym("i64"), sym("wp"), 32n, 1n], [sym("ret"), 2n]]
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
      "rt_acr_claim_worker_wake",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("k"), sym("i64"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("w")]]],
        [sym("ret"), [sym("if"), [sym("!="), sym("k"), 0n], 1n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_shard_has_waiters",
      [[sym("w"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("shs"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("shs"), 0n], [sym("ret"), 0n]],
        [
          sym("let"),
          [
            [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n]],
            [
              sym("nsh"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("wid"), 0n], [sym(">="), sym("wid"), sym("nsh")]],
            [sym("ret"), 0n]
          ],
          [
            sym("let"),
            [[sym("sh"), sym("i64"), [sym("+"), sym("shs"), [sym("shl"), sym("wid"), 7n]]]],
            [
              sym("if"),
              [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 32n], 0n],
              [sym("ret"), 1n]
            ],
            [
              sym("if"),
              [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("sh")], 48n], 0n],
              [sym("ret"), 0n]
            ],
            [
              sym("if"),
              [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("sh")], 0n, 1n], 0n],
              [sym("call-void"), "rt_spin_lock", sym("sh")]
            ],
            [
              sym("let*"),
              [
                [sym("r"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("sh")], 48n]],
                [
                  sym("act"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("!="), sym("r"), 0n],
                      [
                        sym("or"),
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 232n], 0n],
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 392n], 0n],
                        [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("r")], 216n], 0n]
                      ]
                    ],
                    1n,
                    0n
                  ]
                ]
              ],
              [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("sh")], 0n, 0n],
              [sym("ret"), sym("act")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_reactor_kick_worker",
      [[sym("w"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("shs"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_wshards"]], 0n]
          ]
        ],
        [sym("if"), [sym("=="), sym("shs"), 0n], [sym("ret")]],
        [
          sym("let"),
          [
            [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n]],
            [
              sym("nsh"),
              sym("i64"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_reactor_nwshards"]], 0n]
            ]
          ],
          [
            sym("if"),
            [sym("or"), [sym("<"), sym("wid"), 0n], [sym(">="), sym("wid"), sym("nsh")]],
            [sym("ret")]
          ],
          [
            sym("let"),
            [
              [
                sym("evfd"),
                sym("i64"),
                [
                  sym("load"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("shs"), [sym("shl"), sym("wid"), 7n]]],
                  16n
                ]
              ],
              [sym("one"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]]
            ],
            [
              sym("if"),
              [sym(">="), sym("evfd"), 0n],
              [
                sym("progn"),
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("one")], 0n, 1n],
                [
                  sym("let"),
                  [[sym("rc"), sym("i64"), [sym("sys"), sym("write"), sym("evfd"), sym("one"), 8n]]],
                  [
                    sym("while"),
                    [sym("=="), sym("rc"), -4n],
                    [sym("set!"), sym("rc"), [sym("sys"), sym("write"), sym("evfd"), sym("one"), 8n]]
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
      "rt_acr_signal_worker",
      [[sym("w"), sym("i64")], [sym("kind"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("if"),
        [sym("=="), sym("kind"), 1n],
        [sym("sys-void"), sym("futex"), [sym("+"), sym("w"), 32n], 129n, 1n, 0n, 0n, 0n],
        [
          sym("impl"),
          [sym("acr-no-reactor"), [sym("progn")]],
          [
            sym("portable"),
            [
              sym("if"),
              [sym("=="), sym("kind"), 2n],
              [sym("call-void"), "rt_acr_reactor_kick_worker", sym("w")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_wake_local_io",
      [
        [sym("w"), sym("i64")],
        [sym("wid"), sym("i64")],
        [sym("act"), sym("i64")],
        [sym("waiter"), sym("i64")],
        [sym("take"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("call-void"), "rt_spin_lock", sym("w")],
      [
        sym("if"),
        [
          sym("or"),
          [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8n], sym("wid")],
          [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n], 5n]
        ],
        [sym("progn"), [sym("call-void"), "rt_spin_unlock", sym("w")], [sym("ret"), 0n]]
      ],
      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("waiter")], 56n, 1n],
      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, 1n],
      [
        sym("store"),
        sym("i64"),
        [sym("i64->ptr"), sym("act")],
        16n,
        [sym("if"), [sym("!="), sym("take"), 0n], 1n, 0n]
      ],
      [
        sym("if"),
        [sym("=="), sym("take"), 0n],
        [sym("call-void"), "rt_acr_runq_push_locked", sym("w"), sym("act")]
      ],
      [sym("call-void"), "rt_spin_unlock", sym("w")],
      [sym("ret"), [sym("if"), [sym("!="), sym("take"), 0n], 2n, 1n]]
    ]
  ];
}

/** Emit batched I/O wakeup and handoff bookkeeping. */
// local
function xaAcrRtCoreIoWakeBatch(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_wake_batch_on_worker",
      [[sym("w"), sym("i64")], [sym("wlist"), sym("i64")], [sym("take_first"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [
          [
            sym("warr"),
            sym("i64"),
            [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_workers_ptr"]], 0n]
          ],
          [sym("wid"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 72n]],
          [
            sym("self_act"),
            sym("i64"),
            [sym("load"), sym("i64"), [sym("i64->ptr"), [sym("+"), [sym("tc-load"), sym("base")], 122888n]], 0n]
          ],
          [sym("first_act"), sym("i64"), 0n],
          [sym("pushed_w"), sym("i64"), 0n],
          [sym("cur"), sym("i64"), sym("wlist")],
          [sym("rest_head"), sym("i64"), 0n],
          [sym("rest_tail"), sym("i64"), 0n]
        ],
        [
          sym("if"),
          [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 1n], 0n],
          [sym("call-void"), "rt_spin_lock", sym("w")]
        ],
        [
          sym("let"),
          [[sym("bh"), sym("i64"), 0n], [sym("bt"), sym("i64"), 0n], [sym("bc"), sym("i64"), 0n]],
          [
            sym("while"),
            [sym("!="), sym("cur"), 0n],
            [
              sym("let*"),
              [
                [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
                [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 40n]]
              ],
              [
                sym("if"),
                [sym("and"), [sym("!="), sym("act"), 0n], [sym("=="), sym("act"), sym("self_act")]],
                [
                  sym("progn"),
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n, 1n],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56n, 1n]
                ],
                [
                  sym("if"),
                  [
                    sym("and"),
                    [sym("!="), sym("act"), 0n],
                    [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8n], sym("wid")],
                    [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n], 5n]
                  ],
                  [
                    sym("let"),
                    [
                      [
                        sym("take"),
                        sym("i64"),
                        [
                          sym("if"),
                          [sym("and"), [sym("=="), sym("first_act"), 0n], [sym("!="), sym("take_first"), 0n]],
                          1n,
                          0n
                        ]
                      ]
                    ],
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56n, 1n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, 1n],
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, sym("take")],
                    [
                      sym("if"),
                      [sym("!="), sym("take"), 0n],
                      [sym("set!"), sym("first_act"), sym("act")],
                      [
                        sym("progn"),
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 56n, 0n],
                        [
                          sym("if"),
                          [sym("=="), sym("bt"), 0n],
                          [sym("set!"), sym("bh"), sym("act")],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bt")], 56n, sym("act")]
                        ],
                        [sym("set!"), sym("bt"), sym("act")],
                        [sym("set!"), sym("bc"), [sym("+"), sym("bc"), 1n]]
                      ]
                    ]
                  ],
                  [
                    sym("progn"),
                    [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, 0n],
                    [
                      sym("if"),
                      [sym("=="), sym("rest_tail"), 0n],
                      [sym("set!"), sym("rest_head"), sym("cur")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("rest_tail")], 0n, sym("cur")]
                    ],
                    [sym("set!"), sym("rest_tail"), sym("cur")]
                  ]
                ]
              ],
              [sym("set!"), sym("cur"), sym("nxt")]
            ]
          ],
          [
            sym("if"),
            [sym(">"), sym("bc"), 0n],
            [
              sym("let"),
              [
                [sym("wp"), sym("ptr"), [sym("i64->ptr"), sym("w")]],
                [sym("tl"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 16n]]
              ],
              [
                sym("store"),
                sym("i64"),
                sym("wp"),
                152n,
                [sym("+"), [sym("load"), sym("i64"), sym("wp"), 152n], sym("bc")]
              ],
              [
                sym("if"),
                [sym("=="), sym("tl"), 0n],
                [sym("store"), sym("i64"), sym("wp"), 8n, sym("bh")],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("tl")], 56n, sym("bh")]
              ],
              [sym("store"), sym("i64"), sym("wp"), 16n, sym("bt")],
              [sym("set!"), sym("pushed_w"), 1n]
            ]
          ]
        ],
        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("w")], 0n, 0n],
        [sym("set!"), sym("cur"), sym("rest_head")],
        [
          sym("while"),
          [sym("!="), sym("cur"), 0n],
          [
            sym("let*"),
            [
              [sym("nxt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n]],
              [sym("act"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cur")], 40n]]
            ],
            [
              sym("if"),
              [
                sym("and"),
                [sym("!="), sym("act"), 0n],
                [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8n], sym("wid")]
              ],
              [
                sym("let"),
                [
                  [
                    sym("local"),
                    sym("i64"),
                    [
                      sym("call"),
                      "rt_acr_wake_local_io",
                      sym("w"),
                      sym("wid"),
                      sym("act"),
                      sym("cur"),
                      [sym("if"), [sym("=="), sym("first_act"), 0n], sym("take_first"), 0n]
                    ]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), sym("local"), 0n],
                  [
                    sym("progn"),
                    [
                      sym("if"),
                      [sym("=="), sym("local"), 2n],
                      [sym("set!"), sym("first_act"), sym("act")],
                      [sym("set!"), sym("pushed_w"), 1n]
                    ],
                    [sym("set!"), sym("cur"), sym("nxt")],
                    [sym("continue")]
                  ]
                ]
              ]
            ],
            [
              sym("if"),
              [sym("!="), sym("act"), 0n],
              [sym("xadd"), sym("i64"), [sym("i64->ptr"), sym("act")], 208n, 1n]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cur")], 0n, 0n],
            [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("cur")], 56n, 1n],
            [
              sym("if"),
              [sym("!="), sym("act"), 0n],
              [
                sym("let"),
                [[sym("mlk"), sym("i64"), [sym("+"), sym("act"), 64n]]],
                [sym("call-void"), "rt_spin_lock", sym("mlk")],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 216n, 1n],
                [
                  sym("let"),
                  [[sym("widx"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8n]]],
                  [
                    sym("if"),
                    [sym("<"), sym("widx"), 0n],
                    [
                      sym("progn"),
                      [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                      [sym("sys-void"), sym("futex"), [sym("+"), sym("act"), 216n], 129n, 1n, 0n, 0n, 0n]
                    ],
                    [
                      sym("let"),
                      [
                        [sym("ow"), sym("i64"), 0n],
                        [sym("taken"), sym("i64"), 0n],
                        [sym("need_wake"), sym("i64"), 0n],
                        [sym("wake_peer"), sym("i64"), 0n]
                      ],
                      [
                        sym("while"),
                        [sym("=="), 1n, 1n],
                        [sym("set!"), sym("ow"), [sym("+"), sym("warr"), [sym("*"), sym("widx"), 192n]]],
                        [sym("call-void"), "rt_spin_lock", sym("ow")],
                        [
                          sym("let"),
                          [[sym("widx2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("act")], 8n]]],
                          [
                            sym("if"),
                            [sym("=="), sym("widx2"), sym("widx")],
                            [
                              sym("progn"),
                              [
                                sym("if"),
                                [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n], 5n],
                                [
                                  sym("progn"),
                                  [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 128n, 0n],
                                  [
                                    sym("if"),
                                    [
                                      sym("and"),
                                      [sym("!="), sym("ow"), sym("w")],
                                      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("act")], 144n], 0n]
                                    ],
                                    [
                                      sym("progn"),
                                      [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("act")], 8n, sym("wid")],
                                      [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("ow")],
                                        56n,
                                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 56n], 1n]
                                      ],
                                      [sym("call-void"), "rt_spin_unlock", sym("ow")],
                                      [sym("set!"), sym("ow"), sym("w")],
                                      [sym("call-void"), "rt_spin_lock", sym("ow")],
                                      [
                                        sym("store"),
                                        sym("i64"),
                                        [sym("i64->ptr"), sym("w")],
                                        56n,
                                        [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 56n], 1n]
                                      ]
                                    ]
                                  ],
                                  [
                                    sym("if"),
                                    [
                                      sym("and"),
                                      [sym("=="), sym("ow"), sym("w")],
                                      [sym("!="), sym("take_first"), 0n],
                                      [sym("=="), sym("first_act"), 0n]
                                    ],
                                    [
                                      sym("progn"),
                                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 1n],
                                      [sym("set!"), sym("first_act"), sym("act")],
                                      [sym("set!"), sym("taken"), 1n]
                                    ],
                                    [
                                      sym("progn"),
                                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("act")], 16n, 0n],
                                      [sym("call-void"), "rt_acr_runq_push_locked", sym("ow"), sym("act")],
                                      [
                                        sym("if"),
                                        [sym("=="), sym("ow"), sym("w")],
                                        [sym("set!"), sym("pushed_w"), 1n],
                                        [
                                          sym("progn"),
                                          [sym("set!"), sym("wake_peer"), 1n],
                                          [sym("set!"), sym("need_wake"), [sym("call"), "rt_acr_claim_worker_wake_ex", sym("ow")]],
                                          [
                                            sym("if"),
                                            [
                                              sym("and"),
                                              [sym("!="), sym("need_wake"), 0n],
                                              [
                                                sym("=="),
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 8n],
                                                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("ow")], 16n]
                                              ]
                                            ],
                                            [sym("set!"), sym("wake_peer"), 0n]
                                          ]
                                        ]
                                      ]
                                    ]
                                  ]
                                ]
                              ],
                              [sym("call-void"), "rt_spin_unlock", sym("ow")],
                              [sym("break")]
                            ],
                            [
                              sym("progn"),
                              [sym("call-void"), "rt_spin_unlock", sym("ow")],
                              [sym("set!"), sym("widx"), sym("widx2")],
                              [sym("if"), [sym("<"), sym("widx"), 0n], [sym("break")]]
                            ]
                          ]
                        ]
                      ],
                      [sym("call-void"), "rt_spin_unlock", sym("mlk")],
                      [
                        sym("if"),
                        [sym("!="), sym("need_wake"), 0n],
                        [sym("call-void"), "rt_acr_signal_worker", sym("ow"), sym("need_wake")]
                      ],
                      [
                        sym("if"),
                        [sym("!="), sym("wake_peer"), 0n],
                        [sym("call-void"), "rt_acr_wake_sleeping_peer", sym("ow")]
                      ]
                    ]
                  ]
                ]
              ]
            ],
            [sym("if"), [sym("!="), sym("act"), 0n], [sym("call-void"), "rt_acr_desc_release", sym("act")]],
            [sym("set!"), sym("cur"), sym("nxt")]
          ]
        ],
        [
          sym("if"),
          [sym("!="), sym("pushed_w"), 0n],
          [sym("call-void"), "rt_acr_wake_sleeping_peer_io", sym("w")]
        ],
        [sym("ret"), sym("first_act")]
      ]
    ]
  ];
}

/** Emit pooled 4 KiB (16 KiB AArch64) closure-capture block allocation and bounded release. */
// local
function xaAcrRtCoreCapPool(): unknown {
  return [[sym("routine"), "rt_acr_cap_pgz", null, sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("ret"), [sym("if"), [sym("=="), [sym("arch-id")], 1n], 16384n, 4096n]]], [sym("routine"), "rt_acr_cap_alloc", null, sym("->"), [sym("i64")], [sym("attrs"), sym("noguard")], [sym("let"), [[sym("mslot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 127520n]]], [sym("if"), [sym("!="), sym("mslot"), 0n], [sym("let"), [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n]]], [sym("if"), [sym("!="), sym("hd"), 0n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n], 1n]], [sym("ret"), sym("hd")]]]]]], [sym("let"), [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cap_lock"]], [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_cap_free"]], [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_cap_cnt"]]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("let"), [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]]], [sym("if"), [sym("!="), sym("hd"), 0n], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n], 1n]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_act"]], 0n, 1n], [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret"), sym("hd")]]]], [sym("call-void"), "rt_spin_unlock", sym("lk")]], [sym("let*"), [[sym("pgz"), sym("i64"), [sym("call"), "rt_acr_cap_pgz"]], [sym("m"), sym("i64"), [sym("sys"), sym("mmap"), 0n, sym("pgz"), 3n, 34n, -1n, 0n]]], [sym("if"), [sym("or"), [sym("<="), sym("m"), 0n], [sym("u>"), sym("m"), -4096n]], [sym("ret"), 0n]], [sym("ret"), sym("m")]]], [sym("routine"), "rt_acr_cap_release", [[sym("base"), sym("i64")], [sym("sz"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("if"), [sym("or"), [sym("=="), sym("base"), 0n], [sym("<="), sym("sz"), 0n]], [sym("ret")]], [sym("let"), [[sym("pgz"), sym("i64"), [sym("call"), "rt_acr_cap_pgz"]], [sym("pcap"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0n]]], [sym("if"), [sym("and"), [sym("=="), sym("sz"), sym("pgz")], [sym(">"), sym("pcap"), 0n]], [sym("progn"), [sym("let"), [[sym("mslot"), sym("i64"), [sym("call"), "rt_acr_mag_slot", 127520n]], [sym("wcap"), sym("i64"), [sym("if"), [sym("<"), sym("pcap"), 16n], sym("pcap"), 16n]]], [sym("if"), [sym("!="), sym("mslot"), 0n], [sym("let"), [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n]]], [sym("if"), [sym("<"), sym("cnt"), sym("wcap")], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("base")], 0n, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n, sym("base")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n, [sym("+"), sym("cnt"), 1n]], [sym("if"), [sym("=="), sym("cnt"), 4n], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_act"]], 0n, 1n]], [sym("ret")]]]]]], [sym("let*"), [[sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cap_lock"]], [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_cap_free"]], [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_cap_cnt"]], [sym("nw_c"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_nworkers"]], 0n]], [sym("gmax"), sym("i64"), [sym("if"), [sym(">"), sym("nw_c"), 16n], [sym("shl"), sym("nw_c"), 4n], 256n]], [sym("gcap"), sym("i64"), [sym("if"), [sym("<"), sym("pcap"), 16n], sym("pcap"), sym("gmax")]]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("let"), [[sym("gcnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n]]], [sym("if"), [sym("<"), sym("gcnt"), sym("gcap")], [sym("progn"), [sym("store"), sym("i64"), [sym("i64->ptr"), sym("base")], 0n, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, sym("base")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n, [sym("+"), sym("gcnt"), 1n]], [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_act"]], 0n, 1n], [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("ret")]]]], [sym("call-void"), "rt_spin_unlock", sym("lk")]]]]], [sym("sys-void"), sym("munmap"), sym("base"), sym("sz")], [sym("ret")]], [sym("routine"), "rt_acr_cap_reclaim_idle", [[sym("w"), sym("i64")], [sym("wseq_s"), sym("i64")], [sym("dl"), sym("i64")]], sym("->"), null, [sym("attrs"), sym("noguard")], [sym("let*"), [[sym("pcap"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_pool_cap"]], 0n]], [sym("keep"), sym("i64"), [sym("if"), [sym("<="), sym("pcap"), 16n], 0n, 4n]], [sym("pgz"), sym("i64"), [sym("call"), "rt_acr_cap_pgz"]], [sym("epfd"), sym("i64"), -1n], [sym("mslot"), sym("i64"), [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("w")], 48n], 127520n]]], xaAcrRtCoreIdleEpfd(), [sym("if"), [sym("and"), [sym(">"), sym("keep"), 0n], [sym("<="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n], sym("keep")], [sym("<="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_cap_cnt"]], 0n], sym("keep")]], [sym("ret")]], [sym("if"), [sym("and"), [sym(">"), sym("keep"), 0n], [sym("=="), [sym("call"), "rt_acr_cap_trim_ready"], 0n]], [sym("ret")]], [sym("while"), [sym("and"), [sym(">"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n], sym("keep")], [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n], 0n], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0n]], [sym("let*"), [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n]], [sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n, sym("nx")], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n, [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n], 1n]], [sym("sys-void"), sym("munmap"), sym("hd"), sym("pgz")]]], [sym("let"), [[sym("cp"), sym("i64"), [sym("sym-addr"), "acr_cap_cnt"]], [sym("fp"), sym("i64"), [sym("sym-addr"), "acr_cap_free"]], [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_cap_lock"]]], [sym("while"), [sym("and"), [sym(">"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n], sym("keep")], [sym("=="), [sym("call"), "rt_acr_slab_reclaim_yield", sym("w"), sym("wseq_s"), sym("dl"), sym("epfd")], 0n]], [sym("let"), [[sym("batch"), sym("i64"), 0n]], [sym("call-void"), "rt_spin_lock", sym("lk")], [sym("let"), [[sym("gcnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n]]], [sym("if"), [sym("and"), [sym("=="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("w")], 32n], sym("wseq_s")], [sym(">"), sym("gcnt"), sym("keep")]], [sym("let"), [[sym("want"), sym("i64"), [sym("-"), sym("gcnt"), sym("keep")]], [sym("n"), sym("i64"), 0n]], [sym("if"), [sym(">"), sym("want"), 16n], [sym("set!"), sym("want"), 16n]], [sym("while"), [sym("<"), sym("n"), sym("want")], [sym("let"), [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]]], [sym("if"), [sym("=="), sym("hd"), 0n], [sym("break")]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n, sym("batch")], [sym("set!"), sym("batch"), sym("hd")], [sym("set!"), sym("n"), [sym("+"), sym("n"), 1n]]]], [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n, [sym("-"), sym("gcnt"), sym("n")]]]]], [sym("call-void"), "rt_spin_unlock", sym("lk")], [sym("if"), [sym("=="), sym("batch"), 0n], [sym("break")]], [sym("while"), [sym("!="), sym("batch"), 0n], [sym("let"), [[sym("nx"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("batch")], 0n]]], [sym("sys-void"), sym("munmap"), sym("batch"), sym("pgz")], [sym("set!"), sym("batch"), sym("nx")]]]]]], [sym("ret")]]]];
}

/** Emit zero-mmap small closure-capture copying with fallback to rt_w2p_copy_capture. */
// local
function xaAcrRtCoreCapCopy(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_cap_copy_one_small",
      [
        [sym("vw"), sym("i64")],
        [sym("ns"), sym("i64")],
        [sym("hp"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("ob"), sym("i64")],
        [sym("tab"), sym("i64")],
        [sym("cnt_slot"), sym("i64")],
        [sym("bump_slot"), sym("i64")],
        [sym("end_lim"), sym("i64")],
        [sym("dst_tc"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("tg"), sym("i64"), [sym("and"), sym("vw"), 7n]]],
        [
          sym("if"),
          [sym("or"), [sym("=="), sym("tg"), 0n], [sym("=="), sym("vw"), 7n]],
          [sym("ret"), sym("vw")]
        ],
        [
          sym("let*"),
          [
            [sym("obj"), sym("i64"), [sym("-"), sym("vw"), sym("tg")]],
            [
              sym("in_src"),
              sym("b1"),
              [
                sym("or"),
                [
                  sym("and"),
                  [sym("!="), sym("ns"), 0n],
                  [sym("u>="), sym("obj"), sym("ns")],
                  [sym("u<"), sym("obj"), sym("hp")]
                ],
                [
                  sym("and"),
                  [sym("!="), sym("os"), 0n],
                  [sym("u>="), sym("obj"), sym("os")],
                  [sym("u<"), sym("obj"), sym("ob")]
                ]
              ]
            ]
          ],
          [
            sym("if"),
            [sym("not"), sym("in_src")],
            [
              sym("progn"),
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("tg"), 5n],
                  [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n], 248n], 40n]
                ],
                [sym("ret"), -1n]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("tg"), 2n], [sym("=="), sym("tg"), 5n]],
                [
                  sym("let"),
                  [[sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]]],
                  [
                    sym("if"),
                    [
                      sym("or"),
                      [sym("!="), [sym("and"), sym("hdr"), 4n], 0n],
                      [sym("=="), [sym("and"), sym("hdr"), 248n], 144n]
                    ],
                    [
                      sym("if"),
                      [
                        sym("=="),
                        [sym("call"), "rt_w2p_sbin_register_tc", sym("dst_tc"), [sym("-"), sym("obj"), 16n]],
                        0n
                      ],
                      [sym("ret"), -3n]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [
                  sym("and"),
                  [sym("=="), sym("tg"), 5n],
                  [sym("=="), [sym("and"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n], 248n], 176n]
                ],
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
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64n]], 0n, 1n]
                  ]
                ]
              ],
              [sym("ret"), sym("vw")]
            ]
          ],
          [
            sym("let"),
            [
              [
                sym("idx"),
                sym("i64"),
                [sym("and"), [sym("xor"), [sym("shr"), sym("obj"), 3n], [sym("shr"), sym("obj"), 10n]], 63n]
              ]
            ],
            [
              sym("while"),
              [sym("=="), 1n, 1n],
              [
                sym("let"),
                [
                  [
                    sym("k"),
                    sym("i64"),
                    [
                      sym("load"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("idx"), 4n]]],
                      0n
                    ]
                  ]
                ],
                [sym("if"), [sym("=="), sym("k"), 0n], [sym("break")]],
                [
                  sym("if"),
                  [sym("=="), sym("k"), sym("obj")],
                  [
                    sym("ret"),
                    [
                      sym("load"),
                      sym("i64"),
                      [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("idx"), 4n]]],
                      8n
                    ]
                  ]
                ],
                [sym("set!"), sym("idx"), [sym("and"), [sym("+"), sym("idx"), 1n], 63n]]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cnt_slot")], 0n]],
                [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("obj")], 0n]],
                [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
                [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
                [sym("dst"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0n]]
              ],
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("tg"), 5n], [sym("=="), sym("sub"), 40n]],
                [sym("ret"), -1n]
              ],
              [
                sym("if"),
                [
                  sym("or"),
                  [sym(">="), sym("cnt"), 48n],
                  [sym("u>"), [sym("+"), sym("dst"), sym("totb")], sym("end_lim")]
                ],
                [sym("ret"), -2n]
              ],
              [
                sym("if"),
                [sym("and"), [sym("=="), sym("tg"), 5n], [sym("=="), sym("sub"), 176n]],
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
                    [sym("store-rel"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend"), 64n]], 0n, 1n]
                  ]
                ]
              ],
              [
                sym("let"),
                [[sym("nv"), sym("i64"), [sym("or"), sym("dst"), sym("tg")]]],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("bump_slot")],
                  0n,
                  [sym("+"), sym("dst"), sym("totb")]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("idx"), 4n]]],
                  0n,
                  sym("obj")
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), [sym("+"), sym("tab"), [sym("shl"), sym("idx"), 4n]]],
                  8n,
                  sym("nv")
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cnt_slot")], 0n, [sym("+"), sym("cnt"), 1n]],
                [sym("memcpy"), [sym("i64->ptr"), sym("dst")], [sym("i64->ptr"), sym("obj")], sym("totb")],
                [
                  sym("if"),
                  [sym("and"), [sym("=="), sym("tg"), 5n], [sym("=="), sym("sub"), 176n]],
                  [
                    sym("let"),
                    [[sym("pend2"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("dst")], 16n]]],
                    [
                      sym("if"),
                      [
                        sym("and"),
                        [sym("!="), sym("pend2"), 0n],
                        [sym("!="), sym("pend2"), 1n],
                        [sym("!="), sym("pend2"), 2n]
                      ],
                      [
                        sym("if"),
                        [
                          sym("=="),
                          [sym("call"), "rt_w1s_fut_weak_reg_tc", sym("dst_tc"), sym("dst"), sym("pend2"), 0n],
                          0n
                        ],
                        [sym("ret"), -3n],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("pend2"), 56n]], 0n, 1n]
                      ]
                    ]
                  ]
                ],
                [sym("ret"), sym("nv")]
              ]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_copy_capture",
      [[sym("clo"), sym("val")], [sym("dst_tc"), sym("i64")]],
      sym("->"),
      [sym("val"), sym("i64"), sym("i64"), sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cw"), sym("i64"), [sym("val->i64"), sym("clo")]],
          [sym("cobj"), sym("i64"), [sym("-"), sym("cw"), 4n]],
          [sym("ns"), sym("i64"), [sym("tc-load"), sym("nursery-start")]],
          [sym("hp"), sym("i64"), [sym("hp-get")]],
          [sym("os"), sym("i64"), [sym("tc-load"), sym("old-start")]],
          [sym("ob"), sym("i64"), [sym("tc-load"), sym("old-bump")]],
          [
            sym("in_n"),
            sym("b1"),
            [
              sym("and"),
              [sym("!="), sym("ns"), 0n],
              [sym("u>="), sym("cobj"), sym("ns")],
              [sym("u<"), sym("cobj"), sym("hp")]
            ]
          ],
          [
            sym("in_o"),
            sym("b1"),
            [
              sym("and"),
              [sym("!="), sym("os"), 0n],
              [sym("u>="), sym("cobj"), sym("os")],
              [sym("u<"), sym("cobj"), sym("ob")]
            ]
          ]
        ],
        [
          sym("if"),
          [sym("not"), [sym("or"), sym("in_n"), sym("in_o")]],
          [sym("ret"), sym("clo"), 0n, 0n, 0n]
        ],
        [
          sym("let*"),
          [
            [sym("pgz"), sym("i64"), [sym("call"), "rt_acr_cap_pgz"]],
            [sym("blk"), sym("i64"), [sym("call"), "rt_acr_cap_alloc"]]
          ],
          [
            sym("if"),
            [sym("=="), sym("blk"), 0n],
            [sym("tailcall"), "rt_w2p_copy_capture", sym("clo"), sym("dst_tc")]
          ],
          [
            sym("let*"),
            [
              [sym("tab"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 1024n]]],
              [sym("cnt_slot"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [sym("bump_slot"), sym("i64"), [sym("ptr->i64"), [sym("alloca"), 8n]]],
              [sym("end_lim"), sym("i64"), [sym("+"), sym("blk"), sym("pgz")]],
              [sym("zi"), sym("i64"), 0n]
            ],
            [
              sym("while"),
              [sym("<"), sym("zi"), 1024n],
              [sym("store"), sym("i64"), [sym("i64->ptr"), [sym("+"), sym("tab"), sym("zi")]], 0n, 0n],
              [sym("set!"), sym("zi"), [sym("+"), sym("zi"), 16n]]
            ],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("cnt_slot")], 0n, 0n],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0n, sym("blk")],
            [
              sym("let"),
              [
                [
                  sym("ncw"),
                  sym("i64"),
                  [
                    sym("call"),
                    "rt_acr_cap_copy_one_small",
                    sym("cw"),
                    sym("ns"),
                    sym("hp"),
                    sym("os"),
                    sym("ob"),
                    sym("tab"),
                    sym("cnt_slot"),
                    sym("bump_slot"),
                    sym("end_lim"),
                    sym("dst_tc")
                  ]
                ],
                [sym("ovf"), sym("i64"), 0n]
              ],
              [
                sym("if"),
                [sym("or"), [sym("=="), sym("ncw"), -1n], [sym("=="), sym("ncw"), -3n]],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_acr_cap_release", sym("blk"), sym("pgz")],
                  [sym("ret"), [null], sym("ncw"), 0n, 0n]
                ]
              ],
              [sym("if"), [sym("=="), sym("ncw"), -2n], [sym("set!"), sym("ovf"), 1n]],
              [
                sym("let"),
                [[sym("scan"), sym("i64"), sym("blk")]],
                [
                  sym("while"),
                  [
                    sym("and"),
                    [sym("=="), sym("ovf"), 0n],
                    [sym("u<"), sym("scan"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0n]]
                  ],
                  [
                    sym("let*"),
                    [
                      [sym("hdr"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("scan")], 0n]],
                      [sym("sub"), sym("i64"), [sym("and"), sym("hdr"), 248n]],
                      [sym("totb"), sym("i64"), [sym("shr"), sym("hdr"), 8n]],
                      [sym("sbeg"), sym("i64"), 0n],
                      [sym("send"), sym("i64"), 0n]
                    ],
                    [
                      sym("if"),
                      [sym("=="), sym("sub"), 8n],
                      [
                        sym("progn"),
                        [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 8n]],
                        [sym("set!"), sym("send"), [sym("+"), sym("scan"), 24n]]
                      ],
                      [
                        sym("if"),
                        [
                          sym("or"),
                          [sym("=="), sym("sub"), 24n],
                          [sym("=="), sym("sub"), 64n],
                          [sym("=="), sym("sub"), 120n],
                          [sym("=="), sym("sub"), 152n],
                          [sym("=="), sym("sub"), 176n],
                          [sym("=="), sym("sub"), 200n]
                        ],
                        [
                          sym("progn"),
                          [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 8n]],
                          [sym("set!"), sym("send"), [sym("+"), sym("scan"), 16n]]
                        ],
                        [
                          sym("if"),
                          [sym("=="), sym("sub"), 168n],
                          [
                            sym("progn"),
                            [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 16n]],
                            [sym("set!"), sym("send"), [sym("+"), sym("scan"), 24n]]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("sub"), 32n],
                            [
                              sym("progn"),
                              [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 32n]],
                              [sym("set!"), sym("send"), [sym("+"), sym("scan"), sym("totb")]]
                            ],
                            [
                              sym("if"),
                              [sym("or"), [sym("=="), sym("sub"), 104n], [sym("=="), sym("sub"), 232n]],
                              [
                                sym("progn"),
                                [sym("set!"), sym("sbeg"), [sym("+"), sym("scan"), 16n]],
                                [sym("set!"), sym("send"), [sym("+"), sym("scan"), sym("totb")]]
                              ]
                            ]
                          ]
                        ]
                      ]
                    ],
                    [
                      sym("let"),
                      [[sym("p"), sym("i64"), sym("sbeg")]],
                      [
                        sym("while"),
                        [sym("u<"), sym("p"), sym("send")],
                        [
                          sym("let*"),
                          [
                            [sym("ov"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n]],
                            [
                              sym("nv"),
                              sym("i64"),
                              [
                                sym("call"),
                                "rt_acr_cap_copy_one_small",
                                sym("ov"),
                                sym("ns"),
                                sym("hp"),
                                sym("os"),
                                sym("ob"),
                                sym("tab"),
                                sym("cnt_slot"),
                                sym("bump_slot"),
                                sym("end_lim"),
                                sym("dst_tc")
                              ]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("or"), [sym("=="), sym("nv"), -1n], [sym("=="), sym("nv"), -3n]],
                            [
                              sym("progn"),
                              [sym("call-void"), "rt_acr_cap_release", sym("blk"), sym("pgz")],
                              [sym("ret"), [null], sym("nv"), 0n, 0n]
                            ]
                          ],
                          [
                            sym("if"),
                            [sym("=="), sym("nv"), -2n],
                            [sym("progn"), [sym("set!"), sym("ovf"), 1n], [sym("break")]]
                          ],
                          [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, sym("nv")]
                        ],
                        [sym("set!"), sym("p"), [sym("+"), sym("p"), 8n]]
                      ]
                    ],
                    [sym("set!"), sym("scan"), [sym("+"), sym("scan"), sym("totb")]]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("ovf"), 0n],
                [
                  sym("progn"),
                  [sym("call-void"), "rt_w2p_sbin_release_all_tc", sym("dst_tc"), 1n],
                  [sym("call-void"), "rt_w1s_fut_weak_release_all", sym("dst_tc"), 0n],
                  [sym("call-void"), "rt_w2p_fut_drain_dead", sym("dst_tc")],
                  [sym("call-void"), "rt_w1s_fut_weak_unmap_tab", sym("dst_tc")],
                  [sym("call-void"), "rt_acr_cap_release", sym("blk"), sym("pgz")],
                  [sym("tailcall"), "rt_w2p_copy_capture", sym("clo"), sym("dst_tc")]
                ]
              ],
              [
                sym("ret"),
                [sym("i64->val"), sym("ncw")],
                sym("blk"),
                [sym("load"), sym("i64"), [sym("i64->ptr"), sym("bump_slot")], 0n],
                sym("end_lim")
              ]
            ]
          ]
        ]
      ]
    ]
  ];
}

/**
 * Emit the ACR old-gen slab pool's size classes (buckets: 64K, 128K, 256K, 512K, 1M, 2M), the promotion limit of a
 * pooled slab, and the byte cap with its CAS reservation.
 */
// local
function xaAcrRtCoreOldPoolSizing(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_old_bucket",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("=="), sym("sz"), 65536n], [sym("ret"), 0n]],
      [sym("if"), [sym("=="), sym("sz"), 131072n], [sym("ret"), 1n]],
      [sym("if"), [sym("=="), sym("sz"), 262144n], [sym("ret"), 2n]],
      [sym("if"), [sym("=="), sym("sz"), 524288n], [sym("ret"), 3n]],
      [sym("if"), [sym("=="), sym("sz"), 1048576n], [sym("ret"), 4n]],
      [sym("if"), [sym("=="), sym("sz"), 2097152n], [sym("ret"), 5n]],
      [sym("ret"), -1n]
    ],
    [
      sym("routine"),
      "rt_acr_old_soft_end",
      [
        [sym("tc"), sym("i64")],
        [sym("os"), sym("i64")],
        [sym("oe"), sym("i64")],
        [sym("nsz"), sym("i64")]
      ],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("osz"), sym("i64"), [sym("-"), sym("oe"), sym("os")]]],
        [
          sym("if"),
          [
            sym("or"),
            [sym("u<"), sym("osz"), 65536n],
            [sym("u>"), sym("osz"), 2097152n],
            [sym("!="), [sym("and"), sym("osz"), [sym("-"), sym("osz"), 1n]], 0n],
            [sym("!="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 122904n], 0n]
          ],
          [sym("ret"), sym("oe")]
        ],
        [
          sym("let*"),
          [
            [sym("semi"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("tc")], 80n]],
            [
              sym("lim"),
              sym("i64"),
              [
                sym("+"),
                [
                  sym("+"),
                  sym("os"),
                  [sym("+"), [sym("if"), [sym("u<"), sym("semi"), 65536n], 65536n, sym("semi")], sym("nsz")]
                ],
                4096n
              ]
            ]
          ],
          [sym("ret"), [sym("if"), [sym("u<"), sym("lim"), sym("oe")], sym("lim"), sym("oe")]]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_old_pool_reserve",
      [[sym("sz"), sym("i64")], [sym("cap"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("bp"), sym("ptr"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]]]],
        [
          sym("while"),
          [sym("=="), 1n, 1n],
          [
            sym("let"),
            [[sym("cur"), sym("i64"), [sym("load-acq"), sym("i64"), sym("bp"), 0n]]],
            [
              sym("if"),
              [sym("or"), [sym("<"), sym("cur"), 0n], [sym("u>"), [sym("+"), sym("cur"), sym("sz")], sym("cap")]],
              [sym("ret"), 0n]
            ],
            [
              sym("let-mv"),
              [[sym("_old"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), sym("bp"), 0n, sym("cur"), [sym("+"), sym("cur"), sym("sz")]],
              [sym("if"), sym("ok"), [sym("ret"), 1n]]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_old_pool_cap",
      null,
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("cp"), sym("i64"), [sym("sym-addr"), "acr_old_pool_cap"]],
          [sym("raw"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n]]
        ],
        [
          sym("if"),
          [sym("=="), sym("raw"), 0n],
          [
            sym("let"),
            [
              [
                sym("ocap"),
                sym("i64"),
                [
                  sym("call"),
                  "rt_acr_parse_env_u64",
                  [sym("val->i64"), [sym("data"), "acr_d_env_old_pool_cap"]],
                  23n,
                  67108864n,
                  0n,
                  1073741824n
                ]
              ]
            ],
            [
              sym("let-mv"),
              [[sym("old"), sym("i64")], [sym("ok"), sym("b1")]],
              [sym("cas"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n, 0n, [sym("+"), sym("ocap"), 1n]],
              [sym("set!"), sym("raw"), [sym("if"), sym("ok"), [sym("+"), sym("ocap"), 1n], sym("old")]]
            ]
          ]
        ],
        [sym("ret"), [sym("if"), [sym(">"), sym("raw"), 0n], [sym("-"), sym("raw"), 1n], 0n]]
      ]
    ]
  ];
}

/** Emit byte-capped power-of-2 ACR old-gen slab pool allocation and release (zero-filled reuse, warm or page-dropped). */
// local
function xaAcrRtCoreOldPool(): unknown {
  return [
    [
      sym("routine"),
      "rt_acr_old_alloc",
      [[sym("sz"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("let*"),
        [
          [sym("b"), sym("i64"), [sym("call"), "rt_acr_old_bucket", sym("sz")]],
          [
            sym("cap"),
            sym("i64"),
            [sym("if"), [sym(">="), sym("b"), 0n], [sym("call"), "rt_acr_old_pool_cap"], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym(">="), sym("b"), 0n], [sym(">"), sym("cap"), 0n]],
          [
            sym("progn"),
            [
              sym("xadd"),
              sym("i64"),
              [sym("i64->ptr"), [sym("+"), [sym("sym-addr"), "acr_old_bkt_act"], [sym("shl"), sym("b"), 3n]]],
              0n,
              1n
            ],
            [
              sym("let"),
              [
                [
                  sym("mslot"),
                  sym("i64"),
                  [sym("call"), "rt_acr_mag_slot", [sym("+"), 127792n, [sym("shl"), sym("b"), 4n]]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), sym("mslot"), 0n],
                [
                  sym("let"),
                  [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n]]],
                  [
                    sym("if"),
                    [sym("!="), sym("hd"), 0n],
                    [
                      sym("progn"),
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("mslot")],
                        0n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("mslot")],
                        8n,
                        [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n], 1n]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n, 0n],
                      [
                        sym("xadd"),
                        sym("i64"),
                        [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]],
                        0n,
                        [sym("-"), 0n, sym("sz")]
                      ],
                      [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_hits"]], 0n, 1n],
                      [sym("ret"), sym("hd")]
                    ]
                  ]
                ]
              ]
            ],
            [
              sym("let*"),
              [
                [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_old_pool_lock"]],
                [
                  sym("fp"),
                  sym("i64"),
                  [sym("+"), [sym("sym-addr"), "acr_old_pool_free"], [sym("shl"), sym("b"), 3n]]
                ],
                [
                  sym("cp"),
                  sym("i64"),
                  [sym("+"), [sym("sym-addr"), "acr_old_pool_cnt"], [sym("shl"), sym("b"), 3n]]
                ]
              ],
              [
                sym("if"),
                [sym("!="), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n], 0n],
                [
                  sym("progn"),
                  [
                    sym("if"),
                    [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
                    [sym("call-void"), "rt_spin_lock", sym("lk")]
                  ],
                  [
                    sym("let"),
                    [[sym("hd"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]]],
                    [
                      sym("if"),
                      [sym("!="), sym("hd"), 0n],
                      [
                        sym("progn"),
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("fp")],
                          0n,
                          [sym("load"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n]
                        ],
                        [
                          sym("store"),
                          sym("i64"),
                          [sym("i64->ptr"), sym("cp")],
                          0n,
                          [sym("-"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n], 1n]
                        ],
                        [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n],
                        [sym("store"), sym("i64"), [sym("i64->ptr"), sym("hd")], 0n, 0n],
                        [
                          sym("xadd"),
                          sym("i64"),
                          [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]],
                          0n,
                          [sym("-"), 0n, sym("sz")]
                        ],
                        [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_hits"]], 0n, 1n],
                        [sym("ret"), sym("hd")]
                      ]
                    ]
                  ],
                  [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n]
                ]
              ]
            ],
            [sym("xadd"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_misses"]], 0n, 1n]
          ]
        ],
        [sym("ret"), [sym("sys"), sym("mmap"), 0n, sym("sz"), 3n, 34n, -1n, 0n]]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_old_dn_zero",
      [[sym("p"), sym("i64")], [sym("pg"), sym("i64")]],
      sym("->"),
      [sym("i64")],
      [sym("attrs"), sym("noguard")],
      [
        sym("impl"),
        [sym("apple"), [sym("ret"), 0n]],
        [
          sym("portable"),
          [
            sym("let*"),
            [
              [sym("st"), sym("i64"), [sym("sym-addr"), "acr_old_pool_dnz"]],
              [sym("v"), sym("i64"), [sym("load-acq"), sym("i64"), [sym("i64->ptr"), sym("st")], 0n]]
            ],
            [sym("if"), [sym("!="), sym("v"), 0n], [sym("ret"), [sym("if"), [sym("=="), sym("v"), 1n], 1n, 0n]]],
            [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, -1n],
            [
              sym("let*"),
              [
                [
                  sym("rc"),
                  sym("i64"),
                  [sym("call"), "rt_acr_madvise_inward", sym("p"), [sym("+"), sym("p"), sym("pg")]]
                ],
                [
                  sym("ok"),
                  sym("i64"),
                  [
                    sym("if"),
                    [
                      sym("and"),
                      [sym("=="), sym("rc"), 0n],
                      [sym("=="), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n], 0n]
                    ],
                    1n,
                    0n
                  ]
                ]
              ],
              [
                sym("if"),
                [sym("=="), sym("ok"), 0n],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("p")], 0n, 0n]
              ],
              [
                sym("store-rel"),
                sym("i64"),
                [sym("i64->ptr"), sym("st")],
                0n,
                [sym("if"), [sym("=="), sym("ok"), 0n], 2n, 1n]
              ],
              [sym("ret"), sym("ok")]
            ]
          ]
        ]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_old_zero",
      [[sym("p"), sym("i64")], [sym("sz"), sym("i64")], [sym("zlen"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [
        sym("let"),
        [[sym("pg"), sym("i64"), [sym("call"), "rt_acr_pagesz"]]],
        [
          sym("if"),
          [
            sym("and"),
            [
              sym("u>"),
              [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]], 0n],
              [sym("call"), "rt_acr_old_warm_cap"]
            ],
            [sym(">="), sym("pg"), 4096n],
            [sym("u<"), sym("pg"), sym("zlen")],
            [sym("=="), [sym("and"), sym("p"), [sym("-"), sym("pg"), 1n]], 0n],
            [sym("=="), [sym("and"), sym("sz"), [sym("-"), sym("pg"), 1n]], 0n],
            [sym("!="), [sym("call"), "rt_acr_old_dn_zero", [sym("+"), sym("p"), sym("pg")], sym("pg")], 0n]
          ],
          [
            sym("progn"),
            [sym("memset"), [sym("i64->ptr"), sym("p")], [sym("trunc"), sym("i8"), 0n], sym("pg")],
            [
              sym("if"),
              [
                sym("!="),
                [
                  sym("call"),
                  "rt_acr_madvise_inward",
                  [sym("+"), sym("p"), sym("pg")],
                  [
                    sym("+"),
                    sym("p"),
                    [sym("and"), [sym("+"), sym("zlen"), [sym("-"), sym("pg"), 1n]], [sym("-"), 0n, sym("pg")]]
                  ]
                ],
                0n
              ],
              [
                sym("memset"),
                [sym("i64->ptr"), [sym("+"), sym("p"), sym("pg")]],
                [sym("trunc"), sym("i8"), 0n],
                [sym("-"), sym("zlen"), sym("pg")]
              ]
            ]
          ],
          [sym("memset"), [sym("i64->ptr"), sym("p")], [sym("trunc"), sym("i8"), 0n], sym("zlen")]
        ],
        [sym("ret")]
      ]
    ],
    [
      sym("routine"),
      "rt_acr_old_free",
      [[sym("p"), sym("i64")], [sym("sz"), sym("i64")], [sym("used"), sym("i64")]],
      sym("->"),
      null,
      [sym("attrs"), sym("noguard")],
      [sym("if"), [sym("or"), [sym("=="), sym("p"), 0n], [sym("<="), sym("sz"), 0n]], [sym("ret")]],
      [
        sym("if"),
        [sym("=="), sym("sz"), [sym("call"), "rt_acr_cap_pgz"]],
        [sym("tailcall"), "rt_acr_cap_release", sym("p"), sym("sz")]
      ],
      [
        sym("let*"),
        [
          [sym("b"), sym("i64"), [sym("call"), "rt_acr_old_bucket", sym("sz")]],
          [
            sym("cap"),
            sym("i64"),
            [sym("if"), [sym(">="), sym("b"), 0n], [sym("call"), "rt_acr_old_pool_cap"], 0n]
          ]
        ],
        [
          sym("if"),
          [sym("and"), [sym(">="), sym("b"), 0n], [sym(">"), sym("cap"), 0n]],
          [
            sym("if"),
            [sym("!="), [sym("call"), "rt_acr_old_pool_reserve", sym("sz"), sym("cap")], 0n],
            [
              sym("let*"),
              [
                [
                  sym("zlen0"),
                  sym("i64"),
                  [
                    sym("if"),
                    [sym("or"), [sym("<"), sym("used"), 0n], [sym("u>"), sym("used"), sym("sz")]],
                    sym("sz"),
                    [sym("and"), [sym("+"), sym("used"), 7n], -8n]
                  ]
                ],
                [
                  sym("zlen"),
                  sym("i64"),
                  [sym("if"), [sym("u>"), sym("zlen0"), sym("sz")], sym("sz"), sym("zlen0")]
                ],
                [
                  sym("mslot"),
                  sym("i64"),
                  [sym("call"), "rt_acr_mag_slot", [sym("+"), 127792n, [sym("shl"), sym("b"), 4n]]]
                ],
                [sym("wcap"), sym("i64"), [sym("if"), [sym(">"), sym("b"), 3n], 1n, [sym("shr"), 8n, sym("b")]]]
              ],
              [
                sym("if"),
                [sym("!="), sym("mslot"), 0n],
                [
                  sym("let"),
                  [[sym("cnt"), sym("i64"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n]]],
                  [
                    sym("if"),
                    [sym("<"), sym("cnt"), sym("wcap")],
                    [
                      sym("progn"),
                      [
                        sym("if"),
                        [sym(">"), sym("zlen"), 0n],
                        [sym("memset"), [sym("i64->ptr"), sym("p")], [sym("trunc"), sym("i8"), 0n], sym("zlen")]
                      ],
                      [
                        sym("store"),
                        sym("i64"),
                        [sym("i64->ptr"), sym("p")],
                        0n,
                        [sym("load"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n]
                      ],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 0n, sym("p")],
                      [sym("store"), sym("i64"), [sym("i64->ptr"), sym("mslot")], 8n, [sym("+"), sym("cnt"), 1n]],
                      [sym("ret")]
                    ]
                  ]
                ]
              ],
              [
                sym("if"),
                [sym(">"), sym("zlen"), 0n],
                [sym("call-void"), "rt_acr_old_zero", sym("p"), sym("sz"), sym("zlen")]
              ],
              [
                sym("let*"),
                [
                  [sym("lk"), sym("i64"), [sym("sym-addr"), "acr_old_pool_lock"]],
                  [
                    sym("fp"),
                    sym("i64"),
                    [sym("+"), [sym("sym-addr"), "acr_old_pool_free"], [sym("shl"), sym("b"), 3n]]
                  ],
                  [
                    sym("cp"),
                    sym("i64"),
                    [sym("+"), [sym("sym-addr"), "acr_old_pool_cnt"], [sym("shl"), sym("b"), 3n]]
                  ]
                ],
                [
                  sym("if"),
                  [sym("!="), [sym("xchg"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 1n], 0n],
                  [sym("call-void"), "rt_spin_lock", sym("lk")]
                ],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("p")],
                  0n,
                  [sym("load"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n]
                ],
                [sym("store"), sym("i64"), [sym("i64->ptr"), sym("fp")], 0n, sym("p")],
                [
                  sym("store"),
                  sym("i64"),
                  [sym("i64->ptr"), sym("cp")],
                  0n,
                  [sym("+"), [sym("load"), sym("i64"), [sym("i64->ptr"), sym("cp")], 0n], 1n]
                ],
                [sym("store-rel"), sym("i64"), [sym("i64->ptr"), sym("lk")], 0n, 0n]
              ],
              [
                sym("if"),
                [
                  sym("u>"),
                  [sym("load-acq"), sym("i64"), [sym("i64->ptr"), [sym("sym-addr"), "acr_old_pool_bytes"]], 0n],
                  [sym("call"), "rt_acr_old_warm_cap"]
                ],
                [sym("call-void"), "rt_acr_old_pool_trim_idle", 0n, 0n, 0n, -1n]
              ],
              [sym("ret")]
            ]
          ]
        ]
      ],
      [sym("sys-void"), sym("munmap"), sym("p"), sym("sz")],
      [sym("ret")]
    ]
  ];
}

/**
 * Return Alien-S v2 routines for env config parsing, the refcounted descriptor pool,
 * 65536-bucket actor hash table, runqueue helpers, and lazy main actor setup.
 */
export function xaAcrRtCoreRoutines(): unknown {
  return [...xaAcrRtCoreEnvAndTcCleanup(), ...xaAcrRtCoreSlabAlloc(), ...xaAcrRtCoreSlabRelease(), ...xaAcrRtCoreSlabIdle(), ...xaAcrRtCoreTcPoolGet(), ...xaAcrRtCoreTcPoolState(), ...xaAcrRtCoreCapPool(), ...xaAcrRtCoreCapCopy(), ...xaAcrRtCoreOldPoolSizing(), ...xaAcrRtCoreOldPool(), ...xaAcrRtOldPoolMaint(), ...xaAcrRtOldPoolDrain(), ...xaAcrRtCoreCompactBlocks(), ...xaAcrRtCoreMsgMag(), ...xaAcrRtCoreMsgPool(), ...xaAcrRtCoreMsgPoolMaint(), ...xaAcrRtCoreSparseSnapshot(), ...xaAcrRtCoreStackImage(), ...xaAcrRtCoreStackAttach(), ...xaAcrRtCoreSpawnArgs(), ...xaAcrRtCoreDescriptors(), ...xaAcrRtCoreActorTable(), ...xaAcrRtCoreActorTableUnlink(), ...xaAcrRtCoreTimerHeap(), ...xaAcrRtCoreRunqueuePop(), ...xaAcrRtCorePeerWake(), ...xaAcrRtCoreSteal(), ...xaAcrRtCoreIoWake(), ...xaAcrRtCoreIoWakeBatch(), ...xaAcrRtCoreMainActor()];
}

